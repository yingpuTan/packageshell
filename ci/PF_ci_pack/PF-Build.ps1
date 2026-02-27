################################################################################
#                                                                              #
#                                   插入宏编译脚本                             #
#                                                                              #
################################################################################
[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    [string] $ClientPath,                       # 客户端client路径

    [Parameter(ParameterSetName = "Default")]
    [string] $Rebuild                           # 是否重编
)

# 脚本工作目录
$cur_shell_path = Get-Location    

#if (!($Rebuild -eq "n"))
#{
    $dir_client = $ClientPath
    $macroPath = "$cur_shell_path\PF-Define.props"
    $VsMSBuildCmd = "C:\Program Files\Microsoft Visual Studio\2022\Enterprise\MSBuild\Current\Bin\MSBuild.exe"

    # 开始编译
    "start-build ..."
    [string]$curtime = Get-Date
    Write-Host $curtime "start-build ..."


if (!($Rebuild -eq "n"))
{
    &$VsMSBuildCmd "$dir_client\quantsclient.sln" /p:ForceImportBeforeCppTargets=$macroPath /m /t:rebuild /p:Platform=x64 /p:Configuration=Release_MT
    &$VsMSBuildCmd "$dir_client\quantsclient.sln" /p:ForceImportBeforeCppTargets=$macroPath /m /t:rebuild /p:Platform=x64 /p:Configuration=Release_QStudio
}
else
{
    &$VsMSBuildCmd "$dir_client\quantsclient.sln" /p:ForceImportBeforeCppTargets=$macroPath /m /P:IncrementalBuild=true /p:Platform=x64 /p:Configuration=Release_MT
    &$VsMSBuildCmd "$dir_client\quantsclient.sln" /p:ForceImportBeforeCppTargets=$macroPath /m /P:IncrementalBuild=true /p:Platform=x64 /p:Configuration=Release_QStudio
}

    [string]$curtime = Get-Date
    Write-Host $curtime "end-build ..."
    "end-build ..."
#}
# else
# {
#     [string]$curtime = Get-Date
#     Write-Host $curtime "no need build ..."
# }

cd $cur_shell_path
