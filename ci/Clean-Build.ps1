################################################################################
##
## Clean-Build
## 
## 清理build目录
##
################################################################################

[CmdletBinding()]
param(
	[Parameter(ParameterSetName = "Default")]
    [string] $PlateForm                         # 编译平台
)


$items="build\bin\quote",
"build\$PlateForm",
"build\exception",
"build\log",
"build\qsclient\BasketFiles",
"build\qsclient\users",
"build\market.db",
"build\sector.db",
"build\*.pdb",
"build\Resources\debug.log",
"build\component\strategy\remote"

# 整理需要签名的文件
$dll_unsigned_folder = "dll_unsigned\$PlateForm"
if((Test-Path $dll_unsigned_folder)){
    Remove-Item -Recurse -Force $dll_unsigned_folder | Out-Null
}
mkdir $dll_unsigned_folder

# if($PlateForm -eq "win32")
# {
# 	copy "build\x86\Release\*.dll" $dll_unsigned_folder
# 	Remove-Item -Recurse -Force "build\x86\Release" | Out-Null
# }

copy "build\$PlateForm\Release\*.dll" $dll_unsigned_folder
copy "build\$PlateForm\Release\*.exe" $dll_unsigned_folder
copy "build\$PlateForm\Release_QStudio\qstudio.exe" $dll_unsigned_folder
copy "build\bugreport.exe" $dll_unsigned_folder

foreach($item in $items){
    if((Test-Path $item)){
        Remove-Item -Recurse -Force $item | Out-Null
    }
}

# 还原build文件夹，恢复文件
git restore build
