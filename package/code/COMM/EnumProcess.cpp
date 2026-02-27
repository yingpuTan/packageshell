// EnumProcess.cpp: implementation of the CEnumThread class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "EnumProcess.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//
// 判断是不是支持PSAPI
//
//static BOOL IsPsapiSupported()
//{
//	BOOL bResult = FALSE;
//	HMODULE hModPSAPI = NULL;
//	
//	hModPSAPI = ::LoadLibrary("PSAPI.DLL");
//	bResult = (NULL != hModPSAPI);
//	if (NULL != hModPSAPI)
//		::FreeLibrary(hModPSAPI);
//	return bResult;


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
PFNENUMPROCESSES				CEnumProcess::m_pfnEnumProcesses = NULL;
PFNENUMPROCESSMODULES			CEnumProcess::m_pfnEnumProcessModules = NULL;
PFNGETMODULEBASENAME			CEnumProcess::m_pfnGetModuleBaseName = NULL;
PFNGETMODULEFILENAMEEX			CEnumProcess::m_pfnGetModuleFileNameEx = NULL;
PFNGETMODULEINFORMATION			CEnumProcess::m_pfnGetModuleInformation = NULL;

PFNCREATETOOLHELP32SNAPSHOT		CEnumProcess::m_pfnCreateToolhelp32Snapshot = NULL;
PFNPROCESS32FIRST				CEnumProcess::m_pfnProcess32First = NULL;
PFNPROCESS32NEXT				CEnumProcess::m_pfnProcess32Next = NULL;
PFNMODULE32FIRST				CEnumProcess::m_pfnModule32First = NULL;
PFNMODULE32NEXT					CEnumProcess::m_pfnModule32Next = NULL;
PFNTHREAD32FIRST				CEnumProcess::m_pfnThread32First = NULL;
PFNTHREAD32NEXT					CEnumProcess::m_pfnThread32Next = NULL;

CEnumProcess::CEnumProcess()
{

}

CEnumProcess::~CEnumProcess()
{

}

BOOL CEnumProcess::GetToolhelpEntry()
{
	BOOL bResult = TRUE;
	HMODULE hModToolHelp;
	char *pKernel = DecodeChar(gc_szKernel,__countof(gc_szKernel));
	hModToolHelp = ::GetModuleHandle(pKernel);
	delete []pKernel;
	if (NULL != hModToolHelp)
	{
		char *pCreateToolhelp = DecodeChar(gc_szToolhelp,__countof(gc_szToolhelp));
		m_pfnCreateToolhelp32Snapshot = (PFNCREATETOOLHELP32SNAPSHOT)::GetProcAddress(hModToolHelp, pCreateToolhelp);
		delete []pCreateToolhelp;
		
		char *pProcess32First = DecodeChar(gc_szProcess32First,__countof(gc_szProcess32First));
		m_pfnProcess32First = (PFNPROCESS32FIRST)::GetProcAddress(hModToolHelp, pProcess32First);
		delete []pProcess32First;
		
		char *pProcess32Next = DecodeChar(gc_szProcess32Next,__countof(gc_szProcess32Next));
		m_pfnProcess32Next = (PFNPROCESS32NEXT)::GetProcAddress(hModToolHelp, pProcess32Next);
		delete []pProcess32Next;
		
		char *pModule32First = DecodeChar(gc_szModule32First,__countof(gc_szModule32First));
		m_pfnModule32First = (PFNMODULE32FIRST)::GetProcAddress(hModToolHelp, pModule32First);
		delete []pModule32First;
		
		char *pModule32Next = DecodeChar(gc_szModule32Next,__countof(gc_szModule32Next));
		m_pfnModule32Next = (PFNMODULE32NEXT)::GetProcAddress(hModToolHelp, pModule32Next);
		delete []pModule32Next;
		
		char *pThread32First = DecodeChar(gc_szThread32First,__countof(gc_szThread32First));
		m_pfnThread32First = (PFNTHREAD32FIRST)::GetProcAddress(hModToolHelp, pThread32First);
		delete []pThread32First;
		
		char *pThread32Next = DecodeChar(gc_szThread32Next,__countof(gc_szThread32Next));
		m_pfnThread32Next = (PFNTHREAD32NEXT)::GetProcAddress(hModToolHelp, pThread32Next);
		delete []pThread32Next;
	}
	bResult = m_pfnCreateToolhelp32Snapshot && m_pfnProcess32First && m_pfnProcess32Next &&
				m_pfnModule32First && m_pfnModule32Next && m_pfnThread32First && m_pfnThread32Next;

	return bResult;
}

