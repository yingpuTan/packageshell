param(
    [string]$Key,
	[string]$Name,
    [string]$ProjectPath,
    [string]$SolutionDir
)

$SolutionDir += "\"

$ProjectDir = Split-Path $ProjectPath;

$ProjectDir += "\"

# 读取VS项目文件内容  
[xml]$projectContent = Get-Content $ProjectPath  
  
# 初始化存储依赖文件的列表  
$sourceFiles = @()  
$headerFiles = @()

#初始化存储依赖库的列表
$libraryFiles = New-Object System.Collections.Generic.HashSet[System.String];

# 初始化依赖文件的额外路径
$IncludeDirectories = @();
$IncludeDirectories += $ProjectDir

# 用于保存一扫描过的文件，减少重复扫描的次数
$AlreadyScanDirectories = New-Object System.Collections.Generic.HashSet[System.String];

# 初始化依赖库的额外路径
$IncludeLibraryDirectories = @();
$IncludeLibraryDirectories += $ProjectDir

function GetAbsolute{
    param (
        $Params
    )

    $directory = $Params[0]
    $filePath = $Params[1]

    foreach ($Path in $directory) { 
        $tmpAbsoluteFilePath =  [System.IO.Path]::Combine($Path, $filePath)

        $absoluteFilePath = [System.IO.Path]::GetFullPath($tmpAbsoluteFilePath)

        if (Test-Path -Path $absoluteFilePath -PathType Leaf) {
           return $absoluteFilePath;
        }
    }
    
}

function GetFileAbsolutePath {
    param (
        $filePath
    )
    
    return GetAbsolute($IncludeDirectories, $filePath)
}

function GetLibraryAbsolutePath {
    param (
        $filePath
    )

    return GetAbsolute($IncludeLibraryDirectories, $filePath)
}

#获取头文件或源文件中include的文件
function GetIncludeFile {
    param (
        $FilePath
    )

    $FilePath = GetFileAbsolutePath($FilePath)

    # 初始化存储头文件路径的集合  
    $includedFiles = New-Object System.Collections.Generic.HashSet[string]  

    if ($null -ne $FilePath) {
       # 读取文件内容  
        $fileContent = Get-Content -Path $FilePath -Raw

        if($null -ne $fileContent)
        {
            if(-not $AlreadyScanDirectories.Contains($fullPath))
            {
                # 使用正则表达式匹配#pragma comment(lib, "指令  
                $libraryPattern = '#pragma comment\(lib, "([^"]+)"\)'
                $librarymatches = [Regex]::Matches($fileContent, $libraryPattern)  
                
                # 遍历匹配结果并添加到集合中  
                foreach ($librarymatch in $librarymatches) {
                    $dirPath = GetLibraryAbsolutePath($librarymatch.Groups[1].Value)
                    if ($null -ne $dirPath) {
                        $libraryFiles.Add($dirPath)
                    }
                }
            }

            # 使用正则表达式匹配 #include 指令  
            $includePattern = '#include\s*["<](.*?)[">]'

            $matches = [Regex]::Matches($fileContent, $includePattern)
            
            # 遍历匹配结果并添加到集合中  
            foreach ($match in $matches) {

                # Write-Host "file $match"
                $includedFile = $match.Groups[1].Value  
                
                # 注意：这里假设包含的文件路径是相对于源文件目录的  
                # 如果需要绝对路径，请根据实际情况进行调整  
                # 例如，可以使用 $sourceFile.DirectoryName 来获取源文件目录  
                # 然后使用 Join-Path 来构建绝对路径（如果需要的话） 
                
                $absoluteFilePath = GetFileAbsolutePath($includedFile)
                if ($null -ne $absoluteFilePath) {
                    #将路径中的.和..去除掉
                    $fullPath = $absoluteFilePath
                    $includedFiles += $fullPath
                    if(-not $AlreadyScanDirectories.Contains($fullPath))
                    {
                        $AlreadyScanDirectories.Add($fullPath)
                        $includedFiles += GetIncludeFile($includedFile)
                    }
                    
                }
            }
        }
    }
    
    return $includedFiles;
}

# 替换vs中的宏
function ReplaceDirMacro{
    param (
        $dirPath
    )

    if ($dirPath.Contains('$(SolutionDir)')) {
        $dirPath = $dirPath.Replace('$(SolutionDir)', $SolutionDir);
    }
    elseif ($dirPath.Contains('$(ProjectDir)')) {
        $dirPath = $dirPath.Replace('$(ProjectDir)', $ProjectDir);
    }

    if ($dirPath.Contains('$(Platform)')) {
        $dirPath = $dirPath.Replace('$(Platform)', "x64");
    }

    if ($dirPath.Contains('$(Configuration)')) {
        $dirPath = $dirPath.Replace('$(Configuration)', "Release");
    }

    if ($dirPath -like "..*" -or $dirPath -like ".*")
    {
        $dirPath = $ProjectDir + $dirPath
    }

    return $dirPath
}

