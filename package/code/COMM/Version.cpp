//version.cpp  -- 版本管理函数
#include "stdafx.h"

#include <windowsx.h>
#include <afxcmn.h>
#include "version.h"
#include "hooks.h"
#include "tools.h"
#include "mminstall.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#define new DEBUG_NEW
#endif

#define VERSION_FORMAT		_T("%d.%02d.%02d.%04d")

//比较版本号，不包括产品代码
int CompareVersion(LPCTSTR lpszVer1, LPCTSTR lpszVer2)
{
	long lVer1[4], lVer2[4];
	memset(lVer1, 0, sizeof(lVer1));
	memset(lVer2, 0, sizeof(lVer2));
	
	_stscanf(lpszVer1, VERSION_FORMAT, &lVer1[0], &lVer1[1], &lVer1[2], &lVer1[3]);
	_stscanf(lpszVer2, VERSION_FORMAT, &lVer2[0], &lVer2[1], &lVer2[2], &lVer2[3]);
	
	int nRet = 0;
	for(int i = 0; i < 4; i++)
	{
		nRet = lVer1[i] - lVer2[i];
		if(nRet != 0)
		{
			return nRet;
		}
	}
	return nRet;
}

// 2001/9  王辰
// GetVersionFromFile 新版取文件的版本信息，从PE，NE文件中取版本信息
static BOOL GetVersionFromFile(TCHAR* szFileName, NewVersion  &nvInfo)
{
	struct TRANSLATE 
	{
		WORD languageId;
		WORD characterSet;
	} translation;

	if (szFileName==NULL)
		return FALSE;

	DWORD dwHandle;
	int nLen = ::GetFileVersionInfoSize(szFileName, &dwHandle);
	if (nLen <= 0) 
		return FALSE;

	BOOL bRet = TRUE;
	PBYTE pVersionInfo = new BYTE [nLen];
	try
	{
		if (!::GetFileVersionInfo (szFileName, NULL, nLen, pVersionInfo)) 
			throw FALSE;

		LPVOID pVoid;
		UINT   uLen;

		if (!::VerQueryValue(pVersionInfo, _T("\\VarFileInfo\\Translation"), &pVoid, &uLen)) 
			throw FALSE;
		translation = *(TRANSLATE*)pVoid;

		CString strQuery;

// 使用Define减少函数代码
#define QueryValue(name, data)                                   \
		pVoid=NULL;                                              \
		strQuery.Format(_T("\\StringFileInfo\\%04x%04x\\"#name), \
			translation.languageId, translation.characterSet);   \
		if (::VerQueryValue (pVersionInfo, (LPTSTR)(LPCTSTR)strQuery, &pVoid, &uLen)) \
			data = (TCHAR *) pVoid;

		QueryValue(Comments, nvInfo.m_strComments);
		QueryValue(CompanyName, nvInfo.m_strCompanyName);
		QueryValue(FileDescription, nvInfo.m_strFileDescription);
		QueryValue(FileVersion, nvInfo.m_strFileVersion);
		QueryValue(InternalName, nvInfo.m_strInternalName);
		QueryValue(LegalCopyright, nvInfo.m_strLegalCopyright);
		QueryValue(LegalTrademarks, nvInfo.m_strLegalTrademarks);
		QueryValue(OriginalFilename, nvInfo.m_strOriginalFilename);
		QueryValue(PrivateBuild, nvInfo.m_strPrivateBuild);
		QueryValue(ProductName, nvInfo.m_strProductName);
		QueryValue(ProductVersion, nvInfo.m_strProductVersion);
		QueryValue(SpecialBuild, nvInfo.m_strSpecialBuild);

#undef QueryValue
		// 2008/06/25 zhuyanjun 朱志峰说去掉公司名称判断，高华需求，允许客户修改公司名称
/*
		if(GetSystemDefaultLangID() != 0x404)	// 繁体版不判断
		{
			if (nvInfo.m_strCompany.Find(_T("核新软件")) < 0 && nvInfo.m_strCompany.Find(_T("HEXIN")) < 0)	  // 不是俺们公司的产品
			{
				throw FALSE;
			}
		}
*/
		// strOldVesion是兼容老的版本。老的版本见Version.h中
		// 结构VersionInfo说明
		CString str= nvInfo.m_strInternalName.Left(3);
		if (str.GetLength()==0)
			nvInfo.m_strOldVersion.Format(_T("   "));
		else
			nvInfo.m_strOldVersion.Format(_T("%-3s"), (LPCTSTR)str);

		if (!::VerQueryValue (pVersionInfo, _T ("\\"), &pVoid, &uLen)) 
		{
			str=_T("0.0");
		}
		else
		{
			VS_FIXEDFILEINFO FixedFileInfo = *(VS_FIXEDFILEINFO*)pVoid;
			str.Format("%d.%02d.%02d.%03d", 
						HIWORD(FixedFileInfo.dwProductVersionMS),
						LOWORD(FixedFileInfo.dwProductVersionMS),
						HIWORD(FixedFileInfo.dwProductVersionLS),
						LOWORD(FixedFileInfo.dwProductVersionLS));		// Task[版本号取全]：__Modify_by_NieBinBin_Begin_[8/23/2013]
		}
		nvInfo.m_strOldVersion += str;
		bRet = TRUE;
	}
	catch(...)
	{
		bRet = FALSE;
	}

	if (pVersionInfo!=NULL)
		delete pVersionInfo;

	return bRet;
}


// 2006/02/22 祝燕军
// 取文件版本，日期
CString GetFileVersion(LPCTSTR lpszFileName)
{
	NewVersion newVer;
	GetVersionFromFile((TCHAR*)lpszFileName, newVer);
	
	CString strFileVersion = newVer.m_strFileVersion;
	long lYear = atol(strFileVersion);
	
	strFileVersion = strFileVersion.Mid(strFileVersion.Find(',') + 1);
	long lMonth = atol(strFileVersion);
	
	strFileVersion = strFileVersion.Mid(strFileVersion.Find(',') + 1);
	long lDay = atol(strFileVersion);
	
	strFileVersion.Format(_T("%d%02d%02d"), lYear, lMonth, lDay);
	
	return strFileVersion;
}


// 2001/9  王辰
// GetVersionFromFile 取文件的版本信息，该函数与原来关于相兼容
BOOL GetVersionFromFile(TCHAR* szFileName, VersionInfoInFile& vInfo)
{
	NewVersion nvInfo;

	if (!GetVersionFromFile(szFileName, nvInfo))
		return FALSE;
	_tcsncpy(vInfo.m_szProductName, nvInfo.m_strProductName, 
		     sizeof(vInfo.m_szProductName)/sizeof(TCHAR)-1);
	_tcsncpy(vInfo.m_szCopyRight, nvInfo.m_strLegalCopyright, 
		     sizeof(vInfo.m_szCopyRight)/sizeof(TCHAR)-1);
	_tcsncpy(vInfo.m_szVersion, nvInfo.m_strOldVersion,
		     sizeof(vInfo.m_szVersion)/sizeof(TCHAR)-1);

	return TRUE;
}


// 2001/9  王辰
//         与原来的程序兼容。需要将原来程序中的GetVerInfo删除，否则有连接错误
//         这里在第一次取版本号以后将版本号保存，防止每次都从文件中读取版本信息

TCHAR *GetVerInfoString()
{
	static TCHAR szVersion[20];
	static BOOL  bInitVer=FALSE;

	if (!bInitVer)
	{
		NewVersion nvInfo;
		TCHAR szFileName[_MAX_PATH];

		::GetModuleFileName(AfxGetInstanceHandle(), szFileName, _MAX_PATH);
		if (!GetVersionFromFile(szFileName, nvInfo))
		{
			ASSERT(FALSE);  // 取自己的版本信息读不到，这怎么会发生？？
			return NULL;
		}
		_stprintf(szVersion, _T("%-.*s"), sizeof(szVersion)-1, nvInfo.m_strOldVersion); 
//		::AfxMessageBox(szVersion);
		bInitVer=TRUE;
	}
	return szVersion;
}

BOOL GetVerInfoStruct(VersionInfoInFile &vInfoRet)
{
	static VersionInfoInFile vInfo;
	static BOOL  bInitVer=FALSE;

	if (!bInitVer)
	{
		TCHAR szFileName[_MAX_PATH];

		::GetModuleFileName(AfxGetInstanceHandle(), szFileName, _MAX_PATH);
		if (!GetVersionFromFile(szFileName, vInfo))
		{
			ASSERT(FALSE);  // 取自己的版本信息读不到，这怎么会发生？？
			return FALSE;
		}
		bInitVer=TRUE;
	}
	vInfoRet=vInfo;
	return TRUE;
}

CString GetVerInfo()
{
	TCHAR *p=GetVerInfoString();
	return p;
}

CString GetVerSpecialBuild()
{
	NewVersion nvInfo;
	TCHAR szFileName[_MAX_PATH];
	::GetModuleFileName(AfxGetInstanceHandle(), szFileName, _MAX_PATH);

	GetVersionFromFile(szFileName, nvInfo);
	return nvInfo.m_strSpecialBuild;
}

BOOL GetFullVersionInfo(NewVersion& nvInfo)
{
	TCHAR szFileName[_MAX_PATH];
	::GetModuleFileName(AfxGetInstanceHandle(), szFileName, _MAX_PATH);
	return GetVersionFromFile(szFileName, nvInfo);
}

BOOL GetVerInfo(VersionInfoInFile &vInfo)
{
	TCHAR *p=GetVerInfoString();
	if (p==NULL)
		return FALSE;
	else
	{
		_tcsncpy(vInfo.m_szVersion, p, sizeof(vInfo.m_szVersion));
		return TRUE;
	}
}

BOOL GetVersionFromBuffer(char* pBuffer, DWORD dwLength, VersionInfoInFile& vInfo)
{
	if(vInfo.m_szCopyRight[0] == '\0'||pBuffer==NULL)
	{
		if (!GetVerInfoStruct(vInfo))
			return FALSE;
	}

	if(pBuffer != NULL)
	{
		TCHAR szTmpName[_MAX_PATH];
		DWORD  dwWrite;
		_ttmpnam(szTmpName);
		HANDLE hFile = CreateFile(szTmpName, GENERIC_WRITE, FILE_SHARE_WRITE, NULL,
								CREATE_ALWAYS, 0, NULL);
		if (hFile==NULL)
			return FALSE;

		WriteFile(hFile, pBuffer, dwLength, &dwWrite, NULL);
		CloseHandle(hFile);
		if (!GetVersionFromFile(szTmpName, vInfo))
		{
			DeleteFile(szTmpName);
			return FALSE;
		}
		DeleteFile(szTmpName);
	}


	return TRUE;
}

BOOL GetVersionInfo(const TCHAR* szPath, CStringArray& vArray, int nMode)
{
	VersionInfoInFile vInfo;
//	strcpy(vInfo.m_szCopyRight, yyyVerInfo);
	TCHAR szInfo[_MAX_PATH];
	WIN32_FIND_DATA  wfData;
	HANDLE hFind = FindFirstFile(szPath, &wfData);
	if(hFind == INVALID_HANDLE_VALUE)
	{
		return FALSE;
	}
	BOOL bExist = TRUE;
	TCHAR szFileName[_MAX_PATH];
	TCHAR szFilePath[_MAX_PATH];
	_tcscpy(szFilePath, szPath);
	TCHAR* p = _tcsrchr(szFilePath, _T('\\'));
	if(p != NULL)
	{
		*(p + 1) = _T('\0');
	}
	while(bExist)
	{
		_tcscpy(szFileName, szFilePath);
		_tcscat(szFileName, wfData.cFileName);
		if(GetVersionFromFile(szFileName, vInfo))
		{
			memset(szInfo, 0, sizeof(szInfo));
			if(nMode == VI_DISPLAY)
			{
				_tcscpy(szInfo, vInfo.m_szProductName);
				_tcscat(szInfo, _T("("));
				_tcscat(szInfo, wfData.cFileName);
				_tcscat(szInfo, _T(")\t"));
				_tcscat(szInfo, vInfo.m_szVersion);
			}
			else
			{
				memcpy(szInfo, vInfo.m_szVersion, sizeof(vInfo.m_szVersion));
			}
			vArray.Add(szInfo);
		}
		bExist = FindNextFile(hFind, &wfData);
	}
	FindClose(hFind);
	return TRUE;
}

void GetAppVersionInfo(const TCHAR* szPath, CStringArray& vArray, int nMode)
{
	TCHAR szFileName[_MAX_PATH];
	TCHAR szFilePath[_MAX_PATH];
	strcpy(szFilePath, szPath);

	TCHAR* p=_tcsrchr(szFilePath, _T('\\'));
	if(p != NULL)
	{
		*(p + 1) = _T('\0');
	}
	
	_tcscpy(szFileName, szFilePath);
	_tcscat(szFileName, _T("*.exe"));
	GetVersionInfo(szFileName, vArray, nMode);
	
	_tcscpy(szFileName, szFilePath);
	_tcscat(szFileName, _T("*.dll"));
	GetVersionInfo(szFileName, vArray, nMode);
}

void GetAppVersionInfo(CStringArray& vArray, int nMode)
{
	TCHAR szFilePath[_MAX_PATH];
	GetModuleFileName(AfxGetInstanceHandle(), szFilePath, sizeof(szFilePath));
	
	GetAppVersionInfo(szFilePath, vArray, nMode);
}

/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About
#ifndef _WINDLL
class CAboutDlg : public CDialog
{
public:
	CAboutDlg();
	~CAboutDlg();

// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA
	CString		m_strProductName;
	CString		m_strCompany;
	CString		m_strTelphone;
	CListCtrl	m_ctlVerList;
	CString     m_strReg;
	CStatic*    m_pWndStatic;
// Implementation
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL OnInitDialog();
	//{{AFX_MSG(CAboutDlg)
		// No message handlers
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
	m_pWndStatic = NULL;
}

CAboutDlg::~CAboutDlg()
{
	if (m_pWndStatic)
		delete m_pWndStatic;
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	DDX_Text(pDX, AFX_IDS_APP_TITLE, m_strProductName);
	DDX_Text(pDX, IDC_Company, m_strCompany);
	DDX_Text(pDX, IDC_TELPHONE, m_strTelphone);
	DDX_Control(pDX, IDC_LIST_VER, m_ctlVerList);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
		// No message handlers
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


#ifdef _SERVER_NEED_CERT
extern BOOL AuthGetAuthCode(char *pBuf, int *pnBuf); 
extern BOOL AuthGetCertTime(BOOL);

CString GetRegInfo()
{
	CString strReg;
	char buf[256];
	if(IsBig5Region())
		strReg = "猔  絏:";
	else
		strReg = "注 册 码:";
	int nBuf = sizeof(buf);
	if (AuthGetAuthCode(buf, &nBuf))
	{
		buf[nBuf] = 0;
		strReg += buf;
	}
	else
		strReg += "E00-0000-0000-0000-0000-0000-000";


	strReg += "\r\n";

	CTime tmBegin(AuthGetCertTime(FALSE));
	CTime tmEnd(AuthGetCertTime(TRUE));

	if(IsBig5Region())
		strReg += "Τら戳: ";
	else
		strReg += "有效日期: ";
	strReg += tmBegin.Format("%Y/%m/%d");
	strReg += " - ";
	strReg += tmEnd.Format("%Y/%m/%d");
	
	return strReg;
}

#endif

BOOL CAboutDlg::OnInitDialog()
{
	m_strProductName.LoadString(AFX_IDS_APP_TITLE);
	m_strCompany.LoadString(IDC_Company);
	m_strTelphone.LoadString(IDC_TELPHONE);

	CDialog::OnInitDialog();

#ifdef _SERVER_NEED_CERT
	m_strReg = GetRegInfo();
	
	int nRegHeight = 40;

	// 取确定键的位置
	CWnd* pWnd = (CWnd*) GetDlgItem(1);
	if (pWnd)
	{
		CRect rect, rectStatic; 
		pWnd->GetWindowRect(&rect);

		// 以确定键y坐标，确定注册码的位置。
		rectStatic.top = rect.top; 	rectStatic.left = 80;
		rectStatic.right = 500;		rectStatic.bottom = rectStatic.top + nRegHeight;
		ScreenToClient(&rectStatic);

		// 显示注册码
		m_pWndStatic = new CStatic;
		m_pWndStatic->Create(m_strReg, WS_CHILD|WS_VISIBLE|SS_LEFT, 
			rectStatic, this, 0);
		CFont* pFont = pWnd->GetFont();
		m_pWndStatic->SetFont(pFont);

		// 将确定键往下移动
		rect.top += nRegHeight;
		rect.bottom += nRegHeight;
		ScreenToClient(&rect);
		pWnd->MoveWindow(&rect);

		// 将对话框窗口变大
		GetWindowRect(&rect);
		rect.bottom += nRegHeight;
		ScreenToClient(&rect);
		MoveWindow(&rect);
	}
#endif

	CStringArray sArray;
	
	GetAppVersionInfo(sArray, VI_DISPLAY);
	
	CRect rect;	
	m_ctlVerList.GetClientRect(&rect);

	TCHAR szFileName[_MAX_PATH];
	if(IsBig5Region())
		_tcscpy(szFileName, _T("祘嘿  "));
	else
		_tcscpy(szFileName, _T("程序名称  "));
	int nWidth = m_ctlVerList.GetStringWidth(szFileName);

	LV_COLUMN col;
	col.mask = LVCF_FMT | LVCF_SUBITEM | LVCF_TEXT | LVCF_WIDTH;
	col.fmt  = LVCFMT_LEFT;
	col.pszText = szFileName;
	col.cx   = rect.right - nWidth;
	col.iSubItem = 0;
	m_ctlVerList.InsertColumn(0, &col);

	if(IsBig5Region())
		_tcscpy(szFileName, _T("セ腹"));
	else
		_tcscpy(szFileName, _T("版本号"));
	col.pszText = szFileName;
	col.cx   = nWidth;
	col.iSubItem = 1;
	m_ctlVerList.InsertColumn(1, &col);

	TCHAR szBuf[256];
	LV_ITEM item;
	for(int i = 0; i < sArray.GetSize(); i++)
	{
		_tcscpy(szBuf, sArray[i]);
		TCHAR* p = _tcstok(szBuf, _T("\t"));
		if(p)
		{
			item.iItem = i;
			item.mask     = LVIF_TEXT;
			item.iSubItem = 0;
			item.pszText  = p;
			item.iItem    = m_ctlVerList.InsertItem(&item);
			
			p = _tcstok(NULL, _T("\t"));
			if(p)
			{
				p += 3;
				item.iSubItem = 1;
				item.pszText  = p;
				m_ctlVerList.SetItem(&item);
			}
		}
	}
	CenterWindow();
	return TRUE;
}

void yyyOnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}
#endif

char *GetSectionNames(const char *szFrom)
{
	char *pBuf;
	DWORD nBuf, dwSize;

	nBuf = 512;
	while (TRUE)
	{
		pBuf = new char [nBuf];
		if (pBuf == NULL)
			return NULL;

		dwSize = ::GetPrivateProfileSectionNames(pBuf, nBuf, szFrom);
		if (dwSize == 0)
			return NULL;
		else if (dwSize == nBuf - 2)
		{
			nBuf = nBuf * 2;
			delete [] pBuf;
		}
		else
			break;
	}

	return pBuf;
}

char *GetSection(const char *szFrom, const char *szSection)
{
	char *pBuf;
	DWORD nBuf, dwSize;

	nBuf = 512;
	while (TRUE)
	{
		pBuf = new char [nBuf];
		if (pBuf == NULL)
			return NULL;

		dwSize = ::GetPrivateProfileSection(szSection, pBuf, nBuf, szFrom);
		if (dwSize == 0)
			return NULL;
		else if (dwSize == nBuf - 2)
		{
			nBuf = nBuf * 2;
			delete [] pBuf;
		}
		else
			break;
	}

	return pBuf;
}


void CopyIniFile(const char *szFrom, const char *szTo)
{
	char *pSections;
	char *pKeys;
	char *pKey, *pVal;
	CString strLine;
	int nIniPos = 0;
	

	if ((pSections = GetSectionNames(szFrom)) == NULL)
		return;

	char *p = pSections;
	while (1)
	{
		if (*p == '\0')
			break;

		if ((pKeys = GetSection(szFrom, p)) == NULL)
			continue;

		char *q = pKeys;
		while (1)
		{
			if (*q == '\0')
				break;

			pKey = q;
			q = q + strlen(q) + 1;

			pVal = strchr(pKey, '=');
			if (pVal != NULL)
			{
				*pVal++ = '\0';
				::WritePrivateProfileString(p, pKey, pVal, szTo);
			}

		}
		delete [] pKeys;

		p = p + strlen(p) + 1;
	} ;

	delete [] pSections;
}
