################################################################################
#                                                                              #
#                                外网自动化打包脚本                              #
#                                                                              #
################################################################################


[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    $UnCheckLists,       #未签名的列表

    [Parameter(ParameterSetName = "Default")]
    [string] $DestinationFolder                     # 回复邮件附件保存目录
)

$start = Get-Date

$SourceFolder = [string](Get-Location) + "\build\"
$ReSignFolder = [string](Get-Location) + "\src\"

Write-Host "ReSignFolder : $ReSignFolder"

mkdir $ReSignFolder

$have_cp = $false;
# 如果原文件签名失败，则重新发起未加壳邮件签名
foreach($unCheckfile in $unCheckList)
{
    $filepath = $SourceFolder + $unCheckfile

    Write-Host "filepath : $filepath"

    $file_exist = (Test-Path $filepath)
    if ($file_exist -eq "True") 
    {
        cp $filepath $ReSignFolder
        $have_cp = $true;
    }
    else
    {
        Write-Host "Error : $unCheckfile not exist"
    }
}

if($have_cp)
{
    .\tools\ci\Auto-Sign.ps1 -AttachmentFolder "src" -DestinationFolder $DestinationFolder -MailSubject "【数字签名】【银河版】智能交易动态库签名" -ReTry "true"
}

$end = Get-Date
$span = $end - $start
Write-Host "BeginTime: $start"
Write-Host "EndTime: $end"
Write-Host "DoingTime: $span"
