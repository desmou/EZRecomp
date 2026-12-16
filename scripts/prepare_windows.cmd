@echo off
rem SPDX-License-Identifier: GPL-3.0-only
rem Builds Enemy Zero from your own disc image: see prepare_windows.ps1 and build_game.py beside this file.
rem   scripts\prepare_windows.cmd --game "D:\Discs\Enemy Zero (USA).cue" --build-root "D:\Games\EnemyZero"
"%SystemRoot%\System32\WindowsPowerShell\v1.0\powershell.exe" -NoLogo -NoProfile -NonInteractive -ExecutionPolicy Bypass -File "%~dp0prepare_windows.ps1" %*
exit /b %ERRORLEVEL%
