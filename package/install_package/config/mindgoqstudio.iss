#include "version.iss"
#define mindgoqstudio

#define THS_NAME        "同花顺量化交易MindGo版"
; #define THS_VERSION     "4.2.1.0526.178902"
; #define QS_VERSION      "178902"
; #define APP_VERSION     "2017.05.26.0"
#define SUBKEY          "SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\QstudioMindGo"
#define APP_NAME        "qstudio.exe"
#define uninstallexe    "unins000.exe"

[Setup]
AppName={#THS_NAME}
AppVerName={#THS_NAME}(v{#THS_VERSION})
DefaultDirName=C:\Users\{username}\MindGoQstudio
DisableProgramGroupPage=yes
UsePreviousAppDir=yes
UsePreviousTasks=yes
SourceDir ={#SRCDIR}
OutputDir ={#DSTDIR}
SetupIconFile=res\setup.ico
VersionInfoVersion={#APP_VERSION}
AppVersion={#APP_VERSION}
VersionInfoCompany=浙江核新同花顺网络股份有限公司
VersionInfoDescription={#THS_NAME}
OutputBaseFilename=THS_MindGo_Qstudio_Setup_v{#THS_VERSION}
UninstallDisplayName={#THS_NAME}
UninstallDisplayIcon=res\uninstall.ico

[Files]
Source: "xiadan.exe"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "qstudio.exe"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "*.dll"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "logging\*"; DestDir: "{app}\logging"; Flags: recursesubdirs ignoreversion
Source: "jsscript\*"; DestDir: "{app}\jsscript"; Flags: recursesubdirs ignoreversion
Source: "qsclient\html.ui"; DestDir: "{app}\qsclient"; Flags: recursesubdirs ignoreversion
Source: "qsclient\system\mindgouser.cfg"; DestDir: "{app}\qsclient\system"; Flags: recursesubdirs ignoreversion
Source: "qsclient\system\*.chm"; DestDir: "{app}\qsclient\system"; Flags: recursesubdirs ignoreversion
Source: "qsclient\template\*"; DestDir: "{app}\qsclient\template"; Flags: recursesubdirs ignoreversion
Source: "ui.pkg"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "*.ui"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "ext.cfg"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "Microsoft.VC90.CRT.manifest"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "res\*"; DestDir: "{app}\res"; Flags: recursesubdirs ignoreversion
Source: "market.db"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "sector.db"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "icudtl.dat"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "natives_blob.bin"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "mfcweb.exe"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "Resources\*"; DestDir: "{app}\Resources"; Flags: recursesubdirs ignoreversion
Source: "*.txt"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion

[Run]
Filename:"{app}\{#APP_NAME}";Description:"运行应用程序";Flags:shellexec postinstall nowait

[Registry]
Root:HKLM;SubKey:"{#SUBKEY}";ValueType:string;ValueName:"ExePath";ValueData:{app}\{#APP_NAME};Flags:uninsdeletekey;
Root:HKLM;SubKey:"{#SUBKEY}";ValueType:string;ValueName:"Version";ValueData:{#THS_VERSION}.{#QS_VERSION};Flags:uninsdeletekey;

[Messages]
BeveledLabel=『核新软件 荣誉出品』

[Languages]
Name: "chinesesimp"; MessagesFile: "compiler:Languages\Chinese.isl"

[Tasks]
Name: desktopicon; Description: "创建桌面快捷方式"; GroupDescription: "添加快捷方式："
Name: startmenu; Description: "创建开始菜单快捷方式"; GroupDescription: "添加快捷方式："

[Icons]
Name: {commondesktop}\{#THS_NAME}; Filename: "{app}\{#APP_NAME}"
Name: {userstartmenu}\{#THS_NAME}; Filename: "{app}\{#APP_NAME}";Tasks: startmenu

[Code]
procedure CurUninstallStepChanged(CurUninstallStep: TUninstallStep);
begin
DelTree(ExpandConstant('{app}'), True, True, True);
end;