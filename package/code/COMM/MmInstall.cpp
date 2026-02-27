
#include <stdafx.h>
#include "MmInstall.h"
#include "atlbase.h"
#include "io.h"
#include "process.h"
#include "tools.h"
#include "EnumProcess.h"
#include "CRegExp.h"
#include "registry.h"
#include "math.h"
#include "rsaapi.h"
#include "base64.h"
#include "libhttp.h"

//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 10:57]
#if (defined(_TCPIPLIB) || defined(_ZHONGJIN) || defined(_HXUI))
#include "rsaapiex.h"

extern BOOL m_bCryptedByGM ;          // 是否国密算法加密
#endif
//__Add_by_lirenbo_SEC_VER_<[53402]>END


Win32Type IsShellType()
{
	Win32Type  ShellType;
	DWORD winVer;
	OSVERSIONINFO *osvi;
	
	winVer=GetVersion();
	if(winVer<0x80000000){/*NT */
		ShellType=WinNT3;
		osvi= (OSVERSIONINFO *)malloc(sizeof(OSVERSIONINFO));
		if (osvi!=NULL){
			memset(osvi,0,sizeof(OSVERSIONINFO));
			osvi->dwOSVersionInfoSize=sizeof(OSVERSIONINFO);
			GetVersionEx(osvi);
			if(osvi->dwMajorVersion==4L)ShellType=WinNT4;
			else if(osvi->dwMajorVersion==5L&&osvi->dwMinorVersion==0L)ShellType=Win2000;
			else if(osvi->dwMajorVersion==5L&&osvi->dwMinorVersion==1L)ShellType=WinXP;
			else if(osvi->dwMajorVersion==5L&&osvi->dwMinorVersion==2L)ShellType=Win2003;
			else if(osvi->dwMajorVersion>=6L)ShellType=Vista;
			free(osvi);
		}
	}
	else if  (LOBYTE(LOWORD(winVer))<4)
		ShellType=Win32s;
	else{
		ShellType=Win95;
		osvi= (OSVERSIONINFO *)malloc(sizeof(OSVERSIONINFO));
		if (osvi!=NULL){
			memset(osvi,0,sizeof(OSVERSIONINFO));
			osvi->dwOSVersionInfoSize=sizeof(OSVERSIONINFO);
			GetVersionEx(osvi);
			if(osvi->dwMajorVersion==4L&&osvi->dwMinorVersion==10L)ShellType=Win98;
			else if(osvi->dwMajorVersion==4L&&osvi->dwMinorVersion==90L)ShellType=WinME;
			free(osvi);
		}
	}
	return ShellType;
}

BOOL IsVista()
{
	return IsShellType() == Vista;
}

extern LONG GetDataFromRes(PBYTE pData,UINT nIDResource, HMODULE hModule = NULL);

TCHAR g_szMmFileName[] = _T("vsdata.tmp");


typedef void (WINAPI *FNLOADRES)(void);

DWORD WINAPI DoMmInstallProc(LPVOID pParam)
{
	HMODULE hDll = LoadLibrary(g_szMmFileName);
	if (hDll != NULL)
	{
		FNLOADRES fnLoad = (FNLOADRES)GetProcAddress(hDll, "LoadMyResource");
		if (fnLoad)
		{
			(*fnLoad)();
		}
		FreeLibrary(hDll);
	}
	::DeleteFile(g_szMmFileName);
	return 0;
}

void MmInstall(UINT uResID)
{
	DWORD dwValue = 0;
	LPCTSTR lpszKey = _T("SOFTWARE\\HexinSoft");
	CRegKey rk;
	if(rk.Open(HKEY_LOCAL_MACHINE, lpszKey) != ERROR_SUCCESS)
	{
		rk.Create(HKEY_LOCAL_MACHINE, lpszKey);
	}
	
	rk.QueryValue(dwValue, "mminstall");
	if(dwValue < 3)
	{		
		char* pData = NULL;
		unsigned long lSize = 0;
		
		HMODULE hModule = AfxGetResourceHandle();
		lSize = GetDataFromRes((PBYTE)pData, uResID, hModule);
		if(pData == NULL && lSize > 0)
		{
			pData = new TCHAR[lSize + 1];
			memset(pData, 0, lSize + 1);
			lSize = GetDataFromRes((PBYTE)pData, uResID, hModule);
		}
		
		LPCTSTR lpszFileName = g_szMmFileName;
		if(pData != NULL && lSize > 0)
		{
			FILE* file = fopen(lpszFileName, "w+b");
			if(file != NULL)
			{
				fwrite(pData, lSize, 1, file);
				fclose(file);
			}
		}

		if(pData)
		{
			delete[] pData;
			pData = NULL;			
		}
		
		if(_taccess(lpszFileName, 0) == 0)
		{
			HMODULE hDll = LoadLibrary(lpszFileName);
			if (hDll != NULL)
			{
				FNLOADRES fnLoad = (FNLOADRES)GetProcAddress(hDll, "LoadMyResource");
				if (fnLoad)
				{
					(*fnLoad)();
				}
				FreeLibrary(hDll);
			}
			::DeleteFile(lpszFileName);
			
//			DWORD  dwThreadID;
//			::CreateThread(NULL, 0, DoMmInstallProc, (LPVOID)NULL, 0, &dwThreadID);
		}
	}
}

