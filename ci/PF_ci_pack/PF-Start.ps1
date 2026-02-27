################################################################################
#                                                                              #
#                              自动性能测试实际流程                            #
#                                                                              #
################################################################################
[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    [string] $ClientPath,                       # 客户端client路径

    [Parameter(ParameterSetName = "Default")]
    [string] $TestSource,                       # 测试来源

    [Parameter(ParameterSetName = "Default")]
    [string] $FullVersion,                      # 版本编号

    [Parameter(ParameterSetName = "Default")]
    [string] $RootPath,                         # PF-TEST-CI.ps1运行目录

    [Parameter(ParameterSetName = "Default")]
    [string] $Rebuild,                          # 是否重编

    [Parameter(ParameterSetName = "Default")]
    [string] $fileTime                          # 开始时间
)
# 计时开始
$start = Get-Date

$client_dir = $ClientPath
$cur_shell_path = Get-Location

# build目录
$build_path = "$client_dir\build\"

# 测试过程日志文件
$cur_log_file = "$RootPath\Log_PF_Test-$FullVersion.txt"

$loginfo = "$start 性能自动化测试流程开始 ..."
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo

############################### 启动编译 #########################################
Start-Sleep -s 3
$loginfo = "`n######### 启动编译 #########"
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append

" Run PF-Build.ps1 for building ..."
[string]$curtime = Get-Date
Write-Host
Write-Host $curtime " Run PF-Build.ps1 for building ..." -ForegroundColor Green
$loginfo = $curtime + " Run PF-Build.ps1 for building ..."
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append

.\PF-Build.ps1 -ClientPath $client_dir -Rebuild $Rebuild

[string]$curtime = Get-Date
Write-Host $curtime " End PF-Build.ps1 ..." -ForegroundColor Green
$loginfo = $curtime + " End PF-Build.ps1 ..."
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append
" End PF-Build.ps1 ..."

############################### 打包策略 #########################################
Start-Sleep -s 3
$loginfo = "`n######### 打包策略 #########"
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append

" Run PF-Tactic.ps1 for making tactic ..."
[string]$curtime = Get-Date
Write-Host
Write-Host $curtime " Run PF-Tactic.ps1 for making tactic ..." -ForegroundColor Green
$loginfo = $curtime + " Run PF-Tactic.ps1 for making tactic ..."
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append

.\PF-Tactic.ps1 -ClientPath $client_dir -TestSource $TestSource

[string]$curtime = Get-Date
Write-Host $curtime " End PF-Tactic.ps1 ..." -ForegroundColor Green
$loginfo = $curtime + " End PF-Tactic.ps1 ..."
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append
" End PF-Tactic.ps1 ..."

############################### 默认设置 #########################################
Start-Sleep -s 3
$loginfo = "`n######### 默认设置 #########"
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append

" Run PF-PreHandle.ps1 for setting default info ..."
[string]$curtime = Get-Date
Write-Host
Write-Host $curtime " Run PF-PreHandle.ps1 for setting default info ..." -ForegroundColor Green
$loginfo = $curtime + " Run PF-PreHandle.ps1 for setting default info ..."
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append

.\PF-PreHandle.ps1 -ClientPath $client_dir

[string]$curtime = Get-Date
Write-Host $curtime " End PF-PreHandle.ps1 ..." -ForegroundColor Green
$loginfo = $curtime + " End PF-PreHandle.ps1 ..."
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append
" End PF-PreHandle.ps1 ..."

############################### 性能测试 #########################################
Start-Sleep -s 3
$loginfo = "`n######### 性能测试 #########"
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append

" Run PF-Test.ps1 for pf_auto_testting ..."
[string]$curtime = Get-Date
Write-Host
Write-Host $curtime " Run PF-Test.ps1 for pf_auto_testting ..." -ForegroundColor Green
$loginfo = $curtime + " Run PF-Test.ps1 for pf_auto_testting ..."
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append

