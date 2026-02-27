[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    [string] $TargetFolder                     # 目标文件夹

)

$update_dir = ".\tools\package\make_update"						# 升级包脚本目录

#获取需要编译的程序
.\tools\ci\Get-BuildProject.ps1 -TargetFolder $TargetFolder

#执行命令
$buildDir = Get-Location
cd $update_dir

Write-Host "Make version"
$param = "--cmd=makeversion --version=thsqstudio"
Start-Process ".\makeupdate.exe" -ArgumentList $param -Wait 

Write-Host "git add thsqstudio"
git add thsqstudio

Write-Host "git commit -m chore 提交自动升级配置文件"
git commit -m "chore 提交自动升级配置文件 commit by : Package Server"
	
cd $buildDir