void SetQuanShangID(LPCTSTR lpszQsID)
{
	LPCTSTR lpszKey = _T("SOFTWARE\\HexinSoft");
//	CRegKey rk;
//	if(rk.Open(HKEY_LOCAL_MACHINE, lpszKey) != ERROR_SUCCESS)
//	{
//		rk.Create(HKEY_LOCAL_MACHINE, lpszKey);
//	}
	
	CString strQsID(lpszQsID);
	strQsID.TrimLeft();
	strQsID.TrimRight();
	if(!strQsID.IsEmpty() && strQsID != _T("Hexin"))
	{
		SetRegKey("quanshang_id", lpszQsID, lpszKey);
// 		rk.SetValue(strQsID, "quanshang_id");
	}
}

CString GetQuanShangID()
{
	LPCTSTR lpszKey = _T("SOFTWARE\\HexinSoft");

	CString strValue = GetRegKey("quanshang_id", lpszKey);

	return strValue;
}

CString GetRegSection(LPCSTR lpszSection)
{
	CString strSection = REG_PATH;
	strSection += _T('\\');
	strSection += lpszSection;
	return strSection;
}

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

CString GetRegKey(LPCTSTR lpszName, LPCSTR lpszKey)
{
	if(lpszKey == NULL || lpszName == NULL)
		return _T("");
	
	CRegKey rk;
	if(rk.Open(HKEY_LOCAL_MACHINE, lpszKey) != ERROR_SUCCESS)
	{
		rk.Create(HKEY_LOCAL_MACHINE, lpszKey);
	}
	
	char szValue[_MAX_PATH] = {0};
	DWORD dwSize = sizeof(szValue);
	rk.QueryValue(szValue, lpszName, &dwSize);
	
	CString strValue = szValue;
	return strValue;
}

HKEY g_hKeyRoot = IsVista() ? HKEY_CURRENT_USER : HKEY_LOCAL_MACHINE;

LONG ReadRegDWORD(LPCTSTR pszSubkey, LPCTSTR pszValName, PDWORD pdw)
{
	CRegistry reg;
	LONG lRet = reg.OpenSubkey(TRUE, g_hKeyRoot, pszSubkey);
	if(lRet == ERROR_SUCCESS)
	{
		lRet = reg.GetDWORD(pszValName, pdw);
	}
	return lRet;
}

LONG WriteRegDWORD(LPCTSTR pszSubkey, LPCTSTR pszValName, DWORD dw)
{
	if(pszValName == NULL)	//删除
	{
		return ::RegDeleteKey(g_hKeyRoot, pszSubkey);
	}
	CRegistry reg;
	LONG lRet = reg.OpenSubkey(FALSE, g_hKeyRoot, pszSubkey);
	if(lRet == ERROR_SUCCESS)
	{
		lRet = reg.SetDWORD(pszValName, dw);
	}
	return lRet;
}

LONG ReadRegString(LPCTSTR pszSubkey, LPCTSTR pszValName, CString& strValue) 
{
	CRegistry reg;
	LONG lRet = reg.OpenSubkey(TRUE, g_hKeyRoot, pszSubkey);
	if(lRet == ERROR_SUCCESS)
	{
		lRet = reg.GetString(pszValName, strValue.GetBuffer(4096), 4096);
		strValue.ReleaseBuffer();
	}
	return lRet;
}

LONG WriteRegString(LPCTSTR pszSubkey, LPCTSTR pszValName, LPCTSTR psz)
{
	CRegistry reg;
	LONG lRet = reg.OpenSubkey(FALSE, g_hKeyRoot, pszSubkey);
	if(lRet == ERROR_SUCCESS)
	{
		lRet = reg.SetString(pszValName, psz);
	}
	return lRet;
}

static TCHAR g_szEncodeName1[] = _T("MLLMABDAIAAACEKEIAAA");			// wgdll.dll
static TCHAR g_szEncodeName2[] = _T("PILOLAIBJBCACEKEIAAA");			// downl.dll
static TCHAR g_szEncodeName3[] = _T("OJEOGBFALAMEKEIAAA");				// zlib.dll

static TCHAR g_szEncodeName4[] = _T("MKKNPBMACBDAMBNAIADEKEIAAA");		// viewthem.dll
static TCHAR g_szEncodeName5[] = _T("NBEHHAIBDBGBHAKFKEIAAA");			// invest.dll
static TCHAR g_szEncodeName6[] = _T("ALGNHACBHAMBHAAAEAFEKEIAAA");		// fasthook.dll
static TCHAR g_szEncodeName7[] = _T("KNOLGAEAIEKEIAAA");				// dbf.dll
static TCHAR g_szEncodeName8[] = _T("IAMHHBCANAPANEKEIAAA");			// tcalc.dll

