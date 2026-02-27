[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    [string] $TargetFolder,                     # 安装包脚本目录

    [Parameter(ParameterSetName = "Default")]
    [string] $ClientVersion,                    # 客户端发布版本

    [Parameter(ParameterSetName = "Default")]
    [string] $Revision,                         # SVN开发版本
	
	[Parameter(ParameterSetName = "Default")]
    [string] $PlateForm                         # 编译平台
)

$package_dir = ".\tools\package\install_package"            # 安装包脚本目录
$package_qstudio = "$package_dir\data\$PlateForm\qstudio"              # 客户端目录
$package_src = "$package_dir\data\$PlateForm\src"                      # 压缩包文件目录
$update_dir = "tools\package\make_update"
$tactic_dir = ".\tactics"
$update_src_dir = "$update_dir\src"
$update_dst_dir = "$update_dir\pack"
if($PlateForm -eq "x64")
{
	$update_dst_dir = "$update_dir\pack64"
}
$update_tactic_dir = "$update_dir\src\component\strategy\local"

if(Test-Path $update_src_dir){
    Remove-Item -Recurse $update_src_dir
}

copy -Recurse $package_src $update_src_dir

if(Test-Path $update_tactic_dir){
    Remove-Item -Recurse $update_tactic_dir
}

copy -Recurse $tactic_dir $update_tactic_dir

#执行升级包命令
$buildDir = Get-Location
cd $update_dir
$src_dir = [string]$buildDir + "\" + [string]$update_src_dir;
$dst_dir = [string]$buildDir + "\" + [string]$update_dst_dir;
$autoupdate_dir = [string]$buildDir + "\tools\package\AutoUpdate\*" ;
$param = "--cmd=makeupdate --version=thsqstudio --src=$src_dir --dst=$dst_dir"
Start-Process ".\makeupdate.exe" -ArgumentList $param -Wait 

cd $buildDir

#拷贝升级包程序至目标路径
copy -Recurse $dst_dir $TargetFolder
copy -Recurse $autoupdate_dir $TargetFolder

