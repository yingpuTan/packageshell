// EnumProcess.h: interface for the CEnumThread class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_ENUMPROCES_H__A520D210_E2BF_4BAC_B893_7EF0566803BB__INCLUDED_)
#define AFX_ENUMPROCESS_H__A520D210_E2BF_4BAC_B893_7EF0566803BB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include <tlhelp32.h>

#define		MAX_PROCESS_COUNT	1024
#define		MAX_MODULES_COUNT	1024

#define		__countof(x)		sizeof(x)/sizeof(x[0])

// 下面的文字为了混淆故意进行处理
const BYTE gc_szPsapi[] = {'P'|0x80,'S'|0x80,'A'|0x80,'P'|0x80,'I'|0x80,'.'|0x80,'D'|0x80,'L'|0x80,'L'|0x80};
const BYTE gc_szEnumProcesses[] = {'E'|0x80,'n'|0x80,'u'|0x80,'m'|0x80,'P'|0x80,'r'|0x80,'o'|0x80,'c'|0x80,'e'|0x80,'s'|0x80,'s'|0x80,'e'|0x80,'s'|0x80};
const BYTE gc_szEnumProcessModules[] = {'E'|0x80,'n'|0x80,'u'|0x80,'m'|0x80,'P'|0x80,'r'|0x80,'o'|0x80,'c'|0x80,'e'|0x80,'s'|0x80,'s'|0x80,'M'|0x80,'o'|0x80,'d'|0x80,'u'|0x80,'l'|0x80,'e'|0x80,'s'|0x80};
const BYTE gc_szGetModuleBaseName[] = {'G'|0x80,'e'|0x80,'t'|0x80,'M'|0x80,'o'|0x80,'d'|0x80,'u'|0x80,'l'|0x80,'e'|0x80,'B'|0x80,'a'|0x80,'s'|0x80,'e'|0x80,'N'|0x80,'a'|0x80,'m'|0x80,'e'|0x80, 'A'|0x80};
const BYTE gc_szGetModuleFileNameEx[] = {'G'|0x80,'e'|0x80,'t'|0x80,'M'|0x80,'o'|0x80,'d'|0x80,'u'|0x80,'l'|0x80,'e'|0x80,'F'|0x80,'i'|0x80,'l'|0x80,'e'|0x80,'N'|0x80,'a'|0x80,'m'|0x80,'e'|0x80,'E'|0x80,'x'|0x80,'A'|0x80};
const BYTE gc_szGetModuleInformation[] = {'G'|0x80,'e'|0x80,'t'|0x80,'M'|0x80,'o'|0x80,'d'|0x80,'u'|0x80,'l'|0x80,'e'|0x80,'I'|0x80,'n'|0x80,'f'|0x80,'o'|0x80,'r'|0x80,'m'|0x80,'a'|0x80,'t'|0x80,'i'|0x80,'o'|0x80,'n'|0x80};

const BYTE gc_szKernel[] = {'K'|0x80,'E'|0x80,'R'|0x80,'N'|0x80,'E'|0x80,'L'|0x80,'3'|0x80,'2'|0x80,'.'|0x80,'D'|0x80,'L'|0x80,'L'|0x80};
const BYTE gc_szToolhelp[] = {'C'|0x80,'r'|0x80,'e'|0x80,'a'|0x80,'t'|0x80,'e'|0x80,'T'|0x80,'o'|0x80,'o'|0x80,'l'|0x80,'h'|0x80,'e'|0x80,'l'|0x80,'p'|0x80,'3'|0x80,'2'|0x80,'S'|0x80,'n'|0x80,'a'|0x80,'p'|0x80,'s'|0x80,'h'|0x80,'o'|0x80,'t'|0x80};
const BYTE gc_szProcess32First[] = {'P'|0x80,'r'|0x80,'o'|0x80,'c'|0x80,'e'|0x80,'s'|0x80,'s'|0x80,'3'|0x80,'2'|0x80,'F'|0x80,'i'|0x80,'r'|0x80,'s'|0x80,'t'|0x80};
const BYTE gc_szProcess32Next[] = {'P'|0x80,'r'|0x80,'o'|0x80,'c'|0x80,'e'|0x80,'s'|0x80,'s'|0x80,'3'|0x80,'2'|0x80,'N'|0x80,'e'|0x80,'x'|0x80,'t'|0x80};
const BYTE gc_szModule32First[] = {'M'|0x80,'o'|0x80,'d'|0x80,'u'|0x80,'l'|0x80,'e'|0x80,'3'|0x80,'2'|0x80,'F'|0x80,'i'|0x80,'r'|0x80,'s'|0x80,'t'|0x80};
const BYTE gc_szModule32Next[] = {'M'|0x80,'o'|0x80,'d'|0x80,'u'|0x80,'l'|0x80,'e'|0x80,'3'|0x80,'2'|0x80,'N'|0x80,'e'|0x80,'x'|0x80,'t'|0x80};
const BYTE gc_szThread32First[] = {'T'|0x80,'h'|0x80,'r'|0x80,'e'|0x80,'a'|0x80,'d'|0x80,'3'|0x80,'2'|0x80,'F'|0x80,'i'|0x80,'r'|0x80,'s'|0x80,'t'|0x80};
const BYTE gc_szThread32Next[] = {'T'|0x80,'h'|0x80,'r'|0x80,'e'|0x80,'a'|0x80,'d'|0x80,'3'|0x80,'2'|0x80,'N'|0x80,'e'|0x80,'x'|0x80,'t'|0x80};
const BYTE gc_szOpenThread[] = {'O'|0x80,'p'|0x80,'e'|0x80,'n'|0x80,'T'|0x80,'h'|0x80,'r'|0x80,'e'|0x80,'a'|0x80,'d'|0x80};
const BYTE gc_szIsDebuggerPresent[] = {'I'|0x80,'s'|0x80,'D'|0x80,'e'|0x80,'b'|0x80,'u'|0x80,'g'|0x80,'g'|0x80,'e'|0x80,'r'|0x80,'P'|0x80,'r'|0x80,'e'|0x80,'s'|0x80,'e'|0x80,'n'|0x80,'t'|0x80};

