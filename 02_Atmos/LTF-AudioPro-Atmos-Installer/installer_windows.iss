; Inno Setup script - menghasilkan LTF_AudioPro_Atmos_Setup.exe (Next > Install), lengkap dengan logo LTF Audio.
; Letakkan di folder utama proyek (sejajar CMakeLists.txt), build plugin dulu, lalu compile dengan Inno Setup.

[Setup]
AppId={{A93D5B17-6E24-4C8F-8D71-2B0F4E9A3C56}
AppName=LTF AUDIO PRO ATMOS
AppVersion=1.0.0
AppPublisher=LTF Audio
DefaultDirName={autopf}\LTF Audio\LTF AUDIO PRO ATMOS
DisableDirPage=yes
DisableProgramGroupPage=yes
PrivilegesRequired=admin
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
OutputDir=installer_output
OutputBaseFilename=LTF_AudioPro_Atmos_Setup
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
SetupIconFile=installer_assets\logo.ico
UninstallDisplayIcon={app}\logo.ico
UninstallDisplayName=LTF AUDIO PRO ATMOS
WizardImageFile=installer_assets\wizard_large.bmp,installer_assets\wizard_large_2x.bmp
WizardSmallImageFile=installer_assets\wizard_small.bmp,installer_assets\wizard_small_2x.bmp
WizardImageBackColor=$000000

[Files]
; Plugin VST3 untuk Cubase
Source: "build\LTFAudioPro_artefacts\Release\VST3\LTF AUDIO PRO ATMOS.vst3\*"; \
    DestDir: "{commoncf64}\VST3\LTF AUDIO PRO ATMOS.vst3"; \
    Flags: recursesubdirs createallsubdirs ignoreversion
; Aplikasi mandiri (Standalone) + ikon logo untuk shortcut
Source: "build\LTFAudioPro_artefacts\Release\Standalone\LTF AUDIO PRO ATMOS.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "installer_assets\logo.ico"; DestDir: "{app}"; Flags: ignoreversion
; Gambar logo untuk halaman loading instalasi
Source: "installer_assets\install_logo.bmp"; Flags: dontcopy

[Icons]
Name: "{autoprograms}\LTF AUDIO PRO ATMOS"; Filename: "{app}\LTF AUDIO PRO ATMOS.exe"; IconFilename: "{app}\logo.ico"
Name: "{autodesktop}\LTF AUDIO PRO ATMOS"; Filename: "{app}\LTF AUDIO PRO ATMOS.exe"; IconFilename: "{app}\logo.ico"

[UninstallDelete]
Type: filesandordirs; Name: "{commoncf64}\VST3\LTF AUDIO PRO ATMOS.vst3"

[Messages]
FinishedLabel=Instalasi selesai.%n%nShortcut LTF AUDIO PRO ATMOS sudah dibuat di Desktop dan Start Menu.%n%nBuka Cubase, lalu pilih Studio > VST Plug-in Manager > Rescan. Plugin ada di kategori Spatial.

[Code]
procedure InitializeWizard;
var
  Img: TBitmapImage;
begin
  ExtractTemporaryFile('install_logo.bmp');
  Img := TBitmapImage.Create(WizardForm);
  Img.Parent := WizardForm.InstallingPage;
  Img.Stretch := True;
  Img.Width := ScaleX(221);
  Img.Height := ScaleY(130);
  Img.Left := (WizardForm.InstallingPage.Width - Img.Width) div 2;
  Img.Top := WizardForm.FilenameLabel.Top + WizardForm.FilenameLabel.Height + ScaleY(12);
  Img.Bitmap.LoadFromFile(ExpandConstant('{tmp}\install_logo.bmp'));
end;
