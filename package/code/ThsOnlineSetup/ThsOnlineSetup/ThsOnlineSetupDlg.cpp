
// ThsOnlineSetupDlg.cpp : implementation file
//

#include "stdafx.h"
#include "ThsOnlineSetup.h"
#include "ThsOnlineSetupDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CThsOnlineSetupDlg dialog


static char g_b[1024] = {0};          //文件下载url地址
static char g_c[1024] = {0};		  //下载到指定的路径
static char g_d[1024] = {0};          //旧客户端user路径
int errCode = 12000;

CThsOnlineSetupDlg::CThsOnlineSetupDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CThsOnlineSetupDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDI_ICON_TITLE);
}

void CThsOnlineSetupDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_PROGRESS_DOWNLOAD, m_Prodownload);
	DDX_Control(pDX, IDC_STATIC_PROCESS, m_staticProcess);
	DDX_Control(pDX, IDC_STATIC_INFO, m_staticInfo);
}

BEGIN_MESSAGE_MAP(CThsOnlineSetupDlg, CDialog)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDCANCEL, &CThsOnlineSetupDlg::OnBnClickedCancel)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_PROGRESS_DOWNLOAD, &CThsOnlineSetupDlg::OnNMCustomdrawProgressDownload)
	ON_BN_CLICKED(IDOK, &CThsOnlineSetupDlg::OnBnClickedOk)
	ON_STN_CLICKED(IDC_STATIC_PROCESS, &CThsOnlineSetupDlg::OnStnClickedStaticProcess)
END_MESSAGE_MAP()


void replace(char* orgin,char source,char dest)
{
	for (int i = 0 ; orgin[i]; i++)
	{
		if( orgin[i] == source)
		{
			orgin[i] = dest;
		}
	}
}

// CThsOnlineSetupDlg message handlersw
BOOL CThsOnlineSetupDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon
	ShowWindow(SW_SHOW);
	// TODO: Add extra initialization here
	initMyDialog();
	CString sCmdline = AfxGetApp()->m_lpCmdLine;
	sscanf(sCmdline,"%s %s %s",g_b,g_c,g_d);
	replace(g_b,'@',' ');
	replace(g_c,'@',' ');
	replace(g_d,'@',' ');
	hThread = (HANDLE)_beginthreadex(NULL, 0, (unsigned int(_stdcall *)(void *))ThreadFunc, this->GetSafeHwnd(), 0, &ThreadID);
	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CThsOnlineSetupDlg::initMyDialog()
{	
	m_Prodownload.SetRange(0,100);
	m_Prodownload.SetStep(1);
	m_staticInfo.SetWindowText(_T("程序初始化..."));
}
// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CThsOnlineSetupDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CThsOnlineSetupDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