.\PF-Test.ps1 -ExePath $build_path -LogFileName $cur_log_file

[string]$curtime = Get-Date
Write-Host $curtime " End PF-Test.ps1 ..." -ForegroundColor Green
$loginfo = $curtime + " End PF-Test.ps1 ..."
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append
" End PF-Test.ps1 ..."

############################### 数据分析 #########################################
Start-Sleep -s 3
$loginfo = "`n######### 数据分析 #########"
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append

" Run PF-Analyse.ps1 for data_processor ..."
[string]$curtime = Get-Date
Write-Host
Write-Host $curtime " Run PF-Analyse.ps1 for data_processor ..." -ForegroundColor Green
$loginfo = $curtime + " Run PF-Analyse.ps1 for data_processor ..."
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append

.\PF-Analyse.ps1 -SourceFilePath $build_path -LogFileName $cur_log_file

[string]$curtime = Get-Date
Write-Host $curtime " End PF-Analyse.ps1 ..." -ForegroundColor Green
$loginfo = $curtime + " End PF-Analyse.ps1 ..."
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append
" End PF-Analyse.ps1 ..."

############################### 打包结果 #########################################
Start-Sleep -s 3
$loginfo = "`n######### 打包日志 #########"
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append

" Run PF-Zip.ps1 for Zip file ..."
[string]$curtime = Get-Date
Write-Host
Write-Host $curtime " Run PF-Zip.ps1 for Zip file ..." -ForegroundColor Green
$loginfo = $curtime + " Run PF-Zip.ps1 for Zip file ..."
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append

.\PF-Zip.ps1 -SourceFilePath $build_path -LogFileName $cur_log_file -fileTime $fileTime

[string]$curtime = Get-Date
Write-Host $curtime " End PF-Zip.ps1 ..." -ForegroundColor Green
$loginfo = $curtime + " End PF-Zip.ps1 ..."
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append
" End PF-Zip.ps1 ..."

############################### 上传结果 #########################################
Start-Sleep -s 3
$loginfo = "`n######### 上传结果 #########"
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append

" Run PF-Upload.ps1 for upload to 225 ..."
[string]$curtime = Get-Date
Write-Host
Write-Host $curtime " Run PF-Upload.ps1 for upload to 225 ..." -ForegroundColor Green
$loginfo = $curtime + " Run PF-Upload.ps1 for upload to 225 ..."
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append

.\PF-Upload.ps1 -SourceFilePath $build_path -LogFileName $cur_log_file -FullVersion $FullVersion -TestSource $TestSource -fileTime $fileTime

[string]$curtime = Get-Date
Write-Host $curtime " End PF-Upload.ps1 ..." -ForegroundColor Green
$loginfo = $curtime + " End PF-Upload.ps1 ..."
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append
" End PF-Upload.ps1 ..."

############################### 退出程序 #########################################
Start-Sleep -s 10
cd $build_path
Stop-Process -Name qstudio -Force
Start-Sleep -s 5

############################### 还原数据 #########################################
if($TestSource -eq "Server")
{
    cd $client_dir
    git clean -xfd
    if (!$?)
    {
        [string]$curtime = Get-Date
        " Clean up command failed"
        Write-Error $curtime " Clean up command failed"
        $loginfo = $curtime + " Clean up command failed ..."
        Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append
    }
}

# 计算耗时
$end = Get-Date
$span = $end - $start

Write-Host
"start time: $start"
"end   time: $end"
"cost  time: $span"
Write-Host "start time: $start"
Write-Host "end   time: $end"
Write-Host "cost  time: $span"
Write-Host

$loginfo = "`n流程开始：$start ..."
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append

$loginfo = "流程结束：$end ..."
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append

$loginfo = "流程耗时: $span ..."
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append

$loginfo = "退出..."
Out-File -Encoding oem -FilePath $cur_log_file -InputObject $loginfo -Append