#define MyAppName "REVOL EQ"
#define MyAppVersion "0.1.0"
#define MyPublisher "Keyzvibez"
#define Vst3Source "..\\..\\build\\REVOL_EQ_artefacts\\Release\\VST3\\REVOL EQ.vst3"

[Setup]
AppId={{B9A1F9E2-5F2A-4F3A-9C12-123456789001}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher={#MyPublisher}
DefaultDirName={autopf}\Common Files\VST3
DisableProgramGroupPage=yes
UninstallDisplayIcon={app}\REVOL EQ.vst3
OutputDir=..\..\build\installer
OutputBaseFilename=REVOL-EQ-Windows-Setup
ArchitecturesInstallIn64BitMode=x64
PrivilegesRequired=admin
Compression=lzma2
SolidCompression=yes
WizardStyle=modern

[Files]
Source: "{#Vst3Source}\*"; DestDir: "{commoncf}\VST3\REVOL EQ.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs

[UninstallDelete]
Type: filesandordirs; Name: "{commoncf}\VST3\REVOL EQ.vst3"
