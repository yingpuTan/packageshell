################################################################################
#                                                                              #
#                             自动性能测试--数据分析                           #
#                                                                              #
################################################################################
[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    [string] $SourceFilePath,                   # 测试结果文件路径

    [Parameter(ParameterSetName = "Default")]
    [string] $LogFileName                       # 测试全过程日志记录文件
)

$cur_shell_path = Get-Location 

# 进入数据分析程序执行路径
cd $SourceFilePath
cd ..\src\third_party\DataProcessor\Release

# 执行数据分析程序
./DataProcessor.exe # $SourceFilePath $LogFileName
if (!$?)
{
    [string]$curtime = Get-Date
    " start DataProcessor.exe failed ..."
    Write-Host $curtime " start DataProcessor.exe failed ..."
    $loginfo = $curtime + " Start DataProcessor.exe failed ..."
    Out-File -Encoding oem -FilePath $LogFileName -InputObject $loginfo -Append
    return
}

cd $SourceFilePath

# 分析结果输出文件
$OutFile = "LogPF_Result.csv"

# 循环次数
$count = 0

# 每隔 5秒 循环监测是否分析完毕
do{
    # 读取 AnalyseResult.txt 文件
    
    if(Test-Path -Path .\$OutFile)
    {
        $content = Get-Content .\$OutFile
        $result = $content[-1] -match "success"
        if($result)
        {
            # 成功退出
            [string]$curtime = Get-Date
            " data_processor success ..."
            Write-Host $curtime " data_processor success ..."
            $loginfo = $curtime + " data_processor success ..."
            Out-File -Encoding oem -FilePath $LogFileName -InputObject $loginfo -Append
            break
        }
    }

    if($count -eq 120)
    {
        # 10分钟 还未分析结束 则失败退出
        [string]$curtime = Get-Date
        " data_processor failed ..."
        Write-Host $curtime " data_processor failed ..."
        $loginfo = $curtime + " data_processor failed ..."
        Out-File -Encoding oem -FilePath $LogFileName -InputObject $loginfo -Append
        break
    }

    $count += 1
    Start-Sleep -s 5    # 休眠 5秒
}while(1)

# 返回源路径
cd $cur_shell_path
