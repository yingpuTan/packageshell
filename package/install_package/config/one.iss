#include "version.iss"
#define thsqstudio

#define THS_NAME        "同花顺智能交易"
; #define THS_VERSION     "4.2.1.0526.178902"
; #define QS_VERSION      "178902"
; #define APP_VERSION     "2017.05.26.0"
#define SUBKEY          "SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\ThsQstudio"
#define APP_NAME        "qstudio.exe"
#define uninstallexe    "unins000.exe"

[Setup]
AppName={#THS_NAME}
AppVerName={#THS_NAME}(v{#APP_VERSION})
DefaultDirName="{code:GetPath}"
DisableProgramGroupPage=yes
UsePreviousAppDir=no
UsePreviousTasks=yes
SourceDir ={#SRCDIR}
OutputDir ={#DSTDIR}
SetupIconFile=res\setup.ico
VersionInfoVersion={#APP_VERSION}
AppVersion={#APP_VERSION}
VersionInfoCompany=浙江核新同花顺网络股份有限公司
VersionInfoDescription={#THS_NAME}
OutputBaseFilename=THS_Qstudio_Setup_v{#APP_VERSION}.{#PLATEFORM}
UninstallDisplayName={#THS_NAME}
UninstallDisplayIcon=res\uninstall.ico

[Files]
Source: "qstudio.exe"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "bugreport.exe"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "hxperformance.exe"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "*.dll"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "skin\*"; DestDir: "{app}\skin"; Flags: recursesubdirs ignoreversion
Source: "LuaInterface\*"; DestDir: "{app}\LuaInterface"; Flags: recursesubdirs ignoreversion
Source: "qsclient\system\znjyuser.cfg"; DestDir: "{app}\qsclient\system"; Flags: recursesubdirs ignoreversion
Source: "qsclient\system\product.cfg"; DestDir: "{app}\qsclient\system"; Flags: recursesubdirs ignoreversion
Source: "qsclient\system\systemset.cfg"; DestDir: "{app}\qsclient\system"; Flags: recursesubdirs ignoreversion
Source: "qsclient\system\verify.cfg"; DestDir: "{app}\qsclient\system"; Flags: recursesubdirs ignoreversion
Source: "qsclient\system\log.cfg"; DestDir: "{app}\qsclient\system"; Flags: recursesubdirs ignoreversion
Source: "qsclient\system\lua_config\*"; DestDir: "{app}\qsclient\system\lua_config"; Flags: recursesubdirs ignoreversion
Source: "qsclient\users\list\*"; DestDir: "{app}\qsclient\users\list"; Flags: recursesubdirs ignoreversion
Source: "ext.cfg"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "update.cfg"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "*.db"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion


[Run]
Filename:"{app}\{#APP_NAME}";Description:"运行应用程序";Flags:shellexec postinstall nowait

[Registry]
Root:HKLM;SubKey:"{#SUBKEY}";ValueType:string;ValueName:"ExePath";ValueData:{app}\{#APP_NAME};Flags:uninsdeletekey;
Root:HKLM;SubKey:"{#SUBKEY}";ValueType:string;ValueName:"Version";ValueData:{#APP_VERSION};Flags:uninsdeletekey;

[Messages]
BeveledLabel=『核新软件 荣誉出品』

[Languages]
Name: "chinesesimp"; MessagesFile: "compiler:Languages\Chinese.isl"

[Tasks]
Name: desktopicon; Description: "创建桌面快捷方式"; GroupDescription: "添加快捷方式：";Flags: checkablealone;
Name: startmenu; Description: "创建开始菜单快捷方式"; GroupDescription: "添加快捷方式：";Flags: checkablealone;

[Icons]
Name: {commondesktop}\{#THS_NAME}; Filename: "{app}\{#APP_NAME}";Tasks: desktopicon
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
		DelTree(sPath + '{#THS_NAME}*', False, True, False);
		DelTree(sPath + '\同花顺量化交易平台*', False, True, False);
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

// 卸载前判断进程是否在运行
function RunTaskU(FileName: string; bFullpath: Boolean): Boolean;
  external 'RunTask@{app}/ISTask.dll stdcall delayload uninstallonly';
function KillTaskU(ExeFileName: string): Integer;
  external 'KillTask@{app}/ISTask.dll stdcall delayload uninstallonly';


function InitializeUninstall(): Boolean;
begin
	Result:= true;
	if RunTaskU('{#APP_NAME}', false) then
	begin
		if MsgBox('卸载程序检测到 {#APP_NAME} 正在运行！'#13''#13'单击“是”按钮关闭程序并继续卸载；'#13''#13'单击“否”按钮退出卸载！', mbConfirmation, MB_YESNO) = IDYES then
		begin
			KillTaskU('{#APP_NAME}');
		end
		else Result:= false;
	end
	UnloadDll(ExpandConstant('{app}/ISTask.dll'));
end;

function GetPath(Value : String): String;
var
	InstallPath: string;
	iLen : Integer;
	iAppLen : Integer;
begin
	Result := 'C:\Users\' + ExpandConstant('{username}') + '\ThsQstudio';//默认
	if RegQueryStringValue(HKLM, '{#SUBKEY}', 'ExePath', InstallPath) then //注册表如果有 则读取 
	begin
		Result := InstallPath;
		iLen := Pos('\{#APP_NAME}',Result);
		iAppLen := Length('\{#APP_NAME}');
		if iLen > 0 then
		begin
			Delete(Result ,iLen,iAppLen);
		end
	end
end;