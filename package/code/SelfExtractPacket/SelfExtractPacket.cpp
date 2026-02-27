// SelfExtractPacket.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "SelfExtractPacket.h"
#include "SelfExtractPacketDlg.h"
#include "EnumProcess.h"
#include "process.h"
#include <share.h>
#include <io.h>
#include "../include/DbgHelp.h"
#include "Utilities.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define MAX_WAIT_TIME 3000
LONG ReadDataFromRes(PBYTE pData, LPSTR szResourceName, HMODULE hModule/* = NULL*/, LPSTR szResourceType/* = RT_HTML*/)
{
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
	if(pData == NULL)
	{
		return dwSize;
	}
	// 资源加锁
	PBYTE pSrc = (PBYTE)LockResource(hResData);
	if (!pSrc)
	{
		FreeResource(hResData);
		return -1;
	};
	// 复制数据
	CopyMemory(pData,pSrc,dwSize);
	// 释放资源
	FreeResource(hResData);
	return dwSize;
}

LONG GetDataFromRes(PBYTE pData,UINT nIDResource, HMODULE hModule/* = NULL*/)
{
	// 将资源ID转成资源名称
	LPSTR szResourceName = MAKEINTRESOURCE(LOWORD(nIDResource));
	
	// 资源的类型
	LPSTR szResourceType = "BIN_DATA";
	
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
	if(pData == NULL)
	{
		return dwSize;
	}
	// 资源加锁
	PBYTE pSrc = (PBYTE)LockResource(hResData);
	if (!pSrc)
	{
		FreeResource(hResData);
		return -1;
	};
	// 复制数据
	CopyMemory(pData,pSrc,dwSize);
	// 释放资源
	FreeResource(hResData);
	return dwSize;
}

CString GetModuleFileNameEx()
{
	TCHAR szPath[MAX_PATH];
	GetModuleFileName(AfxGetInstanceHandle(), szPath, sizeof(szPath));

	return CString(szPath);
}

CString GetModuleOtherName(CString strExt/* = ""*/)
{
	CString strPath = GetModuleFileNameEx();
	if(strExt.IsEmpty())
		return strPath;

	return strPath.Left(strPath.ReverseFind('.') + 1) + strExt;
}

CString GetModulePath()
{
	CString strPath = GetModuleFileNameEx();

	return strPath.Left(strPath.ReverseFind('\\') + 1);
}
BOOL CSelfExtractPacketApp::CheckIsOneInstance()
{
	TCHAR szFileName[MAX_PATH];
	::GetModuleFileName(NULL, szFileName, MAX_PATH);
	CString strFileName = szFileName;
	strFileName.Replace('\\', '_');
	
	HANDLE hMutex = ::OpenMutex(MUTEX_MODIFY_STATE, FALSE, strFileName);
	if (hMutex)
	{
		::CloseHandle(hMutex);
		return TRUE;
	}
	
	m_hMutex = ::CreateMutex(NULL, TRUE, strFileName);
	return FALSE;
}

/////////////////////////////////////////////////////////////////////////////
// CSelfExtractPacketApp

BEGIN_MESSAGE_MAP(CSelfExtractPacketApp, CWinApp)
	//{{AFX_MSG_MAP(CSelfExtractPacketApp)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSelfExtractPacketApp construction

CSelfExtractPacketApp::CSelfExtractPacketApp()
{
	m_hMutex = NULL;
}
CSelfExtractPacketApp::~CSelfExtractPacketApp()
{
	if (m_hMutex != NULL)
	{
		CloseHandle(m_hMutex);
		m_hMutex = NULL;
	}	
}
/////////////////////////////////////////////////////////////////////////////
// The one and only CSelfExtractPacketApp object

CSelfExtractPacketApp theApp;

