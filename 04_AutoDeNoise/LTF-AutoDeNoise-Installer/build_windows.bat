@echo off
echo ====================================================
echo  LTF AUDIO PRO - AUTO DE-NOISE VST3 BUILDER (Windows)
echo ====================================================
if not exist build mkdir build
cmake -B build -G "Visual Studio 17 2022" -A x64 -DCMAKE_BUILD_TYPE=Release
if errorlevel 1 goto err
cmake --build build --config Release --target LtfAudioProAutoDeNoise_VST3
if errorlevel 1 goto err
echo.
echo [SUKSES] File .vst3 berhasil dibuat dan disalin ke:
echo C:\Program Files\Common Files\VST3\LTF AUDIO PRO - AUTO DE-NOISE.vst3
echo Buka Cubase -> Studio -> VST Plug-in Manager -> Rescan.
pause
exit /b 0
:err
echo [GAGAL] Pastikan CMake dan Visual Studio 2022 (C++ Desktop) sudah terpasang.
pause
exit /b 1
