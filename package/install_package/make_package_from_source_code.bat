::请将svn中desktop/src目录下的文件拷贝到data/qstudio目录下，然后执行本脚本

REM @echo off
set ROOT_DIR=%~dp0
set PLATEFORM=%1
set DELETEBAT=%ROOT_DIR%delete_files.bat
set DELETEFILE=%ROOT_DIR%delete.txt
set TOOL_DIR=%ROOT_DIR%tools
set DATA_DIR=%ROOT_DIR%data\%PLATEFORM%
set CONFIG_DIR=%ROOT_DIR%config
set OUTPUT_DIR=%ROOT_DIR%output

if exist "%OUTPUT_DIR%" del "%OUTPUT_DIR%\*.*" /q /s
if exist "%DATA_DIR%\src" rd /s /q "%DATA_DIR%\src"
mkdir "%DATA_DIR%\src"
xcopy /s "%DATA_DIR%\qstudio\*" "%DATA_DIR%\src\*"

if exist "%DATA_DIR%\src_mini" rd /s /q "%DATA_DIR%\src_mini"
mkdir "%DATA_DIR%\src_mini"

cd "%DATA_DIR%\src"
call "%TOOL_DIR%\make_src.bat" 
set EXT_CFG=%DATA_DIR%\src\ext.cfg

set VERSION_CFG=%CONFIG_DIR%\version.iss
for /f  "tokens=1-2 delims==" %%i in (ext.cfg) do set CONFIG.%%i=%%j
set THS_VERSION=%CONFIG.version:~0,-7%
set QS_VERSION=%CONFIG.version:~-6%
set APP_VERSION=%CONFIG.version%
set SRCDIR=%DATA_DIR%\src
set SRCMINIDIR=%DATA_DIR%\src_mini
set DSTDIR=%OUTPUT_DIR%

::处理完完整的压缩包后，将完整压缩包内容拷贝到精简版目录下准备进行删除
xcopy /s "%DATA_DIR%\src\*" "%DATA_DIR%\src_mini\*"

call "%DELETEBAT%" %DELETEFILE% %SRCMINIDIR%

if exist "%VERSION_CFG%" del /f /q "%VERSION_CFG%"
echo #define THS_VERSION "%THS_VERSION%">> "%VERSION_CFG%"
echo #define QS_VERSION "%QS_VERSION%">> "%VERSION_CFG%"
echo #define APP_VERSION "%APP_VERSION%">> "%VERSION_CFG%"
echo #define SRCDIR "%SRCMINIDIR%">> "%VERSION_CFG%"
echo #define DSTDIR "%DSTDIR%">> "%VERSION_CFG%"
echo #define PLATEFORM "%PLATEFORM%">> "%VERSION_CFG%"

REM pause

echo 打包....
"%TOOL_DIR%\Inno Setup 5\Compil32.exe" /cc "%CONFIG_DIR%\one.iss"

::call "%TOOL_DIR%\svn_commit.bat"