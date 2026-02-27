#define tyytqstudio

#define THS_NAME        "同花顺量化交易平台(投研一体版)"
#define THS_VERSION     "2.13"
#define QS_VERSION      "131323"
#define APP_VERSION     "2015.11.24.0"
#define SUBKEY          "SOFTWARE\Qstudio\Tyyt"

[Setup]
AppName={#THS_NAME}
AppVerName={#THS_NAME}(v{#THS_VERSION})
DefaultDirName=D:\TyytThsQstudio
DisableProgramGroupPage=yes
SourceDir =.\
OutputDir =.\Output
UsePreviousAppDir=no
SetupIconFile=res\setup.ico
VersionInfoVersion={#APP_VERSION}
AppVersion={#APP_VERSION}
VersionInfoCompany=浙江核新同花顺网络股份有限公司
VersionInfoDescription={#THS_NAME}
OutputBaseFilename=THS_Tyyt_Qstudio_Setup_v{#THS_VERSION}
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
Source: "wscite\*"; DestDir: "{app}\wscite"; Flags: recursesubdirs ignoreversion
Source: "qsclient\html.ui"; DestDir: "{app}\qsclient"; Flags: recursesubdirs ignoreversion
Source: "qsclient\system\tyytuser.cfg"; DestDir: "{app}\qsclient\system"; Flags: recursesubdirs ignoreversion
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

[Registry]
Root:HKLM;SubKey:"{#SUBKEY}";ValueType:string;ValueName:"ExePath";ValueData:{app}\qstudio.exe;Flags:uninsdeletekey;
Root:HKLM;SubKey:"{#SUBKEY}";ValueType:string;ValueName:"Version";ValueData:{#THS_VERSION}.{#QS_VERSION};Flags:uninsdeletekey;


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