int downloadFile(const CString strFileURLInServer,const CString strFileLocalFullPath,HWND hwnd)
{
	ASSERT(strFileURLInServer != "");
	ASSERT(strFileLocalFullPath != "");
	CInternetSession session;
	CHttpConnection* pHttpConnection = NULL;
	CHttpFile* pHttpFile = NULL;
	CString strServer, strObject;
	INTERNET_PORT wPort;

	DWORD dwType;
	const int nTimeOut = 2000;
	session.SetOption(INTERNET_OPTION_CONNECT_TIMEOUT, nTimeOut); //重试之间的等待延时
	session.SetOption(INTERNET_OPTION_CONNECT_RETRIES, 1);   //重试次数
	char* pszBuffer = NULL;

	try
	{	
		if (!AfxParseURL(strFileURLInServer, dwType, strServer, strObject, wPort))
		{
			//url地址解析失败
			return -1;
		}
		::PostMessage(hwnd, 100001, 1, NULL);
		pHttpConnection = session.GetHttpConnection(strServer, wPort);
		if( pHttpConnection == NULL)
		{
			//建立网络连接失败
			pHttpConnection->Close();
			return -2;
		}
		::PostMessage(hwnd, 100001, 2, NULL);
		//发起get请求
		pHttpFile = pHttpConnection->OpenRequest(CHttpConnection::HTTP_VERB_GET, strObject);
		if(pHttpFile->SendRequest() == FALSE)
			//发送GET请求失败
			return -3;
		DWORD dwStateCode;

		pHttpFile->QueryInfoStatusCode(dwStateCode);
		if(dwStateCode == HTTP_STATUS_OK)
		{
			HANDLE hFile = CreateFile(strFileLocalFullPath, GENERIC_WRITE,
				FILE_SHARE_WRITE, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL,
				NULL);  //创建本地文件
			if(hFile == INVALID_HANDLE_VALUE)
			{
				pHttpFile->Close();
				pHttpConnection->Close();
				session.Close();
				//创建文件句柄失败
				return -5;
			}

			char szInfoBuffer[1000];  //返回消息
			DWORD dwFileSize = 0;   //文件长度
			DWORD dwInfoBufferSize = sizeof(szInfoBuffer);
			BOOL bResult = FALSE;
			bResult = pHttpFile->QueryInfo(HTTP_QUERY_CONTENT_LENGTH,
				(void*)szInfoBuffer,&dwInfoBufferSize,NULL);
			::PostMessage(hwnd, 100001, 3, NULL);
			dwFileSize = atoi(szInfoBuffer);
			const int BUFFER_LENGTH = 1024 * 1024 * 2;
			pszBuffer = new char[BUFFER_LENGTH];  //读取文件的缓冲
			DWORD dwWrite, dwTotalWrite;
			dwWrite = dwTotalWrite = 0;
			::PostMessage(hwnd, 100001, 4, NULL);
			UINT nRead = pHttpFile->Read(pszBuffer, BUFFER_LENGTH); //读取服务器上数据
			int temp = -1;
			while(nRead > 0)
			{
				WriteFile(hFile, pszBuffer, nRead, &dwWrite, NULL);  //写到本地文件
				dwTotalWrite += dwWrite;
				int percent = (dwTotalWrite *1.0/dwFileSize) * 100;
				if( temp != percent){
					temp = percent;
					::PostMessage(hwnd, 100002, percent,NULL);
				}
				nRead = pHttpFile->Read(pszBuffer, BUFFER_LENGTH);
			}

			delete[]pszBuffer;
			pszBuffer = NULL;

			CloseHandle(hFile);
		}
		else
		{
			delete[]pszBuffer;
			pszBuffer = NULL;
			if(pHttpFile != NULL)
			{
				pHttpFile->Close();
				delete pHttpFile;
				pHttpFile = NULL;
			}
			if(pHttpConnection != NULL)
			{
				pHttpConnection->Close();
				delete pHttpConnection;
				pHttpConnection = NULL;
			}
			session.Close();
			//服务器不接收请求
			return -4;
		}
	}
	catch(...)
	{
		DWORD dwError = GetLastError();
		delete[]pszBuffer;
		pszBuffer = NULL;
		if(pHttpFile != NULL)
		{
			pHttpFile->Close();
			delete pHttpFile;
			pHttpFile = NULL;
		}
		if(pHttpConnection != NULL)
		{
			pHttpConnection->Close();
			delete pHttpConnection;
			pHttpConnection = NULL;
		}
		session.Close();
		//写文件异常
		if (12000 <= dwError && 12175 >=dwError)
		{
			errCode = dwError;
			return -7;
		}
		else
		{
			return -6;
		}
	}

	if(pHttpFile != NULL)
		pHttpFile->Close();
	if(pHttpConnection != NULL)
		pHttpConnection->Close();
	session.Close();
	return 0;
}

void CopyDirectory(CString source,CString target)
{
	CreateDirectory(target,NULL);
	CFileFind finder;
	CString path = source + _T("\\*.*");
	bool bWorking = finder.FindFile(path);
	while( bWorking)
	{
		bWorking = finder.FindNextFile();
		if( finder.IsDirectory() && !finder.IsDots())
		{
			CopyDirectory(finder.GetFilePath(), target+ _T("\\") + finder.GetFileName());
		}
		else
		{
			CopyFile(finder.GetFilePath(), target + _T("\\") + finder.GetFileName(), FALSE);
		}
	}
}



int CThsOnlineSetupDlg::ThreadFunc(HWND hwnd)
{
	char pFileName[1024];
	int nPos = GetCurrentDirectory( 1024, pFileName); 
	CString csFullNmae(pFileName);
	CString temp;
	temp.Format(_T("%s\\users"),g_c);
	csFullNmae += _T("\\QstudioSetup.tmp");
	CString path("http://download.10jqka.com.cn/index/download/id/408");
	if ( strlen(g_b) != 0)
	{
		path.Format("%s", g_b);
	}
	if ( strlen(g_c) != 0)
	{
		csFullNmae.Format("%s\\QstudioSetup.tmp", g_c);
	}
	if ( strlen(g_d) != 0)
	{
		CopyDirectory(g_d,temp);
	}
	int retCode = downloadFile(path,csFullNmae,hwnd);
	switch (retCode)
	{
	case 0: {
			::PostMessage(hwnd, 100001, 5, NULL);
			break;
		}
	case -1: 
		{
			::PostMessage(hwnd, 100001, 6, NULL);
			break; 
		}
	case -2:
		{
			::PostMessage(hwnd, 100001, 7, NULL);
			break;
		}
	case -3: 
			::PostMessage(hwnd, 100001, 8, NULL);
			break;
	case -4:
		{
			::PostMessage(hwnd, 100001, 9, NULL);
			break;
		}
	case -5: 
		{
			::PostMessage(hwnd, 100001, 10, NULL);
			break;
		}
	case -6: 
		{
			::PostMessage(hwnd, 100001, 11, NULL);
			break;
		}
	case -7: 
		{
			::PostMessage(hwnd, 100001, 12, NULL);
			break;
		}
	default:
		{
			::PostMessage(hwnd, 100001, 13, NULL);
			break;
		}
	}
	return 0;
}

