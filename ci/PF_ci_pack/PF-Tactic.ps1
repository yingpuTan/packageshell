################################################################################
#                                                                              #
#                                   打包策略脚本                               #
#                                                                              #
################################################################################
[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    [string] $ClientPath,                        # 客户端client路径
    
    [Parameter(ParameterSetName = "Default")]
    [string] $TestSource                        # 测试来源
)

$cur_shell_path = Get-Location

# 进入client目录
cd $ClientPath

# 打包策略
if($TestSource -eq "Server")
{
    # 服务器测试时 打包策略如下

    # 策略打包代码目录
    $tactic_dir = "..\web\tactics"

    # 券商定制时需要打包的策略ID。【最后一个结尾不要加逗号】
    $tactic_ids = @(
        "38971ef6-2145-7a0c-7ca5-d9fb7296c315"  #账户管理
    )

    # 策略ID的命令行格式
    $tactic_id_list = ""
    foreach ($id in $tactic_ids)
    {
        $tactic_id_list += "$id,"
    }

    cd $tactic_dir
    if ($tactic_id_list -eq "")
    {
        # 如果未指定需要打包的ID，则全量打包
        node tactic build -u
    }
    else
    {
        # 如果制定了需要打包的ID，则将策略直接打包到客户端策略目录
        $tactic_output_dir = "$ClientPath\build\component\strategy\local"
        if (!(Test-Path $tactic_output_dir))
        {
            mkdir $tactic_output_dir -Force
        }
        # -u代表不要压缩。-p指定需要打包的策略ID列表，用逗号分隔。-d代表输出路径
        node tactic build -u -p $tactic_id_list -d $tactic_output_dir
    }
}
else
{
    # 本地测试时 打包策略如下
    # web策略目录
    $tactic_dir = "..\web\tactics\public"

    # 需要打包的策略
    $tactic_ids = @(
        "38971ef6-2145-7a0c-7ca5-d9fb7296c315:账户管理"
    )

    # 策略目标路径
    $tactic_output_dir = "$ClientPath\build\component\strategy\local"

    # 拷贝策略到目标路径
    foreach ($tactic in $tactic_ids)
    {
        $id = $tactic.split(":")[0]
        $name = $tactic.split(":")[-1]
        $tar_path = "$tactic_output_dir\$id"
        mkdir $tar_path -Force
        copy -Recurse "$tactic_dir\$name\page\*" $tar_path -Force
    }
}

# 返回目录
cd $cur_shell_path
