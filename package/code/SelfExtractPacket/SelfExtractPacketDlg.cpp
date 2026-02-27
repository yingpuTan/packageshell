// SelfExtractPacketDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Lock.h"
#include "SelfExtractPacket.h"
#include "SelfExtractPacketDlg.h"
#include "SmartBuffer.h"
#include "EnumProcess.h"
#include <share.h>
#include "windows.h"
#include <process.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CProgressCtrl *g_pProctrl = NULL;
CSelfExtractPacketDlg* g_pDlg = NULL;

CMutex			m_guard;
CMutex			m_guardLog;

void ProcessOffSet()
{
	CLock lock(m_guard);
	if (g_pProctrl)
	{
		g_pProctrl->OffsetPos(1);	//进度条
	}	
}

CString csTmpDir = L"";
typedef struct extrucFileStruct
{
	CString strID;
	CString strFileName;
	POSITION pos;
}extrucFileStruct;

typedef std::vector<extrucFileStruct> VECEXFILE;
std::vector<VECEXFILE> g_vecParam;

static void UpdateFiles(void* pArg);
static void ExtracFileThread(void* pArg);


LONG ReadDataFromRes(CSmartBuffer& buffer, UINT nIDResource, HMODULE hModule = NULL, LPSTR szResourceType = RT_HTML)
{
	buffer.Empty();
	
	// 将资源ID转成资源名称
	LPSTR szResourceName = MAKEINTRESOURCE(LOWORD(nIDResource));
	
	// 查找资源句柄
	HRSRC hRes = FindResource(hModule, szResourceName, szResourceType);
	
	// 获得资源数据的句柄
	HGLOBAL hResData;
	if (!hRes || !(hResData = LoadResource(hModule, hRes)))
	{
		return -1;
	};
	
	// 资源数据的大小
	DWORD dwSize = SizeofResource(hModule, hRes);
	buffer.AllocBuffer(dwSize);
	
	// 资源加锁
	PBYTE pSrc = (PBYTE)LockResource(hResData);
	if (!pSrc)
	{
		FreeResource(hResData);
		return -1;
	};
	
	// 复制数据
	CopyMemory(buffer.GetBuffer(), pSrc, dwSize);
	
	// 释放资源
	FreeResource(hResData);
	
	return dwSize;
}
/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//{{AFX_MSG(CAboutDlg)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
		// No message handlers
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSelfExtractPacketDlg dialog

CSelfExtractPacketDlg::CSelfExtractPacketDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSelfExtractPacketDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSelfExtractPacketDlg)
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	m_strTmpLocalDir = "";
	m_strPrompt = "";
	m_nStaticMarginX = 15;
	m_nStaticMarginY = 5;
}

void CSelfExtractPacketDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//DDX_Control(pDX, IDC_EDIT_TIPS, m_ctlStatic);
	//{{AFX_DATA_MAP(CSelfExtractPacketDlg)
	//}}AFX_DATA_MAP
}

BOOL CSelfExtractPacketDlg::PreTranslateMessage(MSG* pMsg)
{
	if (WM_RBUTTONDOWN == pMsg->message)
	{
		int nId = 0;
		if (GetFocus() == GetDlgItem(IDC_EDIT_TIPS))
		{
			return TRUE;
		}
		
	}
	return CDialog::PreTranslateMessage(pMsg);
}

BEGIN_MESSAGE_MAP(CSelfExtractPacketDlg, CDialog)
	//{{AFX_MSG_MAP(CSelfExtractPacketDlg)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_TIMER()
	ON_BN_DOUBLECLICKED(IDCANCEL, OnDoubleclickedCancel)
	ON_BN_CLICKED(IDOK, OnClickedOk)
	ON_EN_SETFOCUS(IDC_EDIT_TIPS,OnSetFocusEdit)
	ON_EN_KILLFOCUS(IDC_EDIT_TIPS,OnSetFocusEdit)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSelfExtractPacketDlg message handlers

