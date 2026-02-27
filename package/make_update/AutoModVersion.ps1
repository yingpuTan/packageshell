git config --global core.quotepath false
git config --global gui.encoding utf-8
git config --global i18n.commit.encoding utf-8
git config --global i18n.logoutputencoding utf-8
$env:LESSCHARSET='utf-8'
chcp 65001
if($args[0] -eq "")
{
	Write-Host "获取上次修改记录失败"
	pause;
}
else
{
	$LastCommitID = git rev-parse HEAD
	if($LastCommitID -eq "")
	{
		Write-Host "获取最新修改记录失败"
		pause;
	}
	else
	{
		Write-Host "最后一次提交ID: $LastCommitID"
		Write-Host "上一次提交ID:" $args[0]
		
		if($LastCommitID -eq $args[0])
		{
			Write-Host "无修改记录，无需更新"
			pause;
		}
		else
		{
			Write-Host "开始对比差异"
			$OutPut = git diff $LastCommitID $args[0] --name-only
			Add-Content -Path '.\file.txt' -Value $OutPut
			Out-File -Encoding oem -FilePath '.\commit' -InputObject $LastCommitID -NoNewLine
		}
	}
}

chcp 936


