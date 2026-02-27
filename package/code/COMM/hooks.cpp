// !!!
#include "stdafx.h"

#include <Tlhelp32.h>
#include <io.h>
#include <direct.h>
#include "detours.h"
#include "hooks.h"
#include <atlbase.h>

static HINSTANCE g_hInstance = NULL;
static UINT g_nTimerID = NULL;
static DWORD g_nThreadID = 0;
static int g_bWinNT = 0;
static CStringList g_listWhiteName;
static CStringList g_listKickName;

int	g_nKick3rdDll = KICK_3RD_DLL_REFUSE;

///////////////////////////////////////////////////////////////////////////////
//

struct CModuleInfo
{
	char *m_pszFile;
	int m_bNew;
	DWORD m_nThreadID;
	DWORD m_nFlags;
	struct CModuleInfo *m_pNext;
};

static CModuleInfo *g_pLibList = NULL;
static CModuleInfo *g_pModuleList = NULL;
static CModuleInfo *g_pHookList = NULL;

static int UpdateModuleList(CModuleInfo * &pList, const char *pszFile, 
	DWORD nThreadID, DWORD nFlags)
{
	CModuleInfo *p;
	for (p = pList; p != NULL; p = p->m_pNext)
	{
		if (nThreadID == p->m_nThreadID && nFlags == p->m_nFlags 
			&& !stricmp(p->m_pszFile, pszFile))
		{
			return 0;
		}
	}
	p = new CModuleInfo;
	if (p)
	{
		p->m_pszFile = new char[strlen(pszFile) + 1];
		strcpy(p->m_pszFile, pszFile);
		p->m_bNew = 1;
		p->m_nThreadID = nThreadID;
		p->m_pNext = pList;
		p->m_nFlags = nFlags;
		pList = p;
		return 1;
	}
	return 0;
}

static int UpdateHookList(CModuleInfo * &pList, 
	DWORD nThreadID, DWORD nFlags)
{
	CModuleInfo *p;
	for (p = pList; p != NULL; p = p->m_pNext)
	{
		if (p->m_nThreadID == nThreadID && p->m_nFlags == nFlags)
		{
			return 0;
		}
	}

	int nRet = 0;
	HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
	if (hSnap != INVALID_HANDLE_VALUE)
	{
		THREADENTRY32 te;
		te.dwSize = sizeof(te);
		BOOL bSucc = Thread32First(hSnap, &te);
		while (bSucc)
		{
			if (te.th32ThreadID == nThreadID)
			{
				HANDLE hSnap2 = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
				if (hSnap2 != INVALID_HANDLE_VALUE)
				{
					PROCESSENTRY32 pe;
					pe.dwSize = sizeof(pe);
					BOOL bSucc2 = Process32First(hSnap2, &pe);
					while (bSucc2)
					{
						if (te.th32OwnerProcessID == pe.th32ProcessID)
						{
							nRet = UpdateModuleList(pList, pe.szExeFile, nThreadID, nFlags);
							break;
						}
						pe.dwSize = sizeof(pe);
						bSucc2 = Process32Next(hSnap2, &pe);
					}
					CloseHandle(hSnap2);
				}
				break;
			}
			te.dwSize = sizeof(te);
			bSucc = Thread32Next(hSnap, &te);
		}
		CloseHandle(hSnap);
	}

	return nRet;
}

static int GetListNewCount(CModuleInfo * pList)
{
	int nCount = 0;
	while (pList)
	{
		if (pList->m_bNew)
		{
			nCount++;
		}
		pList = pList->m_pNext;
	}
	return nCount;
}