BOOL CSelfExtractPacketDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	//ModifyStyleEx(WS_EX_APPWINDOW,WS_EX_TOOLWINDOW);//去掉任务栏
	//隐藏窗口


	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		CString strAboutMenu;
		strAboutMenu.LoadString(IDS_ABOUTBOX);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon
	

	//////////////////////////////////////////////////////////////////////////
/*
	m_ctlStatic.SetWrapText(TRUE);
	m_ctlStatic.SetBkMode(TRANSPARENT);
	m_ctlStatic.SetAlign(PPHTMLSTATIC_ALIGN_LEFT);*/

	//银河需求---加载本地配置文件处理更新信息

	CWnd *pWnd = GetDlgItem(IDC_EDIT_TIPS);
	if (pWnd && pWnd->GetStyle() & WS_VISIBLE)
	{
		if (!GetTipInfo(m_strPrompt))
		{
			return FALSE ;
		}
	}
	if (!m_strPrompt.IsEmpty())
	{
		pWnd->SetWindowText(m_strPrompt);
		//InitPPHtmlControl();
	//	ResizeWindow();
	}



	TCHAR szPath[_MAX_PATH];
	GetModuleFileName(NULL, szPath, _MAX_PATH);
	m_strModulePath = szPath;
	CString strDir = "old_qstudio";
	m_strTmpLocalDir = GetModulePath() + strDir;
	if(!IsDirExist(m_strTmpLocalDir))
	{
		BOOL bCreated = CreateDirectory(m_strTmpLocalDir,NULL);
		if (!bCreated)
		{
			MessageBox("数据备份文件夹创建失败","提示",MB_OK);
			return FALSE;
		}
	}
	SetTimer(1000, 1000, NULL);

	return TRUE;  // return TRUE  unless you set the focus to a control
}

int CSelfExtractPacketDlg::FindProcess(CString strPath)
{
	DWORD dwMyProcessID = GetCurrentProcessId();
	CMapStringToString mapProcess;
	CEnumProcess process;
	process.GetProcess(mapProcess);

	POSITION pos = mapProcess.GetStartPosition();
	while(pos)
	{
		CString strKey, strValue;
		mapProcess.GetNextAssoc(pos, strKey, strValue);

		DWORD dwProcessID = (DWORD)atol(strKey);
		CString strPath2 = process.GetModulePath(dwProcessID, strValue);

		if(strPath2.CompareNoCase(strPath) != 0 || dwProcessID == dwMyProcessID)
		{
			mapProcess.RemoveKey(strKey);
		}
	}
	return mapProcess.GetCount();
}

BOOL CSelfExtractPacketDlg::GetTipInfo(CString  &strOutTips)
{
	CString strProfileID;
	strProfileID.LoadString(IDS_UPDATE_INFOR);
	int nProfileID = atol(strProfileID);
	if(nProfileID <= 0)
		return FALSE;
	BYTE* pszData = NULL;
	long lSize = 0;
	lSize = GetDataFromRes(pszData, IDR_BIN_DATA1);
	if(lSize > 0)
	{
		pszData = new BYTE[lSize + 1];
		memset(pszData, 0, sizeof(pszData));
		long lSize2 = GetDataFromRes(pszData, nProfileID);
		if(lSize2 == lSize)
		{
			pszData[lSize] = '\0';
			//CString str(pszData,lSize);
			strOutTips  = pszData;
			strOutTips.TrimRight();
			//m_profile.init_dic((const char*)pszData, lSize);
		}
		delete[] pszData;
		pszData = NULL;
	}
	
	return TRUE;
}

void CSelfExtractPacketDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CSelfExtractPacketDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, (WPARAM) dc.GetSafeHdc(), 0);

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

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CSelfExtractPacketDlg::OnQueryDragIcon()
{
	return (HCURSOR) m_hIcon;
}

void CSelfExtractPacketDlg::OnTimer(UINT nIDEvent)
{
	if(nIDEvent == 1000)
	{
		EndAllRelateProcess(m_strModulePath);
		if(FindProcess(m_strModulePath) > 0)
		{
			return;
		}
		KillTimer(nIDEvent);
		HANDLE hHandle = (HANDLE)_beginthread(UpdateFiles, 0, this);
	}
	
	CDialog::OnTimer(nIDEvent);
}

