################################################################################
#                                                                              #
#                             客户端自动化动化签名脚本                           #
#                                                                              #
################################################################################

[CmdletBinding()]
param(
    [Parameter(ParameterSetName = "Default")]
    [string] $MailSubject,                          # 签名邮件主题

    [Parameter(ParameterSetName = "Default")]
    [string] $AttachmentFolder,                     # 签名邮件附件存放目录
    
    [Parameter(ParameterSetName = "Default")]
    [string] $DestinationFolder,                     # 回复邮件附件保存目录

    [Parameter(ParameterSetName = "Default")]
    [string] $ReTry                                  # 签名重试标志
)

$rootDir = [string](Get-Location)

# 参数合法性判断
if(($AttachmentFolder.Length -eq 0) -or ($DestinationFolder.Length -eq 0))
{
    Write-Host "The params is not invalid"
    return
}

# 发送签名邮件
function SendSignMail
{
    Param(
        [System.Management.Automation.PSCredential] $credential,
        [string] $unique_tag
    )
    
    # 只有dll和exe文件可以发送
    $attachments = Get-ChildItem -Path "$AttachmentFolder\*" -Include *.exe,*.dll
    if($attachments -eq $null)
    {
        Write-Host "Specify directory $attachmentFolder has no invalid file to sign"
        return $false
    }
    
    $from = $credential.UserName + "@myhexin.com"                               # 发件人
    $to = "verisign@myhexin.com"                                                # 收件人
    $subject = "$MailSubject-$unique_tag"                                       # 主题

    $CurrentUser = (Get-WmiObject -Class Win32_UserAccount | Where-Object {$_.Name -eq $env:username}).FullName
    $body = "【用户名】$CurrentUser`n【计算机】$env:computername`n【内  容】这是一封签名邮件"  # 邮件内容
    
    cd $attachmentFolder
    Send-MailMessage -From $from -To $to -Subject $subject -Body $body -Credential $credential -SmtpServer "mail.myhexin.com" -Attachments $attachments -Encoding ([System.Text.Encoding]::UTF8) -UseSsl
    $result = $?
    
	cd $rootDir

    if($result)
    {
        Write-Host "have sended mail: $subject" -ForegroundColor Green
    }

    return $result
}

# 连接邮件服务器
function ConnectMailServer()
{
    Param(
        [System.Management.Automation.PSCredential] $credential
    )

    # 处理用户名和密码
    $username = $credential.UserName
    $unmanaged = [System.Runtime.InteropServices.Marshal]::SecureStringToGlobalAllocUnicode($credential.Password)
    $password = [System.Runtime.InteropServices.Marshal]::PtrToStringUni($unmanaged)
    [System.Runtime.InteropServices.Marshal]::ZeroFreeGlobalAllocUnicode($unmanaged)
    Write-Host "connect mail server..."
    
    $pop3Client = New-Object OpenPop.Pop3.Pop3Client
    # 启用SSL连接，使用995端口
    $pop3Client.connect("mail.myhexin.com", 995, $true)
    if (!$pop3Client.connected)
    {
        throw "connect mail server error"
    }

    Write-Host "connect success"

    $pop3Client.authenticate($username, $password)
    return $pop3Client
}