static void LogSnap()
{
	// 日志增长太快，不记录日志
 	return;

	static char szLogFile[384];

	if (szLogFile[0] == '\0')
	{
		GetModuleFileName(g_hInstance, szLogFile, sizeof(szLogFile) - 1);
		int i;
		for (i = strlen(szLogFile) - 1; i >= 0 && szLogFile[i] != '\\'; i--);
		i++;
		szLogFile[i] = '\0';
		strcat(szLogFile, "seclog");
		if (access(szLogFile, 0) != 0)
		{
			mkdir(szLogFile);
		}
		char szFile[32];
		time_t cur = time(NULL);
		struct tm * tm = localtime(&cur);
		sprintf(szFile, "\\%04d%02d%02d.log", tm->tm_year + 1900, 
			tm->tm_mon + 1, tm->tm_mday);
		strcat(szLogFile, szFile);
	}

	HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, 0);
	if (hSnap != INVALID_HANDLE_VALUE)
	{
		MODULEENTRY32 me;
		me.dwSize = sizeof(me);
		BOOL bSucc = Module32First(hSnap, &me);
		while (bSucc)
		{
			UpdateModuleList(g_pModuleList, me.szExePath, 0, 0);
	
			me.dwSize = sizeof(me);
			bSucc = Module32Next(hSnap, &me);
		}
		CloseHandle(hSnap);
	}
	
	int nCount = GetListNewCount(g_pLibList) + 
		GetListNewCount(g_pModuleList) + 
		GetListNewCount(g_pHookList);
	if (nCount > 0)
	{
		FILE *fp = fopen(szLogFile, "a");
		if (fp)
		{
			time_t cur = time(NULL);
			struct tm * tm = localtime(&cur);
			fprintf(fp, "-----%04d-%02d-%02d %02d:%02d:%02d-----\n", 
				tm->tm_year + 1900, tm->tm_mon + 1, tm->tm_mday, 
				tm->tm_hour, tm->tm_min, tm->tm_sec);
			CModuleInfo *p;
			for (p = g_pLibList; p != NULL; p = p->m_pNext)
			{
				if (p->m_bNew)
				{
					fprintf(fp, "LoadLibrary: %s\n", p->m_pszFile);
					p->m_bNew = 0;
				}
			}
			for (p = g_pModuleList; p != NULL; p = p->m_pNext)
			{
				if (p->m_bNew)
				{
					fprintf(fp, "EnumModule: %s\n", p->m_pszFile);
					p->m_bNew = 0;
				}
			}
			for (p = g_pHookList; p != NULL; p = p->m_pNext)
			{
				if (p->m_bNew)
				{
					fprintf(fp, "Hook: %u, %s\n", p->m_nFlags, p->m_pszFile);
					p->m_bNew = 0;
				}
			}
			fprintf(fp, "-----END-----\n");
			fclose(fp);
		}
	}
}

static void FreeModuleList(CModuleInfo * &pList)
{
	while (pList)
	{
		CModuleInfo * p = pList->m_pNext;
		if (pList->m_pszFile)
		{
			delete [] pList->m_pszFile;
		}
		delete pList;
		pList = p;
	}
}

static void FreeLog()
{
	FreeModuleList(g_pLibList);
	FreeModuleList(g_pModuleList);
	FreeModuleList(g_pHookList);
}