inline char* DecodeChar(const BYTE *pSource, int nSize)
{
	ASSERT(pSource != NULL);
	ASSERT(nSize > 0);
	char *pNewBuffer = new char[nSize + 1];
	memset(pNewBuffer,0,sizeof(char)*(nSize + 1));
	for(int i = 0; i < nSize; i ++)
	{
		pNewBuffer[i] = pSource[i] & (~0x80);
	}
	return pNewBuffer;
}

/////////////////////////////
//  定义PSAPI中的函数入口 //
/////////////////////////////////////////////////////////////////////////

typedef struct _MODULEINFO {
    LPVOID lpBaseOfDll;
    DWORD SizeOfImage;
    LPVOID EntryPoint;
} MODULEINFO, *LPMODULEINFO;

typedef BOOL (WINAPI * PFNENUMPROCESSES)(
										 DWORD * lpidProcess,
										 DWORD   cb,
										 DWORD * cbNeeded
										 );

typedef BOOL (WINAPI * PFNENUMPROCESSMODULES)(
											  HANDLE hProcess,
											  HMODULE *lphModule,
											  DWORD cb,
											  LPDWORD lpcbNeeded
											  );

typedef DWORD (WINAPI * PFNGETMODULEBASENAME)(
											HANDLE hProcess,    // handle to process
											HMODULE hModule,    // handle to module
											LPTSTR lpBaseName,  // base name buffer
											DWORD nSize         // maximum characters to retrieve
											);

typedef DWORD (WINAPI * PFNGETMODULEFILENAMEEX)(
												 HANDLE hProcess,
												 HMODULE hModule,
												 LPSTR lpFilename,
												 DWORD nSize
												 );

typedef DWORD (WINAPI * PFNGETMODULEINFORMATION)(
												 HANDLE hProcess,         // handle to process
												 HMODULE hModule,         // handle to module
												 LPMODULEINFO lpmodinfo,  // information buffer
												 DWORD cb                 // size of buffer
												 );
//////////////////////////////
//	定义ToolHelp的函数入口 //
////////////////////////////////////////////////////////////////////////
typedef HANDLE (WINAPI * PFNCREATETOOLHELP32SNAPSHOT)(
													  DWORD dwFlags,
													  DWORD th32ProcessID
													  );

typedef BOOL (WINAPI * PFNPROCESS32FIRST)(
									   HANDLE hSnapshot,
									   LPPROCESSENTRY32 lpte
									   );

typedef BOOL (WINAPI * PFNPROCESS32NEXT)(
									   HANDLE hSnapshot,
									   LPPROCESSENTRY32 lpte
									   );

typedef BOOL (WINAPI * PFNMODULE32FIRST)(
									   HANDLE hSnapshot,
									   LPMODULEENTRY32 lpte
									   );

typedef BOOL (WINAPI * PFNMODULE32NEXT)(
									   HANDLE hSnapshot,
									   LPMODULEENTRY32 lpte
									   );

typedef BOOL (WINAPI * PFNTHREAD32FIRST)(
										  HANDLE hSnapshot,
										  LPTHREADENTRY32 lpte
										  );

typedef BOOL (WINAPI * PFNTHREAD32NEXT)(
										 HANDLE hSnapshot,
										 LPTHREADENTRY32 lpte
										 );

class CEnumProcess  
{
public:
	CEnumProcess();
	virtual ~CEnumProcess();
	void GetProcess(CMapStringToString& mapProcessID, CStringList* pListWhiteName = NULL);
	void GetModules(DWORD dwProcessID, CDWordArray &ayModuleID);
	void GetThreads(DWORD dwProcessID, CDWordArray &ayThreadID);

	void GetModuleEntry(DWORD dwProcessID, LPCTSTR lpszName, MODULEENTRY32& moduleEntry);
	void GetModuleAddress(DWORD dwProcessID, LPCTSTR lpszName, BYTE*& byteBaseAddress, DWORD& wSize);
	TCHAR* GetModulePath(DWORD dwProcessID, LPCTSTR lpszName);

	static BOOL GetPsapiEntry();
	static PFNENUMPROCESSES					m_pfnEnumProcesses;
	static PFNENUMPROCESSMODULES			m_pfnEnumProcessModules;
	static PFNGETMODULEBASENAME				m_pfnGetModuleBaseName;
	static PFNGETMODULEFILENAMEEX			m_pfnGetModuleFileNameEx;
	static PFNGETMODULEINFORMATION			m_pfnGetModuleInformation;
			
	static BOOL GetToolhelpEntry();
	static PFNCREATETOOLHELP32SNAPSHOT		m_pfnCreateToolhelp32Snapshot;
	static PFNPROCESS32FIRST				m_pfnProcess32First;
	static PFNPROCESS32NEXT					m_pfnProcess32Next;
	static PFNMODULE32FIRST					m_pfnModule32First;
	static PFNMODULE32NEXT					m_pfnModule32Next;
	static PFNTHREAD32FIRST					m_pfnThread32First;
	static PFNTHREAD32NEXT					m_pfnThread32Next;
};

#endif // !defined(AFX_ENUMPROCESS_H__A520D210_E2BF_4BAC_B893_7EF0566803BB__INCLUDED_)