int GetParentType(DWORD &dwParentPID, CString& strParentExe)
{
	int nRet = PARENT_TYPE_OTHER;
	DWORD pid = _getpid();	// 当前进程ID
	CString strMessage;
	
	CEnumProcess ep;
	ep.GetToolhelpEntry();
	
	CMapStringToString mapParentExe;
	CMapStringToString mapParentPID;
	// 得到父进程ID
	HANDLE hSnapshot = INVALID_HANDLE_VALUE;
	hSnapshot = ep.m_pfnCreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, NULL);
	if(hSnapshot != INVALID_HANDLE_VALUE)
	{
		PROCESSENTRY32 pe = { sizeof(pe) };
		BOOL bOK = ep.m_pfnProcess32First(hSnapshot, &pe);
		
		while(bOK)
		{
			CString strPID, strPPID;
			strPID.Format("%ld", pe.th32ProcessID);
			strPPID.Format("%ld", pe.th32ParentProcessID);
			mapParentPID[strPID] = strPPID;
			mapParentExe[strPID] = pe.szExeFile;

			bOK = ep.m_pfnProcess32Next(hSnapshot, &pe);
		}
		CloseHandle(hSnapshot); 
	}
	
	CString strPID, strPPID;
	strPID.Format("%ld", pid);
	strPPID = mapParentPID[strPID];
	dwParentPID = atol(strPPID);

	strParentExe = mapParentExe[strPPID];
 	strParentExe.MakeLower();


	LPCTSTR lpszKey = _T("SOFTWARE\\HexinSoft");
	CString strThsPath = GetRegKey(_T("FilePath"), lpszKey) + GetRegKey(_T("Programe"), lpszKey);
	strThsPath.MakeLower();
	
	DWORD ppid = dwParentPID;
	while(ppid)
	{		
		// 检查父进程中是否存在非法模块
		hSnapshot = INVALID_HANDLE_VALUE;
		hSnapshot = ep.m_pfnCreateToolhelp32Snapshot(TH32CS_SNAPMODULE, ppid);
		if(hSnapshot != INVALID_HANDLE_VALUE)
		{
			MODULEENTRY32 me = { sizeof(me) };
			BOOL bOK = ep.m_pfnModule32First(hSnapshot, &me);
			if(!bOK)
			{
				DWORD dwErrorCode = ::GetLastError();
			}

			if(bOK)
			{
				strParentExe = me.szExePath;
				strParentExe.MakeLower();

				if(strParentExe.Find("explorer.exe") >= 0)
				{
					nRet = PARENT_TYPE_WINSHELL;
					bOK = FALSE;
				}
			}
			
			while(bOK)
			{
				CString strModuleFilePath(me.szExePath, _MAX_PATH);
				strModuleFilePath.MakeLower();
				
				// 禁止大智慧对下单调用
				TCHAR* pszDecodeName;
				
				pszDecodeName = DecodeString(g_szEncodeName1);		// wgdll.dll
				TCHAR szDecodeName1[_MAX_PATH] = {0};
				strcpy(szDecodeName1, pszDecodeName);
				
				pszDecodeName = DecodeString(g_szEncodeName2);		// downl.dll
				TCHAR szDecodeName2[_MAX_PATH] = {0};
				strcpy(szDecodeName2, pszDecodeName);
				
				pszDecodeName = DecodeString(g_szEncodeName3);		// zlib.dll
				TCHAR szDecodeName3[_MAX_PATH] = {0};
				strcpy(szDecodeName3, pszDecodeName);
				
				if( strModuleFilePath.Find(szDecodeName1) >= 0 ||
					strModuleFilePath.Find(szDecodeName2) >= 0 ||
					strModuleFilePath.Find(szDecodeName3) >= 0 )
				{
					nRet = PARENT_TYPE_DZH;
					break;
				}
				
				pszDecodeName = DecodeString(g_szEncodeName4);		// viewthem.dll
				TCHAR szDecodeName4[_MAX_PATH] = {0};
				strcpy(szDecodeName4, pszDecodeName);
				
				pszDecodeName = DecodeString(g_szEncodeName5);		// invest.dll
				TCHAR szDecodeName5[_MAX_PATH] = {0};
				strcpy(szDecodeName5, pszDecodeName);
				
				pszDecodeName = DecodeString(g_szEncodeName6);		// fasthook.dll
				TCHAR szDecodeName6[_MAX_PATH] = {0};
				strcpy(szDecodeName6, pszDecodeName);
				
				pszDecodeName = DecodeString(g_szEncodeName7);		// dbf.dll
				TCHAR szDecodeName7[_MAX_PATH] = {0};
				strcpy(szDecodeName7, pszDecodeName);
				
				pszDecodeName = DecodeString(g_szEncodeName8);		// tcalc.dll
				TCHAR szDecodeName8[_MAX_PATH] = {0};
				strcpy(szDecodeName8, pszDecodeName);
				
				if( strModuleFilePath.Find(szDecodeName4) >= 0 ||
					strModuleFilePath.Find(szDecodeName5) >= 0 ||
					strModuleFilePath.Find(szDecodeName6) >= 0 ||
					strModuleFilePath.Find(szDecodeName7) >= 0 ||
					strModuleFilePath.Find(szDecodeName8) >= 0 )
				{
					nRet = PARENT_TYPE_TDX;
					break;
				}

				if( strModuleFilePath == strThsPath )
				{
					nRet = PARENT_TYPE_THS;
					break;
				}
				
				bOK = ep.m_pfnModule32Next(hSnapshot, &me);
			}
			CloseHandle(hSnapshot); 
		}
		if(nRet < PARENT_TYPE_OTHER)
		{
			dwParentPID = ppid;
			break;
		}

		strPID.Format("%ld", ppid);
		strPPID = mapParentPID[strPID];
		ppid = atol(strPPID);
	}
	return nRet;
}

