// ServerCache.cpp: implementation of the CServerCache class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ServerCache.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
typedef BOOL (WINAPI *ODBC_Connect)(LPCSTR pszSourceName, LPCSTR pszUserId = NULL, LPCSTR pszPassword = NULL);
typedef BOOL (WINAPI *ODBC_Execute)(CString sSQL, CStockCache *Result);
typedef BOOL (WINAPI *ODBC_Exit)();

ODBC_Connect g_pfnConnect = NULL;
ODBC_Execute g_pfnExecute = NULL;
ODBC_Exit    g_pfnExit = NULL;
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CServerCache::CServerCache(LPCSTR pszSourceName, LPCSTR pszUserId/* = NULL*/, LPCSTR pszPassword/* = NULL*/)
{
	m_hMyDll = NULL;
	if(!ConnectDSN(pszSourceName,pszUserId,pszPassword))
		exit(0);
}

CServerCache::~CServerCache()
{
	if(m_hMyDll) (*g_pfnExit)();
}
//////////////////////////////////////////////////////////////////////
BOOL CServerCache::Search(const StockFinanceKey *pData,CPtrArray& resultData)
{
	if(CStockCache::Search(pData,resultData)) return true;

	if(Execute(pData)) return CStockCache::Search(pData,resultData);
	return FALSE;
}

CString CServerCache::CreateSQL(const StockFinanceKey *pData)
{
	CString sField,sWhere;
	sField.Format("select [%d]",pData->m_nType & 0x0FFF);

	sWhere = AllTrim(pData->m_szCode);
	if(!sWhere.IsEmpty())
	{
		if(sWhere.GetLength() < 4 || sWhere.Find('*') != -1 || sWhere.Find('?') != -1)
			sWhere = " where zqdm like '" + sWhere;
		else
			sWhere = " where zqdm = '" + sWhere;
		sWhere += "'";
	}
	return sField + sWhere;
}
BOOL CServerCache::Execute(LPCSTR pszSQL)
{
	return (*g_pfnExecute)(pszSQL,this);
}
BOOL CServerCache::Execute(const StockFinanceKey* pData)
{
	return (*g_pfnExecute)(CreateSQL(pData),this);
}

BOOL CServerCache::LoadLibrary()
{
	m_hMyDll = ::LoadLibrary("dboper");
	if(m_hMyDll)
	{
		FARPROC* pProc = (FARPROC*)&g_pfnConnect;
		*pProc = GetProcAddress(m_hMyDll, "ODBCConnect");
		
		pProc = (FARPROC*)&g_pfnExecute;
		*pProc = GetProcAddress(m_hMyDll, "ODBCExecute");
		
		pProc = (FARPROC*)&g_pfnExit;
		*pProc = GetProcAddress(m_hMyDll, "ODBCExit");
		return true;	
	}
	AfxMessageBox("打开 DBOper.dll 时出错!\n");
	TRACE("打开 DBOper.dll 时出错!\n");
	return false;
}

BOOL CServerCache::ConnectDSN(LPCSTR pszSourceName, LPCSTR pszUserId/* = NULL*/, LPCSTR pszPassword/* = NULL*/)
{
	if(m_hMyDll == NULL) if(!LoadLibrary()) return false;
	return (*g_pfnConnect)(pszSourceName,pszUserId,pszPassword);
}