extern CString GetRegKey(LPCTSTR lpszName, LPCTSTR lpszKey);
extern void SetRegKey(LPCTSTR lpszName, LPCTSTR lpszValue, LPCSTR lpszKey);
/*
void SetRegKey(LPCTSTR lpszName, LPCTSTR lpszValue, LPCSTR lpszKey)
{
	if(lpszKey == NULL || lpszName == NULL || lpszValue == NULL)
		return;
	
	CRegKey rk;
	if(rk.Open(HKEY_LOCAL_MACHINE, lpszKey) != ERROR_SUCCESS)
	{
		rk.Create(HKEY_LOCAL_MACHINE, lpszKey);
	}
	rk.SetValue(lpszValue, lpszName);
}

CString GetRegKey(LPCTSTR lpszName, LPCTSTR lpszKey)
{
	if(lpszKey == NULL || lpszName == NULL)
		return _T("");
	
	CRegKey rk;
	if(rk.Open(HKEY_LOCAL_MACHINE, lpszKey) != ERROR_SUCCESS)
	{
		rk.Create(HKEY_LOCAL_MACHINE, lpszKey);
	}

	char szValue[8] = {0};
	DWORD dwSize = sizeof(szValue);
	rk.QueryValue(szValue, lpszName, &dwSize);

	CString strValue = szValue;
	return strValue;
}
*/
void InitWhiteName()
{
#ifndef _WINDLL
	g_nKick3rdDll = atol(GetRegKey(_T("Kick3rdDll"), _T("SOFTWARE\\HexinSoft\\Xiadan")));
	
	TCHAR szPath[_MAX_PATH] = {0};
	::GetModuleFileName(AfxGetInstanceHandle(), szPath, sizeof(szPath));
	CString strPath = szPath;
	int nPos = strPath.ReverseFind('\\') + 1;
	CString strFileName = strPath.Mid(nPos);
	strFileName.MakeLower();

	g_listWhiteName.AddTail(strFileName);
	g_listWhiteName.AddTail(_T("nomh.dll"));
	g_listWhiteName.AddTail(_T("virusscan_d.dll"));
	g_listWhiteName.AddTail(_T("virusscan.dll"));
	g_listWhiteName.AddTail(_T("virusscan.new"));
	g_listWhiteName.AddTail(_T("virusscan.pre"));
	g_listWhiteName.AddTail(_T("comctl32.dll"));
	g_listWhiteName.AddTail(_T("winhlp32.exe"));
	g_listWhiteName.AddTail(_T("oleaut32.dll"));
	g_listWhiteName.AddTail(_T("psapi.dll"));
	g_listWhiteName.AddTail(_T("rpcrt4.dll"));
	g_listWhiteName.AddTail(_T("asycfilt.dll"));
	g_listWhiteName.AddTail(_T("cjktl32.dll"));
	g_listWhiteName.AddTail(_T("indicdll.dll"));
	g_listWhiteName.AddTail(_T("rasapi32.dll"));
	g_listWhiteName.AddTail(_T("spi60.dll"));
	g_listWhiteName.AddTail(_T("rtutils.dll"));
	g_listWhiteName.AddTail(_T("msafd.dll"));
	g_listWhiteName.AddTail(_T("smfilt.dll"));
	g_listWhiteName.AddTail(_T("wshtcpip.dll"));
	g_listWhiteName.AddTail(_T("user32.dll"));
	g_listWhiteName.AddTail(_T("ntdll.dll"));
	g_listWhiteName.AddTail(_T("shell32.dll"));
	g_listWhiteName.AddTail(_T("userenv.dll"));	
	g_listWhiteName.AddTail(_T("netapi32.dll"));
	g_listWhiteName.AddTail(_T("wsock32"));
	g_listWhiteName.AddTail(_T("ws2_32"));
	g_listWhiteName.AddTail(_T("rasman.dll"));
	g_listWhiteName.AddTail(_T("sensapi.dll"));
	g_listWhiteName.AddTail(_T("shlwapi.dll"));
	g_listWhiteName.AddTail(_T("rnr20.dll"));
	g_listWhiteName.AddTail(_T("iphlpapi.dll"));
	g_listWhiteName.AddTail(_T("kernel32.dll"));
	g_listWhiteName.AddTail(_T("dhcpcsvc.dll"));
	g_listWhiteName.AddTail(_T("winrnr.dll"));
	g_listWhiteName.AddTail(_T("rasadhlp.dll"));
	g_listWhiteName.AddTail(_T("urlmon.dll"));
	g_listWhiteName.AddTail(_T("wininet.dll"));
	g_listWhiteName.AddTail(_T("winspool.drv"));
	g_listWhiteName.AddTail(_T("unidrv.dll"));
	g_listWhiteName.AddTail(_T("unidrvui.dll"));
	g_listWhiteName.AddTail(_T("ole32.dll"));
	g_listWhiteName.AddTail(_T("clbcatq.dll"));
	g_listWhiteName.AddTail(_T("ole32"));
	g_listWhiteName.AddTail(_T("cscui.dll"));
	g_listWhiteName.AddTail(_T("browseui.dll"));
	g_listWhiteName.AddTail(_T("uxtheme.dll"));
	g_listWhiteName.AddTail(_T("ntshrui.dll"));
	g_listWhiteName.AddTail(_T("shdocvw.dll"));
	g_listWhiteName.AddTail(_T("docprop2.dll"));
	g_listWhiteName.AddTail(_T("mmdrv.dll"));
//	g_listWhiteName.AddTail(_T("faxshell.dll"));
//	g_listWhiteName.AddTail(_T("qdshm.dll"));
	g_listWhiteName.AddTail(_T("msvcrt.dll"));
	g_listWhiteName.AddTail(_T("thumbvw.dll"));
	g_listWhiteName.AddTail(_T("hhctrl.ocx"));
	g_listWhiteName.AddTail(_T("imm32.dll"));
	g_listWhiteName.AddTail(_T("msasn1.dll"));
	g_listWhiteName.AddTail(_T("crypt32.dll"));
	g_listWhiteName.AddTail(_T("dnsapi.dll"));
	g_listWhiteName.AddTail(_T("wldap32.dll"));
	g_listWhiteName.AddTail(_T("ws2help.dll"));
	g_listWhiteName.AddTail(_T("ws2_32.dll"));
	g_listWhiteName.AddTail(_T("samlib.dll"));
	g_listWhiteName.AddTail(_T("netrap.dll"));
	g_listWhiteName.AddTail(_T("secur32.dll"));
	g_listWhiteName.AddTail(_T("olepro32.dll"));
	g_listWhiteName.AddTail(_T("ole32.dll"));
	g_listWhiteName.AddTail(_T("oledlg.dll"));
	g_listWhiteName.AddTail(_T("mpr.dll"));
	g_listWhiteName.AddTail(_T("advapi32.dll"));
	g_listWhiteName.AddTail(_T("comdlg32.dll"));
	g_listWhiteName.AddTail(_T("gdi32.dll"));
	g_listWhiteName.AddTail(_T("lz32.dll"));
	g_listWhiteName.AddTail(_T("version.dll"));
	g_listWhiteName.AddTail(_T("msi.dll"));
#endif
}

