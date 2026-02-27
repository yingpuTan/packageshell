################################################################################
#                                                                              #
#                                签名完整性校验脚本                              #
#                                                                              #
################################################################################

[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    [string] $AttachmentFolder                     # 如果签名不通过则放在这个目录
)

Write-Host "开始校验签名文件的完整性"
$fileinfos = Get-AuthenticodeSignature -FilePath "build\*.dll","build\*.exe"
$invalid_count = 0
$sign_black_list = "Qt5Core.dll", "Qt5Gui.dll", "Qt5Sql.dll", "Qt5Widgets.dll";
$location = Get-Location
Write-Host "location:" $location

if(Test-Path "$location\$AttachmentFolder")
{
    Write-Host "$AttachmentFolder file exists delete"
    Remove-Item -Recurse -Force "$location\$AttachmentFolder"
}

foreach ($fileinfo in $fileinfos)
{
    if ($fileinfo.Status -ne "Valid")
    {
        $filename = [System.IO.Path]::GetFileName($fileinfo.Path)
		
		#QT文件不确定是否有版权问题，不建议做签名操作
		if (!($sign_black_list -contains $filename))
		{
			Write-Host "file" $filename "no sign, please check[Result:"$fileinfo.Status"]" -ForegroundColor Red
			$invalid_count++

			if(!(Test-Path "$location\$AttachmentFolder"))
			{
				Write-Host "mkdir $AttachmentFolder"
				mkdir $AttachmentFolder
			}
			
			cp "build\$filename" "$AttachmentFolder\"
		}
		else 
		{
			Write-Host "$filename don't need sign"
		}
    }
}
