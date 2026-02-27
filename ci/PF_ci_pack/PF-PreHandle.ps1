################################################################################
#                                                                              #
#        启动测试前的预处理（压缩皮肤，设置不升级，设置默认225服务器）          #
#                                                                              #
################################################################################
[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    [string] $ClientPath                        # 客户端client路径
)

$cur_shell_path = Get-Location        

# 压缩皮肤
cd $ClientPath\build\skin
.\make_skin.bat | Out-Null

# 设置机构角色
$update_info = "saved_role=83_6"
$remind_waste = "setting_config_remind_WasteOrder=0"
$remind_account = "setting_config_remind_Reconnect=0"
$remind_entrust = "setting_config_remind_EntrustReturn=0"
$update_path="$ClientPath\build\qsclient\users\user.cfg"
Out-File -Encoding oem -FilePath $update_path -InputObject $update_info -Append
Out-File -Encoding oem -FilePath $update_path -InputObject $remind_waste -Append
Out-File -Encoding oem -FilePath $update_path -InputObject $remind_account -Append
Out-File -Encoding oem -FilePath $update_path -InputObject $remind_entrust -Append

# 设置不升级
$update_info = "IsUpdate=false"
$update_path="$ClientPath\build\qsclient\system\systemset.cfg"
Out-File -Encoding oem -FilePath $update_path -InputObject $update_info -Append

# 删除服务器缓存
$common_path="$ClientPath\build\qsclient\users\commu.cfg"
if(Test-Path -Path common_path)
{
    Remove-Item $common_path -Force
}

# 设置默认225服务器
$update_info = "defaultcommu={`"225`":{`"filter`":`"h`",`"srvAddr`":`"172.19.80.225:9999`",`"srvPos`":6}}"
$update_path="$ClientPath\build\qsclient\system\znjyuser.cfg"
$content = Get-content $update_path
Clear-content $update_path
foreach($line in $content)
{
    $result = $line -match "defaultcommu"
    if($result)
    {
        $perline = $line.Replace($line, $update_info)
        Add-content $update_path -Value $perline
    }
    else
    {
        Add-content $update_path -Value $line
    }
}

cd $cur_shell_path