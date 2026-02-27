#include "version.iss"
#define qstudio

#define THS_NAME        "同花顺量化交易平台(管理版)"
; #define THS_VERSION     "4.2.1.0526.178902"
; #define QS_VERSION      "178902"
; #define APP_VERSION     "2017.05.26.0"
#define APP_NAME        "qstudio.exe"

[Setup]
AppName={#THS_NAME}
AppVerName={#THS_NAME}(v{#THS_VERSION})
DefaultDirName=D:\ThsQstudio
DisableProgramGroupPage=yes
DisableStartupPrompt=yes
UsePreviousAppDir=yes
UsePreviousTasks=yes
SourceDir ={#SRCDIR}
OutputDir ={#DSTDIR}
SetupIconFile=res\setup.ico
VersionInfoVersion={#APP_VERSION}
AppVersion={#APP_VERSION}
VersionInfoCompany=浙江核新同花顺网络股份有限公司
VersionInfoDescription={#THS_NAME}
OutputBaseFilename=THS_Qstudio_Setup_v{#THS_VERSION}
UninstallDisplayName={#THS_NAME}
UninstallDisplayIcon=res\uninstall.ico

[Files]
Source: "qstudio.exe"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "*.dll"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "logging\*"; DestDir: "{app}\logging"; Flags: recursesubdirs ignoreversion
Source: "jsscript\*"; DestDir: "{app}\jsscript"; Flags: recursesubdirs ignoreversion
Source: "wscite\*"; DestDir: "{app}\wscite"; Flags: recursesubdirs ignoreversion
Source: "qsclient\html.ui"; DestDir: "{app}\qsclient"; Flags: recursesubdirs ignoreversion
Source: "qsclient\system\adminuser.cfg"; DestDir: "{app}\qsclient\system"; Flags: recursesubdirs ignoreversion
Source: "qsclient\system\qstudio.chm"; DestDir: "{app}\qsclient\system"; Flags: recursesubdirs ignoreversion
Source: "qsclient\template\*"; DestDir: "{app}\qsclient\template"; Flags: recursesubdirs ignoreversion
Source: "ui.pkg"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "ctrl.ui"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "ext.cfg"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "Microsoft.VC90.CRT.manifest"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "res\*"; DestDir: "{app}\res"; Flags: recursesubdirs ignoreversion
Source: "market.db"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "sector.db"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "icudtl.dat"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "natives_blob.bin"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "mfcweb.exe"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "Resources\*"; DestDir: "{app}\Resources"; Flags: recursesubdirs ignoreversion
Source: "cef_interface\*"; DestDir: "{app}\cef_interface"; Flags: recursesubdirs ignoreversion


[Languages]
Name: "chinesesimp"; MessagesFile: "compiler:Languages\Chinese.isl"

[Tasks]
Name: desktopicon; Description: "创建桌面快捷方式"; GroupDescription: "添加快捷方式："
Name: startmenu; Description: "创建开始菜单快捷方式"; GroupDescription: "添加快捷方式："

[Icons]
Name: {commondesktop}\{#THS_NAME}; Filename: "{app}\{#APP_NAME}"
Name: {userstartmenu}\{#THS_NAME}; Filename: "{app}\{#APP_NAME}";Tasks: startmenu

[Messages]
BeveledLabel=『核新软件 荣誉出品』

[Run]
;Flags 不能为skipifsilent，否则自动升级安装时会出现所有向导页
Filename:"{app}\{#APP_NAME}";Description:"运行应用程序";Flags:shellexec postinstall nowait

[Code]
procedure CurUninstallStepChanged(CurUninstallStep: TUninstallStep);
begin
DelTree(ExpandConstant('{app}'), True, True, True);
end;