# 从指定索引开始接收指定数量的邮件，判断是否收到回复邮件
function FetchMail
{
    Param(
        [OpenPop.Pop3.Pop3Client] $pop3Client,
        [int] $startMailIndex,
        [int] $mailCount,
        [string] $unique_tag
    )

    for($i = 0; $i -lt $mailCount; $i++)
    {
        $msg = $pop3Client.GetMessage($startMailIndex + $i)
        # 获取邮件主题
        $subject = $msg.Headers.Subject
        Write-Host "mail topic : " $subject

        if($subject.Contains($unique_tag))
        {
            Write-Host "This message is not the specified reply message" -ForegroundColor Green

            # 准备好接受附件的目录
            $OutDir = [string](Get-Location) + "\$DestinationFolder\"
            
            # 获取并保存邮件附件
            $attachments = $msg.FindAllAttachments()
            Write-Host "attachments count is :" $attachments.Count
            foreach($attachment in $attachments)
            {
                Write-Host "attachments name is :" $attachment.FileName
                $outURL = $OutDir + $attachment.FileName
                $attachment.Save($outURL)
            }
            
			try {
				$pop3Client.DeleteMessage($startMailIndex + $i)
				# 尝试执行可能会引发异常的代码
			    Write-Host "delete sign email"
			} catch {
				# 处理捕获到的异常
				Write-Output "delete sign email error"
			}

            return $true
        }
        else
        {
            Write-Host "This message is not the specified reply message" -ForegroundColor Red
        }
    }

    # 收取的邮件里面没有指定标识的回复邮件
    return $false
}

# 检查目标文件夹是否有预期的文件
function CheckAttachment
{
    $result = $true;
    $srcFiles = Get-ChildItem -Path "$AttachmentFolder\*" -Include *.exe,*.dll
    $unCheckList = New-Object System.Collections.ArrayList;
    foreach($file in $srcFiles)
    {
        $fileName = $file.Name
        if(-not (Test-Path "$DestinationFolder\$fileName"))
        {
            $unCheckList.Add($fileName)
            Write-Host "The file $file not recive sign, please check the reason" -ForegroundColor Red
            $result = $false
        }
    }

    if(!$result)
    {
        if (!($Retry -eq "true")) 
        {
          # 策略打包，打成一个包
          .\tools\ci\re_package.ps1 -UnCheckLists $unCheckList -DestinationFolder $DestinationFolder
        }
        
    }

    return $result
}

################################################################################
#                                 以下步骤发送签名邮件                           #
################################################################################

# 签名邮件的唯一标识
$tag = Get-Date -Format 'yyyy.MM.dd hh:mm:ss'

# 发送邮件
# 个人邮箱凭证，用于发送邮件
$CredentialPath = [string](Get-Location) + "\tools\ci\Credential.dll"
[Reflection.Assembly]::LoadFile($CredentialPath)
$credential = [Sign.Credential]::Create()

$result = SendSignMail $credential $tag
if(!$result)
{
    Write-Host "Send email fail"
    return
}

Write-Host "Send email success"

################################################################################
#          经过以上步骤，签名邮件已经发送成功，接下来需要接收回复的签名邮件          #
################################################################################

# 加载第三方库
$OpenPopPath = [string](Get-Location) + "\tools\ci\OpenPop.dll"
[Reflection.Assembly]::LoadFile($OpenPopPath)
if(!$?) 
{ 
    Write-Host "OpenPop load fail"
    return
}

$lastTotalMailCount = 0                                          # 收件箱的邮件个数
$roundNumber = 1                                                 # 轮次
while($true)
{
    # 连接邮件服务器
    $pop3Client = ConnectMailServer($credential)

    # 获取收件箱总数
    $totalMailCount = $pop3Client.GetMessageCount()
    Write-Host "The $roundNumber time recieve，the last email counts：$lastTotalMailCount , this email counts：$totalMailCount" -ForegroundColor Cyan

    if($lastTotalMailCount -gt 0)
    {
        if(FetchMail $pop3Client ($lastTotalMailCount + 1) ($totalMailCount - $lastTotalMailCount) $tag)
        {
            $pop3Client.Disconnect()
            Write-Host "Sign Over, Disconnect Session`n`n"
            break
        }
    }

    # 断开连接
    $pop3Client.Disconnect()
    Write-Host "This time sign is over, Disconnect Session`n`n"

    $lastTotalMailCount = $totalMailCount

    $roundNumber++
    Start-Sleep 15
}

# 检查附件是否完整
$checkResult = CheckAttachment
if(!$checkResult)
{
	Write-Host "Sign Fail" -ForegroundColor Red
}
else
{
    Write-Host "Sign Success" -ForegroundColor Green
}
return
