################################################################################
##                                                                            ##
##  Prevent-ConsoleClosing                                                    ##
##                                                                            ##
##  防止运行脚本的窗口被误关                                                  ##
##                                                                            ##
################################################################################

# 需要运行C#代码
$SourceCode = @"
using System;
using System.Runtime.InteropServices;
public class Wrapper
{
    private const int MF_BYCOMMAND = 0x00000000;
    private const int SC_CLOSE = 0xF060;
    private const int IDOK = 1;

    public delegate int CtrlDelegate(int ctrlType);

    [DllImport("user32.dll")]
    public static extern int MessageBox(IntPtr hWnd, string strText, string strCaption, int uType);
    
    [DllImport("user32.dll")]
    public static extern int DeleteMenu(IntPtr hMenu, int nPosition, int wFlags);

    [DllImport("user32.dll")]
    private static extern IntPtr GetSystemMenu(IntPtr hWnd, bool bRevert);

    [DllImport("kernel32.dll", ExactSpelling = true)]
    private static extern IntPtr GetConsoleWindow();

    [DllImport("kernel32.dll")]
    public static extern int SetConsoleCtrlHandler(CtrlDelegate HandlerRoutine, int Add);
    
    public static int Handler(int ctrlType)
    {
        if(MessageBox(GetConsoleWindow(), "停止运行后可能导致脚本执行异常，确认要停止运行吗？", "信息", 49) == IDOK)
        {
            return 0;
        }
        return 1;
    }
    // 确保控制台窗口不会被意外关闭，如点击关闭按钮和按下Ctrl+C
    public static void Prevent()
    {
        DeleteMenu(GetSystemMenu(GetConsoleWindow(), false), SC_CLOSE, MF_BYCOMMAND);
        SetConsoleCtrlHandler(new CtrlDelegate(Handler), 1);
    }
}
"@

Add-Type -TypeDefinition $SourceCode
[Wrapper]::Prevent();