CSelfExtractPacketApp* GetSxpApp()
{
	return &theApp;
}
void CSelfExtractPacketApp::InitMfcEnv()
{
#ifndef _DEBUG
	CString strTestFlag;
	strTestFlag.LoadString(IDS_TEST_VERSION);
	if (strTestFlag == _T("T"))
	{
		::MessageBox(NULL, _T("此程序是测试程序，不要发布使用！"), _T("自解压包程序"), MB_OK);
	}
#endif
	
	AfxEnableControlContainer();
	
#ifdef _AFXDLL
	Enable3dControls();			// Call this when using MFC in a shared DLL
#else
	Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif
}
////////////////////////////////////////////////////////IDS_EXECUTE_NAME/////////////////////
// CSelfExtractPacketApp initialization
BOOL CSelfExtractPacketApp::ParseIniFile()
{
	CString strProfileID;
	strProfileID.LoadString(IDS_PROFILE_ID);
	int nProfileID = atol(strProfileID);
	if(nProfileID <= 0)
		return FALSE;
	
	BYTE* pszData = NULL;
	long lSize = 0;
	lSize = GetDataFromRes(pszData, nProfileID);
	if(lSize > 0)
	{
		pszData = new BYTE[lSize + 1];
		memset(pszData, 0, lSize+1);
		long lSize2 = GetDataFromRes(pszData, nProfileID);
		if(lSize2 == lSize)
		{
			m_profile.init_dic((const char*)pszData, lSize);
		}
		delete[] pszData;
		pszData = NULL;
	}
	
	return TRUE;
}

CString GetCurrentTickCount()
{
	CString strDumpTime;
	strDumpTime.Format(_T("%d"), CTime::GetCurrentTime().GetTickCount());	
	return strDumpTime;
}

LONG WINAPI CSelfExtractPacketApp::WheatyUnhandledExceptionFilter(PEXCEPTION_POINTERS pExceptionInfo )
{
	try
	{
		//获取客户端路径
		CString strCrashTime = GetCurrentTickCount();
		TCHAR szPath[_MAX_PATH] = {0};
		DWORD dwSize = GetModuleFileName(NULL, szPath, _MAX_PATH);
		for (int i = dwSize - 1; i >= 0; --i)
		{
			if (szPath[i] == '\\' )
			{
				szPath[i] = '\0';
				break;
			}
		}
		 
		//获取用户名
		CString strVersion, strUser;
		UserConfig userCfg = CUtility::GetLocalConfig();
		if (userCfg.find("curuser") != userCfg.end())
		{
			strUser = userCfg["curuser"].c_str();
		}

		//获取版本号
		userCfg = CUtility::GetLocalConfig(EXT_PATH);	
		if (userCfg.find("version") != userCfg.end())
		{
			strVersion = userCfg["version"].c_str();
		}
		
		//写入崩溃txt，用于上传elk，上传逻辑在主程序中
		CString strDumpTxt;
		strDumpTxt.Format(_T("\\exception\\update_%s_%s_%s.txt"), strCrashTime, strVersion, strUser);
		userCfg.clear();
		userCfg["curuser"] = strUser.GetBuffer(0);
		userCfg["version"] = strVersion.GetBuffer(0);
		userCfg["msg"] = "auto update crash, You can see the details from dmps!";
		CUtility::SetLocalConfig(userCfg, strDumpTxt.GetBuffer(0));
		strUser.ReleaseBuffer();
		strVersion.ReleaseBuffer();
		strDumpTxt.ReleaseBuffer();
		
		//写入崩溃dump，用于上传邮件，上传逻辑在主程序中
		CString strDumpFile;
		strDumpFile.Format(_T("%s\\exception\\update_%s_%s_%s.dmp"), szPath, strCrashTime, strVersion, strUser);
		HANDLE hFile = CreateFile(strDumpFile, GENERIC_READ | GENERIC_WRITE, 0, NULL,
			CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
		if(hFile != NULL && hFile != INVALID_HANDLE_VALUE)
		{
			MINIDUMP_EXCEPTION_INFORMATION dumpSrc;
			dumpSrc.ThreadId = GetCurrentThreadId();
			dumpSrc.ExceptionPointers = pExceptionInfo;
			dumpSrc.ClientPointers = NULL;
			MINIDUMP_TYPE dumpType = MiniDumpNormal;
			
			MiniDumpWriteDump(GetCurrentProcess(), GetCurrentProcessId(), hFile, dumpType, 
				(pExceptionInfo != NULL) ? &dumpSrc : 0, 0, NULL);
			
			CloseHandle(hFile);
		}

		MessageBox(NULL, _T("程序升级异常，请重新启动"), _T("异常提示"), 0);
	}
	catch (...)
	{
		OutputDebugString(_T("exception in WheatyExceptionReport::WheatyUnhandledExceptionFilter"));
	}
	
#ifdef _DEBUG
	//调用外部调试器
	if ( m_previousFilter )
		return m_previousFilter( pExceptionInfo );
#endif
	
#ifdef _DEBUG	
	return EXCEPTION_CONTINUE_SEARCH;
#else
	return EXCEPTION_EXECUTE_HANDLER;
#endif
}

BOOL CSelfExtractPacketApp::InitInstance()
{
	//设置记录dump回调
	::SetUnhandledExceptionFilter(WheatyUnhandledExceptionFilter);

	if (CheckIsOneInstance())
		return FALSE;
	InitMfcEnv();

	m_strCmdLine = m_lpCmdLine;
	if (!KillExeProcess())
		return FALSE;
	if (!ParseIniFile())
		return FALSE;

	CSelfExtractPacketDlg dlg;
	m_pMainWnd = &dlg;
	int nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with OK
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: Place code here to handle when the dialog is
		//  dismissed with Cancel
	}

	return FALSE;
}

