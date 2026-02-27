REM @echo off
set ROOT_DIR=%~dp0
set TOOL_DIR=%ROOT_DIR%tools
set DATA_DIR=%ROOT_DIR%data
set CONFIG_DIR=%ROOT_DIR%config
set OUTPUT_DIR=%ROOT_DIR%output

if exist "%OUTPUT_DIR%" del "%OUTPUT_DIR%\*.*" /q /s
if exist "%DATA_DIR%\src" rd /s /q "%DATA_DIR%\src"
mkdir "%DATA_DIR%\src"
xcopy /s "%DATA_DIR%\qstudio\*" "%DATA_DIR%\src\*"
cd "%DATA_DIR%\src"
call "%TOOL_DIR%\make_src.bat" 
set EXT_CFG=%DATA_DIR%\src\ext.cfg

set VERSION_CFG=%CONFIG_DIR%\version.iss
for /f  "tokens=1-2 delims==" %%i in (ext.cfg) do set CONFIG.%%i=%%j
set THS_VERSION=%CONFIG.version:~0,-7%
set QS_VERSION=%CONFIG.version:~-6%
set APP_VERSION=%date:~0,4%.%date:~5,2%.%date:~8,2%.0
set SRCDIR=%DATA_DIR%\src
set DSTDIR=%OUTPUT_DIR%
if exist "%VERSION_CFG%" del /f /q "%VERSION_CFG%"
echo #define THS_VERSION "%THS_VERSION%">> "%VERSION_CFG%"
echo #define QS_VERSION "%QS_VERSION%">> "%VERSION_CFG%"
echo #define APP_VERSION "%APP_VERSION%">> "%VERSION_CFG%"
echo #define SRCDIR "%SRCDIR%">> "%VERSION_CFG%"
echo #define DSTDIR "%DSTDIR%">> "%VERSION_CFG%"

REM pause

call "%TOOL_DIR%\replace.bat" mark admin 
echo 打包管理版....
"%TOOL_DIR%\Inno Setup 5\Compil32.exe" /cc "%CONFIG_DIR%\admin.iss"

call "%TOOL_DIR%\replace.bat" mark grjy 
echo 打包个人交易版....
"%TOOL_DIR%\Inno Setup 5\Compil32.exe" /cc "%CONFIG_DIR%\grjyqstudio.iss"

call "%TOOL_DIR%\replace.bat" mark ifind 
echo 打包ifind版....
"%TOOL_DIR%\Inno Setup 5\Compil32.exe" /cc "%CONFIG_DIR%\ifindqstudio.iss"

call "%TOOL_DIR%\replace.bat" mark znjy
echo 打包机构交易版....
"%TOOL_DIR%\Inno Setup 5\Compil32.exe" /cc "%CONFIG_DIR%\jgjyqstudio.iss"

call "%TOOL_DIR%\replace.bat" mark mindgo
echo 打包mindgo交易版....
"%TOOL_DIR%\Inno Setup 5\Compil32.exe" /cc "%CONFIG_DIR%\mindgoqstudio.iss"

call "%TOOL_DIR%\make_zip.bat"
