set KEY=%1
set VALUE=%2
set TEMP_FILE=temp
for /f  "tokens=1-2 delims==" %%i in (ext.cfg) do (
    if "%%i"=="%KEY%" (echo %%i=%VALUE%>>%TEMP_FILE%) else (echo %%i=%%j>>%TEMP_FILE%)
)
move %TEMP_FILE% ext.cfg