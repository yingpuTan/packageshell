################################################################################
##
## Handle-TestSuite
## 
## 处理自动测试需要的文件
##
################################################################################

[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    [string] $TargetFolder,                     # 目标文件夹

    [Parameter(ParameterSetName = "Default")]
    [string] $ClientVersion,                    # 客户端发布版本

    [Parameter(ParameterSetName = "Default")]
    [string] $Revision                          # 客户端小版本号
)

# 返回简单的随机字符串
function Get-RandomString
{
    Param(
        [int] $Length
    )
    [char[]]$letters = 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z',
               'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z',
               '0', '1', '2', '3', '4', '5', '6', '7', '8', '9'
    return -join ($letters | Get-Random -Count $Length)
}

# 目标压缩文件
$targetFile = "$TargetFolder\test_suite_$ClientVersion.$Revision.7z"
# 密码
$password = "thsqstudio"
Write-Host "Test Suite Password: $password"
$content = "Build Version: $ClientVersion.$Revision, Password: $password"
Out-File -Encoding oem -FilePath "D:\git\B2B-Institution\password.log" -InputObject $content -Append

# 压缩需要的文件
$zip="C:\Program Files\7-Zip\7z.exe"
&$zip a -mmt $targetFile "-p$password" -mhe=on ".\build\LuaInterface\test\"
&$zip a -mmt $targetFile "-p$password" -mhe=on ".\src\third_party\测试集\"
&$zip a -mmt $targetFile "-p$password" -mhe=on ".\src\third_party\testcase\"
