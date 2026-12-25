#!/usr/bin/env bash
set -e
echo "===================================================="
echo " LTF AUDIO PRO - AUTO DE-NOISE VST3 BUILDER (macOS)"
echo "===================================================="
cmake -B build -G Xcode -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target LtfAudioProAutoDeNoise_VST3
echo ""
echo "[SUKSES] Bundle .vst3 disalin ke ~/Library/Audio/Plug-Ins/VST3/"
echo "Buka Cubase -> Studio -> VST Plug-in Manager -> Rescan."
