# LTF Audio Pro — Paket Source Code VST3 untuk Cubase (JUCE 8 / CMake)

Browser tidak dapat menghasilkan file binary `.vst3` native Windows/macOS secara langsung. Paket ini berisi **source code C++17 JUCE 8 lengkap & siap kompilasi** dengan seluruh 8-band parametric EQ, Low/High Cut, Tilt Filter, Dynamic/Masking Link, Bypass, anti-denormal DSP, dan semua preset pabrik yang identik dengan antarmuka web LTF Audio Pro.

## Prasyarat Kompilasi (Windows / Cubase)
1. **Visual Studio 2022 Community** (centang workload *"Desktop development with C++"*)
2. **CMake 3.22+**
3. **Git** (CMake otomatis mengunduh JUCE 8.0.4 saat konfigurasi)

## Cara Build & Instalasi di Cubase (1 Klik)
1. Ekstrak file ZIP ini ke folder lokal (misal `C:\AudioDev\LTFAudioPro`).
2. Klik dua kali `build_windows_cubase.bat` (Windows) atau jalankan `chmod +x build_macos_cubase.sh && ./build_macos_cubase.sh` (macOS).
3. Setelah selesai, file `LTF Audio Pro.vst3` otomatis terpasang di:
   - **Windows**: `C:\Program Files\Common Files\VST3\LTF Audio Pro.vst3`
   - **macOS**: `~/Library/Audio/Plug-Ins/VST3/LTF Audio Pro.vst3`
4. Buka **Cubase** -> **Studio** -> **VST Plug-in Manager** -> klik ikon **Rescan** -> cari **LTF Audio Pro** di kategori **EQ / Analyzer**.

## Catatan Keandalan DSP
- Menggunakan `juce::ScopedNoDenormals` untuk mencegah lonjakan CPU saat silence.
- Seluruh parameter divalidasi dengan `ltf::clampSafe()` agar bebas `NaN`/`Inf`.
- Mendukung penuh otomasi parameter Cubase via `AudioProcessorValueTreeState`.
- Preset pabrik yang dimuat saat ini: **GTR - Fuzz Heavy** (20 preset total).
