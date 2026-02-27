
#include "stdafx.h"
#include <windows.h>
#include "RegUtil.h"

HKEY GetRegKey(HKEY hRoot, const char **pszSubKey, int nSubKey)
{
	HKEY hSubKey = NULL;
	for (int i = 0;	i < nSubKey; i++)
	{
		DWORD dw;
		if (RegCreateKeyEx(hRoot, pszSubKey[i], 0, REG_NONE,
			REG_OPTION_NON_VOLATILE, KEY_WRITE|KEY_READ, NULL,
			&hSubKey, &dw) == ERROR_SUCCESS)
		{
			if (i > 0)
			{
				RegCloseKey(hRoot);
			}
			hRoot = hSubKey;
		}
		else
		{
			if (i > 0)
			{
				RegCloseKey(hRoot);
			}
			hSubKey = NULL;
			break;
		}
	}
	return hSubKey;
}

BOOL GetRegStringValue(HKEY hRoot, const char **pszSubKey, int nSubKey, const char *pszEntry, char *pszValue)
{
	DWORD dwType, dwCount;
	HKEY hKey = GetRegKey(hRoot, pszSubKey, nSubKey);
	if (!hKey)
	{
		return FALSE;
	}
	LONG lResult = RegQueryValueEx(hKey, (LPTSTR)pszEntry, NULL, &dwType,
		NULL, &dwCount);
	if (lResult == ERROR_SUCCESS)
	{
		if (dwType == REG_SZ)
		{
			lResult = RegQueryValueEx(hKey, (LPTSTR)pszEntry, NULL, &dwType,
				(LPBYTE)pszValue, &dwCount);
			if (lResult == ERROR_SUCCESS)
			{
				pszValue[dwCount] = '\0';
			}
		}
		else
		{
			lResult = -1;
		}
	}
	RegCloseKey(hKey);
	return lResult == ERROR_SUCCESS;
}

BOOL GetRegIntValue(HKEY hRoot, const char **pszSubKey, int nSubKey, const char *pszEntry, DWORD &dwValue)
{
	DWORD dwType, dwCount;
	HKEY hKey = GetRegKey(hRoot, pszSubKey, nSubKey);
	if (!hKey)
	{
		return FALSE;
	}
	dwCount = sizeof(DWORD);
	LONG lResult = RegQueryValueEx(hKey, (LPTSTR)pszEntry, NULL, &dwType,
		(LPBYTE)&dwValue, &dwCount);
	if (lResult == ERROR_SUCCESS)
	{
		if (dwType != REG_DWORD)
		{
			lResult = -1;
		}
	}
	else
	{
		lResult = -1;
	}
	RegCloseKey(hKey);
	return lResult == ERROR_SUCCESS;
}

BOOL SetRegStringValue(HKEY hRoot, const char **pszSubKey, int nSubKey, const char *pszEntry, const char *pszValue)
{
	HKEY hKey = GetRegKey(hRoot, pszSubKey, nSubKey);
	if (!hKey)
	{
		return FALSE;
	}
	LONG lResult = RegSetValueEx(hKey, pszEntry, NULL, REG_SZ,
		(LPBYTE)pszValue, strlen(pszValue) + 1);
	RegCloseKey(hKey);
	return lResult == ERROR_SUCCESS;
}

BOOL SetRegIntValue(HKEY hRoot, const char **pszSubKey, int nSubKey, const char *pszEntry, DWORD dwValue)
{
	HKEY hKey = GetRegKey(hRoot, pszSubKey, nSubKey);
	if (!hKey)
	{
		return FALSE;
	}
	LONG lResult = RegSetValueEx(hKey, pszEntry, NULL, REG_DWORD,
		(LPBYTE)&dwValue, sizeof(dwValue));
	RegCloseKey(hKey);
	return lResult == ERROR_SUCCESS;
}
