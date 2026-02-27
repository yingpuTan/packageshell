#ifndef __MMINSTALL_H__
#define __MMINSTALL_H__

#include "SmartBuffer.h"

enum Win32Type{
		Win32s,
		WinNT3,
		Win95,
		Win98,
		WinME,
		WinNT4,
		Win2000,
		WinXP,
		Win2003,
		Vista
};
Win32Type IsShellType();

void SetQuanShangID(LPCTSTR lpszQsID);
CString GetQuanShangID();

void MmInstall(UINT uResID);

#define PARENT_TYPE_WINSHELL	0
#define PARENT_TYPE_THS			1
#define PARENT_TYPE_TDX			2
#define PARENT_TYPE_DZH			3
#define PARENT_TYPE_OTHER		4

#define REG_PATH		_T("SoftWare\\HexinSoft")

int GetParentType(DWORD &dwParentPID, CString& strParentExe);

CString GetRegSection(LPCSTR lpszSection);

void SetRegKey(LPCTSTR lpszName, LPCTSTR lpszValue, LPCSTR lpszKey);
CString GetRegKey(LPCTSTR lpszName, LPCTSTR lpszKey);

LONG ReadRegDWORD(LPCTSTR pszSubkey, LPCTSTR pszValName, PDWORD pdw);
LONG WriteRegDWORD(LPCTSTR pszSubkey, LPCTSTR pszValName, DWORD dw);
LONG ReadRegString(LPCTSTR pszSubkey, LPCTSTR pszValName, CString& strValue);
LONG WriteRegString(LPCTSTR pszSubkey, LPCTSTR pszValName, LPCTSTR psz);

CString GetModuleFilePath();

BOOL DeleteDirectory(LPCTSTR lpszDirName);

void EnableDebugPriv(BOOL bEnable = TRUE);

void SkipBreakString(CString& strString);
BOOL MatchSubString(CString& strString, CString& strSubString, BOOL bSkipBreak = FALSE);
CString GetBigFormatAmount(double dAmount);
CString GetBigMoney(CString strMoney);

int SplitString(const TCHAR* psz, TCHAR cTok, CStringArray& ayItem, BOOL bCanEmpty);
int SplitString(const TCHAR* psz, TCHAR* pTok1, TCHAR* pTok2, CStringArray& ayItem);

void SetArrayString(CStringArray& ayItem, LPCTSTR lpszString, TCHAR cTok);
CString GetArrayString(CStringArray& ayItem, int nIndex);

void SetMapString(CMapStringToString& mapString, LPCTSTR lpszString, char cSep);
void SetMapString(CMapStringToString& mapString, LPCTSTR lpszString, LPCTSTR strExp=_T("([^ =,\n]+)=([^,\n]+)"), BOOL bMakeLower = FALSE);
CString GetMapString(CMapStringToString& mapString, LPCTSTR lpszKey);
CString SearchMapString(CMapStringToString& mapString, LPCTSTR lpszValue, BOOL bFindAll = TRUE);

extern BOOL IsNeedErase(CWnd* pWnd);

LONG ReadDataFromRes(CSmartBuffer& buffer, UINT nIDResource, HMODULE hModule = NULL, LPSTR szResourceType = RT_HTML);
LONG ReadDataFromRes(CSmartBuffer& buffer, LPSTR szResourceName, HMODULE hModule = NULL, LPSTR szResourceType = RT_HTML);

int MakeStringRightAlign(CString& strText, int nFormatLen);

long MyGetTickCount();

DWORD GetTickCountInterval(DWORD dwBegin, DWORD dwNow = 0);

#define MD5_LENGTH	16
CString GetMD5String(CString strSource);
CString GetMD5String(LPCTSTR lpszSource, long lSize);
CString encode_base64ex(CString strSource);
CString decode_base64ex(CString strSource);
CString encode_url(CString strSource);
CString decode_url(CString strSource);
CString encode_base64ex_url(CString strSource);
CString decode_base64ex_url(CString strSource);

CString encode_base64(CString strSource);
CString decode_base64(CString strSource);


BOOL IsBig5Region();
DWORD GetParentProcessID(DWORD dwProcessID);
CString GetAllModuleDll(DWORD dParentId);

#endif // __MMINSTALL_H__