#include "version.iss"
#define thsqstudio

#define THS_NAME        "东亚前海悦涨增强版"
; #define THS_VERSION     "4.2.1.0526.178902"
; #define QS_VERSION      "178902"
; #define APP_VERSION     "2017.05.26.0"
#define SUBKEY          "SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\ThsQstudio"
#define APP_NAME        "qstudio.exe"
#define uninstallexe    "unins000.exe"

[Setup]
AppName={#THS_NAME}
AppVerName={#THS_NAME}(v{#THS_VERSION})
DefaultDirName=C:\Users\{username}\ThsQstudio_{#THS_VERSION}.{#QS_VERSION}
DisableProgramGroupPage=yes
UsePreviousAppDir=no
UsePreviousTasks=yes
SourceDir ={#SRCDIR}
OutputDir ={#DSTDIR}
SetupIconFile=res\setup.ico
VersionInfoVersion={#APP_VERSION}
AppVersion={#APP_VERSION}
VersionInfoCompany=东亚前海悦涨增强版
VersionInfoDescription={#THS_NAME}
OutputBaseFilename=THS_Qstudio_Setup_v{#THS_VERSION}.{#QS_VERSION}
UninstallDisplayName={#THS_NAME}
UninstallDisplayIcon=res\uninstall.ico

[Files]
Source: "xiadan.exe"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "qstudio.exe"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "*.dll"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "logging\*"; DestDir: "{app}\logging"; Flags: recursesubdirs ignoreversion
Source: "jsscript\*"; DestDir: "{app}\jsscript"; Flags: recursesubdirs ignoreversion
Source: "skin\*"; DestDir: "{app}\skin"; Flags: recursesubdirs ignoreversion
Source: "LuaInterface\*"; DestDir: "{app}\LuaInterface"; Flags: recursesubdirs ignoreversion
Source: "component\*"; DestDir: "{app}\component"; Flags: recursesubdirs ignoreversion
Source: "qsclient\html.ui"; DestDir: "{app}\qsclient"; Flags: recursesubdirs ignoreversion
Source: "qsclient\system\znjyuser.cfg"; DestDir: "{app}\qsclient\system"; Flags: recursesubdirs ignoreversion
Source: "qsclient\system\grjyuser.cfg"; DestDir: "{app}\qsclient\system"; Flags: recursesubdirs ignoreversion
Source: "qsclient\system\mindgouser.cfg"; DestDir: "{app}\qsclient\system"; Flags: recursesubdirs ignoreversion
Source: "qsclient\system\product.cfg"; DestDir: "{app}\qsclient\system"; Flags: recursesubdirs ignoreversion
Source: "qsclient\system\systemset.cfg"; DestDir: "{app}\qsclient\system"; Flags: recursesubdirs ignoreversion
Source: "qsclient\system\lua_config\*"; DestDir: "{app}\qsclient\system\lua_config"; Flags: recursesubdirs ignoreversion
Source: "qsclient\system\*.pdf"; DestDir: "{app}\qsclient\system"; Flags: recursesubdirs ignoreversion
Source: "qsclient\template\*"; DestDir: "{app}\qsclient\template"; Flags: recursesubdirs ignoreversion
Source: "ui.pkg"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "*.ui"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "ext.cfg"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "res\*"; DestDir: "{app}\res"; Flags: recursesubdirs ignoreversion
Source: "icudtl.dat"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "natives_blob.bin"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "mfcweb.exe"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "Resources\*"; DestDir: "{app}\Resources"; Flags: recursesubdirs ignoreversion
Source: "*.txt"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "bin\quote\quote.ini"; DestDir: "{app}\bin\quote"; Flags: recursesubdirs ignoreversion

[Run]
Filename:"{app}\{#APP_NAME}";Description:"运行应用程序";Flags:shellexec postinstall nowait

[Registry]
Root:HKLM;SubKey:"{#SUBKEY}";ValueType:string;ValueName:"ExePath";ValueData:{app}\{#APP_NAME};Flags:uninsdeletekey;
Root:HKLM;SubKey:"{#SUBKEY}";ValueType:string;ValueName:"Version";ValueData:{#THS_VERSION}.{#QS_VERSION};Flags:uninsdeletekey;

[Messages]
BeveledLabel=『东亚前海 荣誉出品』

[Languages]
Name: "chinesesimp"; MessagesFile: "compiler:Languages\Chinese.isl"

[Tasks]
Name: desktopicon; Description: "创建桌面快捷方式"; GroupDescription: "添加快捷方式："
Name: startmenu; Description: "创建开始菜单快捷方式"; GroupDescription: "添加快捷方式："

[Icons]
Name: {commondesktop}\{#THS_NAME}; Filename: "{app}\{#APP_NAME}"
Name: {userstartmenu}\{#THS_NAME}{#THS_VERSION}; Filename: "{app}\{#APP_NAME}";Tasks: startmenu

[Code]
var
sDir:string;

procedure DirDirEditOnChange(Sender: TObject);
var 
	iLen: Integer;
begin
	iLen := Pos(' ', WizardForm.DirEdit.text) 
    if iLen > 0 then
    begin
		WizardForm.DirEdit.text:=sDir;
		MsgBox('安装路径不能存在空格', MBInformation, MB_OK);
    end
end;

procedure InitializeWizard();
begin
    sDir:=WizardForm.DirEdit.text;
    WizardForm.DirEdit.OnChange:=@DirDirEditOnChange;
end;

procedure CurStepChanged(CurStep: TSetupStep);
var 
	sPath : String;
	iLen : Integer;
	iErrorCode : Integer;
	sCmdLine : String;
	sCmdBat : String;
	sSource : String;
begin
	if CurStep=ssInstall then 
	begin
		sPath:= ExpandConstant('{commondesktop}');
		DelTree(sPath + '\东亚前海悦涨增强版*', False, True, False);
		DelTree(sPath + '\东亚前海悦涨增强版*', False, True, False);
	end;
	if CurStep=ssPostinstall then
	begin
		sCmdLine := ParamStr(2);
		sCmdBat := ParamStr(3);
		iLen := Length(sCmdLine);
		if iLen <> 0 then
		begin
			sSource := ExpandConstant('{app}') + '\qsclient\users\';
			iLen := Pos(' ',sSource);		
			while iLen >0 do
			begin
				sSource[iLen] := '@';
				iLen:=Pos(' ',sSource);
			end;
			
			iLen := Pos('@',sCmdBat);	
			while iLen >0 do
			begin
				sCmdBat[iLen] := ' ';
				iLen:=Pos('@',sCmdBat);
			end;
			ShellExec('open',sCmdBat,sCmdLine + ' ' + sSource,'',SW_HIDE,ewNoWait,iErrorCode);
		end;
	end;
end;

procedure CurUninstallStepChanged(CurUninstallStep: TUninstallStep);
begin
	//卸载完成清空目录下文件
	if CurUninstallStep=usDone then 
    begin
         DelTree(ExpandConstant('{app}'), True, True, True);
    end;
end;
