################################################################################
##
## CI-Release
## 
## CI发布
##
################################################################################
[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    [string] $TargetFolder,                     # 需要上传的目录

    [Parameter(ParameterSetName = "Default")]
    [string] $ClientVersion,                    # 客户端发布版本

    [Parameter(ParameterSetName = "Default")]
    [string] $Revision,                         # SVN开发版本

    [Parameter(ParameterSetName = "Default")]
    [string] $Suffix,                            # 后缀【可选】

    [Parameter(ParameterSetName = "Default")]
    [string] $QsName,                            # 券商名称【可选】
	
	[Parameter(ParameterSetName = "Default")]
    [string] $Branch                            # 券商名称【可选】
)

# 必须提供正确的参数才可以往下执行
if(($TargetFolder.Length -eq 0) -or ($ClientVersion.Length -eq 0) -or ($Revision.Length -eq 0))
{
    Write-Host "CI-Release: Invalid Parameter";
    return
}

# 保存当前工作目录
$build_dir = Get-Location
$ci_release_dir = "D:\upload\"
$ci_upload_dir = "D:\upload\cd-tool\"

# CI上传
Remove-Item -Recurse "$ci_upload_dir\output\build\*"

# 创建用于存放上传文件的目录
$tarfoldername = "$ci_upload_dir\output\build\pack_" + $ClientVersion + "." + $Revision
if($Suffix.Length -gt 0)
{
    $tarfoldername = $tarfoldername + "_" + $Suffix
}
if($QsName.Length -eq 0)
{
    $QsName = "thsqstudio"
}
$tarfoldername = $tarfoldername + "_" + $QsName

mkdir $tarfoldername
cp -Recurse "$TargetFolder\*" $tarfoldername
# 复制安装脚本到build目录
cp "$ci_upload_dir\install_product.sh" "$ci_upload_dir\output\build\install_product.sh"

# 使用工具上传至仓库
$build_number = [int] [System.Environment]::GetEnvironmentVariable("CI_CLIENT_BUILD_NUMBER", 'User')
write-Host "Old: CI_CLIENT_BUILD_NUMBER = $build_number"
$build_number = $build_number + 1
$build_number = [string]$build_number
write-Host "New: CI_CLIENT_BUILD_NUMBER = $build_number"
[System.Environment]::SetEnvironmentVariable("CI_CLIENT_BUILD_NUMBER", $build_number, 'User')

cd $ci_upload_dir

# 上传之前需要清理cd-tool目录，否则会失败
Remove-Item -Force -Recurse b2blh*

# 执行上传命令
.\cd-tool-3.1.12.exe upload --build-path="$ci_upload_dir\output\build"
# 判断构建是否从研发平台发起
$build_from_cv = ($env:DRONE_BUILD_FROM_CV -ne $null)
if ($build_from_cv)
{
    # 研发平台发起的构建目前不需要其他操作
}
else
{
    # PACK网站发起的构建需要增加一步触发操作
    # .\cd-tool-3.0.1.exe release --trigger-user="sunyi@myhexin.com" --tester="fujie@myhexin.com" --is-dist-test="1" --dist-cluster="test" --deploy-units="quants-test-80-225"
}

cd $build_dir

#判断是否为feature分支，feature分支自动提交thsqstudio文件
if($Branch -match "feature-" -or $Branch -match "release-" -or $Branch -match "fix-")
{
	Write-Host "git Push"
	git push
}
#非feature分支，删除本地提交记录
else
{
	#清空最后一次提交本地提交，提交内容为自动升级版本文件提交记录
	Write-Host "git reset HEAD^"
	git reset HEAD^

	# 还原thsqstudio文件
	Write-Host "git checkout -- ./tools/package/make_update/thsqstudio"
	git checkout -- ./tools/package/make_update/thsqstudio
}	

