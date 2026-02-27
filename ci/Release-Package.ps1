[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    [string] $TargetFolder,
	
	[Parameter(ParameterSetName = "Default")]
    [string] $PlateForm
)

if($TargetFolder.Length -eq 0)
{
    Write-Host "Invalid Parameter!"
    return
}

$zip="C:\Program Files\7-Zip\7z.exe"
$param1="a"
$param2=".\$TargetFolder\release_pack.tar"
$param3="build"
&$zip $param1 $param2 $param3

# »¹Ô­toolsÄ¿Â¼
git clean -xfd tools
git restore tools

$param3="tools\ci"
&$zip $param1 $param2 $param3

$param3="tools\customize"
&$zip $param1 $param2 $param3

$param3="tools\package"
&$zip $param1 $param2 $param3

$param3="tactics"
&$zip $param1 $param2 $param3

$param3="dll_unsigned"
&$zip $param1 $param2 $param3

$param3="package.ps1"
&$zip $param1 $param2 $param3

$param3="dll\$PlateForm\Release"
&$zip $param1 $param2 $param3

$param3="Plateform.txt"
&$zip $param1 $param2 $param3