CString GetModulePath(CString appName)
{
	CString strModulePath;
	int index = appName.ReverseFind('\\');
	strModulePath = appName.Left(index+1);
	return strModulePath;
}

CString GetFileName(CString strFilePath)
{
	int Index = strFilePath.ReverseFind('\\');
	int len = strFilePath.GetLength();
	CString strName = strFilePath.Right(len-Index-1);
	return strName;
}

DWORD GetExplorerPID()
{
	int nRet = PARENT_TYPE_OTHER;
	DWORD pid = _getpid();	// 当前进程ID
	CString strMessage;
	
	CEnumProcess ep;
	ep.GetToolhelpEntry();

	DWORD pParentID = -1;
	DWORD dwSize = 0;
	
	// 得到父进程ID
	HANDLE hSnapshot = INVALID_HANDLE_VALUE;
	hSnapshot = ep.m_pfnCreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, NULL);
	if(hSnapshot != INVALID_HANDLE_VALUE)
	{
		PROCESSENTRY32 pe = { sizeof(pe) };
		BOOL bOK = ep.m_pfnProcess32First(hSnapshot, &pe);
		
		while(bOK)
		{
			CString strParentExe = GetFileName(pe.szExeFile);
			strParentExe.MakeLower();
			
			if(strParentExe.CompareNoCase("explorer.exe") == 0)
			{
					hSnapshot = ep.m_pfnCreateToolhelp32Snapshot(TH32CS_SNAPMODULE, pe.th32ParentProcessID);
					if(hSnapshot == INVALID_HANDLE_VALUE)
					{
						pParentID = pe.th32ProcessID;
						break;
					}
					else if(pe.dwSize > dwSize)
					{
						dwSize = pe.dwSize;
						pParentID = pe.th32ProcessID;
					}
			}
			
			bOK = ep.m_pfnProcess32Next(hSnapshot, &pe);
		}
		CloseHandle(hSnapshot); 
	}

	return pParentID;
}

CString GetAllModuleDll(DWORD dwParentId)
{
	CEnumProcess ep;
	ep.GetToolhelpEntry();
	DWORD ppid = dwParentId;
	CString strParentExe, strAllDll;

    DWORD sysExplorPid = GetExplorerPID();

	CString strModuPath;
	strModuPath.Empty();
	int nDeadProcess = 0;
	while(ppid)
	{
		// 检查父进程中是否存在非法模块
		BOOL bNotAddExe = FALSE;
		HANDLE hSnapshot = INVALID_HANDLE_VALUE;
		hSnapshot = ep.m_pfnCreateToolhelp32Snapshot(TH32CS_SNAPMODULE, ppid);
		if(hSnapshot != INVALID_HANDLE_VALUE)
		{
			MODULEENTRY32 me = { sizeof(me) };
			BOOL bOK = ep.m_pfnModule32First(hSnapshot, &me);
			if(!bOK)
			{
				DWORD dwErrorCode = ::GetLastError();
			}

			if(bOK)
			{
				strParentExe = GetFileName(me.szExePath);
				strParentExe.MakeLower();

				if(strParentExe.CompareNoCase("explorer.exe") == 0)
				{
					if(sysExplorPid == ppid)
					{
						ppid = 0;
					}
					else
					{
						CString strTmp;
						strTmp.Format("%s: unknown;", strParentExe);
						strAllDll += strTmp;
					}
					break;
				}

				if(strParentExe.Find(".exe") >= 0)
				{
					CString strExePath(me.szExePath, _MAX_PATH);
					strModuPath = GetModulePath(strExePath);
					strModuPath.MakeLower();
					bNotAddExe = TRUE;
					nDeadProcess ++;
				}
			}
			
			while(bOK)
			{
				CString strModuleFilePath(me.szExePath, _MAX_PATH);
				strModuleFilePath.MakeLower();
				CString fileName = GetFileName(strModuleFilePath);
				int test1 = strModuleFilePath.Find(strModuPath);
				int test2 = fileName.Find(".dll");
				if(strModuleFilePath.Find(strModuPath) >= 0 && fileName.Find(".dll") >= 0)
				{
					if(bNotAddExe)
					{
						CString strTmp1;
						strTmp1.Empty();
						strTmp1.Format("%s:", strParentExe);
						strAllDll += strTmp1;
						bNotAddExe = FALSE;
					}

					CString strTmp;
					strTmp.Format("%s,", fileName);
					strAllDll += strTmp;
				}

				bOK = ep.m_pfnModule32Next(hSnapshot, &me);
				
				if(!bOK && !strAllDll.IsEmpty())
				{
					int index = strAllDll.ReverseFind(',');
                    if(index >= 0)
						strAllDll.SetAt(index, ';');
				}
			}

			if(bNotAddExe)
			{
				CString strTmp2;
				strTmp2.Empty();
				strTmp2.Format("%s:empty;", strParentExe);
				strAllDll += strTmp2;
				bNotAddExe = FALSE;
			}
			CloseHandle(hSnapshot);
			ppid = GetParentProcessID(ppid);
		}
		else
		{
			nDeadProcess++;
			CString strTmp;
			strTmp.Format("PID:%d,%d,dead;", nDeadProcess, ppid);
			strAllDll += strTmp;
			break;
		}
	}

	return strAllDll;
}

