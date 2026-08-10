#define MyAppName      "Scrapper"
#define MyAppVersion   "2.0"
#define MyAppPublisher "ConsultancyOutfit"
#define MyAppURL       "https://consultancyoutfit.co.uk"
#define MyAppExeName   "scrapper.exe"
#define SrcDir         "D:\scrapper\build\Release"
#define ImgDir         "D:\scrapper\installer"

; ── Application identity ───────────────────────────────────────────────────
[Setup]
AppId={{B3A7C2D1-4E5F-4A6B-9C8D-1E2F3A4B5C6D}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppVerName={#MyAppName} {#MyAppVersion}
AppPublisher={#MyAppPublisher}
AppPublisherURL={#MyAppURL}
AppSupportURL={#MyAppURL}
AppUpdatesURL={#MyAppURL}
AppComments=Multi-mode web scraper: Clutch profiles, universal URLs, email extraction, and TopDoctors doctor-directory crawling. Supports CSV and Excel input with column selection.

; ── Install location ───────────────────────────────────────────────────────
DefaultDirName={autopf}\{#MyAppName}
DefaultGroupName={#MyAppName}
AllowNoIcons=yes
DisableProgramGroupPage=yes

; ── Output ────────────────────────────────────────────────────────────────
OutputDir={#ImgDir}\output
OutputBaseFilename=Scrapper_Setup_v{#MyAppVersion}
SetupIconFile=

; ── Compression ───────────────────────────────────────────────────────────
Compression=lzma2/ultra64
SolidCompression=yes
LZMAUseSeparateProcess=yes
LZMANumBlockThreads=4

; ── Visual style ──────────────────────────────────────────────────────────
WizardStyle=modern
WizardImageFile={#ImgDir}\wizard_image.bmp
WizardSmallImageFile={#ImgDir}\wizard_small.bmp
WizardImageStretch=no
WizardSizePercent=120

; ── Platform ──────────────────────────────────────────────────────────────
PrivilegesRequired=admin
ArchitecturesInstallIn64BitMode=x64compatible
ArchitecturesAllowed=x64compatible
MinVersion=10.0

; ── Uninstall ─────────────────────────────────────────────────────────────
UninstallDisplayIcon={app}\{#MyAppExeName}
UninstallDisplayName={#MyAppName} {#MyAppVersion}
CreateUninstallRegKey=yes

; ── Languages ─────────────────────────────────────────────────────────────
[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

; ── Custom wizard page text ───────────────────────────────────────────────
[Messages]
WelcomeLabel1=Welcome to [name] Setup
WelcomeLabel2=This will install [name/ver] on your computer.%n%nScrapper is a high-performance Windows desktop scraper with four modes:%n%n  •  Clutch.co Profiles  — extract website URL + emails%n  •  Universal Scraper  — visit any URL, capture title, emails, status%n  •  Email Extractor  — paste website URLs, get emails fast%n  •  TopDoctors  — crawl topdoctors.co.uk for full doctor details (CV, clinics, reviews)%n%nSupports CSV and Excel (.xlsx) input with visual column selection.%n%nClick Next to continue or Cancel to exit.
FinishedHeadingLabel=Installation Complete
FinishedLabel=Scrapper {#MyAppVersion} has been installed successfully.%n%nYou can find it in your Start Menu or launch it now using the checkbox below.

; ── Optional tasks ────────────────────────────────────────────────────────
[Tasks]
Name: "desktopicon"; Description: "Create a &Desktop shortcut"; GroupDescription: "Additional shortcuts:"; Flags: unchecked
Name: "quicklaunch"; Description: "Pin to &Taskbar"; GroupDescription: "Additional shortcuts:"; Flags: unchecked; OnlyBelowVersion: 6.2

; ── Files to install ──────────────────────────────────────────────────────
[Files]
; ── Core executable
Source: "{#SrcDir}\scrapper.exe";          DestDir: "{app}"; Flags: ignoreversion

; ── Qt 6 runtime
Source: "{#SrcDir}\Qt6Core.dll";           DestDir: "{app}"; Flags: ignoreversion
Source: "{#SrcDir}\Qt6Gui.dll";            DestDir: "{app}"; Flags: ignoreversion
Source: "{#SrcDir}\Qt6Widgets.dll";        DestDir: "{app}"; Flags: ignoreversion
Source: "{#SrcDir}\Qt6Network.dll";        DestDir: "{app}"; Flags: ignoreversion
Source: "{#SrcDir}\Qt6Svg.dll";            DestDir: "{app}"; Flags: ignoreversion

; ── libcurl + compression (brotli, zlib)
Source: "{#SrcDir}\libcurl.dll";           DestDir: "{app}"; Flags: ignoreversion
Source: "{#SrcDir}\brotlicommon.dll";      DestDir: "{app}"; Flags: ignoreversion
Source: "{#SrcDir}\brotlidec.dll";         DestDir: "{app}"; Flags: ignoreversion
Source: "{#SrcDir}\brotlienc.dll";         DestDir: "{app}"; Flags: ignoreversion
Source: "{#SrcDir}\z.dll";                 DestDir: "{app}"; Flags: ignoreversion

; ── Direct3D / software OpenGL fallback
Source: "{#SrcDir}\D3Dcompiler_47.dll";    DestDir: "{app}"; Flags: ignoreversion
Source: "{#SrcDir}\opengl32sw.dll";        DestDir: "{app}"; Flags: ignoreversion

; ── MSVC 2022 runtime
Source: "{#SrcDir}\vcruntime140.dll";      DestDir: "{app}"; Flags: ignoreversion
Source: "{#SrcDir}\vcruntime140_1.dll";    DestDir: "{app}"; Flags: ignoreversion
Source: "{#SrcDir}\msvcp140.dll";          DestDir: "{app}"; Flags: ignoreversion

; ── Qt plugin subdirectories
Source: "{#SrcDir}\platforms\*";           DestDir: "{app}\platforms";           Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#SrcDir}\styles\*";              DestDir: "{app}\styles";              Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#SrcDir}\imageformats\*";        DestDir: "{app}\imageformats";        Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#SrcDir}\iconengines\*";         DestDir: "{app}\iconengines";         Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#SrcDir}\networkinformation\*";  DestDir: "{app}\networkinformation";  Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#SrcDir}\tls\*";                 DestDir: "{app}\tls";                 Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#SrcDir}\generic\*";             DestDir: "{app}\generic";             Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#SrcDir}\translations\*";        DestDir: "{app}\translations";        Flags: ignoreversion recursesubdirs createallsubdirs

; ── Start Menu / Desktop shortcuts ────────────────────────────────────────
[Icons]
Name: "{group}\{#MyAppName}";                    Filename: "{app}\{#MyAppExeName}"
Name: "{group}\Uninstall {#MyAppName}";          Filename: "{uninstallexe}"
Name: "{autodesktop}\{#MyAppName}";              Filename: "{app}\{#MyAppExeName}"; Tasks: desktopicon

; ── Registry (add to Apps & Features cleanly) ─────────────────────────────
[Registry]
Root: HKLM; Subkey: "Software\{#MyAppPublisher}\{#MyAppName}"; ValueType: string; ValueName: "InstallPath"; ValueData: "{app}"; Flags: uninsdeletekey
Root: HKLM; Subkey: "Software\{#MyAppPublisher}\{#MyAppName}"; ValueType: string; ValueName: "Version";     ValueData: "{#MyAppVersion}"

; ── Launch after install ───────────────────────────────────────────────────
[Run]
Filename: "{app}\{#MyAppExeName}"; \
  Description: "Launch {#MyAppName} now"; \
  Flags: nowait postinstall skipifsilent

; ── Taskbar pin (best-effort, Windows 10/11 only) ─────────────────────────
[Code]
procedure CurStepChanged(CurStep: TSetupStep);
var
  TaskbarScript: string;
  ResultCode: Integer;
begin
  if CurStep = ssPostInstall then begin
    if IsTaskSelected('quicklaunch') then begin
      TaskbarScript :=
        'try { $p = "' + ExpandConstant('{app}\{#MyAppExeName}') + '"; ' +
        '$shell = New-Object -ComObject Shell.Application; ' +
        '$folder = $shell.NameSpace((Split-Path $p)); ' +
        '$item = $folder.ParseName((Split-Path $p -Leaf)); ' +
        '$verb = $item.Verbs() | Where-Object { $_.Name -match "Pin to Taskbar" }; ' +
        'if ($verb) { $verb.DoIt() } } catch {}';
      Exec('powershell.exe',
           '-NonInteractive -WindowStyle Hidden -Command "' + TaskbarScript + '"',
           '', SW_HIDE, ewNoWait, ResultCode);
    end;
  end;
end;