///////////////////////////////////////////////////////////////////////////////
//

typedef HMODULE (__stdcall *LOADLIB)(
	LPCWSTR lpwLibFileName, 
	HANDLE hFile, 
	DWORD dwFlags); 

extern "C" { 
	DETOUR_TRAMPOLINE(HMODULE __stdcall Real_LoadLibraryExW( 
	LPCWSTR lpwLibFileName, 
	HANDLE hFile, 
	DWORD dwFlags), 
	LoadLibraryExW); 
	} 

HMODULE __stdcall Mine_LoadLibraryExW( 
	LPCWSTR lpwLibFileName, 
	HANDLE hFile, 
	DWORD dwFlags) 
{ 
	char szFile[256];
	int i;
	for (i = 0; i < sizeof(szFile) - 1 && lpwLibFileName[i] != 0; i++)
	{
		szFile[i] = (char)lpwLibFileName[i];
	}
	szFile[i] = '\0';
/*
	CString strFile = szFile;
	int nPos = strFile.ReverseFind('\\') + 1;
	if(nPos >= 0)
	{
		strFile = strFile.Mid(nPos);
	}
	strFile.MakeLower();

	if(g_nKick3rdDll != KICK_3RD_DLL_ALLOW)
	{
		CString strMsg;
		strMsg.Format(IDS_KICK_3RD_DLL, szFile);
		POSITION pos = g_listWhiteName.Find(strFile);
		if(!pos)
		{
			BOOL bRefuse = TRUE;
			if(g_nKick3rdDll == KICK_3RD_DLL_PROMPT && AfxMessageBox(strMsg, MB_YESNO) == IDYES)
			{
				bRefuse = FALSE;
			}
			if(bRefuse)
			{
				g_listKickName.AddTail(szFile);
				return NULL;
			}
		}
	}
*/
	UpdateModuleList(g_pLibList, szFile, 0, 0);

	HMODULE res = (LOADLIB(Real_LoadLibraryExW)) ( 
		lpwLibFileName, 
		hFile, 
		dwFlags); 
	return res; 
} 

int SetupAPIHooks() 
{
//	InitWhiteName();
	
	return DetourFunctionWithTrampoline((PBYTE)Real_LoadLibraryExW, 
		(PBYTE)Mine_LoadLibraryExW); 
} 

void RemoveAPIHooks() 
{
	DetourRemove((PBYTE)Real_LoadLibraryExW, 
		(PBYTE)Mine_LoadLibraryExW);
}

///////////////////////////////////////////////////////////////////////////////
//

#ifndef WH_KEYBOARD_LL
#define WH_KEYBOARD_LL     13
#endif
#ifndef WH_MOUSE_LL
#define WH_MOUSE_LL        14
#endif

typedef LRESULT (CALLBACK *HOOKPROC)(int nCode, WPARAM wParam, LPARAM lParam);

