################################################################################
##
## Make-Package
## 
## 制作安装包
##
################################################################################
[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    [string] $TargetFolder,

    [Parameter(ParameterSetName = "Default")]
    [switch] $NeedPack,
	
	[Parameter(ParameterSetName = "Default")]
    [switch] $package_task,

	[Parameter(ParameterSetName = "Default")]
    [string] $PlateForm                         # 编译平台
)
process
{
    # 将build目录的内容复制到安装包脚本目录
    $package_dir = ".\tools\package\install_package"        # 安装包脚本目录
    $package_qstudio = "$package_dir\data\$PlateForm\qstudio"          # 客户端目录
    $package_src = "$package_dir\data\$PlateForm\src"                  # 压缩包文件目录
    if((Test-Path $package_qstudio)){
        Remove-Item -Recurse $package_qstudio
    }
    copy -Recurse "build" $package_qstudio
    copy "$package_qstudio\qstudio.exe" "$package_qstudio\xiadan.exe"
	
    $tactic_output_dir = "$package_qstudio\component\strategy\local"
    if (!(Test-Path $tactic_output_dir))
    {
        mkdir $tactic_output_dir
    }

	# 全量打包后将策略版本文件拷贝策略文件夹下
	copy ".\tactics\ext.cfg" "$tactic_output_dir"
    
    $buildDir = Get-Location
    cd $package_dir
    if($NeedPack)
    {
        .\make_package_from_source_code.bat $PlateForm| Out-Null
        cd $buildDir
        copy "$package_dir\output\*.exe" $TargetFolder | Out-Null
    }
    else
    {
        if($package_task)
        {
            .\ci_pack.bat $PlateForm "true" | Out-Null
        }
        else
        {
            .\ci_pack.bat $PlateForm  "false" | Out-Null
        }
        cd $buildDir
    }
}
