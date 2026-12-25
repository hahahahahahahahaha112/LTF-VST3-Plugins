@echo off
setlocal
title LTF AUDIO PRO - AUTO DE-NOISE - Installer
chcp 65001 >nul

REM === 1. Minta izin Administrator otomatis ===
net session >nul 2>&1
if errorlevel 1 (
    echo Meminta izin Administrator...
    powershell -Command "Start-Process -FilePath '%~f0' -Verb RunAs"
    exit /b
)

cd /d "%~dp0"
echo ====================================================
echo  LTF AUDIO PRO - AUTO DE-NOISE  (Installer 1 klik)
echo ====================================================
echo Proses pertama kali bisa 10-30 menit (mengunduh alat bantu).
echo Jangan tutup jendela ini.
echo.

set "PATH=%PATH%;C:\Program Files\CMake\bin;C:\Program Files\Git\cmd"

REM === 2. Pasang alat yang belum ada (otomatis) ===
where winget >nul 2>&1
if errorlevel 1 goto nowinget

where git >nul 2>&1
if errorlevel 1 winget install -e --id Git.Git --silent --accept-package-agreements --accept-source-agreements

where cmake >nul 2>&1
if errorlevel 1 winget install -e --id Kitware.CMake --silent --accept-package-agreements --accept-source-agreements

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
set "VSOK="
if exist "%VSWHERE%" for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSOK=%%i"
if not defined VSOK (
    echo Memasang Visual Studio Build Tools - ini yang paling lama, mohon tunggu...
    winget install -e --id Microsoft.VisualStudio.2022.BuildTools --accept-package-agreements --accept-source-agreements --override "--passive --wait --norestart --add Microsoft.VisualStudio.Workload.VCTools --includeRecommended"
)
goto build

:nowinget
echo [INFO] winget tidak ditemukan. Pastikan Git, CMake, dan Visual Studio 2022 Build Tools sudah terpasang.

:build
set "PATH=%PATH%;C:\Program Files\CMake\bin;C:\Program Files\Git\cmd"
where cmake >nul 2>&1
if errorlevel 1 goto err

echo.
echo === Membangun plugin ===
cmake -B build -G "Visual Studio 17 2022" -A x64
if errorlevel 1 goto err
cmake --build build --config Release --target LtfAudioProAutoDeNoise_VST3 LtfAudioProAutoDeNoise_Standalone --parallel
if errorlevel 1 goto err

echo.
echo === Memasang aplikasi + shortcut berlogo LTF ===
set "APPDIR=%ProgramFiles%\LTF Audio\LTF AUDIO PRO - AUTO DE-NOISE"
if not exist "%APPDIR%" mkdir "%APPDIR%"
copy /Y "build\LtfAudioProAutoDeNoise_artefacts\Release\Standalone\LTF AUDIO PRO - AUTO DE-NOISE.exe" "%APPDIR%\" >nul
if errorlevel 1 goto err
copy /Y "installer_assets\logo.ico" "%APPDIR%\logo.ico" >nul
powershell -NoProfile -Command "$w=New-Object -ComObject WScript.Shell; foreach($d in 'CommonDesktopDirectory','CommonPrograms'){ $s=$w.CreateShortcut([Environment]::GetFolderPath($d)+'\LTF AUDIO PRO - AUTO DE-NOISE.lnk'); $s.TargetPath='%APPDIR%\LTF AUDIO PRO - AUTO DE-NOISE.exe'; $s.IconLocation='%APPDIR%\logo.ico'; $s.WorkingDirectory='%APPDIR%'; $s.Save() }"

echo.
echo ====================================================
echo  [SUKSES] Plugin VST3 terpasang di:
echo  C:\Program Files\Common Files\VST3
echo  Shortcut berlogo LTF ada di Desktop dan Start Menu.
echo.
echo  Selanjutnya: buka Cubase ^> Studio ^> VST Plug-in Manager ^> Rescan.
echo ====================================================
pause
exit /b 0

:err
echo.
echo [GAGAL] Instalasi tidak selesai. Coba:
echo  1. Restart komputer lalu klik ganda file ini lagi.
echo  2. Pastikan internet aktif.
echo  3. Kirim tangkapan layar pesan error di atas untuk dibantu.
pause
exit /b 1
