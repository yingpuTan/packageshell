git config --global core.quotepath false
git config --global gui.encoding utf-8
git config --global i18n.commit.encoding utf-8
git config --global i18n.logoutputencoding utf-8
$env:LESSCHARSET='utf-8'
$file = Get-Content thsqstudio
$VersionCfg = $file | ConvertFrom-Json
$PreCommitId = $VersionCfg.commitid
$LastCommitID = git rev-parse HEAD
if($LastCommitID -eq "")
{
	Write-Host "获取最新修改记录失败"
	pause;
}
else
{
	Write-Host "最后一次提交ID: $LastCommitID"
	Write-Host "上一次提交ID: $PreCommitId"
	
	if($LastCommitID -eq $PreCommitId)
	{
		Write-Host "无修改记录，无需更新"
		pause
	}
	else
	{
		Write-Host "开始对比差异"
		
		$OutPut = git diff --summary $PreCommitId $LastCommitID -- ../../../build
		$OutPut
		Out-File -Encoding oem -FilePath '.\modify.txt' -InputObject $OutPut
	}
}

chcp 936