CString CSelfExtractPacketApp::GetProfileString( LPCTSTR lpszSection, LPCTSTR lpszEntry, LPCTSTR lpszDefault/* = NULL*/ )
{
	return m_profile.get_data(lpszSection, lpszEntry, lpszDefault);
}

BOOL CSelfExtractPacketApp::WriteProfileString( LPCTSTR lpszSection, LPCTSTR lpszEntry, LPCTSTR lpszValue )
{
	m_profile.set_data(lpszSection, lpszEntry, lpszValue);
	return TRUE;
}

UINT CSelfExtractPacketApp::GetProfileInt( LPCTSTR lpszSection, LPCTSTR lpszEntry, int nDefault )
{
	CString strDefault;
	strDefault.Format(_T("%d"), nDefault);
	CString strValue = GetProfileString(lpszSection, lpszEntry, strDefault);
	return atol(strValue);
}

BOOL CSelfExtractPacketApp::WriteProfileInt( LPCTSTR lpszSection, LPCTSTR lpszEntry, int nValue )
{
	CString strValue;
	strValue.Format(_T("%d"), nValue);
	return WriteProfileString(lpszSection, lpszEntry, strValue);
}

// 是不是Win9x操作系统
//
BOOL IsOSWin9x()
{
	OSVERSIONINFO osvi;
	osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
	GetVersionEx(&osvi);
	if (osvi.dwPlatformId != VER_PLATFORM_WIN32_WINDOWS)
	{
		// not win9x
		return FALSE;
	}
	return TRUE;
}

void CSelfExtractPacketApp::RunExe()
{
	CString strCmdLine;
	TCHAR szPathOrig[_MAX_PATH];
	GetModuleFileName(NULL, szPathOrig, _MAX_PATH);
	
	CString strPathOrig(szPathOrig);
	CString strDirectory = strPathOrig.Left(strPathOrig.ReverseFind('\\') + 1);
	CString strDirectExe = "";
	strDirectExe.LoadString(IDS_EXECUTE_NAME);
	strDirectExe = strDirectory + strDirectExe;
	strCmdLine.Format(_T("\"%s\" %s"), strDirectExe, m_strCmdLine);

	execl((LPCTSTR)strDirectExe, (LPCTSTR)strCmdLine, NULL);
//	::ShellExecute(NULL, NULL, strDirectExe, m_strCmdLine, strDirectory, SW_SHOWNORMAL);
}

