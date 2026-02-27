// ServerCache.h: interface for the CServerCache class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SERVERCACHE_H__2326DC03_6C22_11D3_BD47_0000210E2661__INCLUDED_)
#define AFX_SERVERCACHE_H__2326DC03_6C22_11D3_BD47_0000210E2661__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "stockcache.h"

class CServerCache : public CStockCache  
{
public:
	BOOL		ConnectDSN(LPCSTR pszSourceName, LPCSTR pszUserId = NULL, LPCSTR pszPassword = NULL);
	BOOL		Search(const StockFinanceKey *pData,CPtrArray& resultData);
	BOOL		Execute(LPCSTR pszSQL);

	virtual	~CServerCache();
	CServerCache(LPCSTR pszSourceName, LPCSTR pszUserId = NULL, LPCSTR pszPassword = NULL);
private:
	CString	CreateSQL(const StockFinanceKey *pData);
	BOOL		Execute(const StockFinanceKey* pData);
	BOOL		LoadLibrary();
	HMODULE	m_hMyDll;
};

#endif // !defined(AFX_SERVERCACHE_H__2326DC03_6C22_11D3_BD47_0000210E2661__INCLUDED_)
