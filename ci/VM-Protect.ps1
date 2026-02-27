################################################################################
#                                                                              #
#                                      VMP加壳                                 #
#                                                                              #
################################################################################

[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    [string] $DestinationFolder,                            # 存放加壳后文件的目录
    [string] $sourceFolder                                  # 源文件目录
)

# 需加壳的文件列表
$fileList = "qstudio", "mfcweb"

# VMP目录
$rootDir = [string](Get-Location)
$vmpDir = $rootDir + "\tools\package\VMProtect"
$destDir = $rootDir + "\$DestinationFolder"
$fileDir = Join-Path -Path $rootDir -ChildPath $sourceFolder

cd $vmpDir
foreach($file in $fileList)
{
    $filePath = Join-Path -Path $fileDir -ChildPath "$($file).exe"
    if (Test-Path -Path $filePath -PathType Leaf) {
        Write-Host "$file 存在于未签名文件中，即将进行加壳" -ForegroundColor Green
        copy $filePath "$vmpDir\Projects\"
        .\VMProtect_Con.exe "Projects\$file.exe.vmp"
        mv "$vmpDir\Projects\$file.vmp.exe" "$destDir\$file.exe" -Force
        Remove-Item "$vmpDir\Projects\$file.exe"
    } else {
        Write-Host "$file 不存在于未签名文件中，跳过加壳" -ForegroundColor Green
    }
}

cd $rootDir