void WriteLog(LPCTSTR strErr, LPCTSTR strFileName = "Update.txt")
{
#ifdef _DEBUG
	CLock lock(m_guardLog);
	CFile testFile;
	if (testFile.Open(strFileName, CFile::modeCreate|CFile::modeReadWrite|CFile::modeNoTruncate))
	{
		testFile.SeekToEnd();

		CTime tm = CTime::GetCurrentTime();
		CString strTime = tm.Format("%Y-%m-%d %H:%M:%S ");
		testFile.Write(strTime, strTime.GetLength());

		testFile.Write(strErr, _tcslen(strErr));
		testFile.Write(_T("\r\n"), 2);
		testFile.Close();
	}
#endif
}

void UpdateFiles(void* pArg)
{
	CSelfExtractPacketDlg* pDlg = (CSelfExtractPacketDlg*)pArg;

	CMapStringToString mapFile;
	Inifile* pProfile = GetSxpApp()->GetProfile();
	CString strSection = _T("FILE_LIST@@");
	if(pProfile)
	{
		Inifile::KEYLIST& key = pProfile->get_keylist();
		for(Inifile::KEYLIST::iterator iter = key.begin(); iter != key.end(); ++iter)
		{
			const char* pszKey = iter->c_str();
			if(strncmp(pszKey, (LPCTSTR)strSection, strSection.GetLength()) == 0) 
			{
				CString strID = pszKey;
				strID.TrimLeft(strSection);

				const char* pszValue = pProfile->get_data(*iter);

				mapFile.SetAt(strID, CString(pszValue));
			}
		}
	}
	int count = mapFile.GetCount();
	if (count > 0)
	{
		if (pDlg->GetDlgItem(IDC_SET_PROGRESS))
		{
			g_pProctrl = (CProgressCtrl*) pDlg->GetDlgItem(IDC_SET_PROGRESS);
			if (g_pProctrl)
			{
				g_pProctrl->SetRange(0,count);
			}
		}
	}
	csTmpDir = pDlg->m_strTmpLocalDir + "\\";
	BOOL bret = TRUE;
	
	SYSTEM_INFO sysInfo;
	GetSystemInfo(&sysInfo);
	int nThreadNum = 2 * (int)sysInfo.dwNumberOfProcessors;
	
	VECEXFILE vecExStruct;
	CString strID = "";
	CString strFileName = "";
	extrucFileStruct extrucArg;
	POSITION pos = mapFile.GetStartPosition();
	while(pos)
	{
		extrucArg.pos = pos;
		mapFile.GetNextAssoc(pos, extrucArg.strID, extrucArg.strFileName);
		vecExStruct.push_back(extrucArg);
	}

	if (vecExStruct.size() < 50)
	{
		nThreadNum = 1;
	}

	g_pDlg = pDlg;
	int nPerVecPosNum = (int)(vecExStruct.size() / nThreadNum);
	int nModNum = (int)vecExStruct.size() % nThreadNum;
	VECEXFILE::iterator itor = vecExStruct.begin();
	vector<HANDLE> vecThreadHandle;
	for (int i=0; i<nThreadNum; i++)
	{
		VECEXFILE vecParam;
		for (int j=0; j<nPerVecPosNum; j++)
		{
			if (itor!=vecExStruct.end())
			{
				vecParam.push_back(*itor);
				itor++;
			}			
		}
		if (i == (nThreadNum - 1) && nModNum != 0 && nThreadNum != 1)
		{
			for (int k=0; k<nModNum; k++)
			{
				if (itor!=vecExStruct.end())
				{
					vecParam.push_back(*itor);
					itor++;
				}
			}			
		}
		g_vecParam.push_back(vecParam);
	}
	
 	for (i=0; i<nThreadNum; i++)
 	{
		HANDLE hHandle = (HANDLE)_beginthread(ExtracFileThread, 0, (void*)&g_vecParam[i]);
		vecThreadHandle.push_back(hHandle);
 	}
	
	CString strLog;
	strLog.Format(_T("创建线程,线程数:%d, 并等待"), nThreadNum);
	WriteLog(strLog);

	WaitForMultipleObjects(vecThreadHandle.size(), &vecThreadHandle[0], TRUE, INFINITE);

	WriteLog(_T("全部线程结束!"));

	vector<HANDLE>::iterator iterHandle =  vecThreadHandle.begin();
	for (; iterHandle != vecThreadHandle.end(); ++iterHandle)
	{
		CloseHandle(iterHandle);
	}

	GetSxpApp()->RenameSelfExtractFile();
	CFileFind findFile;
	Sleep(300);
	//判断是否确认框是否显示，如果显示则不自动退出
	CWnd* pWnd = pDlg->GetDlgItem(IDOK);
	if (pWnd && pWnd->GetStyle() & WS_VISIBLE)
	{
		WriteLog(_T("需要确认，关闭升级窗口!"));

		CWnd* pPgr = pDlg->GetDlgItem(IDC_STATIC_PROGRESS);
		if (pPgr)
		{
			CString strTips = "";
			strTips.LoadString(IDS_STR_PROGRESS);
			pPgr->SetWindowText(strTips);
		}
		pWnd->EnableWindow(TRUE);
		GetSxpApp()->UpdateModuleFile(FALSE);

	}
	else
	{
		WriteLog(_T("关闭升级窗口!"));

		GetSxpApp()->UpdateModuleFile();
	}
		
}


