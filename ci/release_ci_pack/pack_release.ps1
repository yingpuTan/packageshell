################################################################################
#                                                                              #
#                                   CI平台自动化打包发布                         #
#                             脚本更新日期：2025-10-09 10：00                    #
#                                     更新开发者： 吕金                          #
#                                                                              #
################################################################################

function Safe-DeleteFileOrFolder {
    param (
        [Parameter(Mandatory=$true)]
        [string]$Path,                # 要删除的文件/目录路径
        
        [int]$RetryCount = 3,         # 自动重试次数（默认3次）
        
        [switch]$ForceCleanup         # 是否强制清理所有占用进程和权限
    )

    begin {
        Write-Host "attempt to delete: $Path" -ForegroundColor Yellow
    }

    process {
        for ($i = 1; $i -le $RetryCount; $i++) {
            try {
                # 尝试直接删除
                Remove-Item -Path $Path -Recurse -Force
                Write-Host "delete successful！" -ForegroundColor Green
                return $true
            } catch {
                $errorMessage = $_.Exception.Message
                Write-Warning "Delete Error!: $errorMessage"
                
                if ($_.FullyQualifiedErrorId -match "UnauthorizedAccess") {
                    Write-Warning "Unauthorized！attempt to get authorization..."
                    # 获取文件/目录的所有权
                    takeown /f "$Path" /r /d y | Out-Null
                    # 赋予当前用户完全控制权限
                    icacls "$Path" /grant administrators:F /t | Out-Null
                } elseif ($_.CategoryInfo.Reason -eq "ContainerBeingUsed") {
                    Write-Warning "file is occupied！attempt to kill proccess..."
                    
                    # 查找占用进程
                    $blockingProcesses = Get-Process | Where-Object { 
                        $_.Modules.FileName -eq $Path -or 
                        $_.MainWindowTitle -like "*$Path*" 
                    }
                    
                    foreach ($proc in $blockingProcesses) {
                        Write-Host "kill proccess：PID $($proc.Id) - name $($proc.ProcessName)" -ForegroundColor Magenta
                        Stop-Process -Id $proc.Id -Force -ErrorAction SilentlyContinue
                    }
                }
                
                # 清除只读属性（防万一）
                Clear-ReadOnlyAttribute -Path $Path
                
                # 最后一次尝试前等待2秒
                if ($i -lt $RetryCount) {
                    Start-Sleep -Seconds 2
                }
            }
        }
    }

    end {
        # 如果最终失败
        if (-not (Test-Path $Path)) {
            Write-Host "delete successful！" -ForegroundColor Green
            return $true
        } else {
            Write-Error "delete error：$Path"
            return $false
        }
    }
}

# 辅助函数：清除只读属性
function Clear-ReadOnlyAttribute {
    param ([string]$Path)
    Get-ChildItem -Path $Path -Recurse -Force | ForEach-Object {
        if ($_.Attributes -band [System.IO.FileAttributes]::ReadOnly) {
            $_.IsReadOnly = $false
        }
    }
}

# 新增：清理函数
function Cleanup-TemporaryFiles {
    param (
        [string]$WorkDir,
        [string[]]$FilesToClean
    )
    
    Write-Host "开始清理临时文件和文件夹..." -ForegroundColor Yellow
    
    foreach ($item in $FilesToClean) {
        $fullPath = Join-Path $WorkDir $item
        Write-Host "清理目录：$fullpath"
        if (Test-Path $fullPath) {
            Write-Host "清理: $fullPath" -ForegroundColor Yellow
            Safe-DeleteFileOrFolder -Path $fullPath -RetryCount 2
        }
    }
    
    Write-Host "清理完成！" -ForegroundColor Green
}

# 新增：错误处理函数
function Handle-Error {
    param (
        [string]$WorkDir,
        [string]$ErrorMessage
    )
    
    Write-Error "脚本执行出错: $ErrorMessage"
    Write-Host "执行错误清理..." -ForegroundColor Red
    
    # 定义需要清理的文件和文件夹列表
    $tempItems = @(
        "release_pack_name.txt",
        "b2blh-client-package",
        "*.tgz",
        "*.tar",
        "release_pack",
        "release_autoupdate",
        $release_version
    )
    
    Cleanup-TemporaryFiles -WorkDir $WorkDir -FilesToClean $tempItems
    
    # 退出脚本并返回错误代码
    exit 1
}

