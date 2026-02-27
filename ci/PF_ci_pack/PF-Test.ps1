################################################################################
#                                                                              #
#                             自动性能测试--测试                               #
#                                                                              #
################################################################################
[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    [string] $ExePath,                           # qstudio.exe 执行路径

    [Parameter(ParameterSetName = "Default")]
    [string] $LogFileName                       # 测试全过程日志记录文件
)
$cur_shell_path = Get-Location   

# 进入执行路径
cd $ExePath

# 获取配置中的结束标志
$endtestflag = ""
cd ..\src\third_party\测试集\性能测试
$content = Get-Content ".\pf_setting.cfg"
foreach($line in $content)
{
    $result = $line -match "end-test-flag"
    if($result)
    {
        $endtestflag = $line.split("=")[-1]
        
        Write-Host $endtestflag
        [string]$curtime = Get-Date
        " The end-test-flag：$endtestflag ..."
        $loginfo = $curtime + " The end-test-flag：$endtestflag ..."
        Out-File -Encoding oem -FilePath $LogFileName -InputObject $loginfo -Append

        break
    }
}

if($endtestflag -eq "")
{
    [string]$curtime = Get-Date
    " Not Find end-test-flag ..."
    $loginfo = $curtime + " Not Find end-test-flag ..."
    Out-File -Encoding oem -FilePath $LogFileName -InputObject $loginfo -Append
    return
}

cd $ExePath

# 执行客户端
"start qstudio.exe ..."
./qstudio.exe
if (!$?)
{
    "start qstudio.exe failed ..."
    Write-Host "start qstudio.exe failed ..."
    [string]$curtime = Get-Date
    $loginfo = $curtime + " Start qstudio.exe failed ..."
    Out-File -Encoding oem -FilePath $LogFileName -InputObject $loginfo -Append
    return
}

[string]$curtime = Get-Date
" PF_Test Running..."
Write-Host $curtime " PF_Test Running..."
$loginfo = $curtime + " PF_Test Running ..."
Out-File -Encoding oem -FilePath $LogFileName -InputObject $loginfo -Append

# 循环次数
$count = 0

# 每隔 10秒 循环监测是否测试完毕
do{
    # 读取 LogPF_Test 文件
    if(Test-Path -Path .\LogPF_Test)
    {
        $content = Get-Content ".\LogPF_Test"
        $retEnd = $content[-1] -match $endtestflag   # 测试过程结束标志
        if($retEnd)
        {
            # 成功退出
            [string]$curtime = Get-Date
            " PF_Test sucess..."
            Write-Host $curtime " PF_Test sucess..."
            $loginfo = $curtime + " PF_Test sucess ..."
            Out-File -Encoding oem -FilePath $LogFileName -InputObject $loginfo -Append
            break
        }
    }

    # if($count -eq 360)
    # {
    #     # 60分钟 还未测试结束 则失败退出
    #     [string]$curtime = Get-Date
    #     " PF_Test failed..."
    #     Write-Host $curtime " PF_Test failed..."
    #     $loginfo = $curtime + " PF_Test failed ..."
    #     Out-File -Encoding oem -FilePath $LogFileName -InputObject $loginfo -Append
    #     break
    # }

    $count += 1
    Start-Sleep -s 10    # 休眠 10秒
}while(1)

# 返回源路径
cd $cur_shell_path