void ExtracFileThread(void* pArg)
{
	VECEXFILE* pExFile = (VECEXFILE*)pArg;
	VECEXFILE::iterator itor = pExFile->begin();

	CString strDir = "";
	CString strCurDir = "";	

	int nThreadID = ::GetCurrentThreadId();
	CString strLog;
	strLog.Format(_T("线程id:%d, 文件数量:%d"), nThreadID, pExFile->size());
	WriteLog(strLog);

	for (; itor!=pExFile->end(); itor++)
	{
		strDir = itor->strFileName;		
		while(strDir.Find('\\') > 0)
		{
			strCurDir += strDir.Left(strDir.Find('\\'));
			if (!g_pDlg->IsDirExist(GetModulePath() + strCurDir))
			{
				CreateDirectory(GetModulePath() + strCurDir,NULL);
			}
			strDir.Delete(0,strDir.Find('\\') +1);
			strCurDir += "\\";
		}
		g_pDlg->ExtractFile(itor->strID, itor->strFileName, csTmpDir);
		strCurDir = "";
		
		ProcessOffSet();

		CString strLog;
		strLog.Format(_T("线程id:%d, 升级文件id:%s, 文件名:%s"), nThreadID, itor->strID, itor->strFileName);
		WriteLog(strLog);
// 		if (g_pProctrl)
// 		{
// 			g_pProctrl->OffsetPos(1);//进度条
// 		}
		Sleep(100);
	}
}

BOOL CSelfExtractPacketDlg::ExtractFile(CString strID, CString strFileName,CString strNewFolder/* = ""*/)
{
	BOOL bRet = TRUE;
	{
		strFileName = GetModulePath() + strFileName;
	}

	CString strName = strFileName.Mid(strFileName.ReverseFind('\\') + 1);
	MoveFileEx(strFileName,strNewFolder + strName,MOVEFILE_COPY_ALLOWED +MOVEFILE_REPLACE_EXISTING);//转移到保存目录
	CString strPrompt;
	long nID = atol(strID);
	if(nID > 0)
	{
		BYTE* pszData = NULL;
		long lSize = 0;
		lSize = GetDataFromRes(pszData, nID);
		if(lSize > 0)
		{
			pszData = new BYTE[lSize];
			long lSize2 = GetDataFromRes(pszData, nID);
			if(lSize2 == lSize)
			{
				FILE* file = _fsopen(strFileName, "w+b", _SH_DENYNO);
				if(file)
				{
					fseek(file, 0, SEEK_END);
					fwrite(pszData, lSize, 1, file);
					fclose(file);
					file = NULL;
				}
				else
				{
					bRet = FALSE;
				}
			}
			delete[] pszData;
			pszData = NULL;
		}
	}
	return TRUE;
}

