// SelfExtractPacket.h : main header file for the SELFEXTRACTPACKET application
//

#if !defined(AFX_SELFEXTRACTPACKET_H__18E03B7B_47F2_418E_9FE5_B7975B646122__INCLUDED_)
#define AFX_SELFEXTRACTPACKET_H__18E03B7B_47F2_418E_9FE5_B7975B646122__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols
#include "..\comm\multilang.h"


/////////////////////////////////////////////////////////////////////////////
// CSelfExtractPacketApp:
// See SelfExtractPacket.cpp for the implementation of this class
//

#define PROCESSID _T("QuantProcessId=")

class CSelfExtractPacketApp : public CWinApp
{
public:
	enum emCmdKey
	{
		em_xd_process_id = 1,
			em_xd_process_cmd,
	};
	CSelfExtractPacketApp();
	virtual ~CSelfExtractPacketApp();
protected:
	Inifile m_profile;
	std::map<int, CString> m_mapCmd;
	CString m_strCmdLine;
	HANDLE m_hMutex;
	static LPTOP_LEVEL_EXCEPTION_FILTER m_previousFilter;
// Overrides
public:
	virtual CString GetProfileString( LPCTSTR lpszSection, LPCTSTR lpszEntry, LPCTSTR lpszDefault = NULL );
	virtual BOOL WriteProfileString( LPCTSTR lpszSection, LPCTSTR lpszEntry, LPCTSTR lpszValue );
	
	virtual UINT GetProfileInt( LPCTSTR lpszSection, LPCTSTR lpszEntry, int nDefault );
	virtual BOOL WriteProfileInt( LPCTSTR lpszSection, LPCTSTR lpszEntry, int nValue );
	static LONG WINAPI WheatyUnhandledExceptionFilter(PEXCEPTION_POINTERS pExceptionInfo );
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSelfExtractPacketApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

	
// Implementation
	Inifile* GetProfile(){return &m_profile;}
	int UpdateModuleFile(BOOL bExit = TRUE);
	BOOL RollBackFiles();
	BOOL CheckIsOneInstance();
	BOOL KillExeProcess();
	CString GetProcessID(CString strKey);
	void InitMfcEnv();
	BOOL ParseIniFile();
	void RunExe();
	void RenameSelfExtractFile();
	//{{AFX_MSG(CSelfExtractPacketApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

LONG GetDataFromRes(PBYTE pData,UINT nIDResource, HMODULE hModule = NULL);
LONG ReadDataFromRes(PBYTE pData, LPSTR szResourceName, HMODULE hModule = NULL, LPSTR szResourceType = RT_HTML);
CSelfExtractPacketApp* GetSxpApp();

CString GetModuleFileNameEx();
CString GetModuleOtherName(CString strExt = "");
CString GetModulePath();

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SELFEXTRACTPACKET_H__18E03B7B_47F2_418E_9FE5_B7975B646122__INCLUDED_)
