################################################################################
#                                                                              #
#                             自动性能测试--打包测试结果                        #
#                                                                              #
################################################################################
[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    [string] $SourceFilePath,                   # 测试结果文件路径

    [Parameter(ParameterSetName = "Default")]
    [string] $LogFileName,                      # 测试全过程日志记录文件

    [Parameter(ParameterSetName = "Default")]
    [string] $fileTime                          # 开始时间
)
$cur_shell_path = Get-Location   

$file = Dir $SourceFilePath -filter LogPF_*
Write-Host $file

$zipfoald = $FullVersion + "_PFresult_" + $fileTime
mkdir $SourceFilePath\$zipfoald\ -Force
$file | Foreach-Object{
    Copy-Item $_.FullName -Destination $SourceFilePath\$zipfoald\ -Force
}

# 获取7z程序
[string]$curtime = Get-Date
" Getting 7z from C:\Program Files\7-Zip\7z.exe ..."
$loginfo = $curtime + " Getting 7z from C:\Program Files\7-Zip\7z.exe ..."
Out-File -Encoding oem -FilePath $LogFileName -InputObject $loginfo -Append
set-alias sz "C:\Program Files\7-Zip\7z.exe"
if (!$?)
{
    "Getting 7z.exe failed ..."
    Write-Host "Getting 7z.exe failed ..."
    [string]$curtime = Get-Date
    $loginfo = $curtime + " Getting 7z.exe failed ..."
    Out-File -Encoding oem -FilePath $LogFileName -InputObject $loginfo -Append
    return
}

# 压缩数据文件
sz a $SourceFilePath\$zipfoald.zip $SourceFilePath\$zipfoald\*
if (!$?)
{
    "Zip failed ..."
    Write-Host "Zip failed ..."
    [string]$curtime = Get-Date
    $loginfo = $curtime + " Zip failed ..."
    Out-File -Encoding oem -FilePath $LogFileName -InputObject $loginfo -Append
    return
}

"Zip success ..."

# 删除文件
$file | Foreach-Object{
    Remove-Item $_.FullName -Force
}

Remove-Item -Path $SourceFilePath\$zipfoald -Recurse

# 返回源路径
cd $cur_shell_path