void CSelfExtractPacketDlg::OnDoubleclickedCancel() 
{
	// TODO: Add your control notification handler code here
	
}


void CSelfExtractPacketDlg::OnSetFocusEdit()
{
	CWnd *pWnd = GetDlgItem(IDC_EDIT_TIPS);
	if (pWnd)
	{
		pWnd->HideCaret();
		CEdit *pEdit = (CEdit *)pWnd;
		if (pEdit)
		{
			pEdit->SetSel(-2,-1);
		}
	//	pWnd->ModifyStyle(0,pWnd->GetStyle() | WS_DISABLED);
	}
}

void CSelfExtractPacketDlg::OnKillFocusEdit()
{
	CWnd *pWnd = GetDlgItem(IDC_EDIT_TIPS);
	if (pWnd)
	{
		//pWnd->ModifyStyle(0,pWnd->GetStyle() | WS_DISABLED);
	}
}

void CSelfExtractPacketDlg::OnClickedOk()
{
	//::ShellExecute(NULL, NULL, strDirectExe, m_strCmdLine, strDirectory, SW_SHOWNORMAL);	
	GetSxpApp()->UpdateModuleFile();
}
void CSelfExtractPacketDlg::EndAllRelateProcess(CString strPath)
{
	DWORD dwMyProcessID = GetCurrentProcessId();
	CMapStringToString mapProcess;
	CEnumProcess process;
	process.GetProcess(mapProcess);
	
	POSITION pos = mapProcess.GetStartPosition();
	while(pos)
	{
		CString strKey, strValue;
		mapProcess.GetNextAssoc(pos, strKey, strValue);
		
		DWORD dwProcessID = (DWORD)atol(strKey);
		CString strPath2 = process.GetModulePath(dwProcessID, strValue);
		
		if(strPath2.CompareNoCase(strPath) == 0 && dwProcessID != dwMyProcessID)
		{
			HANDLE  hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, dwProcessID);
			TerminateProcess(hProcess, 1);
		}
	}
	
}
BOOL CSelfExtractPacketDlg::IsDirExist(const CString &csDir)
{
	DWORD dwAttrib = GetFileAttributes(csDir);
	return -1 != dwAttrib && 0 != (dwAttrib & FILE_ATTRIBUTE_DIRECTORY);
}

BOOL CSelfExtractPacketDlg::IsPathExist(const CString &csPath)
{
	DWORD dwAttrib = GetFileAttributes(csPath);
	return -1 != dwAttrib ;
}

/*
void CSelfExtractPacketDlg::InitPPHtmlControl() //初始化htm
{
	ReSetPPAlign();
	InitPPhtmlOption();	
	
	CRect rcDlg;
	GetWindowRect(&rcDlg);
	int nDlgWidth = rcDlg.Width();
	
	CString strTmp = m_strPrompt;
	CString strScaleNumber;
	strScaleNumber.LoadString(IDS_SCALE_NUMBER);
	if (strScaleNumber.IsEmpty())
	{
		strScaleNumber = _T("1");
	}
	
	CSize szPPStatic;
	if (m_ctlStatic.GetPPHtmlCtrlSize(strTmp, &szPPStatic, nDlgWidth, strScaleNumber))
	{
		//if (szPPStatic.cy > GetGapText2Btn() || nDlgWidth > rcDlg.Width())
		{
			int nCy = rcDlg.Height() + szPPStatic.cy ;	
			SetWindowPos(NULL, 0, 0, nDlgWidth, nCy , SWP_NOMOVE);
		}	
	}
	InitPPHtmlText(szPPStatic);
	Invalidate();

}*/

/*
void CSelfExtractPacketDlg::ReSetPPAlign()
{
	CRect rectDlg, rectStatic;	
	if (::IsWindow(GetDlgItem(IDC_EDIT_TIPS)->GetSafeHwnd()))
	{
		GetWindowRect(&rectDlg);
		GetDlgItem(IDC_EDIT_TIPS)->GetWindowRect(&rectStatic);
		ScreenToClient(rectStatic);
		ScreenToClient(rectDlg);
		
		rectStatic.left = rectDlg.left;
		rectStatic.right = rectDlg.right;
		GetDlgItem(IDC_EDIT_TIPS)->MoveWindow(rectStatic);
	}
}
*/

