
@echo off
setlocal enabledelayedexpansion

REM 参数检查
if "%~1" == "" (
    echo 用法: %0 %~1 %~2
    echo "列表文件每行一个文件名或文件夹(以/结尾)"
    echo "若不指定目标目录则默认为当前目录"
    exit /b 1
)

set "list_file=%~1"
set "target_dir=%~2"

if not defined target_dir set "target_dir=."

REM 检查列表文件是否存在
if not exist "%list_file%" (
    echo 错误: 列表文件 "%list_file%" 不存在
    exit /b 1
)

REM 逐行处理列表文件
for /f "usebackq delims=" %%a in ("%list_file%") do (
    set "item=%%a"
  
    REM 处理文件夹(以/结尾)
    if "!item:~-1!"=="\" (
        set "folder=!item:~0,-1!"
        if exist "%target_dir%\!folder!\" (
            echo 删除文件夹: !folder!
            rd /s /q "%target_dir%\!folder!"
        ) else (
            echo 文件夹不存在: !folder!
        )
    ) else (
        REM 处理文件
        if exist "%target_dir%\!item!" (
            echo 删除文件: !item!
            del /q "%target_dir%\!item!"
        ) else (
            echo 文件不存在: !item!
        )
    )
)

echo 删除操作完成
