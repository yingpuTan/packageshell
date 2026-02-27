set DATA_DIR=%cd%\data
if exist "%DATA_DIR%\src" rd /s /q "%DATA_DIR%\src"
mkdir "%DATA_DIR%\src"
xcopy /s "%DATA_DIR%\qstudio\*" "%DATA_DIR%\src\*"
make_zip.bat