extern LRESULT MyHookProc(int nHookType, int nCode, WPARAM wParam, LPARAM lParam);

#define HOOKPROC(htype) htype##_PROC

#define DEFINE_HOOK(htype) \
LRESULT CALLBACK htype##_PROC (int nCode, WPARAM wParam, LPARAM lParam) \
{ \
	return MyHookProc(htype, nCode, wParam, lParam); \
}

DEFINE_HOOK(WH_DEBUG)
DEFINE_HOOK(WH_JOURNALRECORD)
DEFINE_HOOK(WH_KEYBOARD)
DEFINE_HOOK(WH_KEYBOARD_LL)
DEFINE_HOOK(WH_MOUSE_LL)
DEFINE_HOOK(WH_CALLWNDPROC)
DEFINE_HOOK(WH_CALLWNDPROCRET)
DEFINE_HOOK(WH_GETMESSAGE)
DEFINE_HOOK(WH_MOUSE)
DEFINE_HOOK(WH_MSGFILTER)
DEFINE_HOOK(WH_CBT)
DEFINE_HOOK(WH_SHELL)

struct CHookInfo
{
	int m_nHookType;
	int m_bGlobal;
	HOOKPROC m_fnHookProc;
	HHOOK m_hHook;
};

static CHookInfo g_hookInfo[] = 
{
//	{ WH_JOURNALRECORD, 1, HOOKPROC(WH_JOURNALRECORD), NULL }, 
	{ WH_KEYBOARD_LL, 1, HOOKPROC(WH_KEYBOARD_LL), NULL }, 
//	{ WH_MOUSE_LL, 1, HOOKPROC(WH_MOUSE_LL), NULL }, 
	{ WH_DEBUG, 0, HOOKPROC(WH_DEBUG), NULL }, 
	{ WH_KEYBOARD, 0, HOOKPROC(WH_KEYBOARD), NULL }, 
	{ WH_CALLWNDPROC, 0, HOOKPROC(WH_CALLWNDPROC), NULL }, 
	{ WH_CALLWNDPROCRET, 0, HOOKPROC(WH_CALLWNDPROCRET), NULL }, 
	{ WH_GETMESSAGE, 0, HOOKPROC(WH_GETMESSAGE), NULL }, 
	{ WH_MOUSE, 0, HOOKPROC(WH_MOUSE), NULL }, 
	{ WH_MSGFILTER, 0, HOOKPROC(WH_MSGFILTER), NULL }, 
	{ WH_SHELL, 0, HOOKPROC(WH_SHELL), NULL }, 
//	{ WH_CBT, 1, HOOKPROC(WH_CBT), NULL }, 
	{ -1, 0, NULL, NULL }
};

typedef struct tagKBDLLHOOKSTRUCT {
    DWORD   vkCode;
    DWORD   scanCode;
    DWORD   flags;
    DWORD   time;
    DWORD   dwExtraInfo;
} KBDLLHOOKSTRUCT, FAR *LPKBDLLHOOKSTRUCT, *PKBDLLHOOKSTRUCT;

HWND g_hWndHookRecv = NULL;
BOOL g_bKeyPressed[257] = {0};