void CThsOnlineSetupDlg::OnBnClickedCancel()
{
	// TODO: Add your control notification handler code here
	OnCancel();
}

void CThsOnlineSetupDlg::RetryDownload(CString msg)
{
	msg += _T(":是否重新下载");
	int ret = MessageBoxA(msg,0,MB_OKCANCEL|MB_ICONERROR);
	if ( ret == 1 )
	{
		initMyDialog();
		hThread = (HANDLE)_beginthreadex(NULL, 0, (unsigned int(_stdcall *)(void *))ThreadFunc, this->GetSafeHwnd(), 0, &ThreadID);
	}
	else
	{
		PostMessage(100003);
	}
}

BOOL CThsOnlineSetupDlg::PreTranslateMessage(MSG* pMsg)
{
	char pFileName[1024];
	int nPos = GetCurrentDirectory( 1024, pFileName); 
	CString temp;
	CString csFullNmae(pFileName);
	CString exeName(pFileName);
	csFullNmae += _T("\\QstudioSetup.tmp");
	exeName += _T("\\QstudioSetup.exe");
	if ( strlen(g_c) != 0)
	{
		csFullNmae.Format("%s\\QstudioSetup.tmp", g_c);
		exeName.Format("%s\\QstudioSetup.exe", g_c);
	}
	replace(g_c, ' ', '@');
	temp.Format(_T("%s\\users %s\\CopyDir.bat"),g_c,g_c);
	switch(pMsg->message)
	{
		case 100001:
			{
				CString strMsg;
				if (pMsg->wParam == 1)
				{
					strMsg = _T("建立网络连接...");
					this->m_staticInfo.SetWindowText(strMsg);
				}
				else if (pMsg->wParam == 2)
				{
					strMsg = _T("网络连接成功...");
					this->m_staticInfo.SetWindowText(strMsg);
				}
				else if (pMsg->wParam == 3)
				{
					strMsg = _T("开始下载...");
					this->m_staticInfo.SetWindowText(strMsg);
				}
				else if (pMsg->wParam == 4)
				{
					strMsg = _T("下载中,请稍后");
					this->m_staticInfo.SetWindowText(strMsg);
				}
				else if (pMsg->wParam == 5)
				{
					CFile::Rename(csFullNmae, exeName);
					strMsg = _T("下载成功，准备安装");
					this->m_staticInfo.SetWindowText(strMsg);
					ShellExecute(NULL,_T("open"), exeName, temp, NULL, SW_SHOWNORMAL);
					PostMessage(100003);
				}
				else if (pMsg->wParam == 6)
				{
					strMsg = _T("URL地址解析失败");
					this->m_staticInfo.SetWindowText(strMsg);
				}
				else if (pMsg->wParam == 7)
				{
					strMsg = _T("建立网络连接失败");
					this->m_staticInfo.SetWindowText(strMsg);
				}
				else if (pMsg->wParam == 8)
				{
					strMsg = _T("发送GET请求失败");
					this->m_staticInfo.SetWindowText(strMsg);
					
				}
				else if (pMsg->wParam == 9)
				{
					strMsg = _T("服务器不接收请求");
					this->m_staticInfo.SetWindowText(strMsg);
				}
				else if (pMsg->wParam == 10)
				{
					strMsg = _T("创建文件句柄失败");
					this->m_staticInfo.SetWindowText(strMsg);
				}
				else if (pMsg->wParam == 11)
				{
					strMsg = _T("写文件异常");
					this->m_staticInfo.SetWindowText(strMsg);
				}
				else if (pMsg->wParam == 12)
				{
					strMsg.Format( _T("访问服务器失败,errCode=%d"),errCode);
					this->m_staticInfo.SetWindowText(strMsg);
				}
				else if (pMsg->wParam == 13)
				{
					strMsg = _T("程序异常");
					this->m_staticInfo.SetWindowText(strMsg);
				}
				if ( pMsg->wParam >5 )
				{
					RetryDownload(strMsg);
				}
				break;
			}
		case 100002:
			{
				CString strtemp;
				strtemp.Format(_T("%d"),pMsg->wParam);
				m_Prodownload.SetPos( pMsg->wParam );
				m_staticProcess.SetWindowText(strtemp);
				break;
			}
		case 100003:
			{
				this->OnBnClickedCancel();
				break;
			}
		default:
			{
				return CDialog::PreTranslateMessage(pMsg);
			}
	}
}


void CThsOnlineSetupDlg::OnNMCustomdrawProgressDownload(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	// TODO: Add your control notification handler code here
	*pResult = 0;
}


void CThsOnlineSetupDlg::OnBnClickedOk()
{
	
	// TODO: Add your control notification handler code here
	//OnOK();
}

void CThsOnlineSetupDlg::OnStnClickedStaticProcess()
{
	// TODO: Add your control notification handler code here
}
