[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    [string] $BuildType,
	
	[Parameter(ParameterSetName = "Default")]
    [string] $PlateForm,
	
	[Parameter(ParameterSetName = "Default")]
    [string] $TargetFolder,
	
	[Parameter(ParameterSetName = "Default")]
    [string] $SrcBranch,

	[Parameter(ParameterSetName = "Default")]
    [string] $PackagePath
)

$start = Get-Date

$plate = 'x86'
if ($PlateForm -eq "x64")
{
	$plate = 'x64'
}

$VsMSBuildCmd = "C:\Program Files (x86)\Microsoft Visual Studio\2019\Enterprise\MSBuild\Current\Bin\MSBuild.exe"

$cur_shell_path = Get-Location
$macroPath = "$cur_shell_path\tools\ci\TTL-Define.props"
$build_options = 'Release_MT','Release','Release_QStudio'

#先判断是否设置源分支
if(-not [string]::IsNullOrEmpty($SrcBranch))
{
	$src_lowerpath = $SrcBranch.ToLower()
	
	Write-Host "src_dllPath: $src_dllPath"
	$src_dllPath = "$PackagePath$src_lowerpath\library\"
	$target_dllPath = "$TargetFolder\library\"

	#判断当前分支不存在已编译完成的库且源分支存在编译好的库
	if(-not (Test-Path -Path $target_dllPath) -and (Test-Path -Path $src_dllPath))
	{
		New-Item -Path $target_dllPath -ItemType Directory

		#拷贝源分支已编译好的库到当前分支
		copy "$src_dllPath*" "$target_dllPath"
		
		#由于32位的程序一般测试阶段都不编译，所以不拷贝，全量编译32位程序
		$dll32Path = [System.IO.Path]::Combine($TargetFolder, "library\dll\Win32")
		if(Test-Path -Path $dll32Path)
		{
			Remove-Item -Recurse -Force "$dll32Path"
		}
		
		$lib32Path = [System.IO.Path]::Combine($TargetFolder, "library\lib\Win32")
		if(Test-Path -Path $lib32Path)
		{
			Remove-Item -Recurse -Force "$lib32Path"
		}
		
		# $dllcsharp32Path = [System.IO.Path]::Combine($TargetFolder, "library\dll\x86")
		# if(Test-Path -Path $dllcsharp32Path)
		# {
		# 	Remove-Item -Recurse -Force "$dllcsharp32Path"
		# }
	}
}

foreach ($option in $build_options)
{
	$tmpPlatform = $plate
	if( $plate -ne "x64" )
	{
		$tmpPlatform = "Win32"
	}
	$libPath = [System.IO.Path]::Combine($TargetFolder, "library\lib\$tmpPlatform\$option")
	$dllPath = [System.IO.Path]::Combine($TargetFolder, "library\dll\$tmpPlatform\$option")
	
	#编译32位程序时，c#相关的库的路径会在x86路径下
	# $dll32Path = [System.IO.Path]::Combine($TargetFolder, "library\dll\x86\$option")
	#判断是否存在备份文件，存在的话增量更新
	if (Test-Path -Path $dllPath)
	{
		Write-Host "Start Increase Build Option:$option"
		
		if (-not (Test-Path -Path "build\$tmpPlatform\$option\" -PathType Container)) 
		{
			#增量更新，先将备份中的库拷贝到编译路径下
			New-Item -Path "build\$tmpPlatform\$option\" -ItemType Directory
		}
		
		if (Test-Path -Path "$dllPath\")
		{
			copy "$dllPath\*" "build\$tmpPlatform\$option\"
		}
		
		if (Test-Path -Path "dll\$tmpPlatform\$option\")
		{
			copy "dll\$tmpPlatform\$option\*" "build\"
		}
		
		if (Test-Path -Path "$libPath\")
		{
			copy "$libPath\*" "lib\$tmpPlatform\$option\"
		}
		
		#编译32位程序需要额外处理下c#库
		# if ($plate -eq 'x86')
		# {
		# 	if (Test-Path -Path "$dll32Path\")
		# 	{
		# 		New-Item -Path "build\$plate\$option\" -ItemType Directory
		# 		copy "$dll32Path\*" "build\$plate\$option\"
		# 		copy "$dll32Path\*" "build\"
		# 	}
		# }
		 
		
		#回退下lib中的修改文件，使用最新的
		git restore lib
		
		$project = ""
		if ($option -eq "Release_MT")
		{
			$project = "client_util"
		}
		elseif ($option -eq "Release_QStudio")
		{
			$project = "qstudio"
		}
		
		.\tools\ci\Build-ClientIncrease.ps1 -BuildType $option -PlateForm $tmpPlatform -AssignProject $project
		
		if (!$?)
		{
			Write-Error "Error occurred in building Increase $option"
			return
		}
		
		if (Test-Path -Path "build\$tmpPlatform\$option\")
		{
			copy "build\$tmpPlatform\$option\*.dll" "build\"
		}
		
		if (Test-Path -Path "build\$tmpPlatform\$option\")
		{	
			copy "build\$tmpPlatform\$option\*.exe" "build\"
		}
		
		#处理编译32位时，c#库的路径
		# if ($plate -eq "x86")
		# {
		# 	if (Test-Path -Path "build\$plate\$option\")
		# 	{	
		# 		copy "build\$plate\$option\*.dll" "build\"
		# 	}
		# }
		
	}
	else
	{
		Write-Host "Start Whole Build Option:$option"
		if ($BuildType -eq "t")
		{
			&$VsMSBuildCmd "quantsclient.sln" /p:ForceImportBeforeCppTargets=$macroPath /m /t:build /p:Platform=$plate /p:Configuration=$option
		}
		else
		{
			&$VsMSBuildCmd "quantsclient.sln" /m /t:build /p:Platform=$plate /p:Configuration=$option
		}
		if (!$?)
		{
			Write-Error "Error occurred in building $option"
			return
		}
		
		if(-not (Test-Path $libPath))
		{
			New-Item -Path $libPath -ItemType Directory
		}
		
		if(-not (Test-Path $dllPath))
		{
			New-Item -Path $dllPath -ItemType Directory
		}
	}
    
	#编译完成，将编译数据拷贝到备份路径下
	if (Test-Path -Path "lib\$PlateForm\$option\")
	{
		copy "lib\$PlateForm\$option\*" $libPath
	}
	
	if(Test-Path -Path "build\$PlateForm\$option\")
	{
		copy "build\$PlateForm\$option\*" $dllPath
	}
	
	# if(Test-Path -Path "build\x86\$option\")
	# {
	# 	if( -not (Test-Path $dll32Path))
	# 	{
	# 		New-Item -Path $dll32Path -ItemType Directory
	# 	}	
	# 	copy "build\x86\$option\*" $dll32Path
	# }
}

$end = Get-Date
$span = $end - $start

Write-Host
Write-Host "start_time: $start"
Write-Host "end_time  : $end"
Write-Host "cost_time : $span"
Write-Host
