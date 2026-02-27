[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    [string] $TargetFileName,
	
	[Parameter(ParameterSetName = "Default")]
    [string] $PlateForm                         # 编译平台
)

$package_dir = ".\tools\package\install_package"        # 安装包脚本目录
$zip="C:\Program Files\7-Zip\7z.exe"
$param1=$TargetFileName
$param2="$package_dir\data\$PlateForm\src_mini\*"
&$zip a -mmt $param1 $param2 | Out-Null
