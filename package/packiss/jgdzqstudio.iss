#define jgdzqstudio

#define THS_NAME        "同花顺量化交易平台(机构定制版)"
#define THS_VERSION     "2.13"
#define QS_VERSION      "131323"
#define APP_VERSION     "2015.11.24.0"
#define APP_NAME        "qstudio.exe"

[Setup]
AppName={#THS_NAME}
AppVerName={#THS_NAME}(v{#THS_VERSION})
DefaultDirName=D:\JgdzQstudio
DisableProgramGroupPage=yes
SourceDir =.\
OutputDir =.\Output
UsePreviousAppDir=yes
UsePreviousTasks=yes
SetupIconFile=res\setup.ico
VersionInfoVersion={#APP_VERSION}
AppVersion={#APP_VERSION}
VersionInfoCompany=浙江核新同花顺网络股份有限公司
VersionInfoDescription={#THS_NAME}
OutputBaseFilename=THS_Jgdz_Qstudio_Setup_v{#THS_VERSION}
UninstallDisplayName={#THS_NAME}
UninstallDisplayIcon=res\uninstall.ico

[Languages]
Name: "chinesesimp"; MessagesFile: "compiler:Languages\Chinese.isl"

[Files]
Source: "qstudio.exe"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "qstudioup.exe"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "*.dll"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "logging\*"; DestDir: "{app}\logging"; Flags: recursesubdirs ignoreversion
Source: "jsscript\*"; DestDir: "{app}\jsscript"; Flags: recursesubdirs ignoreversion
Source: "qsclient\html.ui"; DestDir: "{app}\qsclient"; Flags: recursesubdirs ignoreversion
Source: "qsclient\system\jgdzuser.cfg"; DestDir: "{app}\qsclient\system"; Flags: recursesubdirs ignoreversion
Source: "qsclient\system\qstudio.chm"; DestDir: "{app}\qsclient\system"; Flags: recursesubdirs ignoreversion
Source: "qsclient\template\*"; DestDir: "{app}\qsclient\template"; Flags: recursesubdirs ignoreversion
Source: "ui.pkg"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "ctrl.ui"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "ext.cfg"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "Microsoft.VC90.CRT.manifest"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "res\*"; DestDir: "{app}\res"; Flags: recursesubdirs ignoreversion
Source: "market.db"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "sector.db"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion

[Messages]
BeveledLabel=『核新软件 荣誉出品』

[Tasks]
Name: desktopicon; Description: 在桌面上创建一个图标(&D); GroupDescription: 添加图标：
Name: quicklaunchicon; Description: 在快速启动栏创建一个图标(&Q); GroupDescription: 添加图标：
Name: startmenu; Description: 在开始菜单顶层创建一个图标(&S); GroupDescription: 添加图标：

[Icons]
Name: "{commonprograms}\{#THS_NAME}"; Filename: "{app}\{#APP_NAME}"
Name: "{commondesktop}\{#THS_NAME}"; Filename: "{app}\{#APP_NAME}"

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

