#include "version.iss"
#define ifindqstudio

#define THS_NAME        "同花顺量化交易平台(iFinD版)"
; #define THS_VERSION     "4.2.1.0526.178902"
; #define QS_VERSION      "178902"
; #define APP_VERSION     "2017.05.26.0"
#define SUBKEY          "SOFTWARE\Qstudio\Ifind"
#define APP_NAME        "qstudio.exe"

[Setup]
AppName = {#THS_NAME}
AppVerName = {#THS_NAME}(v{#THS_VERSION})
DefaultDirName=C:\Users\{username}\IfindQstudio
DisableProgramGroupPage=yes
UsePreviousAppDir = no
SourceDir ={#SRCDIR}
OutputDir ={#DSTDIR}
SetupIconFile=res\setup.ico
VersionInfoVersion={#APP_VERSION}
AppVersion={#APP_VERSION}
VersionInfoCompany=浙江核新同花顺网络股份有限公司
VersionInfoDescription={#THS_NAME}
OutputBaseFilename = THS_Ifind_Qstudio_Setup_v{#THS_VERSION}
UninstallDisplayName = {#THS_NAME}
UninstallDisplayIcon = res\uninstall.ico

[Files]
Source: "qstudio.exe"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "qstudioup.exe"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "*.dll"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
Source: "logging\*"; DestDir: "{app}\logging"; Flags: recursesubdirs ignoreversion
Source: "jsscript\*"; DestDir: "{app}\jsscript"; Flags: recursesubdirs ignoreversion
Source: "wscite\*"; DestDir: "{app}\wscite"; Flags: recursesubdirs ignoreversion
Source: "qsclient\html.ui"; DestDir: "{app}\qsclient"; Flags: recursesubdirs ignoreversion
Source: "qsclient\template\*"; DestDir: "{app}\qsclient\template"; Flags: recursesubdirs ignoreversion
Source: "qsclient\system\ifinduser.cfg"; DestDir: "{app}\qsclient\system"; Flags: recursesubdirs ignoreversion
Source: "qsclient\system\*.chm"; DestDir: "{app}\qsclient\system"; Flags: recursesubdirs ignoreversion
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

[Languages]
Name: "chinesesimp"; MessagesFile: "compiler:Languages\Chinese.isl"

[Messages]
BeveledLabel=『核新软件 荣誉出品』

[Registry]
Root:HKLM;SubKey:"{#SUBKEY}";ValueType:string;ValueName:"ExePath";ValueData:{app}\qstudio.exe;Flags:uninsdeletekey;
Root:HKLM;SubKey:"{#SUBKEY}";ValueType:string;ValueName:"Version";ValueData:{#THS_VERSION}.{#QS_VERSION};Flags:uninsdeletekey;

[Tasks]
Name: desktopicon; Description: "创建桌面快捷方式"; GroupDescription: "添加快捷方式："
Name: startmenu; Description: "创建开始菜单快捷方式"; GroupDescription: "添加快捷方式："

[Icons]
Name: {commondesktop}\{#THS_NAME}; Filename: "{app}\{#APP_NAME}"
Name: {userstartmenu}\{#THS_NAME}; Filename: "{app}\{#APP_NAME}";Tasks: startmenu


[Code]
var
  g_lstFilterDir : TArrayOfString;
  g_lstFilterDirEx : TArrayOfString;
const
  g_strFilterDir ='tmp';
  g_strFilterDirEx ='autoUpdate;backup;Cache;download;etc;gltportal;hqplug;html;locales;logs;plugins;update;users;tmp;x64';

function InitFilterDirList(): Boolean;
var
  strLeft, strRight:string;
  iPos:Integer;
  bStop:Boolean;
begin
  bStop := false;
  strRight := g_strFilterDir;
  while (false = bStop) do
  begin
    iPos := Pos(';', strRight);
    if iPos > 0 then
    begin
      strLeft := Copy(strRight, 1, iPos - 1);
      strRight := Copy(strRight, iPos+1, Length(strRight)-iPos);
    end
    else
    begin
      strLeft := strRight;
      bStop := true;
    end

    SetArrayLength(g_lstFilterDir, GetArrayLength(g_lstFilterDir) + 1);
    g_lstFilterDir[GetArrayLength(g_lstFilterDir) - 1] := strLeft;
  end
  Result :=true;
end;

  //安装程序初始化的时候调用
function InitializeSetup(): Boolean;
begin
  Result := InitFilterDirList();
end;

function IsInstallWithIFinDDir(strDir:string): Boolean;//在文件夹下是否安装了iFinD
var
  strPath:string;
begin
  Result := true;
  strPath := strDir + '\iFinD.exe';
  if true = FileExists(strPath) then
  begin
    MsgBox('请不要选择在iFinD程序的临时文件夹安装',  mbConfirmation, MB_OK)
    Result := false;
  end
end;

function NextButtonClick(CurPageID: Integer): Boolean;//在组件选择向导页按“下一步”时调用
var
  CustomPath:string;
  Path:string;
  strDir:string;
  strCheckDir:string;
  I:Integer;
  iPos:Integer;
  bStop:Boolean;
begin
   Result := true;
   if CurPageID = wpSelectDir  then
   begin
    CustomPath:= ExpandConstant('{app}');
    I := 0;
    bStop := false;
    while (I < GetArrayLength(g_lstFilterDir)) and (false = bStop) do
    begin
      strDir := '\' + g_lstFilterDir[I] + '\';
      iPos := Pos(strDir, CustomPath);
      if iPos > 0 then
      begin
        strCheckDir := Copy(CustomPath, 1, iPos - 1);
        if false = IsInstallWithIFinDDir(strCheckDir) then
        begin
          Result := false;
          bStop := true;
        end
      end
      else
      begin
        strDir := '\' + g_lstFilterDir[I];
        iPos := Pos(strDir, CustomPath);
        if (iPos > 0) and (Length(CustomPath) = iPos-1 + Length(strDir)) then
        begin
          strCheckDir := Copy(CustomPath, 1, iPos - 1);
          if false = IsInstallWithIFinDDir(strCheckDir) then
          begin
            Result := false;
            bStop := true;
          end
        end
      end

      I := I + 1;
    end
   end
end;
