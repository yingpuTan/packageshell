
//
#include "stdafx.h"
#include "Registry.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//////////////////////////////////////////////////////////////////////
//Registry Functions
CRegistry::CRegistry()
{
	m_hkeySubkey = NULL;
	
	m_bClose = TRUE;
}

CRegistry::CRegistry(BOOL bReadOnly, HKEY hkeyRoot, LPCTSTR pszSubkey)
{
	m_hkeySubkey = NULL;
	OpenSubkey(bReadOnly, hkeyRoot, pszSubkey);
}

CRegistry::~CRegistry()
{
	CloseKey();
}


LONG CRegistry::OpenSubkey(BOOL bReadOnly, HKEY hkeyRoot, LPCTSTR pszSubkey)
{
	CloseKey();
	LONG lErr = ERROR_SUCCESS;
	m_bClose = TRUE;
	if(pszSubkey == NULL || pszSubkey[0] == _T('\0'))
	{
		m_hkeySubkey = hkeyRoot;
		m_bClose = FALSE;
	}
	else
	{
		if (bReadOnly)
		{
			lErr = ::RegOpenKeyEx(hkeyRoot, pszSubkey, 0, 
									KEY_QUERY_VALUE, &m_hkeySubkey); 
		} 
		else
		{
			DWORD dwDisposition;
			lErr = RegCreateKeyEx(hkeyRoot, pszSubkey, 0, NULL, 
						REG_OPTION_NON_VOLATILE, KEY_QUERY_VALUE | KEY_SET_VALUE, 
						NULL, &m_hkeySubkey, &dwDisposition);
		}
		TCHAR szTemp[256];
		FormatMessage(FORMAT_MESSAGE_FROM_SYSTEM, NULL, lErr, 
							MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
							szTemp, sizeof(szTemp), NULL);
	}
	
	return lErr;
}

void CRegistry::CloseKey()
{
	if (m_hkeySubkey != NULL && m_bClose)
	{ 
		::RegCloseKey(m_hkeySubkey); 
		m_hkeySubkey = NULL;
	}
}

DWORD CRegistry::GetMultiStringLength(LPCTSTR psz)
{
	for (DWORD cch = 0; psz[cch] != 0; cch += 1 + lstrlen(&psz[cch]));
	return sizeof(TCHAR) * (cch + 1);
}

BOOL CRegistry::FindMultiString(LPCTSTR psz, LPCTSTR pszFind)
{
	for (DWORD cch = 0; psz[cch] != 0; cch += 1 + lstrlen(&psz[cch]))
	{
		if(!_tcscmp(&psz[cch], pszFind))
		{
			return TRUE;
		}
	}
	return FALSE;
}

BOOL CRegistry::CompMultiString(LPTSTR psz1, LPTSTR psz2)
{
	if(psz1 == NULL || psz2 == NULL)
	{
		return FALSE;
	}
	
	DWORD dwLen1 = GetMultiStringLength(psz1);
	DWORD dwLen2 = GetMultiStringLength(psz2);
	
	for(LPTSTR lp1 = psz1; *lp1;)
	{		
		for(LPTSTR lp2 = psz2; *lp2;)
		{
			if(!_tcscmp(lp2, lp1))
			{
				break;
			}
			lp2 += _tcslen(lp2) + 1;
		}
		if(*lp2)
		{
			int nlen1 = _tcslen(lp1) + 1;			
			int nlen2 = _tcslen(lp2) + 1;
			dwLen1 -= nlen1;
			dwLen2 -= nlen2;
			if(dwLen1 <= 0 || dwLen2 <= 0)
			{
				return FALSE;
			}
			memmove(lp1, lp1 + nlen1, dwLen1);
			memmove(lp2, lp2 + nlen2, dwLen2);
		}
		else
		{
			lp1 += _tcslen(lp1) + 1;
		}
	}
	
	return TRUE;
}

BOOL CRegistry::DeleteMultiString(LPTSTR psz, LPCTSTR pszFind)
{
	if(psz == NULL || pszFind == NULL)
	{
		return FALSE;
	}
	int nlen = _tcslen(pszFind);
	if(nlen <= 0)
	{
		return TRUE;
	}
	TCHAR* pTemp = (TCHAR*)new TCHAR(nlen + 2);
	memset(pTemp, 0, sizeof(TCHAR)*(nlen+2));
	_tcscpy(pTemp, pszFind);
	BOOL bRet = CompMultiString(psz, pTemp);
	delete [] pTemp;
	return bRet;
}


