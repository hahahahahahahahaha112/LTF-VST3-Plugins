#!/usr/bin/env bash
set -euo pipefail
cmake -B build -G "Xcode" -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
echo "[SUKSES] LTF Audio Pro.vst3 disalin ke ~/Library/Audio/Plug-Ins/VST3/"
echo "Buka Cubase -> Studio -> VST Plug-in Manager -> Rescan."
