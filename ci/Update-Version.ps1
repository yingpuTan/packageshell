################################################################################
##
## Update-Version
## 
## 修改资源文件版本信息
##
################################################################################
[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    [string] $ClientVersion,                    # 客户端发布版本

    [Parameter(ParameterSetName = "Default")]
    [string] $Revision                          # 构建版本
)

Write-Host "Update rc source ClientVersion:$ClientVersion  Revision:$Revision"
$file_version = "$ClientVersion.$Revision"                      # 文件版本
$product_version = "$ClientVersion.$Revision"                   # 产品版本
$copyright = "Copyright (C) " + (Get-Date -Format 'yyyy')       # 版权信息
Write-Host "copyright:$copyright"


$file_date = Get-Date -Format 'yyyy-MM-dd hh:mm:ss'             # 文件日期
Write-Host "file_date:$file_date"

$file_version_comma = $file_version -replace '\.',','           # 文件版本，逗号分隔
$product_version_comma = $product_version -replace '\.',','     # 产品版本，逗号分隔

# 项目资源文件文件所在的文件夹
$traversal_paths = 'src'
foreach ($path in $traversal_paths)
{
    $rc_files = Get-ChildItem -Path $path -Include *.rc -Recurse
    foreach ($rc_file in $rc_files)
    {
        Write-Host "modify rc_file:$rc_file"
        $file_content = Get-Content $rc_file
        $file_content = $file_content -creplace '^([\s]*FILEVERSION)[\s]*([\s\S]+)$', ('$1 ' + $file_version_comma)
        $file_content = $file_content -creplace '^([\s]*PRODUCTVERSION)[\s]*([\s\S]+)$', ('$1 ' + $product_version_comma)
        
        $file_content = $file_content -creplace '^([\s]*VALUE[\s]*"FileVersion",)[\s]*([\s\S]+)$', ('$1 ' + "`"$file_version`"")
        $file_content = $file_content -creplace '^([\s]*VALUE[\s]*"LegalCopyright",)[\s]*([\s\S]+)$', ('$1 ' + "`"$copyright`"")
        $file_content = $file_content -creplace '^([\s]*VALUE[\s]*"ProductVersion",)[\s]*([\s\S]+)$', ('$1 ' + "`"$product_version`"")
        $file_content = $file_content -creplace '^([\s]*VALUE[\s]*"FileDate",)[\s]*([\s\S]+)$', ('$1 ' + "`"$file_date`"")

        Set-Content -Path $rc_file -Value $file_content -Encoding Oem
    }
}