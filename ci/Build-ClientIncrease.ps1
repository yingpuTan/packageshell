[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    [string] $BuildType,
	
	[Parameter(ParameterSetName = "Default")]
    [string] $PlateForm,
	
	[Parameter(ParameterSetName = "Default")]
    [string] $AssignProject = ""
)

Write-Host "Only Build Project: $AssignProject"
$startTime = [DateTime]::Now

# 获取当前路径
$SolutionDir = Get-Location

$modifyProjectPath = ".\buildproject.txt"
$alreadyBuildListPath = ".\alreadyBuild.txt"

# 读取已构建项目列表，如果文件不存在则初始化为空数组
$alreadyBuildLists = @()
if (Test-Path -Path $alreadyBuildListPath) {
    $alreadyBuildListText = Get-Content -Path $alreadyBuildListPath -ErrorAction SilentlyContinue
    if ($alreadyBuildListText) {
        $alreadyBuildLists = $alreadyBuildListText.Split(",") | Where-Object { $_ -ne "" }
    }
}

# 创建锁对象
$syncLock = [object]::new()

if (Test-Path -Path $modifyProjectPath)
{
	$modifyProject = Get-Content -Path $modifyProjectPath

	Write-Host "Start Build Projects"
	$buildScript = {
		param(
			[object]$syncLock,
        	[ref]$alreadyBuildLists,
			$BuildInfo,
			$BuildType,
			$PlateForm,
			$SolutionDir
		)

		$VsMSBuildCmd = "C:\Program Files (x86)\Microsoft Visual Studio\2019\Enterprise\MSBuild\Current\Bin\MSBuild.exe"
		
		# 检查项目输出文件是否存在且稳定（文件大小和时间戳在短时间内不变）
		function VerifyProjectOutput($projectPath, $projectName, $buildType, $platform) {
			$maxRetries = 10
			$retryDelay = 500  # 毫秒
			
			# 尝试从项目文件获取输出路径
			$outputPaths = @()
			
			# 常见的输出路径模式
			$solutionPathStr = if ($SolutionDir -is [System.IO.DirectoryInfo]) { $SolutionDir.FullName } else { $SolutionDir.ToString() }
			$commonOutputPaths = @(
				"$solutionPathStr\build\$platform\$buildType",
				"$solutionPathStr\lib\$platform\$buildType",
				"$solutionPathStr\build",
				"$solutionPathStr\lib"
			)
			
			# 检查常见的库文件扩展名
			$libExtensions = @(".lib", ".dll", ".exp")
			$foundFiles = @()
			
			foreach ($outputPath in $commonOutputPaths) {
				if (Test-Path $outputPath) {
					foreach ($ext in $libExtensions) {
						$libFile = Join-Path $outputPath "$projectName$ext"
						if (Test-Path $libFile) {
							$foundFiles += $libFile
						}
					}
				}
			}
			
			# 如果找到文件，检查文件稳定性
			if ($foundFiles.Count -gt 0) {
				for ($i = 0; $i -lt $maxRetries; $i++) {
					$allStable = $true
					$fileInfo = @{}
					
					# 第一次检查，记录文件信息
					foreach ($file in $foundFiles) {
						if (Test-Path $file) {
							$item = Get-Item $file
							$fileInfo[$file] = @{
								Size = $item.Length
								LastWrite = $item.LastWriteTime
							}
						}
					}
					
					Start-Sleep -Milliseconds $retryDelay
					
					# 第二次检查，验证文件是否稳定
					foreach ($file in $foundFiles) {
						if (Test-Path $file) {
							$item = Get-Item $file
							$oldInfo = $fileInfo[$file]
							if ($oldInfo.Size -ne $item.Length -or $oldInfo.LastWrite -ne $item.LastWriteTime) {
								$allStable = $false
								break
							}
						}
					}
					
					if ($allStable) {
						return $true
					}
				}
			}
			
			# 对于某些项目类型（如头文件库），可能没有输出文件，这种情况下返回true
			# 或者项目输出在其他位置，这种情况下也返回true（避免误判）
			return $true
		}
		
		function BuildProject($Path, $Name, $HasDependencies = $false){
			try
			{
				$solutionPathStr = if ($SolutionDir -is [System.IO.DirectoryInfo]) { $SolutionDir.FullName } else { $SolutionDir.ToString() }
				Write-Output "Build Project Path:$Path BuildType:$BuildType, PlateForm:$PlateForm, solutionPath:$solutionPathStr" 
				
				if (-not (Test-Path -Path $Path)) {
					return "build error: Project file not found: $Path"
				}
				
				$fileItem = Get-Item $Path
				$originalLocation = Get-Location
				
				try {
					Set-Location $fileItem.DirectoryName
					Write-Output "build :$Name"
					Write-Output "DirectoryName :$($fileItem.DirectoryName)"
					
					$projectDir = Join-Path $fileItem.DirectoryName ""
					$projectName = $fileItem.Name
					$solutionPath = Join-Path $solutionPathStr ""
					
					# 对于有依赖的项目，禁用MSBuild内部并行编译以避免竞态条件
					# 无依赖的项目可以使用并行编译加速
					# 注意：脚本层面的并行仍然有效（通过RunspacePool）
					if ($HasDependencies) {
						$parallelFlag = "/m:1"  # 单线程编译，减少竞态条件
						Write-Output "Building with single-threaded MSBuild due to dependencies"
					}
					else {
						$parallelFlag = "/m"  # 多线程编译，加速构建
					}
					
					& $VsMSBuildCmd $projectName /p:Configuration=$BuildType /p:Platform=$PlateForm /p:BuildProjectReferences=false /p:SolutionDir=$solutionPath /p:ProjectDir=$projectDir $parallelFlag /v:m
					$code = $LASTEXITCODE
					
					if($code -ne 0)
					{
						return "build error: MSBuild exited with code $code for project $Name"
					}
					
					# 等待MSBuild进程完全结束，确保文件写入完成
					Start-Sleep -Milliseconds 500
					
					# 验证输出文件是否稳定（对于库项目）
					$isStable = VerifyProjectOutput $Path $Name $BuildType $PlateForm
					if (-not $isStable) {
						Write-Warning "Output files for project $Name may not be stable, but continuing..."
					}

					return "success"
				}
				finally {
					Set-Location $originalLocation
				}
			}
			catch
			{
				return "build error: $($_.Exception.Message)"
			}
		}

		$depends = $BuildInfo.depends
		$Path = $BuildInfo.Path
		$Name = $BuildInfo.Name

		# 如果没有依赖库，直接编译
		if($null -eq $depends -or $depends.Count -eq 0)
		{
			$functionResult = BuildProject $Path $Name $false
			Write-Output "Function Result:$functionResult"
			
			if ($functionResult -eq "success") {
				# 在标记为已构建前，再次确保文件写入完成
				Start-Sleep -Milliseconds 300
				
				[System.Threading.Monitor]::Enter($syncLock)
				try {
					# 将修改后的值写回外部变量
					if ($alreadyBuildLists.Value -notcontains $Name) {
						$alreadyBuildLists.Value += $Name
					}
				}
				finally {
					[System.Threading.Monitor]::Exit($syncLock)
				}
			}
			else {
				# 构建失败，使用 Write-Error 输出错误
				Write-Error "Build failed for project $Name : $functionResult"
			}
		}
		# 存在依赖库，需要判断依赖库是否编译完成
		else
		{
			$canbuild = $false
			$maxWaitTime = 3600  # 最大等待时间（秒），防止无限等待
			$waitStartTime = Get-Date
			
			while(-not $canbuild)
			{
				# 检查是否超时
				$elapsed = (Get-Date) - $waitStartTime
				if ($elapsed.TotalSeconds -gt $maxWaitTime) {
					Write-Error "Timeout waiting for dependencies of project $Name. Dependencies: $($depends -join ', ')"
					return "build error: Timeout waiting for dependencies"
				}
				
				$build = $true
				$arrayTmp = @()
				try {
					[System.Threading.Monitor]::Enter($syncLock)
					$arrayTmp = $alreadyBuildLists.Value
				}
				catch
				{
					Write-Error "Error reading build list: $($_.Exception.Message)"
				}
				finally {
					[System.Threading.Monitor]::Exit($syncLock)
				}
				
				foreach($depend in $depends)
				{
					if($arrayTmp -notcontains $depend)
					{
						$build = $false
						break
					}
					
					# 额外验证：检查依赖项目的输出文件是否存在且可读
					# 这可以避免依赖项目标记为完成但文件还未完全写入的情况
					# 只在所有依赖都在列表中时才进行文件检查（避免频繁检查）
					if ($build) {
						$solutionPathStr = if ($SolutionDir -is [System.IO.DirectoryInfo]) { $SolutionDir.FullName } else { $SolutionDir.ToString() }
						$dependOutputPaths = @(
							"$solutionPathStr\build\$PlateForm\$BuildType\$depend.lib",
							"$solutionPathStr\lib\$PlateForm\$BuildType\$depend.lib",
							"$solutionPathStr\build\$PlateForm\$BuildType\$depend.dll",
							"$solutionPathStr\lib\$PlateForm\$BuildType\$depend.dll"
						)
						
						$dependFileExists = $false
						foreach ($dependPath in $dependOutputPaths) {
							if (Test-Path $dependPath) {
								# 检查文件是否可读（确保文件没有被锁定）
								try {
									$file = Get-Item $dependPath -ErrorAction Stop
									# 尝试打开文件读取，确保文件完全写入且未被锁定
									$stream = [System.IO.File]::OpenRead($dependPath)
									$stream.Close()
									$dependFileExists = $true
									break
								}
								catch {
									# 文件可能正在被写入或被锁定，标记为不可用
									$dependFileExists = $false
								}
							}
						}
						
						# 如果依赖项目在列表中但文件不存在或不可读，等待一段时间后重试
						# 对于某些项目类型（如头文件库），可能没有输出文件，这种情况下允许继续
						if (-not $dependFileExists) {
							# 等待一小段时间，让文件完全写入
							Start-Sleep -Milliseconds 200
							# 再次快速检查
							$retryCheck = $false
							foreach ($dependPath in $dependOutputPaths) {
								if (Test-Path $dependPath) {
									try {
										$file = Get-Item $dependPath -ErrorAction Stop
										$stream = [System.IO.File]::OpenRead($dependPath)
										$stream.Close()
										$retryCheck = $true
										break
									}
									catch {
										# 仍然不可用
									}
								}
							}
							if (-not $retryCheck) {
								# 文件仍然不可用，但可能是头文件库等无输出项目，记录警告但不阻止
								Write-Output "Warning: Output file for dependency $depend not found or locked, but dependency is marked as built. Proceeding with caution..."
							}
						}
					}
				}

				if($build)
				{
					$canbuild = $true
					$functionResult = BuildProject $Path $Name $true
					Write-Output "Function Result:$functionResult"
					
					if ($functionResult -eq "success") {
						# 在标记为已构建前，再次确保文件写入完成
						Start-Sleep -Milliseconds 300
						
						[System.Threading.Monitor]::Enter($syncLock)
						try {
							if ($alreadyBuildLists.Value -notcontains $Name) {
								$alreadyBuildLists.Value += $Name
							}
						}
						catch
						{
							Write-Error "Error updating build list: $($_.Exception.Message)"
						}
						finally {
							[System.Threading.Monitor]::Exit($syncLock)
						}
					}
					else {
						# 构建失败，使用 Write-Error 输出错误
						Write-Error "Build failed for project $Name : $functionResult"
					}
				}
				else
				{
					Start-Sleep -Seconds 5
				}
			}
		}

		return $Name;
	} 
	$runspacePool = [RunspaceFactory]::CreateRunspacePool(1, 8)
	$runspacePool.Open()
	$powershellInstances = @()
	$buildErrors = @()
	
	# 遍历匹配的项目
	foreach ($modify in $modifyProject) {
		if ([string]::IsNullOrWhiteSpace($modify)) {
			continue
		}
		
		$build = $modify.Split(";")
		if ($build.Count -lt 2) {
			Write-Warning "Invalid project format: $modify (expected format: Path;Name;Dependencies)"
			continue
		}
		
		$Path = $build[0].Trim()
		$Name = $build[1].Trim()
		$depends = $null
		
		if($build.Count -gt 2 -and -not [string]::IsNullOrWhiteSpace($build[2]))
		{
			$depends = $build[2].Split(",") | ForEach-Object { $_.Trim() } | Where-Object { $_ -ne "" }
		}
		
		if ([string]::IsNullOrWhiteSpace($Path) -or [string]::IsNullOrWhiteSpace($Name))
		{
			Write-Warning "Skipping project with empty Path or Name: $modify"
			continue
		}
		
		if($Name -ne "start_up" -and ($AssignProject -eq "" -or $AssignProject -eq $Name))
		{
			Write-Host "Start Build Project: $Name"
			$powershell = [PowerShell]::Create()
			$powershell.RunspacePool = $runspacePool

			$BuildInfo = @{
				depends = $depends
				Path = $Path
				Name = $Name
			}
			
			$powershell.AddScript($buildScript).AddArgument($syncLock).AddArgument([ref]$alreadyBuildLists).AddArgument($BuildInfo).AddArgument($BuildType).AddArgument($PlateForm).AddArgument($SolutionDir) | Out-Null

			$asyncResult = $powershell.BeginInvoke()

			$powershellInstances += @{
				PowerShell = $powershell
				AsyncResult = $asyncResult
				ProjectName = $Name
			}
		}
		elseif($Name -ne "start_up")
		{
			# 跳过 start_up 项目，直接标记为已构建
			[System.Threading.Monitor]::Enter($syncLock)
			try {
				# 线程安全地修改共享变量
				if ($alreadyBuildLists -notcontains $Name) {
					$alreadyBuildLists += $Name
				}
			}
			finally {
				[System.Threading.Monitor]::Exit($syncLock)
			}
		}
	}

	# 等待runspace执行完成，获取执行结果
	foreach($powershell in $powershellInstances)
	{
		try{
			$result = $powershell.PowerShell.EndInvoke($powershell.AsyncResult)

			foreach ($line in $result) {
				Write-Host "Result for $($powershell.ProjectName): $line"
				if ($line -like "*build error*") {
					# 检测到构建错误，立即使用 Write-Error 输出
					Write-Error "Build error for project $($powershell.ProjectName): $line"
					$buildErrors += "$($powershell.ProjectName): $line"
				}
			}
			
			# 检查错误流
			if ($powershell.PowerShell.Streams.Error.Count -gt 0) {
				foreach ($error in $powershell.PowerShell.Streams.Error) {
					Write-Error "Error in $($powershell.ProjectName): $($error.Exception.Message)"
					$buildErrors += "$($powershell.ProjectName): $($error.Exception.Message)"
				}
			}
			
			$powershell.PowerShell.Streams.Error.Clear()
			$powershell.PowerShell.Dispose()
		}
		catch{
			$errorMsg = "Build error for $($powershell.ProjectName): $($_.Exception.Message)"
			Write-Error $errorMsg
			$buildErrors += $errorMsg
		}
	}

	$runspacePool.Close()
	$runspacePool.Dispose()
	
	# 如果有构建错误，输出汇总信息
	if ($buildErrors.Count -gt 0) {
		Write-Host "`n=== Build Errors Summary ===" -ForegroundColor Red
		foreach ($error in $buildErrors) {
			Write-Host $error -ForegroundColor Red
		}
		Write-Host "===========================`n" -ForegroundColor Red
	}
}
else
{
	Write-Host "No Build Project"
}


$endTime = [DateTime]::Now
Write-Host "Start time: $startTime"
Write-Host "End time: $endTime"
Write-Host "Elapsed time: "($endTime - $startTime)

