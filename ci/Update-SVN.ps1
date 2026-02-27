################################################################################
##
## Update-SVN
## 
## 从指定仓库更新代码
##
################################################################################
[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    [string] $WorkDir,
    
    [Parameter(ParameterSetName = "Default")]
    [string] $UserName = "read",
    
    [Parameter(ParameterSetName = "Default")]
    [string] $Password = "read"
)
process
{
    svn update $WorkDir --username $UserName --password $Password
}
