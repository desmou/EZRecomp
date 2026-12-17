// SPDX-License-Identifier: GPL-3.0-only
// Enemy Zero's four discs, for both launchers: which of them a disc image is (the number in its header, "CD-1/4" to
// "CD-4/4"), and the others: those the player chose by hand, and those found beside the one the player chose. The launcher only reads them: never copies,
// moves or changes them. (scripts/build_game.py finds them the same way for the setup.)
#pragma once

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>
#include <vector>

namespace discs {

namespace fs = std::filesystem;

// The names the game's discs go by, in their numbers' order (game.cfg's `discs`)
inline std::string name(int number) {
    return number >= 1 && number <= 4 ? "Disc " + std::to_string(number - 1) : "a disc of the game";
}

// The file a .cue's first (data) track is in, or the image itself
inline fs::path data_track(const fs::path& image) {
    std::string ext = image.extension().string();
    std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return char(std::tolower(c)); });
    if (ext != ".cue") return image;
    std::ifstream in(image);
    std::string line;
    while (std::getline(in, line)) {
        const size_t at = line.find("FILE"), open = line.find('"'), close = line.rfind('"');
        if (at != std::string::npos && open != std::string::npos && close > open) {
            const std::string file = line.substr(open + 1, close - open - 1); // (UTF-8)
            return image.parent_path() / fs::path(std::u8string(file.begin(), file.end()));
        }
    }
    return {};
}

// The product number and the disc's number from a .cue or .iso's header; false if it is not a Saturn disc
inline bool identify(const fs::path& image, std::string& product, int& number) {
    std::ifstream in(data_track(image), std::ios::binary);
    std::array<unsigned char, 16 + 256> start{};
    if (!in.read(reinterpret_cast<char*>(start.data()), start.size())) return false;
    static const unsigned char sync[12] = {0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0};
    const unsigned char* header = std::memcmp(start.data(), sync, 12) == 0 ? start.data() + 16 : start.data();
    if (std::memcmp(header, "SEGA SEGASATURN ", 16) != 0) return false;
    product.assign(reinterpret_cast<const char*>(header) + 0x20, 10);
    while (!product.empty() && product.back() == ' ') product.pop_back();
    const std::string field(reinterpret_cast<const char*>(header) + 0x38, 8);
    number = 0;
    std::sscanf(field.c_str(), "CD-%d/", &number);
    return true;
}

// Where one of the other discs came from, for the window
struct Other {
    fs::path image;
    int number = 0;
    bool by_hand = false; // chosen on the Build page's line, or given by RecompLauncher (not found beside the chosen one)
};

// The game's other discs: those chosen by hand first (`by_hand`: launcher.ini's other_disc lines, or RecompLauncher's
// --disc), then those beside the chosen one: in its folder, the folders in that, and the folders beside its folder (where
// each disc of a set has a folder of its own). The first of each number; the chosen one's number left out.
inline std::vector<Other> find(const fs::path& chosen, const std::string& wanted_product, const std::vector<fs::path>& by_hand = {}) {
    std::vector<Other> found;
    std::string product;
    int number = 0;
    if (chosen.empty() || !identify(chosen, product, number) || product != wanted_product) return found;
    std::vector<int> numbers{number};
    auto take = [&](const fs::path& image, bool hand) {
        int other = 0;
        if (identify(image, product, other) && product == wanted_product && other > 0 &&
            std::find(numbers.begin(), numbers.end(), other) == numbers.end()) {
            numbers.push_back(other);
            found.push_back({image, other, hand});
        }
    };
    std::error_code ec;
    for (const fs::path& image : by_hand)
        if (!image.empty() && fs::is_regular_file(image, ec)) take(image, true);
    const fs::path folder = fs::absolute(chosen, ec).parent_path();
    std::vector<fs::path> folders{folder};
    for (const fs::path& top : {folder, folder.parent_path()})
        for (const auto& entry : fs::directory_iterator(top, fs::directory_options::skip_permission_denied, ec))
            if (entry.is_directory(ec) && entry.path() != folder) folders.push_back(entry.path());
    for (const fs::path& where : folders) {
        std::vector<fs::path> images;
        for (const auto& entry : fs::directory_iterator(where, fs::directory_options::skip_permission_denied, ec)) {
            std::string ext = entry.path().extension().string();
            std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return char(std::tolower(c)); });
            if (entry.is_regular_file(ec) && (ext == ".cue" || ext == ".iso")) images.push_back(entry.path());
        }
        std::sort(images.begin(), images.end());
        for (const fs::path& image : images) take(image, false);
    }
    std::sort(found.begin(), found.end(), [](const Other& a, const Other& b) { return a.number < b.number; });
    return found;
}
inline std::vector<fs::path> others(const fs::path& chosen, const std::string& wanted_product, const std::vector<fs::path>& by_hand = {}) {
    std::vector<fs::path> images;
    for (const Other& other : find(chosen, wanted_product, by_hand)) images.push_back(other.image);
    return images;
}

