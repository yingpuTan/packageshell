################################################################################
##
## Handle-PDB
## 
## 处理生成的PDB文件
##
################################################################################

[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    [string] $TargetFolder,                     # 目标文件夹

    [Parameter(ParameterSetName = "Default")]
    [string] $TargetPdbPath2Analyze,            # 用于崩溃平台自动分析的路径

    [Parameter(ParameterSetName = "Default")]
    [string] $ClientVersion,                    # 客户端发布版本

    [Parameter(ParameterSetName = "Default")]
    [string] $Revision,                         # SVN开发版本
	
	[Parameter(ParameterSetName = "Default")]
    [string] $PlateForm                         # 编译平台
)

process
{
    # PDB临时目录
    $pdbfoldername="$TargetFolder\qstudio_$client_version.$svn_revision.pdb"
    if(!(Test-Path $pdbfoldername))
    {
        mkdir $pdbfoldername
    }

    # 移动PDB到临时目录
    if((Test-Path build\$PlateForm\Release))
    {
		copy build\$PlateForm\Release\*.pdb $pdbfoldername
		# if($PlateForm -eq "win32")
		# {
		# 	copy build\Win32\Release\*.pdb $pdbfoldername
		# }
    }
    if((Test-Path build\$PlateForm\Release_QStudio))
    {
        copy build\$PlateForm\Release_QStudio\*.pdb $pdbfoldername
    }
    if(!(Test-Path "$pdbfoldername\Release"))
    {
        mkdir "$pdbfoldername\Release"
    }
	
    if(!(Test-Path "$pdbfoldername\Release_MT"))
    {
        mkdir "$pdbfoldername\Release_MT"
    }
	
	if($PlateForm -eq "x64")
	{
		copy "lib\x64\Release\*.pdb" "$pdbfoldername\Release"
		copy "lib\x64\Release_MT\*.pdb" "$pdbfoldername\Release_MT"
		copy "dll\x64\Release\*.pdb" "$pdbfoldername\Release"
	}
    else
	{
		copy "lib\win32\Release\*.pdb" "$pdbfoldername\Release"
		copy "lib\win32\Release_MT\*.pdb" "$pdbfoldername\Release_MT"
		copy "dll\win32\Release\*.pdb" "$pdbfoldername\Release"
	}

    $zip="C:\Program Files\7-Zip\7z.exe"
    $param2="$pdbfoldername.$PlateForm.7z"
    $param3="$pdbfoldername\*"
    &$zip a -mmt $param2 $param3

    # 仅处理64位程序崩溃，占绝大数
	if($PlateForm -eq "x64")
	{
		if($TargetPdbPath2Analyze)
		{
			$param5 = "$TargetPdbPath2Analyze\$client_version.$svn_revision"
	
			Write-Host "Pdb Name: $param2 "
			Write-Host "Copy Pdb Path: $param5 "
		
			& $zip "x" $param2 "-o$param5" "-y"
		}
	}

    Remove-Item -Recurse $pdbfoldername     #清理临时目录
}
