#define MyAppName "Zyvora Core"
#define MyAppVersion "1.0.0"
#define MyAppPublisher "Zyvora"
#define MyAppExeName "ZyvoraCore.exe"
[Setup]
AppId={{A4C2B97B-38A1-4B6D-9F43-0F5D6A9B2C11}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher={#MyAppPublisher}
DefaultDirName={autopf}\Zyvora\Core
DefaultGroupName=Zyvora Core
OutputDir=..\dist
OutputBaseFilename=Zyvora-Core-Setup-x64
ArchitecturesInstallIn64BitMode=x64
ArchitecturesAllowed=x64
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
UninstallDisplayIcon={app}\{#MyAppExeName}
PrivilegesRequired=admin
[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"
[Tasks]
Name: "desktopicon"; Description: "Create a desktop shortcut"; GroupDescription: "Additional icons:"
[Files]
Source: "..\package\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs
[Icons]
Name: "{group}\Zyvora Core"; Filename: "{app}\{#MyAppExeName}"
Name: "{autodesktop}\Zyvora Core"; Filename: "{app}\{#MyAppExeName}"; Tasks: desktopicon
[Run]
Filename: "{app}\{#MyAppExeName}"; Description: "Launch Zyvora Core"; Flags: postinstall nowait skipifsilent
