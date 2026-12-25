@echo off
echo ===================================================
echo  LTF Audio Pro - Cubase VST3 Build Script (Windows)
echo ===================================================
where cmake >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo [ERROR] CMake tidak ditemukan. Install CMake 3.22+ dan Visual Studio 2022 C++ Build Tools.
    pause
    exit /b 1
)
cmake -B build -G "Visual Studio 17 2022" -A x64 -DCMAKE_BUILD_TYPE=Release
if %ERRORLEVEL% NEQ 0 pause & exit /b 1
cmake --build build --config Release --parallel
if %ERRORLEVEL% NEQ 0 pause & exit /b 1
echo.
echo [SUKSES] Plugin VST3 selesai dibangun dan disalin otomatis ke:
echo C:\Program Files\Common Files\VST3\LTF Audio Pro.vst3
echo Buka Cubase -> Studio -> VST Plug-in Manager -> Rescan.
pause