LRESULT MyHookProc(int nHookType, int nCode, WPARAM wParam, LPARAM lParam)
{
	int i; 
	HHOOK hHook = NULL;
	for (i = 0; g_hookInfo[i].m_fnHookProc != NULL; i++)
	{
		if (g_hookInfo[i].m_nHookType == nHookType)
		{
			hHook = g_hookInfo[i].m_hHook;
			break;
		}
	}
	if (hHook == NULL)
	{
		return 0;
	}
	if (nCode < 0)
	{
		return CallNextHookEx(hHook, nCode, wParam, lParam);
	}
	switch (nHookType)
	{
	case WH_DEBUG:
		{
			if (!(wParam & 0x80000000))
			{
				DEBUGHOOKINFO *pd = (DEBUGHOOKINFO *)lParam;
				DWORD nThreadID = (pd->idThreadInstaller ? pd->idThreadInstaller : pd->idThread);
				UpdateHookList(g_pHookList, nThreadID, wParam);
			}
//				if (!g_bWinNT || wParam == WH_CBT || wParam == WH_SHELL 
//					|| wParam == WH_FOREGROUNDIDLE)
//				{
//					return CallNextHookEx(hHook, nCode, wParam, lParam);
//				}
			return 0;
		}
	case WH_CBT:
		if(nCode == HCBT_KEYSKIPPED)
		{
			return TRUE;
		}
		return CallNextHookEx(hHook, nCode, wParam, lParam);
	case WH_JOURNALRECORD:
		if (nCode != HC_ACTION)
		{
			return CallNextHookEx(hHook, nCode, wParam, lParam);
		}
		return 0;
	case WH_MOUSE_LL:
	case WH_CALLWNDPROC:
	case WH_CALLWNDPROCRET:
	case WH_GETMESSAGE:
	case WH_MOUSE:
	case WH_MSGFILTER:
	case WH_SHELL:
		return 0;
	case WH_KEYBOARD_LL:
		if(nCode == HC_ACTION)
		{
			PKBDLLHOOKSTRUCT pStruct = (PKBDLLHOOKSTRUCT)lParam;
			if(pStruct)
			{
				DWORD vkCode = pStruct->vkCode;
				if(pStruct->vkCode == VK_LSHIFT || pStruct->vkCode == VK_RSHIFT)
				{
					vkCode = VK_SHIFT;
				}
				if(pStruct->vkCode == VK_CONTROL || pStruct->vkCode == VK_RCONTROL)
				{
					vkCode = VK_CONTROL;
				}
				if(pStruct->vkCode == VK_LMENU || pStruct->vkCode == VK_RMENU)
				{
					vkCode = VK_MENU;
				}

				if((vkCode >= VK_SHIFT && vkCode <= VK_CAPITAL) || vkCode >= VK_F1)
				{
					return CallNextHookEx(hHook, nCode, wParam, lParam);
				}
				
//				TRACE("keyboard event: message: 0x%08X, vkCode: 0x%08X, scanCode: 0x%08X, flags: 0x%08X, dwExtraInfo: 0x%08X\n", wParam, pStruct->vkCode, pStruct->scanCode, pStruct->flags, pStruct->dwExtraInfo);
				LPARAM lParamKeyDown = MAKELONG(1, pStruct->scanCode);

				DWORD dwFlags = pStruct->flags;
				if(pStruct->flags & 0x80)
				{
					g_bKeyPressed[(WORD)pStruct->vkCode] = FALSE;
					dwFlags |= 0x40;
				}
				else
				{
					if(g_bKeyPressed[(WORD)pStruct->vkCode])
					{
						dwFlags |= 0x40;
					}
					g_bKeyPressed[(WORD)pStruct->vkCode] = TRUE;
				}

				lParamKeyDown |= (dwFlags << 24);

//				TRACE("keyboard event: message: 0x%08X, wParam: 0x%08X, lParam: 0x%08X\n", wParam, vkCode, lParamKeyDown);
				
				::PostMessage(g_hWndHookRecv, wParam, vkCode, lParamKeyDown);

				return TRUE;
			}
		}
		return 0;
	case WH_KEYBOARD:
/*		if(nCode == HC_ACTION)
		{
			if(!(lParam & 0x80000000))
			{
				::PostMessage(g_hWndHookRecv, WM_KEYDOWN, wParam, lParam);
			}
			else
			{
				::PostMessage(g_hWndHookRecv, WM_KEYUP, wParam, lParam);
			}
			return TRUE;
		}*/
		if (nCode == HC_ACTION && rand() % 2 == 0)
		{				
			return CallNextHookEx(hHook, nCode, rand() % 128, 0);
		}
		return 0;
	}
	return 0;
}

extern "C" 
typedef void (PASCAL *SYSMSGDLLFUNC)(void);
static HMODULE g_hDll = NULL;
static SYSMSGDLLFUNC g_fnStartHook = NULL;
static SYSMSGDLLFUNC g_fnRehook = NULL;
static SYSMSGDLLFUNC g_fnStopHook = NULL;

VOID CALLBACK HookTimerProc(
	HWND hwnd,         // handle to window
	UINT uMsg,         // WM_TIMER message
	UINT_PTR idEvent,  // timer identifier
	DWORD dwTime       // current system time
	);

