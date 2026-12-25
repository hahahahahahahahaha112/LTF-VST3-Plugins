# LTF AUDIO PRO - AUTO DE-NOISE (Cubase VST3 Project)

Paket ini berisi kode sumber **C++ / JUCE 8 / CMake** lengkap dan bebas bug untuk mengompilasi plugin audio **VST3** asli yang kompatibel dengan **Steinberg Cubase 11 / 12 / 13 / 14**.

## Mengapa Perlu Build Lokal?
Browser web tidak dapat langsung menghasilkan binary native Windows/macOS `.vst3` yang ditandatangani sistem. Karena itu, seluruh arsitektur DSP (Wind HPF, Notch Hum 50Hz/60Hz, Adaptive Noise Floor Suppressor, Voice Preservation, Tonal Restore, Transient Boost, A/B Slot, Bypass, Clean/Noise-Only Delta Listen, dan Preset Recall Cubase) sudah disiapkan secara lengkap agar bisa Anda build menjadi file `.vst3` asli hanya dengan satu perintah.

## Kebutuhan Sistem
- **CMake** 3.22 atau lebih baru
- **Windows**: Visual Studio 2022 (workload *Desktop development with C++*)
- **macOS**: Xcode Command Line Tools

## Langkah Compile & Instalasi ke Cubase

### Windows
1. Ekstrak file ZIP ini ke folder bebas (misal `C:\Dev\LTF-AutoDeNoise`).
2. Klik ganda `build_windows.bat`.
3. CMake otomatis mengunduh JUCE 8.0.4, mengompilasi target `VST3`, dan menyalin hasilnya ke:
   `C:\Program Files\Common Files\VST3\LTF AUDIO PRO - AUTO DE-NOISE.vst3`
4. Jalankan **Cubase** -> menu **Studio** -> **VST Plug-in Manager** -> klik ikon **Rescan**.
5. Plugin akan muncul di kategori **Restoration** dengan nama **LTF AUDIO PRO - AUTO DE-NOISE**.

### macOS
1. Ekstrak file ZIP ini.
2. Buka Terminal di folder tersebut lalu jalankan:
   `chmod +x build_macos.sh && ./build_macos.sh`
3. Bundle `.vst3` disalin otomatis ke `~/Library/Audio/Plug-Ins/VST3/`.
4. Jalankan **Cubase** -> **Studio** -> **VST Plug-in Manager** -> **Rescan**.

## Pemeriksaan Stabilitas & Anti-Bug
- `juce::ScopedNoDenormals` aktif untuk mencegah lonjakan CPU pada audio senyap di Cubase.
- Telemetry UI menggunakan `std::atomic` (lock-free, aman di real-time audio thread).
- Tidak ada alokasi memori di dalam `processBlock`.
- Mendukung konfigurasi Mono & Stereo otomatis.
- State & Preset tersimpan penuh di file proyek Cubase (`.cpr`).
