#!/usr/bin/env bash
# Klik ganda file ini untuk memasang plugin (macOS).
cd "$(dirname "$0")" || exit 1
echo "===================================================="
echo " LTF AUDIO PRO - AUTO DE-NOISE  (Installer 1 klik)"
echo "===================================================="

if ! xcode-select -p >/dev/null 2>&1; then
    echo "Alat pengembang Apple belum ada. Jendela instalasi akan muncul."
    echo "Klik 'Install', tunggu selesai, lalu klik ganda file ini lagi."
    xcode-select --install
    read -n 1 -s -r -p "Tekan tombol apa saja untuk menutup..."
    exit 1
fi

if ! command -v cmake >/dev/null 2>&1; then
    if command -v brew >/dev/null 2>&1; then
        brew install cmake
    else
        echo "CMake belum terpasang. Unduh di https://cmake.org/download/ (pilih macOS), pasang, lalu jalankan ulang."
        read -n 1 -s -r -p "Tekan tombol apa saja untuk menutup..."
        exit 1
    fi
fi

cmake -B build -G Xcode \
  && cmake --build build --config Release --target LtfAudioProAutoDeNoise_VST3 LtfAudioProAutoDeNoise_Standalone
if [ $? -ne 0 ]; then
    echo "[GAGAL] Kirim tangkapan layar error di atas untuk dibantu."
    read -n 1 -s -r -p "Tekan tombol apa saja untuk menutup..."
    exit 1
fi

mkdir -p "$HOME/Applications"
rm -rf "$HOME/Applications/LTF AUDIO PRO - AUTO DE-NOISE.app"
cp -R "build/LtfAudioProAutoDeNoise_artefacts/Release/Standalone/LTF AUDIO PRO - AUTO DE-NOISE.app" "$HOME/Applications/"

echo ""
echo "[SUKSES] Plugin terpasang di ~/Library/Audio/Plug-Ins/VST3/"
echo "Aplikasi berlogo LTF terpasang di ~/Applications (seret ke Dock bila mau)."
echo "Buka Cubase > Studio > VST Plug-in Manager > Rescan."
read -n 1 -s -r -p "Tekan tombol apa saja untuk menutup..."
