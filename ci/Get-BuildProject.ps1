[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    [string] $TargetFolder                     # 目标文件夹

)

[Console]::OutputEncoding = [System.Text.Encoding]::UTF8
#获取当前路径
$SolutionDir = Get-Location;

# 定义要解析的解决方案文件路径
$slnFilePath = "quantsclient.sln"

$modifyFilePath = ".\tools\package\make_update\file.txt"

#获取项目信息
# 读取解决方案文件内容为一个字符串
$slnContent = Get-Content -Path $slnFilePath -Raw

# 用指定字符替换换行符（例如用空格替换）
$modifiedContent = $slnContent -replace '[\s]+', ' '
$modifiedContent = $modifiedContent -replace '\r?\n', ' ';  # 替换为一个空格，你可以替换为任何字符

# 初始化一个空对象来存储信息
$ProjectInfos = @{}

# 使用更简单的正则表达式查找所有项目行
$projectRegex = 'Project\("([^"]+)"\)\s*=\s*"([^"]+)",\s*"([^"]+)",\s*"({[0-9A-F-]+})"(.*?)EndProject'

Write-Host "Begin search project on solution"

$buildProject = New-Object System.Collections.Generic.HashSet[System.String];
# 反向索引：文件绝对路径 -> 项目列表，加速后续匹配
$fileToProjects = @{}

function Add-PathToIndex {
    param(
        [string]$Path,
        [string]$ProjectKey,
        [hashtable]$Index
    )
    if ([string]::IsNullOrWhiteSpace($Path)) { return }

    $normalized = [System.IO.Path]::GetFullPath($Path).ToLowerInvariant()
    if (-not $Index.ContainsKey($normalized)) {
        $Index[$normalized] = [System.Collections.Generic.List[string]]::new()
    }
    if (-not $Index[$normalized].Contains($ProjectKey)) {
        $Index[$normalized].Add($ProjectKey)
    }
}

# 查找所有匹配的项目
$matches = [regex]::Matches($modifiedContent, $projectRegex)

# 检查是否找到了任何匹配项
if ($matches.Count -eq 0) {
    Write-Host "solution not find project"
} else {
    
    $runspacePool = [RunspaceFactory]::CreateRunspacePool(1,[Environment]::ProcessorCount)
    $runspacePool.Open()

    $powershellInstances = @()

    $GetIncludeFileScrpiptPath = "$SolutionDir\tools\ci\GetIncludeFile.ps1"

    # 遍历匹配的项目
    foreach ($match in $matches) {
        # 提取项目信息
        $projectName = $match.Groups[2].Value
        $projectPath = $match.Groups[3].Value
        $projectGuid = $match.Groups[4].Value
        $projectDepends = $match.Groups[5].Value

        if(-not $projectPath.Contains("."))
        {
            continue;
        }
        
        Write-Host "find project: $projectName, start search depends projects"  

        $projectSectionRegex = ' ({[0-9A-F-]+})? = ({[0-9A-F-]+})?'
        $projectsDepends = @()
    
        # 查找所有匹配的项目,获取项目依赖
        $projectMatches = [regex]::Matches($projectDepends, $projectSectionRegex)
        foreach ($projectMatche in $projectMatches) {
            $projectsDepends += $projectMatche.Groups[1].Value
        }

        Write-Host "$projectName, search depend prjects finish"

        $absoluteProjectPath = [System.IO.Path]::Combine($solutionDir, $projectPath)  

        Write-Host "$projectName, start find depends file"
        $powershell = [PowerShell]::Create()
        $powershell.RunspacePool = $runspacePool

        $param = @{
            Key = $projectGuid
			Name = $projectName
            ProjectPath = $absoluteProjectPath
            SolutionDir = $SolutionDir
        }
        
        $powershell.AddScript((Get-Content $GetIncludeFileScrpiptPath -Raw)).AddParameters($param)

        $asyncResult = $powershell.BeginInvoke()

        $powershellInstances += @{PowerShell = $powershell ;AsyncResult = $asyncResult}

        # 创建一个对象保存项目的信息
        $projectInfo = [PSCustomObject]@{
            Name = $projectName
            Path = $absoluteProjectPath
            Depends = $projectsDepends
			DependsName = @()
            Include = @()
            Library = @()
			OutPut = ""
        }
      
        #保存项目信息
        $ProjectInfos[$projectGuid] = $projectInfo;
    }
}

#等待runspace执行完成，获取执行结果
foreach($powershell in $powershellInstances)
{
    $result = $powershell.PowerShell.EndInvoke($powershell.AsyncResult)
    $powershell.PowerShell.Streams.Error.Clear()
    $powershell.PowerShell.Dispose()
    
    #Write-Host $result.Key"find depends file finish"
	
	Write-Host $ProjectInfos[$result.Key].Name"find depends file finish "
    
    if($null -ne $result -and $null-ne $result.Key -and $null-ne $result.Include)
    {
        $Key = $result.Key
        $ProjectInfos[$Key].Include = $result.Include
        $ProjectInfos[$Key].Library = $result.Library
		$ProjectInfos[$Key].OutPut = $result.OutPut
    }
}