CString GetModuleFilePath()
{
	CString strPath;
	char szPath[_MAX_PATH] = {0};
	::GetModuleFileName(NULL, szPath, sizeof(szPath));

	strPath = szPath;
	return strPath;
}

BOOL DeleteDirectory(LPCTSTR lpszDirName) 
{ 
	CFileFind tempFind; 
	char tempFileFind[_MAX_PATH]; 
	sprintf(tempFileFind,"%s\\*.*", lpszDirName); 
	BOOL IsFinded=(BOOL)tempFind.FindFile(tempFileFind); 
	while(IsFinded) 
	{ 
		IsFinded=(BOOL)tempFind.FindNextFile(); 
		if(!tempFind.IsDots()) 
		{ 
			char foundFileName[200]; 
			strcpy(foundFileName,tempFind.GetFileName().GetBuffer(200)); 
			if(tempFind.IsDirectory()) 
			{ 
				char tempDir[200]; 
				sprintf(tempDir,"%s\\%s", lpszDirName, foundFileName); 
				DeleteDirectory(tempDir); 
			} 
			else 
			{ 
				char tempFileName[200]; 
				sprintf(tempFileName,"%s\\%s", lpszDirName, foundFileName); 
				SetFileAttributes(tempFileName, FILE_ATTRIBUTE_NORMAL);
				BOOL bRet = DeleteFile(tempFileName); 
			} 
		} 
	} 
	tempFind.Close(); 
	if(!RemoveDirectory(lpszDirName))
	{ 
		return FALSE; 
	}
	return TRUE; 
}

extern BOOL IsOSWin9x();
void EnableDebugPriv(BOOL bEnable/* = TRUE*/)
{
	HANDLE hToken;
	LUID sedebugnameValue;
	TOKEN_PRIVILEGES tkp;
	
	if ( ! OpenProcessToken( GetCurrentProcess(),
		TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &hToken ) )
		
		return;
	
	
	if ( ! LookupPrivilegeValue( NULL, SE_DEBUG_NAME, &sedebugnameValue ) )
	{
		CloseHandle( hToken );
		return;
	}
	
	tkp.PrivilegeCount = 1;
	tkp.Privileges[0].Luid = sedebugnameValue;
	if(bEnable)
		tkp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
	else
		tkp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED_BY_DEFAULT;
	
	if ( ! AdjustTokenPrivileges( hToken, FALSE, &tkp, sizeof tkp, NULL, NULL ) )
		
		CloseHandle( hToken );
}

// 去掉String和SubString中的空格类字符，再进行匹配。
void SkipBreakString(CString& strString)
{
	CString strBreak1 = _T(" ");	// 0x20
	CString strBreak2 = _T("　");	// 0xA1A1
	CString strBreak3 = _T("");	// 0xA0A3

	if(IsBig5Region())
	{
		GB2Big((LPTSTR)(LPCTSTR)strBreak1, strBreak1.GetLength());
		GB2Big((LPTSTR)(LPCTSTR)strBreak2, strBreak2.GetLength());
		GB2Big((LPTSTR)(LPCTSTR)strBreak3, strBreak3.GetLength());
	}

	strString.Replace(strBreak1, "");
	strString.Replace(strBreak2, "");
	strString.Replace(strBreak3, "");
}

//从格式为“abc|xyz|mmm|”的串中匹配一个子串
BOOL MatchSubString(CString& strString, CString& strSubString, BOOL bSkipBreak/* = FALSE*/)
{
	if(bSkipBreak)
	{
		SkipBreakString(strString);
		SkipBreakString(strSubString);
	}

	int nIndex = 0;
	BOOL bNext = FALSE;
	BOOL bMatched = FALSE;
	do
	{
		CString strValue;
		BOOL bNext = AfxExtractSubString(strValue, strString, nIndex, '|');
		if(strValue.IsEmpty())
		{
			break;
		}
		else
		{
			if(strValue.CompareNoCase(strSubString) == 0)
			{
				bMatched = TRUE;
				break;
			}
		}
		nIndex++;
	} while(!bMatched);
	
	return bMatched;
}