LONG CRegistry::GetDWORD(LPCTSTR pszValName, PDWORD pdw) const 
{
	DWORD cbData = sizeof(pdw);
	return GetVal(pszValName, (PBYTE) pdw, &cbData);
}

LONG CRegistry::SetDWORD(LPCTSTR pszValName, DWORD dw) const 
{
	return SetVal(pszValName, REG_DWORD, (BYTE*) &dw, sizeof(dw));
}

LONG CRegistry::GetString(LPCTSTR pszValName, LPTSTR psz, int nMaxSize) const 
{
	DWORD cbData = nMaxSize;
	return GetVal(pszValName, (PBYTE) psz, &cbData);
}

LONG CRegistry::SetString(LPCTSTR pszValName, LPCTSTR psz) const 
{
	DWORD cb = psz == NULL ? 0 : sizeof(TCHAR) * (lstrlen(psz) + 1);
	return SetVal(pszValName, REG_SZ, (PBYTE) psz, cb);
}

LONG CRegistry::GetMultiString(LPCTSTR pszValName, LPTSTR psz, int nMaxSize) const 
{
	return GetString(pszValName, psz, nMaxSize);
}

LONG CRegistry::SetMultiString(LPCTSTR pszValName, LPCTSTR psz) const 
{
	return SetVal(pszValName, REG_MULTI_SZ, (PBYTE) psz, 
						GetMultiStringLength(psz));
}

LONG CRegistry::AddMultiString(LPCTSTR pszValName, LPCTSTR psz) const
{
	DWORD cch = GetMultiStringLength(psz);
	DWORD cbOrig = 0;
	
	GetSize(pszValName, &cbOrig);

	if((cch + cbOrig) <= 0)
	{
		return -1;
	}
	TCHAR* pszNew = (TCHAR*)new TCHAR[cbOrig + cch];
	memset(pszNew, 0, sizeof(TCHAR)*(cbOrig+cch));
	LONG lRet = GetMultiString(pszValName, pszNew, cbOrig);
	
	if(!FindMultiString(pszNew, psz))
	{
		// Append our new stuff to the end of the buffer
		// Subtract 1 for extra terminating 0 char
		LPTSTR pszInc = (LPTSTR) ((PBYTE) pszNew + cbOrig) - 1;
		memcpy(pszInc, psz, cch);

		// Append our strings
		lRet = SetMultiString(pszValName, pszNew);
	}
	delete [] pszNew;

	return lRet;
}

LONG CRegistry::GetBinary(LPCTSTR pszValName, PBYTE pb, PDWORD pcbData) const 
{
	return GetVal(pszValName, pb, pcbData);
}

LONG CRegistry::SetBinary(LPCTSTR pszValName, CONST BYTE* pb, int nSize) const 
{
	return SetVal(pszValName, REG_BINARY, pb, nSize);
}

LONG CRegistry::GetSize(LPCTSTR pszValName, PDWORD pdw) const
{
	return GetVal(pszValName, NULL, pdw);
}


LONG CRegistry::GetVal(LPCTSTR pszValName, PBYTE pbData, PDWORD pcb) const 
{
	return ::RegQueryValueEx(m_hkeySubkey, pszValName, 
							NULL, NULL, pbData, pcb);
}

LONG CRegistry::SetVal(LPCTSTR pszValName, DWORD dwType, CONST BYTE *pbData, DWORD cb) const 
{
	if(pbData == NULL)
	{
		return ::RegDeleteValue(m_hkeySubkey, pszValName);
	}
	return ::RegSetValueEx(m_hkeySubkey, pszValName, 
							0, dwType, pbData, cb);
}
/*================================================================
 函数描述:	得到一个键下的所以ValueName
				
 输入参数:	ayValueName		存放所有枚举到的ValueName

 返回值:    枚举到的个数

 创建信息:	2004年7月18日 23:24 By ZhangYuBo  
=================================================================*/
LONG CRegistry::EnumValueName(CStringArray &ayValueName)
{
    CHAR  achValue[MAX_PATH]; 
    DWORD cchValue = MAX_PATH; 
	LONG  lResult = 0;
	int	  nIndex = 0;
	do 
	{
		cchValue = MAX_PATH; 
        achValue[0] = '\0'; 
        lResult = RegEnumValue(m_hkeySubkey, nIndex, achValue, 
            &cchValue, 
            NULL, 
            NULL,    // &dwType, 
            NULL,    // &bData, 
            NULL);   // &bcData 
		if(lResult != ERROR_SUCCESS)
		{
			break;
		}
		ayValueName.Add(achValue);
		nIndex ++;
	}
	while(TRUE);
	return ayValueName.GetSize();
}

//////////////////////////////////////////////////////////////////////

