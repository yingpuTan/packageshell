################################################################################
##
## Update-ExtCfg
## 
## 更新ext.cfg文件的内容
##
################################################################################
[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    [string] $ClientVersion,

    [Parameter(ParameterSetName = "Default")]
    [string] $Revision,
	
	[Parameter(ParameterSetName = "Default")]
    [string] $Branch,
    
    [Parameter(ParameterSetName = "Default")]
    [string] $Verify,

    [Parameter(ParameterSetName = "Default")]
    [string] $Mark,

    [Parameter(ParameterSetName = "Default")]
    [string] $ExtCfgDir = "build\ext.cfg"
)
process
{
    if(($ClientVersion.Length -gt 0) -and ($Revision.Length -gt 0))
    {
        $content="version=$ClientVersion.$Revision"
        Out-File -Encoding oem -FilePath $ExtCfgDir -InputObject $content
    }

    if($Verify.Length -gt 0)
    {
        $content="verify=$Verify"
        Out-File -Encoding oem -FilePath $ExtCfgDir -InputObject $content -Append
    }

    if($Mark.Length -gt 0)
    {
        $content="mark=$Mark"
        Out-File -Encoding oem -FilePath $ExtCfgDir -InputObject $content -Append
    }
	
	#feature分支自动提交客户端版本号
	if($Branch -match "feature-" -or $Branch -match "fix-" -or $Branch -match "release-" -or $Branch -match "support-")
	{
		Write-Host "git add build\ext.cfg"
		git add 'build\ext.cfg'

		Write-Host "git commit -m chore 提交客户端版本文件"
		git commit -m "chore 提交客户端版本文件 commit by : Package Server"
	}
}
