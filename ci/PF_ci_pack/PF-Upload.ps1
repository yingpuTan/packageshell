################################################################################
#                                                                              #
#                             自动性能测试--上传测试结果                        #
#                                                                              #
################################################################################
[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    [string] $SourceFilePath,                    # 测试结果文件路径

    [Parameter(ParameterSetName = "Default")]
    [string] $LogFileName,                       # 测试全过程日志记录文件
    
    [Parameter(ParameterSetName = "Default")]
    [string] $FullVersion,                       # 版本编号

    [Parameter(ParameterSetName = "Default")]
    [string] $TestSource,                        # 测试来源

    [Parameter(ParameterSetName = "Default")]
    [string] $fileTime                          # 开始时间
)

$cur_shell_path = Get-Location   

$zipfoald = $FullVersion + "_PFresult_"  + $fileTime
if($TestSource -eq "Local")
{
    "Local Test no need to upload server ..."
    Write-Host "Local Test no need to upload server ..."
    [string]$curtime = Get-Date
    $loginfo = $curtime + " Local Test no need to upload server ..."
    Out-File -Encoding oem -FilePath $LogFileName -InputObject $loginfo -Append

    cd $SourceFilePath
    cd ..\..\
    $cur_path = Get-Location
    cp -Recurse "$SourceFilePath\$zipfoald.zip" $cur_path   #将结果备份至与 client 同级目录

    [string]$curtime = Get-Date
    $loginfo = $curtime + "临时备份目录：" + $cur_path
    Out-File -Encoding oem -FilePath $LogFileName -InputObject $loginfo -Append

    Remove-Item "$SourceFilePath\$zipfoald.zip" -Force

    cd $cur_shell_path
    return
}

# 服务器上传工具固定目录
$ci_upload_dir = "D:\upload\cd-tool\"

# CI上传
Remove-Item -Recurse "$ci_upload_dir\output\build\*"

# 创建用于存放上传文件的目录
$tarfoldername = "$ci_upload_dir\output\build\pack_$zipfoald"
$tarfoldername = $tarfoldername + "_" + "thsqstudio"

mkdir $tarfoldername
cp -Recurse "$SourceFilePath\$zipfoald.zip" $tarfoldername

[string]$curtime = Get-Date
$loginfo = $curtime + "临时备份目录：" + $tarfoldername
Out-File -Encoding oem -FilePath $LogFileName -InputObject $loginfo -Append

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
    #.\cd-tool-3.0.1.exe release --trigger-user="sunyi@myhexin.com" --tester="fujie@myhexin.com" --is-dist-test="1" --dist-cluster="test" --deploy-units="quants-test-80-225"
}

# 返回源路径
cd $cur_shell_path