void CEnumProcess::GetProcess(CMapStringToString& mapProcessID, CStringList* pListWhiteName/* = NULL*/)
{
	mapProcessID.RemoveAll();
	if(m_pfnCreateToolhelp32Snapshot == NULL)
	{
		GetToolhelpEntry();
	}

	if(m_pfnCreateToolhelp32Snapshot == NULL)
		return;
	if(m_pfnProcess32First == NULL)
		return;
	if(m_pfnProcess32Next == NULL)
		return;

	HANDLE hProcessSnap = NULL;
	hProcessSnap = m_pfnCreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if(hProcessSnap == INVALID_HANDLE_VALUE)
		return;

	CString strExeFile;
	PROCESSENTRY32 processEntry = {0};
	processEntry.dwSize = sizeof(PROCESSENTRY32);
	m_pfnProcess32First(hProcessSnap, &processEntry);
	do {
		strExeFile = processEntry.szExeFile;
		strExeFile = strExeFile.Mid(strExeFile.ReverseFind('\\')+1);
		if(pListWhiteName && !pListWhiteName->IsEmpty())
		{
			POSITION pos = pListWhiteName->Find(strExeFile);
			if(pos)
			{
				CString strValue = pListWhiteName->GetAt(pos);
				if(strValue.CompareNoCase(strExeFile) == 0)
				{
					continue;
				}
			}
		}
		CString strPID;
		strPID.Format("%d", processEntry.th32ProcessID);
		mapProcessID.SetAt(strPID, strExeFile);
	}while(m_pfnProcess32Next(hProcessSnap, &processEntry));
}

void CEnumProcess::GetModules(DWORD dwProcessID, CDWordArray& ayModuleID)
{
	ayModuleID.RemoveAll();
	if(m_pfnCreateToolhelp32Snapshot == NULL)
	{
		GetToolhelpEntry();
	}
	
	if(m_pfnCreateToolhelp32Snapshot == NULL)
		return;
	if(m_pfnModule32First == NULL)
		return;
	if(m_pfnModule32Next == NULL)
		return;
	
	HANDLE hModuleSnap = NULL;
	hModuleSnap = m_pfnCreateToolhelp32Snapshot(TH32CS_SNAPMODULE, dwProcessID);
	if(hModuleSnap == INVALID_HANDLE_VALUE)
		return;
	
	MODULEENTRY32 moduleEntry = {0};
	moduleEntry.dwSize = sizeof(MODULEENTRY32);
	m_pfnModule32First(hModuleSnap, &moduleEntry);
	do {
		ayModuleID.Add(moduleEntry.th32ModuleID);
	} while(m_pfnModule32Next(hModuleSnap, &moduleEntry));
}

void CEnumProcess::GetThreads(DWORD dwProcessID,CDWordArray &ayThreadID)
{
	ayThreadID.RemoveAll();
	if(m_pfnCreateToolhelp32Snapshot == NULL)
	{
		GetToolhelpEntry();
	}
	
	if(m_pfnCreateToolhelp32Snapshot == NULL)
		return;
	if(m_pfnThread32First == NULL)
		return;
	if(m_pfnThread32Next == NULL)
		return;

	HANDLE hThreadSnap = NULL; 
	hThreadSnap = m_pfnCreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0); 
	if(hThreadSnap == INVALID_HANDLE_VALUE) 
		return; 

	THREADENTRY32	threadEntry = {0};
	threadEntry.dwSize = sizeof(THREADENTRY32); 
	m_pfnThread32First(hThreadSnap, &threadEntry);
	do {
		if(threadEntry.th32OwnerProcessID == dwProcessID)
		{
			ayThreadID.Add(threadEntry.th32ThreadID);
		}
	}
	while(m_pfnThread32Next(hThreadSnap, &threadEntry));
}

void CEnumProcess::GetModuleEntry(DWORD dwProcessID, LPCTSTR lpszName, MODULEENTRY32& moduleEntry)
{
//	if(m_pfnEnumProcesses == NULL)
//	{
//		GetPsapiEntry();
//	}
//	if(m_pfnEnumProcesses != NULL)
//	{
//		HANDLE hProcess = ::OpenProcess(PROCESS_ALL_ACCESS, TRUE, dwProcessID);
//		HMODULE hModules[MAX_MODULES_COUNT];
//		DWORD cbNeeded;
//		if(m_pfnEnumProcessModules(hProcess, hModules, sizeof(hModules), &cbNeeded))
//		{
//			for ( int i = 0; i < (cbNeeded / sizeof(HMODULE)); i++ )
//			{
//				char szModName[MAX_PATH];
//				
//				if ( m_pfnGetModuleBaseName( hProcess, hModules[i], szModName,sizeof(szModName)))
//				{
//					CString strModName = szModName;
//					if(strModName.CompareNoCase(lpszName) == 0)
//					{
//						MODULEINFO modinfo;					
//						m_pfnGetModuleInformation(hProcess, hModules[i], &modinfo, sizeof(modinfo));
//						MODULEENTRY32* pEntry = (MODULEENTRY32*)modinfo.EntryPoint;
//						break;
//					}
//				}
//			}
//		}
//	}
//	else
	{
		if(m_pfnCreateToolhelp32Snapshot == NULL)
		{
			GetToolhelpEntry();
		}
		
		if(m_pfnCreateToolhelp32Snapshot == NULL)
			return;
		if(m_pfnModule32First == NULL)
			return;
		if(m_pfnModule32Next == NULL)
			return;
		
		HANDLE hModuleSnap = NULL;
		hModuleSnap = m_pfnCreateToolhelp32Snapshot(TH32CS_SNAPMODULE, dwProcessID);
		if(hModuleSnap == INVALID_HANDLE_VALUE)
			return;

		m_pfnModule32First(hModuleSnap, &moduleEntry);
		do {
			CString strModule = moduleEntry.szModule;
			if(strModule.CompareNoCase(lpszName) == 0)
			{
				break;
			}
//			memset(&moduleEntry, 0, sizeof(MODULEENTRY32));
		} while(m_pfnModule32Next(hModuleSnap, &moduleEntry));
	}
}

