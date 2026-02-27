################################################################################
##
## Invoke-Member
## 
## From Windows Powershell Cookbook
## by Lee Holmes
##
################################################################################

<#
.SYNOPSIS

提供访问成员和属性的简单方法

.EXAMPLE

PS > "Hello", "World" | .\Invoke-Member Length
5
5

#>

[CmdletBinding(DefaultParameterSetName = "Member")]
param(
    [Parameter(ParameterSetName = "Method")]
    [Alias("M", "Me")]
    [switch] $Method,

    [Parameter(ParameterSetName = "Method", Position = 0)]
    [Parameter(ParameterSetName = "Member", Position = 0)]
    [string] $Member,

    [Parameter(
        ParameterSetName = "Method", Position = 1,
        Mandatory = $false, ValueFromRemainingArguments = $true
    )]
    [object[]] $ArgumentList = @(),

    [Parameter(ValueFromPipeline = $true)]
    $InputObject
)

process
{
    if($psCmdlet.ParameterSetName -eq "Method")
    {
        $InputObject.$Member.Invoke(@($ArgumentList))
    }
    else
    {
        $InputObject.$Member
    }
}