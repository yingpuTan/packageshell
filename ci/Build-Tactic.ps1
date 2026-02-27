$build_dir = Get-Location

# 策略打包代码目录
$tactic_dir = "..\web\tactics"

# 策略打包输出目录
$tactic_output_dir = "$tactic_dir\tactics"

# 券商定制时需要打包的策略ID。【最后一个结尾不要加逗号】
$tactic_ids = @(
)

# 策略ID的命令行格式
$tactic_id_list = ""
foreach ($id in $tactic_ids)
{
    $tactic_id_list += "$id,"
}

cd $tactic_dir

npm install

if ($tactic_id_list -eq "")
{
    # 如果未指定需要打包的ID，则全量打包
    node tactic build -u

}
else
{
    # 如果制定了需要打包的ID，则将策略直接打包到客户端策略目录
    $tactic_output_dir = "$build_dir\build\component\strategy\local"
    if (!(Test-Path $tactic_output_dir))
    {
        mkdir $tactic_output_dir
    }
    # -u代表不要压缩。-p指定需要打包的策略ID列表，用逗号分隔。-d代表输出路径
    node tactic build -u -p $tactic_id_list -d $tactic_output_dir
}

# 返回目录
cd $build_dir

copy -Recurse "$tactic_output_dir\" ".\tactics"
