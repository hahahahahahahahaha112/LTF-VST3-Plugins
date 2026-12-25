; Inno Setup script - menghasilkan MixBridgeAutoMix_Setup.exe (Next > Install), lengkap dengan logo Anda.
; Letakkan di folder utama proyek (sejajar CMakeLists.txt), build plugin dulu, lalu compile dengan Inno Setup.

[Setup]
AppId={{B7D2E5A1-3C4F-4A6B-8E19-5D0F2A9C7B31}
AppName=MixBridge AutoMix
AppVersion=1.0.0
AppPublisher=MixBridge Audio
DefaultDirName={autopf}\MixBridge Audio\MixBridge AutoMix
DisableDirPage=yes
DisableProgramGroupPage=yes
PrivilegesRequired=admin
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
OutputDir=installer_output
OutputBaseFilename=MixBridgeAutoMix_Setup
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
SetupIconFile=installer_assets\logo.ico
UninstallDisplayIcon={app}\logo.ico
UninstallDisplayName=MixBridge AutoMix
WizardImageFile=installer_assets\wizard_large.bmp,installer_assets\wizard_large_2x.bmp
WizardSmallImageFile=installer_assets\wizard_small.bmp,installer_assets\wizard_small_2x.bmp
WizardImageBackColor=$000000

[Files]
; Plugin VST3 untuk Cubase
Source: "build\MixBridgeAutoMix_artefacts\Release\VST3\MixBridge AutoMix.vst3\*"; \
    DestDir: "{commoncf64}\VST3\MixBridge AutoMix.vst3"; \
    Flags: recursesubdirs createallsubdirs ignoreversion
; Aplikasi mandiri (Standalone) + ikon logo untuk shortcut
Source: "build\MixBridgeAutoMix_artefacts\Release\Standalone\MixBridge AutoMix.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "installer_assets\logo.ico"; DestDir: "{app}"; Flags: ignoreversion
; Gambar logo untuk halaman loading instalasi
Source: "installer_assets\install_logo.bmp"; Flags: dontcopy

[Icons]
Name: "{autoprograms}\MixBridge AutoMix"; Filename: "{app}\MixBridge AutoMix.exe"; IconFilename: "{app}\logo.ico"
Name: "{autodesktop}\MixBridge AutoMix"; Filename: "{app}\MixBridge AutoMix.exe"; IconFilename: "{app}\logo.ico"

[UninstallDelete]
Type: filesandordirs; Name: "{commoncf64}\VST3\MixBridge AutoMix.vst3"

[Messages]
FinishedLabel=Instalasi selesai.%n%nShortcut MixBridge AutoMix sudah dibuat di Desktop dan Start Menu.%n%nBuka Cubase, lalu pilih Studio > VST Plug-in Manager > Rescan. Plugin ada di kategori Dynamics / EQ / Mastering.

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
