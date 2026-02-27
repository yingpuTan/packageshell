[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    [switch] $test_task,

    [Parameter(ParameterSetName = "Default")]
    [switch] $relase_task
)

# 1.修改资源配置
$replacements = @{
    "IDS_FRAMEWORK_SHOW_COMPANY" = "false"
    "IDS_FRAMEWORK_SHOW_SERVICE_PHONE"  = "false"
    "IDS_FRAMEWORK_MODIFY_PASSWORD2"  = "false"
    "IDS_FRAMEWORK_SHOW_YHWND"  = "false"
    "IDS_HIDE_FRAMEWORK_WINDOW"  = "true"
    "IDS_HIDE_QUICK_ORDER"  = "true"
    "IDS_SHOW_WECHAR_QRCODE"  = "false"
    "IDS_IS_AUTO_ADD_ACCOUNT"  = "true"
    "IDS_HOMEPAGE_HIDE_MONI_SEL"  = "true"
    "IDS_HOMEPAGE_HIDE_NEW_STOCK"  = "true"
    "IDS_FRAMEWORK_HIDE_HELP_DOC"  = "true"
    "IDS_FRAMEWORK_HIDE_DUE_TIME"  = "true"
    "IDS_FRAMEWORK_HIDE_WARNING"  = "true"
    "IDS_MULTIALGO_SHOW_ALGO"  = "false"
    "IDS_ALGO_SHOW_AI_ALGO"  = "false"
    "IDS_GRID_SHOW_AI_SECTION"  = "false"
    "IDS_ZNJY_DATALIST_SHOW_SYNC_PLATE"  = "false"
    "IDS_MULTI_COND_SHOW_TARGET"  = "false"
    "IDS_MONITOR_SHOW_PLATE"  = "false"
    "IDS_ZNJY_HIDE_10_OR_QUCIK" = "true"
    "IDS_ZNJY_JZB_VERSION" = "true"
    "IDS_ZNJY_JZB_TEST_VERSION" = "true"
    # 添加其他需要修改的键值...
}

if ($relase_task) {
    $replacements.Remove("IDS_ZNJY_JZB_TEST_VERSION") | Out-Null
}

# 指定.rc文件路径
[string]$root_dir = Get-Location        # 脚本工作目录
$rcFilePath = "$root_dir\src\app\dataframe\dataframe.rc"

# 检查文件是否存在
if (Test-Path $rcFilePath) 
{
    # 逐行读取并修改内容
    $modifiedLines = Get-Content -Path $rcFilePath | ForEach-Object {
        $line = $_
        #Write-Host "行:$line"
        $isModified = $false

        # 在 STRINGTABLE 块内处理配置项
        if ($line -match "^\s*STRINGTABLE") { $inStringTable = $true }
        if ($line -match "^\s*END") { $inStringTable = $false }

        if ($inStringTable) {
            foreach ($key in $replacements.Keys) {
                # 匹配资源ID（保留缩进格式）
                if ($line -match "^\s*$key\s+`"(.+?)`"") {
                    $newValue = $replacements[$key]
                    $line = $line -replace "`"(.+?)`"", "`"$newValue`""
                    $isModified = $true
                    Write-Host "modified: $key = '$newValue'"
                    break
                }
            }
        }
        $line
    }
    $modifiedLines | Set-Content -Path $rcFilePath
}

# 2.修改verify.cfg
$filePath = "$root_dir\build\qsclient\system\verify.cfg"

$newLines = @"
verify=HC
mark=asset
"@

# 检查文件是否存在
if (Test-Path $filePath) {
    # 确保文件以换行符结尾
    $content = Get-Content -Path $filePath -Raw
    # 追加新内容
    try
    {
        Add-Content  -Encoding oem -Path $filePath -Value $newLines
        Write-Host "add success: $filePath"
    }catch{
        Write-Error "Error: $($_.Exception.Message)"
        Write-Host "Error Msg: $($_.Exception)"
    }
}