// For the window's Disc line: which disc the chosen one is ("Disc 1")
inline std::string summary(const fs::path& chosen) {
    std::string product;
    int number = 0;
    return identify(chosen, product, number) ? name(number) : std::string();
}

// For the window's Other discs line: each of the other three, and where it is ("Discs 0 and 2 beside it, Disc 3 by
// hand" or "Disc 3 by hand, Discs 0 and 1 missing"; the game asks for a missing one when it needs it)
inline std::string others_line(const fs::path& chosen, const std::string& wanted_product, const std::vector<fs::path>& by_hand,
                               int count) {
    std::string product;
    int number = 0;
    if (chosen.empty() || !identify(chosen, product, number) || product != wanted_product) return "none";
    const std::vector<Other> found = find(chosen, wanted_product, by_hand);
    auto names = [](const std::vector<int>& list) {
        std::string text = list.size() == 1 ? "Disc " : "Discs ";
        for (size_t i = 0; i < list.size(); ++i)
            text += (i == 0 ? "" : i + 1 == list.size() ? " and " : ", ") + std::to_string(list[i] - 1);
        return text;
    };
    std::vector<int> beside, hand, missing;
    for (int n = 1; n <= count; ++n) {
        if (n == number) continue;
        const auto it = std::find_if(found.begin(), found.end(), [n](const Other& o) { return o.number == n; });
        (it == found.end() ? missing : it->by_hand ? hand : beside).push_back(n);
    }
    std::string text;
    if (!beside.empty()) text += names(beside) + " beside it";
    if (!hand.empty()) text += (text.empty() ? "" : ", ") + names(hand) + " by hand";
    if (!missing.empty()) text += (text.empty() ? "" : ", ") + names(missing) + " missing";
    return text;
}

// What the window tells a player before any disc is chosen: which one to choose, and where the others are looked for
inline std::string choose_line() {
    return "Choose disc… takes any of the four discs, but choose Disc 0, where the game begins: its .cue file, with its .bin "
           "files beside it, or an .iso. The other three are found in its folder or in folders beside it.";
}

// The footer's line once the game is built and a disc is chosen: where Play starts from that disc, and the discs not
// found (the game waits on its "insert disc" screen for one it was not given)
inline std::string ready_line(const fs::path& chosen, const std::string& wanted_product, const std::vector<fs::path>& by_hand,
                              int count) {
    std::string product;
    int number = 0;
    if (chosen.empty() || !identify(chosen, product, number) || product != wanted_product) return "Ready. Click Play.";
    std::string text = number == 1 ? "Ready. Click Play: the game starts on Disc 0, with the opening and the training."
                       : number == 2 ? "Ready. Click Play: the game starts on Disc 1's title (NEW GAME, LOAD). For the opening "
                                       "and the training, choose Disc 0."
                                     : "Ready. Click Play: the game starts on " + name(number) + "'s title, to go on with a saved "
                                       "game. To begin the game, choose Disc 0.";
    const std::vector<Other> found = find(chosen, wanted_product, by_hand);
    std::vector<int> missing;
    for (int n = 1; n <= count; ++n)
        if (n != number && std::none_of(found.begin(), found.end(), [n](const Other& o) { return o.number == n; }))
            missing.push_back(n);
    if (!missing.empty()) {
        text += " Not found: ";
        for (size_t i = 0; i < missing.size(); ++i)
            text += (i == 0 ? "" : i + 1 == missing.size() ? " and " : ", ") + name(missing[i]);
        text += missing.size() == 1 ? ". Choose it by hand on the Build page, or the game waits when it asks for it."
                                    : ". Choose them by hand on the Build page, or the game waits when it asks for one.";
    }
    return text;
}

} // namespace discs
