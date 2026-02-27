################################################################################
#                                                                              #
#                   自动性能测试--监听程序（随系统自动启动）                    #
#                                                                              #
################################################################################

$root_dir = Get-Location
$cur_log_file = "$root_dir\Log_PF_Test.txt"

# 每隔 10秒 循环监测是否有自动测试PipeLine
do{
    # 读取 Log_PF_Test.txt 文件
    if(Test-Path -Path $cur_log_file)
    {
        $content = Get-Content $cur_log_file
        foreach($line in $content)
        {
            $retEnd = $line -match "PF-TEST-BEGIN"   # 开始测试标志
            if($retEnd)
            {
                # 结束标志
                "PF-Check Running ..."
                $loginfo = "PF-Check Running ..."
                Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append

                # 获取环境参数
                $FullVersion = $content[0].SubString(12, $content[0].Length - 12)              # 获取版本号
                $test_source = $content[1].SubString(9, $content[1].Length - 9)                # 获取启动方式
                $client_dir = $content[2].SubString(12, $content[2].Length - 12)               # 获取client目录

                # 进入脚本目录
                cd $client_dir\tools\ci\PF_ci_pack

                # 启动自动测试流程
                [string]$curtime = Get-Date
                " Run PF-Start.ps1 ..."
                Write-Host 
                Write-Host $curtime " Run PF-Start.ps1 ..." -ForegroundColor Green
                .\PF-Start.ps1 -ClientPath $client_dir -TestSource $test_source -FullVersion $FullVersion -RootPath $root_dir

                # 结束标志
                $loginfo = "end_flag=PF-TEST-END"
                Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append
                "end_flag=PF-TEST-END"

                Start-Sleep -s 15  # 休眠 15 秒，大于 PF-TEST-CI的扫描间隔 10 秒，便于正常扫描到数据

                break
            }
        }        
    }

    Start-Sleep -s 10    # 休眠 10秒
}while(1)