# 3.修改brokercustom.lua
$ConfigPath = "$root_dir\build\LuaInterface\brokercustom.lua"
$configChanges = @{
    "g_custom_cfg.Account.showSimulateAccount" = "false"
    "g_custom_cfg.Account.btnDelCheckedAccount "= "false"
    "g_custom_cfg.Account.btnExportAccount" = "false"	
    "g_custom_cfg.Account.btnInportAccount" = "false"
    "g_custom_cfg.Account.btnAddCustomAccount" = "false"
    "g_custom_cfg.Account.addStockAccount" = "false"		
    "g_custom_cfg.Account.addFuturesAccount" = "false"
    "g_custom_cfg.Basket.brokerModel" = "true"
    # 添加更多需要修改的配置项...
}

if (Test-Path -Path $ConfigPath) 
{
    # 读取文件内容
    $content = Get-Content -Path $ConfigPath
    $count = $configChanges.count

    # 处理每行配置
    $modified = $false
    $newContent = $content | ForEach-Object {
        $line = $_
        $modifiedLine = $line

    if (-not [string]::IsNullOrWhiteSpace($line) -and 
            -not $line.Trim().StartsWith("#") -and 
            -not $line.Trim().StartsWith("//") -and 
            -not $line.Trim().StartsWith(";")) {
            
            # 尝试匹配各种格式的键值对
            if ($line -match '^\s*([^=]+?)\s*=\s*([^;]+?)\s*(;.*)?$' -or 
                $line -match '^\s*([^=]+?)\s*=\s*([^;]+?)\s*$') {
                
                $key = $matches[1].Trim()
                $originalValue = $matches[2].Trim()

                # 检查是否需要修改此配置项
                if ($configChanges.ContainsKey($key)) {
                    $newValue = $configChanges[$key]
                    $configChanges.Remove($key)

                    # 检查原始值是否包含分号
                    $hasSemicolon = $line.Contains(';')

                    # 构建新行（保留原始格式）
                    if ($hasSemicolon) {
                        # 保留原始分号位置
                        $modifiedLine = $line -replace "$originalValue(;)", "$newValue`$1"
                    } else {
                        # 没有分号的情况
                        $modifiedLine = $line -replace "=\s*\K$originalValue(?=\s*$)", $newValue

                        # 如果替换失败，尝试另一种方法
                        if ($modifiedLine -eq $line) {
                            $modifiedLine = $line -replace "$originalValue", $newValue
                        }
                    }

                    # 如果修改成功
                    if ($modifiedLine -ne $line) {
                        $modified = $true
                            Write-Host "Key: $key"
                            Write-Host "  Nor: '$line'"
                            Write-Host "  New: '$modifiedLine'"
                    }
                }
            }
        }
        $modifiedLine
    }

    # 写入修改后的内容（仅当有变更时）
    if ($modified) 
    {
        $newContent | Set-Content -Path $ConfigPath
        Write-Host "Update Scuuess: $ConfigPath"
    }
}

# 4.修改systemset.cfg 删除冷备服务器 不显示升级公告
$FilePath = "$root_dir\build\qsclient\system\systemset.cfg"
$MatchText = "DefaultServerList"
if (Test-Path -Path $FilePath) 
{
    # 读取文件内容并删除匹配行
    $content = Get-Content -Path $FilePath
    $newContent = $content | Where-Object { $_ -notmatch $MatchText }

    # 计算删除的行数
    $originalCount = $content.Count
    $newCount = $newContent.Count
    $deletedCount = $originalCount - $newCount

    if ($deletedCount -eq 0)
     {
        Write-Host "Not Found '$MatchText' Line"
    }
    $newContent | Set-Content -Path $FilePath
    Write-Host "Delete $deletedCount Line '$MatchText' Content"
}

$newLines = @"
UpgradeExplainShow=false
"@

if (Test-Path $filePath) 
{
    $content = Get-Content -Path $filePath -Raw
    try
    {
        Add-Content  -Encoding oem -Path $filePath -Value $newLines
        Write-Host "add success: $filePath"
    }catch{
        Write-Error "Error: $($_.Exception.Message)"
        Write-Host "Error Msg: $($_.Exception)"
    }
}

Write-Host "git add build\LuaInterface\brokercustom.lua"
git add 'build\LuaInterface\brokercustom.lua'

Write-Host "git add build\qsclient\system\verify.cfg"
git add 'build\qsclient\system\verify.cfg'

Write-Host "git add build\qsclient\system\systemset.cfg"
git add 'build\qsclient\system\systemset.cfg'

Write-Host "git commit -m chore 提交基准版配置文件"
git commit -m "chore 提交基准版配置文件 commit by : Package Server"