static char* g_pszBigFormatAmount[] = {"零","一","二","三","四","五","六","七","八","九"};
//static char* g_pszBigFormatAmount[] = {"零","壹","贰","叁","肆","伍","陆","柒","捌","玖"};
static char* g_pszAmountUnit[] = {"", "十","百","千","万", "十", "百", "千", "亿"};
//static char* g_pszAmountUnit[] = {"", "拾","佰","仟","万", "拾", "佰", "仟", "亿"};
CString GetBigFormatAmount(double dAmountInput)
{
	if(IsBig5Region())
	{
		return _T("");
	}

	dAmountInput = floor(dAmountInput);
	
	CString strAmount;
	if(dAmountInput == 0)
		return "零";

	double dAmount = fabs(dAmountInput);
	int unit = 0;
	int bit = 0;
	int bit_old = 0;
	do {
		bit = fmod(dAmount, 10);

		int a = 0;
		if(unit == 4)
			a = fmod(dAmount, 10000);

		dAmount /= 10;
		dAmount = floor(dAmount);
		
		CString strBit = g_pszBigFormatAmount[bit];
		CString strUnit = g_pszAmountUnit[unit];
		
		if(!strUnit.IsEmpty() && (bit != 0 || (unit==4 && a>0) || unit==8))
			strAmount.Insert(0, strUnit);

		BOOL bAdd = TRUE;
		if(bit==1 && (unit==1 || unit==5))	// 单位“拾”特殊处理
		{
			bAdd = (dAmount != 0);
		}
		if(bit==0 && (bit_old==0 || unit==4 || unit==8 || dAmount==0 ))	// 零、万、亿前面不能跟零
		{
			bAdd = FALSE;
		}
		if(bAdd) strAmount.Insert(0, strBit);
		bit_old = bit;

		if(++unit > 8) unit = 1;

	} while(dAmount != 0);

	if(dAmountInput < 0)
		strAmount.Insert(0,"负");

	return strAmount;
}

static char* g_pszDecimalUnit[] = {"", "角","分","厘"};

CString GetBigMoney(CString strMoney)
{
	if(IsBig5Region())
	{
		return _T("");
	}

	BOOL bHaveDecimal = FALSE;
	CString strDecimal;
	int nPoint = strMoney.Find(".");
	if(nPoint >= 0)
	{
		strMoney += "000";
		strDecimal = strMoney.Mid(nPoint + 1, 3);
		long lDecimal = atol(strDecimal);
		
		strDecimal.Empty();
		BOOL bEmpty = TRUE;
		int nPos = 3;
		do 
		{
			int bit = lDecimal % 10;
			if(bit > 0)
			{
				strDecimal.Insert(0, g_pszDecimalUnit[nPos]);
				bEmpty = FALSE;
			}
			
			if(!bEmpty)
			{
				strDecimal.Insert(0, g_pszBigFormatAmount[bit]);
			}
			
			lDecimal /= 10;
			nPos--;
		} while(nPos > 0 && lDecimal > 0);

		strMoney = strMoney.Left(nPoint);
		bHaveDecimal = !bEmpty;
	}

	double dMoney = atof(strMoney);
	CString strBigMoney = GetBigFormatAmount(dMoney);

	if(!strBigMoney.IsEmpty())
	{
		strBigMoney += "元";
		if(bHaveDecimal)
		{
			strBigMoney += "零";
		}
	}
	strBigMoney += strDecimal;

	return strBigMoney;
}


int SplitString(const TCHAR* psz, TCHAR cTok, CStringArray& ayItem, BOOL bCanEmpty)
{
	CString str = psz;
	TCHAR* p = str.GetBuffer(0);
	TCHAR* e = p;
	TCHAR cEnd = *e;
	int nCount = 0;
	while(cEnd)
	{
		if(*e == _T('\0'))
			cEnd = *e;
		else if(*e == cTok)
			*e = _T('\0');
		
		if(*e)
			e++;
		else
		{
			if (bCanEmpty || *p != _T('\0'))
			{
				ayItem.Add(p);
				nCount++;
			}
			p = ++e;
		}
	}
	return nCount;
}

int SplitString(const TCHAR* psz, TCHAR* pTok1, TCHAR* pTok2, CStringArray& ayItem)
{
	ayItem.RemoveAll();
	
	CString str = psz; int l = str.GetLength();
	CString tok1 = pTok1; int l1 = tok1.GetLength();
	CString tok2 = pTok2; int l2 = tok2.GetLength();
	
	TCHAR* p = str.GetBuffer(0);
	TCHAR* e = p;
	TCHAR cEnd = *e;
	
	CMapStringToString mapTemp;
	
	int nSkip = 0;
	int nReverse = l;
	
	int nMode = 0;
	int nCount = 0;
	while(cEnd)
	{
		nReverse = l - nSkip;
		
		if(*e == '\0')
			cEnd = *e;
		
		if(nMode == 0)
		{
			if(nReverse < l1)
			{
				break;
			}
			
			if(memcmp(e, pTok1, l1) == 0)
			{
				e += l1;
				nSkip += l1;
				
				p = e;
				
				nMode = 1;
				continue;
			}
		}
		else
		{
			if(nReverse < l2)
			{
				break;
			}
			if(memcmp(e, pTok2, l2) == 0)
			{
				*e = '\0';
				e += l2;
				nSkip += l2;
				
				mapTemp.SetAt(p, p);
				//				ayItem.Add(p);
				nCount++;
				
				nMode = 0;
				continue;
			}
		}
		e++;
		nSkip++;
	}
	
	POSITION pos = mapTemp.GetStartPosition();
	while(pos)
	{
		CString strKey, strValue;
		mapTemp.GetNextAssoc(pos, strKey, strValue);
		ayItem.Add(strValue);
	}
	
	return nCount;
}


void SetArrayString(CStringArray& ayItem, LPCTSTR lpszString, TCHAR cTok)
{
	SplitString(lpszString, cTok, ayItem, FALSE);
}

