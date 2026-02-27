[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    [string] $TargetFolder,                     # 安装包脚本目录

    [Parameter(ParameterSetName = "Default")]
    [string] $ClientVersion,                    # 客户端发布版本

    [Parameter(ParameterSetName = "Default")]
    [string] $Revision                          # SVN开发版本
	
)

$update_dir = ".\tools\package\make_update"					# 升级包脚本目录
$updatecfg_dir = ".\tools\package\make_update\update.cfg"

#执行命令
$buildDir = Get-Location
cd $update_dir

$param = "--cmd=makeupdatecfg --version=thsqstudio"
Start-Process ".\makeupdate.exe" -ArgumentList $param -Wait 

cd $buildDir

#拷贝版本文件至目标路径
copy $updatecfg_dir ".\build\"

