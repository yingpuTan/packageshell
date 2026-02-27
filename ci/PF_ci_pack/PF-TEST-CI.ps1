################################################################################
#                                                                              #
#                       性能自动测试Pipeline启动流程CI                         #
#                                                                              #
################################################################################
$fileTime = (Get-Date -format 'yyyyMMdd-HHmmss')

$root_dir = Get-Location

# 删除上次测试临时文件
$file = Dir $RootPath -filter Log_PF_Test*
$file
$file | Foreach-Object{
    Remove-Item $_.FullName -Force
}

# 测试来源
$test_source = "Server" # Server-服务器测试，Local-本地测试

# 获取环境变量
dir env:
$pf_test = $env:PF_TEST                 # 性能测试标志
$stage_num = $env:DRONE_STAGE_NUMBER    # 性能测试流程
$branch_name = $env:CI_COMMIT_BRANCH    # 获取分支名称
$clean_up = $env:CLEAN_UP               # 重新编译标志
if($branch_name -ne $null)
{
    # 表示是CI打包
    if($stage_num -eq "3" -and $pf_test -eq "t")
    {
        # 在正常打包流程中(测试属于第三个流程)，且有测试标志
        # 需要等到正常打包流程结束才能开始
        
        # 一般打包至少10分钟
        Start-Sleep -s 600

        # 打包结束标志
        $cilog = .\ci.log
        $strmatch = "CI_BUILD_NUMBER=" + $env:CI_BUILD_NUMBER
        
        # 循环判断打包是否结束
        $count = 0
        while(1)
        {
            if(Test-Path -Path $cilog)
            {
                $content = Get-Content $cilog
                $result = $content[-1] -match $strmatch
                if($result)
                {
                    # 打包结束，进入client目录
                    cd .\itrader\client
                    break
                }
            }

            if($count -eq 180)
            {
                # 轮询30分钟还未检查到打包结束，则可能发生异常，退出
                "Can not get package-ci status, Please check your CI status."
                Write-Error "Can not get package-ci status, Please check your CI status."
                return
            }

            $count += 1
            Start-Sleep -s 10
        }
    }
    elseif($stage_num -eq "1")
    {
        # 测试属于第一个流程，说明是直接运行测试CI流程
        # 进入client目录
        cd .\itrader\client
    }
    else
    {
        # 无测试标志直接退出
        "No pf_test flag, exit."
        Write-Error "No pf_test flag, exit."
        return
    }
}
else
{
    # 表示是本地运行测试，进入client目录
    cd ..\..\..\

    $test_source = "Local"
}

# 服务器测试才需进行分支切换更新等处理
if ($test_source -eq "Server")
{
    # 切换分支
    git restore .
    git pull 
    git checkout $branch_name
    if (!$?)
    {
        "Can not checkout branch: $branch_name Please check your CI options."
        Write-Error "Can not checkout branch: $branch_name Please check your CI options."
        return
    }

    # 更新分支
    git pull origin
    if (!$?)
    {
        "Can not update branch: $branch_name Please check your CI settings."
        Write-Error "Can not update branch: $branch_name Please check your CI settings."
        return
    }
}

Write-Host
Write-Host " ----自定义选项设置---- " -ForegroundColor:Red
Write-Host

$selClaenInput = "y"
if ($test_source -eq "Local")
{
    $selClaenInput = (Read-Host "是否清理分支？（N：否）").ToLower()
}

$selRebuild = "y"
if ($test_source -eq "Local")
{
    $selRebuild = (Read-Host "是否重新编译？（N：否）").ToLower()
}

# 清理分支
if (($clean_up -eq "false") -or ($selClaenInput -eq "n"))
{
    "Clean-Up will not be performed."
}
else
{
    "You Choose Clean Up."
    git clean -xfd
    if (!$?)
    {
        "clean up command failed!"
        Write-Error "clean up command failed!"
        return
    }
}

$client_dir = Get-Location

# 编译任务号
[string]$revision = "{0}" -f [int]$env:CI_BUILD_NUMBER

# 客户端版本号
$content = Get-Content ci.ps1
$reg = "client_version = ""(.*)"".*"
foreach($line in $content)
{
    $result = $line -match $reg
    if($result)
    {
        [string]$client_version = $Matches[1]
        break
    }
}

$FullVersion = $client_version + "." + $revision

# Pipeline日志文件
$cur_log_file = "$root_dir\Log_PF_Test.txt"

$loginfo = "full_number=" + $FullVersion
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo 

$loginfo = "opt_type=" + $test_source
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append

[String]$loginfo = "client_path=" + $client_dir
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append

$loginfo = "begin_flag=PF-TEST-BEGIN"
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append

if ($test_source -eq "Local")
{
    # 本次测试 直接运行
    # 进入脚本目录
    cd $client_dir\tools\ci\PF_ci_pack

    # 启动自动测试流程
    [string]$curtime = Get-Date
    " Run PF-Start.ps1 ..."
    Write-Host 
    Write-Host $curtime " Run PF-Start.ps1 ..." -ForegroundColor Green
    .\PF-Start.ps1 -ClientPath $client_dir -TestSource $test_source -FullVersion $FullVersion -RootPath $root_dir -Rebuild $selRebuild -fileTime $fileTime

    cd $client_dir

    # 本地测试不做清空处理（可支持第二次不编译直接运行）
    #git clean -xfd
    #git restore .
}
else
{
    # PipeLine测试 则监听文件内容是否测试结束
    $count = 0

    # 每隔 10秒 循环监测是否结束
    do{
        # 读取 Log_PF_Test.txt 文件
        if(Test-Path -Path $cur_log_file)
        {
            $content = Get-Content $cur_log_file
            $retEnd = $content[-1] -match "PF-TEST-END"   # 测试过程结束标志
            if($retEnd)
            {
                cd $client_dir
                git clean -xfd
                git restore .
                # Write-Host "End Success ..." -ForegroundColor Green
                # Clear-Content $cur_log_file -Force
                # rm $cur_log_file -Force
                break
            }

            $pf_check = 0
            if($count -eq 12)
            {
                # 2 分钟后还未检测到 PF-Check Running 则报错提示
                foreach($line in $content)
                {
                    $retEnd = $line -match "PF-Check Running ..."   # PF-Check 运行标志
                    if($retEnd)
                    {
                        $pf_check = 1
                    }
                }

                if($pf_check -eq 0)
                {
                    " $root_dir\PF-Check.ps1 isnot Running Please Check ..."
                    $loginfo = "$root_dir\PF-Check.ps1 isnot Running Please Check ..."
                    Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append
                    return
                }
            }
        }

        $count += 1
        Start-Sleep -s 10    # 休眠 10秒
    }while(1)
}