void CEnumProcess::GetModuleAddress(DWORD dwProcessID, LPCTSTR lpszName, BYTE*& byteBaseAddress, DWORD& wSize)
{	
	if(m_pfnEnumProcesses == NULL)
	{
		GetPsapiEntry();
	}
	if(m_pfnEnumProcesses != NULL)
	{
		HANDLE hProcess = ::OpenProcess(PROCESS_ALL_ACCESS, TRUE, dwProcessID);
		HMODULE hModules[MAX_MODULES_COUNT];
		DWORD cbNeeded;
		if(m_pfnEnumProcessModules(hProcess, hModules, sizeof(hModules), &cbNeeded))
		{
			for (UINT i = 0; i < (cbNeeded / sizeof(HMODULE)); i++ )
			{
				char szModName[MAX_PATH];
				
				if ( m_pfnGetModuleBaseName( hProcess, hModules[i], szModName,sizeof(szModName)))
				{
					CString strModName = szModName;
					if(strModName.CompareNoCase(lpszName) == 0)
					{
						MODULEINFO modinfo;					
						m_pfnGetModuleInformation(hProcess, hModules[i], &modinfo, sizeof(modinfo));
						byteBaseAddress = (PBYTE)modinfo.lpBaseOfDll;
						wSize = modinfo.SizeOfImage;
						break;
					}
				}
			}
		}
	}
	else
	{
		MODULEENTRY32 moduleEntry = {0};
		moduleEntry.dwSize = sizeof(MODULEENTRY32);
		
		GetModuleEntry(dwProcessID, lpszName, moduleEntry);
		
		byteBaseAddress = moduleEntry.modBaseAddr;
		wSize = moduleEntry.modBaseSize;
	}
}

static TCHAR szPath[_MAX_PATH];
TCHAR* CEnumProcess::GetModulePath(DWORD dwProcessID, LPCTSTR lpszName)
{
	memset(szPath, 0, _MAX_PATH);
	
	MODULEENTRY32 moduleEntry = {0};
	moduleEntry.dwSize = sizeof(MODULEENTRY32);

	GetModuleEntry(dwProcessID, lpszName, moduleEntry);

	CString strExePath = moduleEntry.szExePath;
	memcpy(szPath, moduleEntry.szExePath, strExePath.GetLength());

	return szPath;
}
//
// 需要使用PSAPI.DLL的函数
//
BOOL CEnumProcess::GetPsapiEntry()
{
	BOOL bResult = FALSE;
    HMODULE hPsapiModule = NULL;

	char* pszPsapi = DecodeChar(gc_szPsapi, __countof(gc_szPsapi));
	hPsapiModule = ::LoadLibrary(pszPsapi);
	
    if(hPsapiModule != NULL)
	{
		char* pszEnumProcesses = DecodeChar(gc_szEnumProcesses, __countof(gc_szEnumProcesses));
		m_pfnEnumProcesses = (PFNENUMPROCESSES)::GetProcAddress(hPsapiModule, pszEnumProcesses);

		char* pszEnumProcessModules = DecodeChar(gc_szEnumProcessModules, __countof(gc_szEnumProcessModules));
		m_pfnEnumProcessModules = (PFNENUMPROCESSMODULES)::GetProcAddress(hPsapiModule, pszEnumProcessModules);

		char* pszGetModuleBaseName = DecodeChar(gc_szGetModuleBaseName, __countof(gc_szGetModuleBaseName));
		m_pfnGetModuleBaseName = (PFNGETMODULEBASENAME)::GetProcAddress(hPsapiModule, pszGetModuleBaseName);
		
		char* pszGetModuleFileNameEx = DecodeChar(gc_szGetModuleFileNameEx, __countof(gc_szGetModuleFileNameEx));
		m_pfnGetModuleFileNameEx = (PFNGETMODULEFILENAMEEX)::GetProcAddress(hPsapiModule, pszGetModuleFileNameEx);

		char* pszGetModuleInformation = DecodeChar(gc_szGetModuleInformation, __countof(gc_szGetModuleInformation));
		m_pfnGetModuleInformation = (PFNGETMODULEINFORMATION)::GetProcAddress(hPsapiModule, pszGetModuleInformation);
	}
	bResult = m_pfnEnumProcesses && m_pfnEnumProcessModules && m_pfnGetModuleFileNameEx;

	return bResult;
}