# 解析项目文件中的ItemDefinitionGroup节点，获取依赖文件、库的额外添加路径
foreach ($itemGroup in $projectContent.Project.ItemDefinitionGroup) {
    if ( $itemGroup.Condition.Contains("Release|x64")) {
        
        $AdditionalIncludeDirectories = $itemGroup.ClCompile.AdditionalIncludeDirectories;
        if ($null -ne $AdditionalIncludeDirectories) {
            $includeDirs = $AdditionalIncludeDirectories.Split(';');

            foreach ($dir in $includeDirs) {
                if ($dir -ne '$(IntDir)' -and $dir -ne '%(AdditionalIncludeDirectories)') {
                    $dirPath = ReplaceDirMacro($dir)
                    $IncludeDirectories += $dirPath
                }
            }
        }

        $AdditionalLibraryDirectories = $itemGroup.Link.AdditionalLibraryDirectories;
        if ($null -ne $AdditionalLibraryDirectories) {
            $includeDirs = $AdditionalLibraryDirectories.Split(';');

            foreach ($dir in $includeDirs) {
                if ($dir -ne '$(IntDir)' -and $dir -ne '%(AdditionalLibraryDirectories)') {
                    $dirPath = ReplaceDirMacro($dir)
                    $IncludeLibraryDirectories += $dirPath
                }
            }
        }
       
        $AdditionalLibrary = $itemGroup.Link.AdditionalDependencies;
        if ($null -ne $AdditionalLibrary) {
            $includeLib = $AdditionalLibrary.Split(';');
            foreach ($dir in $includeLib) {
                if ($dir -ne '%(AdditionalDependencies)') {
                    $dirPath = GetLibraryAbsolutePath($dir)
                    if ($null -ne $dirPath) {
                        $libraryFiles.Add($dirPath)
                    }
                }
            }
        }
    }
}


# 解析项目文件中的ItemGroup节点，找到ClCompile和ClInclude项  
foreach ($itemGroup in $projectContent.Project.ItemGroup) {  
    # 处理源文件（ClCompile）  
    foreach ($compileItem in $itemGroup.ClCompile) {
        $includeFile = GetIncludeFile($compileItem.Include)
        $sourceFiles += $includeFile
        $absoluteFilePath = GetFileAbsolutePath($compileItem.Include);
        if($null -ne $absoluteFilePath)
        {
            $fullPath = $absoluteFilePath;
            $sourceFiles += $fullPath
        }
    }  
  
    # 处理头文件（ClInclude，注意：不是所有项目都会使用ClInclude） 
    foreach ($includeItem in $itemGroup.ClInclude) {
        $includeFile = GetIncludeFile($includeItem.Include)
        $headerFiles += $includeFile
        $absoluteFilePath = GetFileAbsolutePath($includeItem.Include);
        if($null -ne $absoluteFilePath)
        {
            $fullPath = $absoluteFilePath;
            $headerFiles += $fullPath
        }
    }   
  
}

$TargetName = @{}
$ConfigurationType = @{}
$ConfigurationRegex = "'\$\(Configuration\)\|\$\(Platform\)'=='([^']+)"

# 遍历PropertyGroup，获取项目输出文件名
foreach ($propertyGroup in $projectContent.Project.PropertyGroup) {
	if($null -ne $propertyGroup.ConfigurationType)
	{
		if($propertyGroup.Condition -match $ConfigurationRegex)
		{
			$ConfigurationType[$matches[1]] = $propertyGroup.ConfigurationType;
		}
	}
	
	if($null -ne $propertyGroup.TargetName)
	{
		if($propertyGroup.Condition -match $ConfigurationRegex)
		{
			$TargetName[$matches[1]] = $propertyGroup.TargetName;
		}
	}
}

$outputFileName = @();
foreach($type in $ConfigurationType.Keys)
{
	$outputfile = "client/build/"
	if ($TargetName.Contains($type))
	{
		$outputfile += $TargetName[$type]
	}
	else
	{
		$outputfile += $Name
	}
	
	if ($ConfigurationType[$type] -eq "DynamicLibrary")
	{
		$outputfile += ".dll"
	}
	elseif ($ConfigurationType[$type] -eq "Application")
	{
		$outputfile += ".exe"
	}
	else
	{
		$outputfile += ".lib"
	}
	
	$outputFileName += $outputfile
}

# 将源文件和头文件写入输出文件  
$allFiles = ($sourceFiles + $headerFiles) | Sort-Object -Unique | Where-Object {$_ -ne "True"}

$output = $outputFileName | Sort-Object -Unique
# Write-Host $allFiles
return @{Key = $Key ; Include = $allFiles; Library = $libraryFiles; OutPut = $output}
# $allFiles | Out-File -FilePath "./output.txt"
