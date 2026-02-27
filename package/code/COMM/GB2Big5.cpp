//GB2Big5.cpp

#include <stdlib.h>
#include <tchar.h>
#include <windows.h>

#include "tools.h"

//---------------------------------------------------------------------------
// 大五码转GBK码：
// い地チ㎝瓣 --> 中華人民共和國
void __fastcall BIG52GBK(char *szBuf, int nSize/* = 0*/)
{
	if(szBuf == NULL || !strcmp(szBuf, ""))
		return;

	if(nSize == 0)
		nSize = strlen(szBuf);

	wchar_t *pws = new wchar_t[nSize + 1];
	__try
	{
		int nReturn = MultiByteToWideChar(950, 0, szBuf, nSize, pws, nSize + 1);
		BOOL bValue = false;
		nReturn = WideCharToMultiByte(936, 0, pws, nReturn, szBuf, nSize + 1, "?", &bValue);
		szBuf[nReturn] = 0;
	}
	__finally
	{
		delete[] pws;
	}
}

//---------------------------------------------------------------------------
// GBK转大五码
// 中華人民共和國 --> い地チ㎝瓣
void __fastcall GBK2BIG5(char *szBuf, int nSize/* = 0*/)
{
	if(szBuf == NULL || !strcmp(szBuf, ""))
		return;
	
	if(nSize == 0)
		nSize = strlen(szBuf);
	
	wchar_t *pws = new wchar_t[nSize + 1];
	__try
	{
		MultiByteToWideChar(936, 0, szBuf, nSize, pws, nSize + 1);
		BOOL bValue = false;
		WideCharToMultiByte(950, 0, pws, nSize, szBuf, nSize + 1, "?", &bValue);
		szBuf[nSize] = 0;
	}
	__finally
	{
		delete[] pws;
	}
}

//----------------------------------------------------------------------------
// GB2312码转GBK码
// 中华人民共和国 --> 中華人民共和國
void __fastcall GB2GBK(char *szBuf, int nSize/* = 0*/)
{
	if(szBuf == NULL || !strcmp(szBuf, ""))
		return;
	
	if(nSize == 0)
		nSize = strlen(szBuf);

	WORD wLCID = (WORD)MAKELCID(MAKELANGID(LANG_CHINESE, SUBLANG_CHINESE_SIMPLIFIED), SORT_CHINESE_PRC);
	int nReturn = LCMapString(wLCID, LCMAP_TRADITIONAL_CHINESE, szBuf, nSize, NULL, 0);
	if(!nReturn)
		return;

	char *pcBuf = new char[nReturn + 1];
	__try
	{
		wLCID = (WORD)MAKELCID(MAKELANGID(LANG_CHINESE, SUBLANG_CHINESE_SIMPLIFIED), SORT_CHINESE_PRC);
		LCMapString(wLCID, LCMAP_TRADITIONAL_CHINESE, szBuf, nReturn, pcBuf, nReturn + 1);
		strncpy(szBuf, pcBuf, nReturn);
	}
	__finally
	{
		delete[] pcBuf;
	}
}

//---------------------------------------------------------------------------
// GBK码转GB2312码
// 中華人民共和國 --> 中华人民共和国
void __fastcall GBK2GB(char *szBuf, int nSize/* = 0*/)
{
	if(szBuf == NULL || !strcmp(szBuf, ""))
		return;
	
	if(nSize == 0)
		nSize = strlen(szBuf);

	WORD wLCID = (WORD)MAKELCID(MAKELANGID(LANG_CHINESE, SUBLANG_CHINESE_SIMPLIFIED), SORT_CHINESE_BIG5);
	int nReturn = LCMapString(wLCID, LCMAP_SIMPLIFIED_CHINESE, szBuf, nSize, NULL, 0);
	if(!nReturn)
		return;

	char *pcBuf = new char[nReturn + 1];
	__try
	{
		wLCID = (WORD)MAKELCID(MAKELANGID(LANG_CHINESE, SUBLANG_CHINESE_SIMPLIFIED), SORT_CHINESE_BIG5);
		LCMapString(wLCID, LCMAP_SIMPLIFIED_CHINESE, szBuf, nReturn, pcBuf, nReturn + 1);
		strncpy(szBuf, pcBuf, nReturn);
	}
	__finally
	{
		delete []pcBuf;
	}
}

//----------------------------------------------------------------------------
// GB2312码转BIG5码
// 中华人民共和国 --> い地チ㎝瓣
void __fastcall GB2BIG5(char *szBuf, int nSize/* = 0*/)
{
	GB2GBK(szBuf, nSize);
	GBK2BIG5(szBuf, nSize);
}

//----------------------------------------------------------------------------
// BIG5码转GB2312码
// い地チ㎝瓣 --> 中华人民共和国
void __fastcall BIG52GB(char *szBuf, int nSize/* = 0*/)
{
	BIG52GBK(szBuf, nSize);
	GBK2GB(szBuf, nSize);
}