# 为目录设置权限
function Set-DirPermissions {
    param (
        [string]$Path
    )
    
    if (-not (Test-Path $Path)) {
        Write-Warning "路径不存在: $Path"
        return $false
    }
    
    try {
        Write-Host "设置目录权限: $Path" -ForegroundColor Yellow
        
        # 获取所有权
        & takeown /f "$Path" /r /d y 2>$null
        
        # 授予完全控制权限
        & icacls "$Path" /grant:r "$env:USERNAME:F" /T /C 2>$null
        
        Write-Host "目录权限设置完成" -ForegroundColor Green
        return $true
        
    } catch {
        Write-Error "设置目录权限失败: $($_.Exception.Message)"
        return $false
    }
}

# 设置错误处理
trap {
    Handle-Error -WorkDir $work_dir -ErrorMessage $_.Exception.Message
}

Write-Host "last update: 2025-09-30, maintianer: lvjin" -ForegroundColor Green

# 工作区目录
$work_dir = "E:/znjy_client_pack/"
# $work_dir = "D:/autoSignTest/test/"
# 持久化目录
$storage_dir = $work_dir + "storage/"
if (-NOT (Test-Path -Path $storage_dir -PathType Container)) {
    Write-Host "storage dir is not existed，creating now" -ForegroundColor Yellow
    New-Item -Path $storage_dir -ItemType Directory | Out-Null
    Write-Host "storage dir create successful" -ForegroundColor Green
}

# 输出全部环境变量，方便调试
dir env:

$zip="C:\Program Files\7-Zip\7z.exe"