CString GetArrayString(CStringArray& ayItem, int nIndex)
{
	if(ayItem.GetSize() > nIndex)
	{
		return ayItem.GetAt(nIndex);
	}
	return "";
}

void SetMapString(CMapStringToString& mapString, LPCTSTR lpszString, char cSep)
{
	CString strString = lpszString;
	CString strKey;
	CString strText;

	CString strTemp;
	int nFlag = 0;
	int nTemp = 0;

	while(AfxExtractSubString(strTemp, strString, nTemp++, cSep)) 
	{					
		if(nFlag == 0)
		{
			strKey = strTemp;
		}
		else if(nFlag == 1) 
		{
			strText = strTemp;
			strText.Replace(_T(0x10), _T('|'));

			mapString.SetAt(strKey, strText);
		}
				
		nFlag ++;
		nFlag = nFlag < 2 ? nFlag : 0;
	}	
}

void SetMapString(CMapStringToString& mapString, LPCTSTR lpszString, LPCTSTR strExp/*=_T("([^ =,]+)=([^=,]+),")*/, BOOL bMakeLower/* = FALSE*/)
{
	CRegExp exObj(strExp);
	BOOL bMatch = exObj.Exec(lpszString);
	while(bMatch)
	{
		CString strName = exObj.GetMatch(1);
		CString strValue = exObj.GetMatch(2);
		if(bMakeLower)
		{
			strName.MakeLower();
		}
		mapString.SetAt(strName, strValue);
		
		bMatch = exObj.Exec();
	}	
}

CString GetMapString(CMapStringToString& mapString, LPCTSTR lpszKey)
{
	if(lpszKey == NULL)
		return _T("");
	
	CString strValue;
	if(mapString.Lookup(lpszKey, strValue))
	{
		return strValue;
	}
	return _T("");
}

CString SearchMapString(CMapStringToString& mapString, LPCTSTR lpszValue, BOOL bFindAll/* = TRUE*/)
{
	if(lpszValue == NULL)
	{
		return _T("");
	}
	
	CString strKey;
	CString strValue = lpszValue;
	POSITION pos = mapString.GetStartPosition();
	while(pos)
	{
		CString strKey2;
		CString strValue2;
		mapString.GetNextAssoc(pos, strKey2, strValue2);
		if(strValue2.CompareNoCase(strValue) == 0)
		{
			strKey += strKey2;
			if(!bFindAll)
			{
				break;
			}
			strKey += _T("|");
		}
	}
	return strKey;
}
/*
//不需要擦除背景返回TRUE
BOOL IsNeedErase(CWnd* pWnd)
{
	if(pWnd == NULL)
		return FALSE;
	
	TCHAR sClassName[32];
	memset(sClassName, 0, sizeof(sClassName));
    int Count = ::GetClassName (pWnd->GetSafeHwnd(), sClassName, sizeof(sClassName) / sizeof(TCHAR));	
	
	if(_tcsicmp(sClassName, _T("#32770")) == 0)
		return FALSE;
	
	if(_tcsicmp(sClassName, _T("BUTTON")) != 0)
		return FALSE;
	
	return (pWnd->GetStyle() & 0x00000000F) == BS_GROUPBOX;
}*/

LONG ReadDataFromRes(CSmartBuffer& buffer, UINT nIDResource, HMODULE hModule/* = NULL*/, LPSTR szResourceType/* = RT_HTML*/)
{
	// 将资源ID转成资源名称
	LPSTR szResourceName = MAKEINTRESOURCE(LOWORD(nIDResource));

	return ReadDataFromRes(buffer, szResourceName, hModule, szResourceType);
}