/*
void CSelfExtractPacketDlg::InitPPhtmlOption()
{
	m_ctlStatic.SetMargins(m_nStaticMarginX, m_nStaticMarginY);
	m_ctlStatic.SetWrapText(TRUE);
	m_ctlStatic.SetBkMode(TRANSPARENT);
	m_ctlStatic.SetAlign(PPHTMLSTATIC_ALIGN_LEFT);
	
/ *
	//__Modify_by_lirenbo_SEC_VER_<[1045][2818]>[中银-委托需求] 增加批量下单的每笔延时功能_BEGIN [2013-12-3 17:39]
	if(m_bRedPrompt)
		m_color = XD_COLOR_RED;
	else
		m_color = XD_COLOR_BLACK;
	//__Modify_by_lirenbo_SEC_VER_<[1045][2818]>END
	
	m_ctlStatic.SetTextColor(m_color);* /
}*/

/*
void CSelfExtractPacketDlg::InitPPHtmlText(CSize size)
{
	//	CRect rectDlg;
	//	GetWindowRect(&rectDlg);
	m_ctlStatic.SetWindowPos(NULL, 0, 0, size.cx, size.cy, SWP_NOMOVE);
	m_ctlStatic.SetWindowText(m_strPrompt);
}*/

/*
void CSelfExtractPacketDlg::ResizeWindow(int nWidth/ * = 0 * /, int nHeight/ * = 0* /)
{
	CRect rcDlg;
	GetWindowRect(&rcDlg);
	int nWidhtAdd = 0;
	if(nWidth == 0 )
	{
		nWidth = rcDlg.Width();
	}
	else
	{
		nWidhtAdd = nWidth - rcDlg.Width();
	}
	
	if(nHeight <= 0)
	{
		nHeight = rcDlg.Height();
	}
	::MoveWindow(GetSafeHwnd(),rcDlg.left,rcDlg.top, nWidth, nHeight, TRUE);

	CWnd *pWndPrompt = GetDlgItem(IDC_EDIT_TIPS);
	CRect rectPrompt;
	if(::IsWindow(pWndPrompt->GetSafeHwnd()))
	{
		pWndPrompt->GetWindowRect(rectPrompt);
		ScreenToClient(rectPrompt);
		pWndPrompt->MoveWindow(CRect(rectPrompt.left, rectPrompt.top, rectPrompt.Width() + nWidhtAdd, rectPrompt.Height()));
	}


	//提示

	//IDC_STATIC

	CRect rcWait;
	CWnd* pWait = GetDlgItem(IDC_STATIC_WAITING);
	if(pWait)
		pWait->GetWindowRect(&rcWait);
	if (rectPrompt.Height() > 0)
	{
		ScreenToClient(rcWait);
		pWait->MoveWindow(CRect(rcWait.left, rectPrompt.bottom + 5, rcWait.Width() + nWidhtAdd, rcWait.Height()));
	}

	//IDC_SET_PROGRESS
	CRect rcProgress;
	CWnd* pProgress = GetDlgItem(IDC_STATIC_WAITING);
	if(pProgress)
		pProgress->GetWindowRect(&rcProgress);
	if (rcWait.Height() > 0)
	{
		ScreenToClient(rcProgress);
		pProgress->MoveWindow(CRect(rcProgress.left, rcWait.bottom + 5, rcProgress.Width() + nWidhtAdd, rcProgress.Height()));
	}
	//
	CRect rcBtnOK;
	CWnd* pBtnOK = GetDlgItem(IDOK);
	if(pBtnOK)
		pBtnOK->GetWindowRect(&rcBtnOK);


	//////////////////////////////////////////////////////////////////////////
	CRect rc;
	rc.top = rcProgress.bottom + 5;
	rc.right = rc.left + rcBtnOK.Width();
	rc.bottom = rc.top + rcBtnOK.Height();

	//IDC_SET_PROGRESS
	if(pBtnOK)
	{
		pBtnOK->MoveWindow(&rc);
	}
}*/