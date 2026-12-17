# SPDX-License-Identifier: GPL-3.0-only
"""The launcher's icon, drawn from the shapes below: a cut-corner tile with a sonar scope on it, its sweep, and one
red blip: something there that cannot be seen.

Nothing of the game is in it. The drawing method (flat shapes sampled on a 4 by 4 grid, written as a
Windows .ico) is that of Command Mission Recomp's launcher (github.com/desmou/MMXCMRecomp,
GPL-3.0-only), by the same maintainer, as Mega Man 8 Recomp's launcher has it.
"""
import math
import struct
import zlib

# The scope's centre, on a 64-unit square
CX, CY = 32, 34


def circle(cx, cy, r, steps=48):
    return [(cx + r * math.cos(2 * math.pi * i / steps), cy + r * math.sin(2 * math.pi * i / steps)) for i in range(steps)]


def ring(cx, cy, outer, inner, steps=48):
    """A ring as one outline: round the outside, across, and back round the inside (the fill is even-odd)."""
    out = circle(cx, cy, outer, steps)
    back = list(reversed(circle(cx, cy, inner, steps)))
    return out + [out[0], back[-1]] + back + [back[-1]]


def wedge(cx, cy, r, start, end, steps=16):
    """A slice of the scope from angle `start` to `end` (degrees, clockwise from the right, as the screen's y goes down)."""
    return [(cx, cy)] + [(cx + r * math.cos(math.radians(start + (end - start) * i / steps)),
                          cy + r * math.sin(math.radians(start + (end - start) * i / steps))) for i in range(steps + 1)]


def bar(x1, y1, x2, y2, width):
    """A straight line of some width, as a long thin quadrilateral."""
    dx, dy = x2 - x1, y2 - y1
    length = math.hypot(dx, dy)
    nx, ny = -dy / length * width / 2, dx / length * width / 2
    return [(x1 + nx, y1 + ny), (x2 + nx, y2 + ny), (x2 - nx, y2 - ny), (x1 - nx, y1 - ny)]


SWEEP = -30  # (where the sweep has got to; it turns clockwise, from straight up)
BLIP = (CX + 19 * math.cos(math.radians(-62)), CY + 19 * math.sin(math.radians(-62)))

# Coordinates on a 64-unit square, drawn in this order. Each shape has one flat, fully opaque colour.
SHAPES = [
    ((13, 25, 48), [(3, 0), (63, 0), (63, 53), (53, 63), (0, 63), (0, 4)]),
    ((22, 44, 82), [(3, 0), (51, 0), (0, 52), (0, 4)]),
    ((255, 196, 84), [(47, 4), (59, 4), (56, 7), (44, 7)]),
    ((8, 18, 38), circle(CX, CY, 26.5)),                       # the scope
    ((24, 78, 122), wedge(CX, CY, 24, -90, SWEEP)),             # what the sweep has just passed over
    ((34, 82, 128), bar(CX - 24, CY, CX + 24, CY, 1)),          # its cross
    ((34, 82, 128), bar(CX, CY - 24, CX, CY + 24, 1)),
    ((96, 214, 244), ring(CX, CY, 24.5, 22.5)),                 # its three rings, fainter inwards
    ((62, 160, 214), ring(CX, CY, 17, 15.2)),
    ((46, 124, 190), ring(CX, CY, 9.5, 8)),
    ((190, 238, 252), bar(CX, CY, CX + 24 * math.cos(math.radians(SWEEP)), CY + 24 * math.sin(math.radians(SWEEP)), 1.4)),
    ((255, 196, 84), circle(CX, CY, 2.2, 16)),                  # where you are
    ((110, 36, 52), ring(BLIP[0], BLIP[1], 6, 4.8, 24)),        # and the blip, with its echo round it
    ((236, 72, 80), circle(BLIP[0], BLIP[1], 3.4, 20)),
]


def rgba(size):
    """Sample each pixel on a 4×4 grid and retain transparency at the tile edges."""
    side = size * 4
    canvas = bytearray(side * side * 4)
    for color, points in SHAPES:
        scaled = [(x * side / 64, y * side / 64) for x, y in points]
        edges = list(zip(scaled, scaled[1:] + scaled[:1]))
        pixel = bytes((*color, 255))
        for row in range(side):
            y = row + 0.5
            xs = sorted(x1 + (y-y1) * (x2-x1) / (y2-y1)
                        for (x1, y1), (x2, y2) in edges if min(y1, y2) <= y < max(y1, y2))
            for first, last in zip(xs[::2], xs[1::2]):
                start, end = max(0, math.ceil(first - 0.5)), min(side, math.ceil(last - 0.5))
                if end > start:
                    offset = 4 * (row * side + start)
                    canvas[offset:offset + (end-start)*4] = pixel * (end-start)
    result = bytearray(size * size * 4)
    for y in range(size):
        for x in range(size):
            offset = (4*y*side + 4*x) * 4
            samples = b''.join(canvas[i:i+16] for i in range(offset, offset+4*side*4, side*4))
            count = sum(samples[3::4]) // 255
            if count:
                color = [sum(samples[channel::4]) // count for channel in range(3)]
                i = 4 * (y * size + x)
                result[i:i+4] = bytes((*color, (255 * count + 8) // 16))
    return bytes(result)


def icon_image(size, pixels):
    row_size = size * 4
    xor = bytearray()
    mask = bytearray()
    for y in reversed(range(size)):
        row = pixels[y*row_size:(y+1)*row_size]
        bgra = bytearray(row)
        bgra[0::4], bgra[2::4] = row[2::4], row[0::4]
        xor.extend(bgra)
        bits = bytearray(4 * ((size + 31) // 32))
        for x, alpha in enumerate(row[3::4]):
            if alpha == 0:
                bits[x // 8] |= 128 >> (x % 8)
        mask.extend(bits)
    return struct.pack('<IiiHHIIiiII', 40, size, 2*size, 1, 32, 0, len(xor), 0, 0, 0, 0) + xor + mask


def windows_icon(render=rgba):
    """Return the .ico file and the expected PE resources in directory order."""
    images = {size: icon_image(size, render(size)) for size in (16, 24, 32, 48, 64, 128, 256)}
    header = bytearray(struct.pack('<HHH', 0, 1, len(images)))
    position = len(header) + 16 * len(images)
    for size, image in images.items():
        dim = size % 256
        header.extend(struct.pack('<BBBBHHII', dim, dim, 0, 0, 1, 32, len(image), position))
        position += len(image)
    return bytes(header) + b''.join(images.values()), images


def png(size, render=rgba):
    """The icon as a PNG file (for the Linux launcher: its window, and its entry in the applications menu)."""
    pixels = render(size)
    rows = b"".join(b"\0" + pixels[y * size * 4:(y + 1) * size * 4] for y in range(size))

    def chunk(kind, body):
        return struct.pack(">I", len(body)) + kind + body + struct.pack(">I", zlib.crc32(kind + body))
    return (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", size, size, 8, 6, 0, 0, 0)) +
            chunk(b"IDAT", zlib.compress(rows, 9)) + chunk(b"IEND", b""))