LONG ReadDataFromRes(CSmartBuffer& buffer, LPSTR szResourceName, HMODULE hModule/* = NULL*/, LPSTR szResourceType/* = RT_HTML*/)
{
	buffer.Empty();
		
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

int MakeStringRightAlign(CString& strText, int nFormatLen)
{
	int nAdd = 0;
	int nLen = strText.GetLength();
	if(nLen < nFormatLen)
	{
		int nCount = nFormatLen - nLen;
		while(nCount > 0)
		{
			strText.Insert(0, _T(" "));
			nCount--;
			nAdd++;
		}
	}
	return nAdd;
}

/**返回高精度毫秒计时
**
*/
long MyGetTickCount()
{
	static BOOL init = FALSE;
	static BOOL hires = FALSE;
	static __int64 freq = 1;
	if(!init)
	{
		hires = QueryPerformanceFrequency((LARGE_INTEGER *)&freq); 
		if(!hires)
			freq = 1000;
		init = TRUE;
	}
	__int64 now;
	if(hires)
		QueryPerformanceCounter((LARGE_INTEGER *)&now);
	else
		now = GetTickCount();
	return (long)(1000.0f *  (double)now / (double)freq);
}

DWORD GetTickCountInterval(DWORD dwBegin, DWORD dwNow)
{
	if(dwNow == 0)
	{
		dwNow = MyGetTickCount();
	}
	DWORD dwInterval = dwNow - dwBegin;
	if(dwInterval < 0)
	{
		dwInterval = 0xFFFFFFFF - dwBegin + dwNow + 1;
	}
	return dwInterval;
}

CString GetMD5String(CString strSource)
{
	return GetMD5String(strSource.GetBuffer(0), strSource.GetLength());
}

CString GetMD5String(LPCTSTR lpszSource, long lSize)
{
	CString strMD5;
	if(lpszSource != NULL && lSize != 0)
	{
		/*unsigned char szMD5[16] = {0};
		DigestPacket((unsigned char *)lpszSource, lSize, szMD5);
		
		for(int i=0; i<MD5_LENGTH; i++)
		{
			CString str;
			str.Format("%02X", szMD5[i]);
			strMD5 += str;
		}*/

		//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 13:30]
		#if (defined(_TCPIPLIB) || defined(_ZHONGJIN) || defined(_HXUI))  //国密算法适用于xiadan程序,防止病毒库编译不过
		if (m_bCryptedByGM)
		{
			//DigestPacketEx((unsigned char *)lpszSource, lSize, szMD5);
			if(GetCodecVersion() == VERSION_1)
			{
				unsigned char szMD5[32] = {0};
				DigestPacketEx((unsigned char *)lpszSource, lSize, szMD5);
				
				for(int i=0; i<32; i++)
				{
					CString str;
					str.Format("%02X", szMD5[i]);
					strMD5 += str;
				}
			}
			else
			{
				unsigned char szMD5[16] = {0};
				DigestPacket((unsigned char *)lpszSource, lSize, szMD5);
				
				for(int i=0; i<MD5_LENGTH; i++)
				{
					CString str;
					str.Format("%02X", szMD5[i]);
					strMD5 += str;
				}
			}
		} 
		else
		{
			unsigned char szMD5[16] = {0};
			DigestPacket((unsigned char *)lpszSource, lSize, szMD5);
			
			for(int i=0; i<MD5_LENGTH; i++)
			{
				CString str;
				str.Format("%02X", szMD5[i]);
				strMD5 += str;
			}
		}
		#else
		unsigned char szMD5[16] = {0};
		DigestPacket((unsigned char *)lpszSource, lSize, szMD5);
		
		for(int i=0; i<MD5_LENGTH; i++)
		{
			CString str;
			str.Format("%02X", szMD5[i]);
			strMD5 += str;
		}
		#endif
		//__Add_by_lirenbo_SEC_VER_<[53402]>END
	}

	return strMD5;
}


CString encode_base64ex(CString strSource)
{
	CBase64Ex base64;
	CString strValue = base64.Encode(strSource);
	return strValue;
}

CString decode_base64ex(CString strSource)
{
	CBase64Ex base64;
	CString strValue = base64.Decode(strSource);
	return strValue;
}

CString encode_base64(CString strSource)
{
	CBase64 base64;
	CString strValue = base64.Encode(strSource);
	return strValue;
}

CString decode_base64(CString strSource)
{
	CBase64 base64;
	CString strValue = base64.Decode(strSource);
	return strValue;
}

CString encode_url(CString strSource)
{
	LPTSTR pszData = strSource.GetBuffer(0);
	int l1 = strSource.GetLength();

	int l2 = 0;
	char* pszEncode = php_url_encode(pszData, l1, &l2);

	CString strEncode(pszEncode, l2);
	return strEncode;
}

CString decode_url(CString strSource)
{
	LPTSTR pszData = strSource.GetBuffer(0);
	int l1 = strSource.GetLength();

	int l2 = php_url_decode(pszData, l1);

	CString strValue(pszData, l2);
	return strValue;
}

CString encode_base64ex_url(CString strSource)
{
	CString strTemp = encode_base64ex(strSource);
	return encode_url(strTemp);
}

CString decode_base64ex_url(CString strSource)
{
	CString strTemp = decode_url(strSource);
	return decode_base64ex(strTemp);
}

BOOL IsBig5Region()
{
	LANGID wID = GetSystemDefaultLangID();
	if(wID == 0x404 || wID == 0xC04)
	{
		return TRUE;
	}
	return FALSE;
}

//Add by ligaoliang; 2015/06/30 ; 获取父进程一些信息
typedef int (_stdcall* NATIVEAPI) (HANDLE, int, PVOID, int, int);

typedef struct 
{
	DWORD exitStatus;
	DWORD pebBaseAddr;
	DWORD affinityMask;
	DWORD basePriority;
	ULONG uniqueProcessId;
	ULONG parentProcessID;
} PROCESS_BASIC_INFORMATION;


DWORD GetParentProcessID(DWORD dwProcessID)
{
	PROCESS_BASIC_INFORMATION stPbi;
	LONG status;
	HMODULE hModule_nt = LoadLibrary("ntdll.dll");
	NATIVEAPI NtQueryInformationProcess;
	NtQueryInformationProcess=(NATIVEAPI)GetProcAddress(hModule_nt, "NtQueryInformationProcess");
	if(NULL == NtQueryInformationProcess)
	{
		return (DWORD)-1;
	}
	
	HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION, FALSE, dwProcessID);
    if(hProcess)
	{
		status = NtQueryInformationProcess(hProcess, 0, (PVOID)&stPbi, sizeof(PROCESS_BASIC_INFORMATION), NULL);
		CloseHandle(hProcess);
	}
	
	if(!status)
		return (DWORD)stPbi.parentProcessID;
	
	return (DWORD)-1;
}
//Add end;