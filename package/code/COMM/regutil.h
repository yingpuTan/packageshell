#ifndef INC_REGTIL_H
#define INC_REGTIL_H

HKEY GetRegKey(HKEY hRoot, const char **pszSubKey, int nSubKey);

BOOL GetRegStringValue(HKEY hRoot, const char **pszSubKey, int nSubKey, const char *pszEntry, char *pszValue);
BOOL GetRegIntValue(HKEY hRoot, const char **pszSubKey, int nSubKey, const char *pszEntry, DWORD &dwValue);

BOOL SetRegStringValue(HKEY hRoot, const char **pszSubKey, int nSubKey, const char *pszEntry, const char *pszValue);
BOOL SetRegIntValue(HKEY hRoot, const char **pszSubKey, int nSubKey, const char *pszEntry, DWORD dwValue);

#endif