$runspacePool.Close()
$runspacePool.Dispose()

$preCommitPath = ".\tools\package\make_update\thsqstudio"

#获取两次commit之间的修改记录
#获取上一次提交的commitid
$jsonData = Get-Content -Path $preCommitPath -Raw | ConvertFrom-Json

#上一次提交的commitid
$PreCommitId = $jsonData.commitid

#获取最新的commitid
$commitid = git rev-parse HEAD

git config --global core.quotepath false
git config --global gui.encoding utf-8
git config --global i18n.commit.encoding utf-8
git config --global i18n.logoutputencoding utf-8
$env:LESSCHARSET='utf-8'

$OutputEncoding = New-Object -typename System.Text.UTF8Encoding

#获取差异文件
$ModifyFiles = git diff $commitid $PreCommitId --name-only

Write-Host "ModifyFiles : $ModifyFiles"

Write-Host "Start Get Modify Project"
# 基于项目 Include/Library 构建反向索引，加速文件命中
foreach($projectKey in $ProjectInfos.Keys)
{
    $projInfo = $ProjectInfos[$projectKey]
    foreach($inc in $projInfo.Include) { Add-PathToIndex -Path $inc -ProjectKey $projectKey -Index $fileToProjects }
    foreach($lib in $projInfo.Library) { Add-PathToIndex -Path $lib -ProjectKey $projectKey -Index $fileToProjects }
}

#根据修改的文件获取需要编译的项目（O(改动文件数)）
foreach($file in $ModifyFiles)
{
    $tmpAbsolutePath =  [System.IO.Path]::Combine("$SolutionDir\..\", $file)
    $absolutePath = [System.IO.Path]::GetFullPath($tmpAbsolutePath).ToLowerInvariant()

    if($fileToProjects.ContainsKey($absolutePath))
    {
        foreach($projectKey in $fileToProjects[$absolutePath])
        {
            $buildProject.Add($projectKey) | Out-Null
        }
    }
}

#根据需要编译的项目，获取是否有项目依赖该项目，有依赖也需要进行编译
foreach($projectKey in $ProjectInfos.Keys)
{
	foreach($depend in $ProjectInfos[$projectKey].Depends)
    {
        $ProjectInfos[$projectKey].DependsName += $ProjectInfos[$depend].Name
    }
	
    if($buildProject.Contains($projectKey))
    {
        continue;
    }

    foreach($project in $buildProject)
    {
        if($ProjectInfos[$projectKey].Depends.Contains($project))
        {
            $buildProject.Add($projectKey)
            break;
        }
    }
}

function Get-builderOrder($project, $dependencies, $visited){
    if($visited.Contains($project))
    {
        return @()
    }

    $visited.Add($project)
    $order = @();

    foreach($dependency in $ProjectInfos[$project].Depends)
    {
        $order +=  Get-builderOrder $dependency $ProjectInfos $visited
    }

    $order += $project;

    return $order
}

Write-Host "Get Build Project Sort"
#获取项目编译顺序
$builderOrder = @()
$visited = New-Object System.Collections.Generic.HashSet[System.String];

foreach($project in $ProjectInfos.Keys)
{
    $builderOrder +=  Get-builderOrder $project $ProjectInfos $visited
}

$buildOrders = $builderOrder | Where-Object { $_ -ne "True"}
Write-Host "buildProject:"$buildProject

$alreadyBuild = @();
foreach ($build in $buildOrders)
{
	$project = $ProjectInfos[$build]
	
	Write-Host "project.Name  :" + $project.Name
	
	#去除不在更新列表里的项目
    if ($buildProject.Contains($build) -and $project.Name -ne "start_up")
    {
		$depends = $project.DependsName -join ","
		$project.Path + ";" + $project.Name + ";" + $depends | Out-File -FilePath ".\buildproject.txt" -Append
		if($null -ne $project.OutPut -and $project.OutPut -ne "")
		{
			Add-Content -Path '.\tools\package\make_update\file.txt' -Value $project.OutPut
		}
    }
	else
	{
		$alreadyBuild += $project.Name
	}
}

$alreadyBuildList = $alreadyBuild -join ","
$alreadyBuildList | Out-File -FilePath ".\alreadyBuild.txt" -Append

Write-Host "copy buildProject.txt"
if (Test-Path ".\buildproject.txt") {
    copy ".\buildproject.txt" $TargetFolder
} 

if (Test-Path ".\alreadyBuild.txt") {
    copy ".\alreadyBuild.txt" $TargetFolder
} 