static void SetupHooks0(int bAll)
{
	int i;
	for (i = 0; g_hookInfo[i].m_fnHookProc != NULL; i++)
	{
		if (bAll || g_hookInfo[i].m_nHookType != WH_JOURNALRECORD)
		{
			HHOOK hHook = SetWindowsHookEx(g_hookInfo[i].m_nHookType, 
				g_hookInfo[i].m_fnHookProc, g_hInstance, 
				g_hookInfo[i].m_bGlobal ? 0 : g_nThreadID);
			if (hHook)
			{
				if (g_hookInfo[i].m_hHook)
				{
					UnhookWindowsHookEx(g_hookInfo[i].m_hHook);
					g_hookInfo[i].m_hHook = NULL;
				}
				g_hookInfo[i].m_hHook = hHook;
			}
		}
	}
	if (g_fnRehook)
	{
		(*g_fnRehook)();
	}
}

VOID CALLBACK HookTimerProc(
	HWND hwnd,         // handle to window
	UINT uMsg,         // WM_TIMER message
	UINT_PTR idEvent,  // timer identifier
	DWORD dwTime       // current system time
	)
{
	static DWORD nCount = 0;
	static DWORD nCount2 = 0;
	
	DWORD nCur = GetTickCount();
	if (nCount == 0)
	{
		nCount = nCur;
	}
	if (nCount2 == 0)
	{
		nCount2 = nCur;
	}

	// 这里装载钩子的速度会影响到鼠标双击
	DWORD nDiff = nCur - nCount;
	if (nDiff > 0x400)
	{
		SetupHooks0(1);
		nCount = nCur;
	}
	
	nDiff = nCur - nCount2;
	if (nDiff > 32000)
	{
		LogSnap();
		nCount2 = nCur;
	}
}

///////////////////////////////////////////////////////////////////////////////
//

void SetupHooksEx(HWND hWndHookRecv)
{
	g_hWndHookRecv = hWndHookRecv;

	SetupHooks(AfxGetInstanceHandle(), GetCurrentThreadId(), "nomh.dll");
}

void SetupHooks(HINSTANCE hInstance, DWORD nThreadID, const char *pszDllName)
{	
	memset(g_bKeyPressed, 0, sizeof(g_bKeyPressed));
	
	g_hInstance = hInstance;
	g_nThreadID = nThreadID;

	SetupAPIHooks();

	srand(time(NULL));
	if (g_nTimerID == NULL)
	{
		g_nTimerID = SetTimer(NULL, 1, 1, (TIMERPROC)HookTimerProc);
	}

	OSVERSIONINFO osv;
	osv.dwOSVersionInfoSize = sizeof(osv);
	if (GetVersionEx(&osv) && osv.dwPlatformId == VER_PLATFORM_WIN32_NT)
	{
		g_bWinNT = 1;
	}
	if (!g_bWinNT)
	{
		g_hDll = LoadLibrary(pszDllName);
		if (g_hDll != NULL)
		{
			g_fnStartHook = (SYSMSGDLLFUNC)GetProcAddress(g_hDll, "StartHook");
			g_fnRehook = (SYSMSGDLLFUNC)GetProcAddress(g_hDll, "Rehook");
			g_fnStopHook = (SYSMSGDLLFUNC)GetProcAddress(g_hDll, "StopHook");
			if (g_fnStartHook)
			{
				(*g_fnStartHook)();
			}
		}
	}
	
	SetupHooks0(1);
}

void UnHooks()
{
	g_hWndHookRecv = NULL;

	if (g_nTimerID != NULL)
	{
		KillTimer(NULL, g_nTimerID);
		g_nTimerID = NULL;
	}

	int i;
	for (i = 0; g_hookInfo[i].m_fnHookProc != NULL; i++)
	{
		if (g_hookInfo[i].m_hHook)
		{
			UnhookWindowsHookEx(g_hookInfo[i].m_hHook);
			g_hookInfo[i].m_hHook = NULL;
		}
	}

	if (g_fnStopHook)
	{
		(*g_fnStopHook)();
	}
	if (g_hDll)
	{
		FreeLibrary(g_hDll);
		g_hDll = NULL;
		g_fnStopHook = NULL;
	}
	
	RemoveAPIHooks();

	g_hWndHookRecv = NULL;
	
	LogSnap();
	FreeLog();
}