int CSelfExtractPacketApp::UpdateModuleFile(BOOL bExit)
{
	int nRet = -1;
	if (bExit)
	{
		RunExe();	
		Sleep(1000);
		ExitProcess(-1);
	}
	return nRet;	
}
void CSelfExtractPacketApp::RenameSelfExtractFile()
{
	TCHAR szFilePath[MAX_PATH];
	GetModuleFileName(NULL, szFilePath, MAX_PATH);
	CString strOrignPath = szFilePath;
	CString strNewPath = strOrignPath.Left(strOrignPath.ReverseFind('.') + 1) + _T("tmp");
	if (_taccess(strNewPath, 0) == 0)
	{
		DeleteFile(strNewPath);
	}
	
	rename(strOrignPath, strNewPath);
}
BOOL CSelfExtractPacketApp::RollBackFiles()
{
	int nRet = -1;
	CFile file;
	CString strFileName = GetModuleOtherName();

	CFileFind fileFind;
	if(!fileFind.FindFile(strFileName))
	{
		return nRet;
	}

	HANDLE hFile = NULL;
	HANDLE hProcessOrig = NULL;
	TCHAR szCmdLine[512];
	TCHAR szPathOrig[_MAX_PATH], szPathClone[_MAX_PATH];
	GetModuleFileName(NULL, szPathOrig, _MAX_PATH);

	if(IsOSWin9x())
	{
		GetTempPath(_MAX_PATH, szPathClone);
		GetTempFileName(szPathClone, _T("Del"), 0, szPathClone); 
		CopyFile(szPathOrig, szPathClone, FALSE);
		
		hFile = CreateFile(szPathClone, 0, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_FLAG_DELETE_ON_CLOSE, NULL);
		hProcessOrig = OpenProcess(SYNCHRONIZE, TRUE, GetCurrentProcessId());
		
		wsprintf(szCmdLine, _T("\"%s\" %d|%s|%s|%s"), 
			szPathClone, hProcessOrig, szPathOrig, strFileName, m_strCmdLine);

		STARTUPINFO si;
		GetStartupInfo(&si);
		
		PROCESS_INFORMATION pi;
		CreateProcess(NULL, szCmdLine, NULL, NULL, TRUE, 0, NULL, NULL, &si, &pi);
	}
	else
	{
		CString strPathOrig(szPathOrig);
		CString strPathTemp = strPathOrig.Left(strPathOrig.ReverseFind('.') + 1) + "tmp";
		CString strPathBack = strPathOrig.Left(strPathOrig.ReverseFind('.') + 1) + "bak";
		
		DeleteFile(strPathTemp);
		rename(strPathOrig, strPathTemp);
		rename(strPathBack, strPathOrig);
		
		wsprintf(szCmdLine, _T("\"%s\" %s"), strPathOrig, m_strCmdLine);

		CString strDirectory = strPathOrig.Left(strPathOrig.ReverseFind('\\') + 1);
		::ShellExecute(NULL, NULL, strPathOrig, m_strCmdLine, strDirectory, SW_SHOWNORMAL);	
	}
	
	Sleep(1000);
	if(IsOSWin9x())
	{
		CloseHandle(hProcessOrig);
		CloseHandle(hFile);
	}
	
	ExitProcess(-1);
	return nRet;	
}
BOOL CSelfExtractPacketApp::KillExeProcess()
{
	BOOL bRet = TRUE;
	
	CString strXdProcessId = GetProcessID(PROCESSID);
	DWORD dwXdProcessId = atoi(strXdProcessId);
	HANDLE hXdProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, dwXdProcessId);
	if (hXdProcess != NULL)
	{
		DWORD dwFlag = WaitForSingleObject(hXdProcess, MAX_WAIT_TIME);
		if (dwFlag == WAIT_TIMEOUT)
		{
			TerminateProcess(hXdProcess, 1);
		}
		
		dwFlag = WaitForSingleObject(hXdProcess, MAX_WAIT_TIME);
		if (dwFlag == WAIT_TIMEOUT)
		{
			bRet = FALSE;
		}
		else
		{
			bRet = TRUE;
		}
		
		CloseHandle(hXdProcess);
	}
	
	return bRet;
}

CString CSelfExtractPacketApp::GetProcessID(CString strKey)
{
	CString strProcessID;
	CString strCmd = m_lpCmdLine;
	CRegExp regExp(_T("xdprocess=(.*);xdCmdLine=(.*)"));
	BOOL bMatch = regExp.Exec(strCmd);
	if (!bMatch)
		return strProcessID;
	
	int nIndex = 1;
	while(true)
	{
		CString strValue = regExp.GetMatch(nIndex);
		if (strValue.IsEmpty())
			break;
		
		if (strValue.Find(strKey) >= 0)
		{
			int nLength = strValue.GetLength() - strKey.GetLength();
			strProcessID = strValue.Right(nLength);
			break;
		}

		nIndex++;
	}

	return strProcessID;
}