try {
    ####################################################
    # 第一步下载打包文件路径（内含release包url必要名称）
    ####################################################
    Write-Host "begin downloading" -ForegroundColor Green

    $download_url = "http://repositories-publish.myhexin.com:8082/repository/packagetrans/znjy/pack/release_pack_name.txt"
    $download_file_name = "release_pack_name.txt"
    ./curl.exe $download_url -o $download_file_name

    # 读取名称
    $file_content = Get-Content $download_file_name
    Write-Host "origin file name：" + $file_content -ForegroundColor Green

    # 计算release版本及文件路径
    $release_infos = $file_content.split("+") # 8.15.3.7353+20221123131248.sunyi.6e0651d1.7353.dev-sunyi-1115
    $global:release_version = $release_infos[0] # 8.15.3.7353
    $release_path = $work_dir + $release_version

    # 上次下载的release包的持久化信息
    $download_storage_file_name_path = Join-Path -Path $storage_dir -ChildPath $download_file_name

    # release包是否更新的标志位
    $has_new_release_pack = $true
    $force_download_release_pack = $env:FORCE_DOWNLOAD

    if (Test-Path -Path $download_storage_file_name_path -PathType Leaf) {
        $last_file_content = Get-Content $download_storage_file_name_path
        Write-Host "get last download release version：" + $last_file_content

        if (($file_content -eq $last_file_content) -and (Test-Path -Path $release_path -PathType Container)) {
            Write-Host "release latest pack version is equal to local，and unzip dir is existed，skip to download"
            $has_new_release_pack = $false
        } else {
            Write-Host "release latest pack version is not equal to local，will to download"
        }
    } else {
        Write-Host "cannot find local release pack info，need to download" -ForegroundColor Yellow
    }

    ###################################################
    # 第二步下载Release包
    ##################################################
    # 拼接下载包url
    $repo_namespace = "b2blh-client-package"#$env:DRONE_REPO_NAMESPACE
    $release_name = $file_content + ".tgz"
    #        http://repositories-publish.myhexin.com:8087/repository/snapshot/b2blh-client-package/-/b2blh-client-package-8.18.0.7097+20221109181447.nieshaofei.9a65701e.7097.release-20221108164258.tgz
    $download_pack_url = "http://repositories-publish.myhexin.com:8082/repository/snapshot/" + $repo_namespace + '/-/' + $repo_namespace + "-" + $release_name

    if ($has_new_release_pack -or $force_download_release_pack -eq 'true') {
        Write-Host "release download url： $download_pack_url" -ForegroundColor Green
        ./curl.exe $download_pack_url -o $release_name
        Write-Host "download finished" -ForegroundColor Green

        # 解压release包
        Write-Host "begin to unzip： $release_name" -ForegroundColor Green
        &$zip x $release_name
        $release_name_tmp = $file_content + ".tar"
        &$zip x $release_name_tmp
        Write-Host "unzip successful" -ForegroundColor Green

        if(Test-Path $release_path)
        {
            # Credential.dll可能存在占用导致删除失败
            cd $release_path
            $release_pack_file = Get-ChildItem | Where-Object { $_.name.StartsWith("pack_") }
            $release_pack_path = Join-Path $release_path $release_pack_file
            $filePath = Join-Path $release_pack_path "tools\ci\Credential.dll"
            cd ..
            Safe-DeleteFileOrFolder -Path $filePath

            
            Remove-Item -Recurse -Force $release_path -Confirm:$false
        }
        mv $repo_namespace $release_path
        Write-Host "release_path: $release_path" -ForegroundColor Green
        Set-DirPermissions -Path $release_path

        cd $release_path

        $release_pack_file = Get-ChildItem | Where-Object { $_.name.StartsWith("pack_") }
        Write-Host "Path:$release_pack_file" -ForegroundColor Green

        cd $release_pack_file

        &$zip x "release_pack.tar"
    } else {
        Write-Host "download is skipped" -ForegroundColor Green

        Write-Host "release_path: $release_path" -ForegroundColor Green
        cd $release_path
        $release_pack_file = Get-ChildItem | Where-Object { $_.name.StartsWith("pack_") }
        Write-Host "Path:$release_pack_file" -ForegroundColor Green
        cd $release_pack_file
    }

    # 覆盖本地持久化存储的release包版本信息
    $source_download_file_name_path = Join-Path $work_dir $download_file_name
    Move-Item -Path $source_download_file_name_path -Destination $download_storage_file_name_path -Force

    ###################################################
    # 第三步签名Release包
    ###################################################
    Write-Host "start sign" -ForegroundColor Green
    ./package.ps1

    # 判断当前包是原来的普通包，还是win32包还是win64包
    $path = Get-Location
    $relativeDir32 = "client_signed\Win32"
    $relativeDir64 = "client_signed\x64"
    $absoluteDir32 = Join-Path $path $relativeDir32
    $absoluteDir64 = Join-Path $path $relativeDir64
    $b32 = Test-Path $absoluteDir32;
    $b64 = Test-Path $absoluteDir64
    $bOld = !$32 -and !$b64

    Write-Host "client_type old:$bOld, b32:$b32, b64:$b64" -ForegroundColor Green

    ###################################################
    # 第四步制作Release压缩包
    ###################################################
    Write-Host "开始制作CDN压缩包" -ForegroundColor Green
    $str_pack_file = [string]$release_pack_file
    $tmp = $str_pack_file.split("_") #pack_8.18.0.7353_release_ci_test
    $client_version = $tmp[1] #8.18.0.7353

    # release_pack 用户打包目录
    if(Test-Path release_pack)
    {
        Remove-Item -Recurse -Force release_pack -Confirm:$false
    }
    mkdir release_pack

    ###################################################
    # 4.1 用于存放Pack、Pack64、AutoUpdate.exe、version.cfg 打包成以版本号命名的tar压缩包例如 8.40.3.16094.tar
    ###################################################
    $pack_AutoUpdate = $env:PACK_AUTOUPDATE_EXE
    if ($pack_AutoUpdate -eq "true")
    {
        if(Test-Path release_autoupdate)
        {
            Remove-Item -Recurse -Force release_autoupdate -Confirm:$false
        }
        mkdir release_autoupdate
    }

    if ($bOld)
    {
        mv "client_unsigned\pack" "release_pack"
        mv "client_unsigned\version.cfg" "release_pack"
        mv "client_signed\AutoUpdate.exe" "release_pack"
    }

    if ($b32)
    {
        mv "client_unsigned\Win32\pack" "release_pack"
        mv "client_unsigned\Win32\version.cfg" "release_pack"
        mv "client_signed\Win32\AutoUpdate.exe" "release_pack"
    }

    if ($b64)
    {
        mv "client_unsigned\x64\pack64" "release_pack"
        if (!$b32)
        {
            mv "client_unsigned\x64\version.cfg" "release_pack"	
            mv "client_signed\x64\AutoUpdate.exe" "release_pack"
        }
    }

    if ($pack_AutoUpdate -eq "true")
    {
        cp "release_pack\version.cfg" "release_autoupdate"	
        cp "release_pack\AutoUpdate.exe" "release_autoupdate"
    }

    $update_version_name = $client_version + ".tar"
    cd release_pack
    &$zip a -r $update_version_name "."
    Get-ChildItem -Recurse | Where-Object { $_.Name -ne $update_version_name } | Remove-Item -Recurse -Force -Confirm:$false

    ###################################################
    # 4.2 将压缩包和安装包放到release_pack包中
    ###################################################
    cd ..
    if ($bOld)
    {
        $client_7z_name = "qstudio_" + $client_version + ".7z" #qstudio_8.18.0.7353.7z
        $client_7z_path =  "client_unsigned\" + $client_7z_name
        mv $client_7z_path "release_pack"
        
        $install_name = "THS_Qstudio_Setup_v" + $client_version + ".exe"
        Write-Host "installname: $install_name" -ForegroundColor Green
        
        $install_name_path =  "client_signed\" + $install_name
        mv $install_name_path "release_pack"
    }

    if ($b32)
    {
        $client_7z_name = "qstudio_" + $client_version + ".Win32.7z" #qstudio_8.18.0.7353.7z
        $client_7z_path =  "client_unsigned\Win32\" + $client_7z_name
        mv $client_7z_path "release_pack"
        
        $install_name = "THS_Qstudio_Setup_v" + $client_version + ".Win32.exe"
        Write-Host "installname: $install_name" -ForegroundColor Green
        
        $install_name_path =  "client_signed\Win32\" + $install_name
        mv $install_name_path "release_pack"
    }

    if ($b64)
    {
        $client_7z_name = "qstudio_" + $client_version + ".x64.7z" #qstudio_8.18.0.7353.7z
        $client_7z_path =  "client_unsigned\x64\" + $client_7z_name
        mv $client_7z_path "release_pack"
        
        $install_name = "THS_Qstudio_Setup_v" + $client_version + ".x64.exe"
        Write-Host "installname: $install_name" -ForegroundColor Green
        
        $install_name_path =  "client_signed\x64\" + $install_name
        mv $install_name_path "release_pack"
    }

    ###################################################
    # 4.3 将版本号.tar 、压缩包.7z  、安装包
    ###################################################
    $pack_AutoUpdate = $env:PACK_AUTOUPDATE_EXE
    Write-Host "make up AutoUpdate: $pack_AutoUpdate" -ForegroundColor Green

    if ($pack_AutoUpdate -eq "true")
    {
        cd release_autoupdate
        "make up AutoUpdate.tar"
        $autoupdate_packname = "AutoUpdate.tar"
        &$zip a $autoupdate_packname "AutoUpdate.exe" "version.cfg"
        mv $autoupdate_packname ../release_pack
        cd ..
    }

    cd release_pack
    "make up release.tar"
    &$zip a "release.tar" "."
    Get-ChildItem -Recurse | Where-Object { $_.Name -ne "release.tar" } | Remove-Item -Recurse -Force -Confirm:$false

    if(Test-Path release)
    {
        Remove-Item -Recurse -Force release -Confirm:$false
    }
    mkdir release
    mv "release.tar" release
    cp ../../../install_product.sh release

    # 第五步上传Release包
    $cur_path = Get-Location
    $tool_upload_url = "http://repositories-publish.myhexin.com:8082/service/rest/v1"
    $tool_upload_url_version = "http://cloud.myhexin.com/mdev/api/v1/bv"
    ./../../../cd-tool-3.1.12.exe upload --build-path="$cur_path\release" --repository-url=$tool_upload_url --report-version-url=$tool_upload_url_version

    Write-Host "脚本执行成功！" -ForegroundColor Green

}
finally {
    # 无论成功还是失败，都执行清理操作
    Write-Host "执行清理操作..." -ForegroundColor Yellow
    
    # 切换回工作目录
    cd $work_dir

    # 定义需要清理的临时文件列表（用于最后的清理）
    $tempFilesToClean = @(
        "release_pack_name.txt",
        "b2blh-client-package",
        "*.tgz",
        "*.tar",
        "release_pack",
        "release_autoupdate",
        $release_version
    )
    
    # 清理临时文件
    Cleanup-TemporaryFiles -WorkDir $work_dir -FilesToClean $tempFilesToClean
    
    Write-Host "清理完成！" -ForegroundColor Green
    exit 0
}