################################################################################
#                                                                              #
#                               CI??????????????????                         #
#                                                                              #
################################################################################

# ???????????????????????
dir env:

# Visual Studio ?·Ú??VS2015:2015??15, VS2019:2019??19
$vs_version = $env:VS_VERSION

# ?§Ý?????????
if (($vs_version -eq "2015") -or ($vs_version -eq "15"))
{
    cd "D:\svn\B2B-Institution\client\itrader\client"
    "Use Visual Studio 2015"
}
else
{
    cd .\itrader\client
    "Use Visual Studio 2019"
}

# ???????????????
$branch_name = $env:CI_COMMIT_BRANCH

# ?§Ý?????????
git restore .                   # ?§Ù????????????????
git pull origin                 # ?§Ù???????????????
git checkout $branch_name
if (!$?)
{
    Write-Error "Can not checkout branch: $branch_name`nPlease check your CI options."
    return
}

# ????????????
git pull origin
if (!$?)
{
    Write-Error "Can not update branch: $branch_name`nPlease check your CI settings."
    return
}

$build_type = $env:BUILD_TYPE
$qs_name = $env:QS_NAME
$clean_up = $env:CLEAN_UP

if ($clean_up -eq "false")
{
    "Clean-Up will not be performed."
}
else
{
    "You Choose Clean Up."
    git clean -xfd
    if (!$?)
    {
        Write-Error "clean up command failed!"
        return
    }
}

# ????????§Õ???????????????????release??????????????
if ($build_type -eq $null)
{
    if ($branch_name.StartsWith("release-"))
    {
        "For release branch, BUILD_TYPE set to default: r"
        $build_type = "r"
    }
    else
    {
        "BUILD_TYPE set to default: t"
        $build_type = "t"
    }
}

# ??????
if ($build_type -eq "t")
{
    "Build Task Type: test"
    .\ci.ps1 -t -qs_name $qs_name
}
elseif ($build_type -eq "r")
{
    "Build Task Type: release"
    .\ci.ps1 -r -qs_name $qs_name
}
else
{
    "Invalid BUILD_TYPE: $build_type"
}

# ????????
cd "D:\git\B2B-Institution\client"

"The build task has been done."
"Build Number: CI_BUILD_NUMBER = " + $env:CI_BUILD_NUMBER
"Commit ID: CI_COMMIT_SHA = " + $env:CI_COMMIT_SHA

$content = (Get-Date -Format 'yyyy.MM.dd hh:mm:ss') + " " + "CI_BUILD_NUMBER=" + $env:CI_BUILD_NUMBER + " CI_COMMIT_SHA=" + $env:CI_COMMIT_SHA + " GRONE_TRIGGER_USER_NAME=" + $env:GRONE_TRIGGER_USER_NAME
Out-File -Encoding oem -FilePath "ci.log" -InputObject $content -Append
