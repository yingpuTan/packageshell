/*
 *adolib.cpp
 *实现数据库连接，同时将取得的数据转换成HXTableFile数据格式输出
 *
 *
 */

#include "stdafx.h"
#include "..\..\comm\adolib.h"
#include "adodblib.h"
#include <afxmt.h>

#ifdef __cplusplus
extern "C" {
#endif

CPtrList g_SessionList;
CMutex	 g_lock;

BOOL WINAPI Init()
{	
	g_SessionList.RemoveAll();
	return TRUE;
}

long WINAPI CreateDBSession(const CHAR* pszConnection)
{
	CAdoDBLib* pLib = new CAdoDBLib;
	if(pLib->Open(pszConnection)) {
		CSingleLock lock(&g_lock);
		lock.Lock();
		g_SessionList.AddTail(pLib);
		lock.Unlock();
	}
	else {
		delete pLib;
		return 0;
	}
	return (long)pLib;
}

//删除一个或全部数据库连接
BOOL WINAPI	FreeDBSession(long lSession)
{
	POSITION pos;
	pos = g_SessionList.Find((void *)lSession);
	if(NULL == pos)
		return FALSE;

	CSingleLock lock(&g_lock);
	lock.Lock();
	g_SessionList.RemoveAt(pos);	
	lock.Unlock();
	
	CBaseData* pData = (CBaseData *)lSession;
	delete pData;
	return TRUE;
}

BOOL WINAPI FreeAllDBSession()
{
	CSingleLock lock(&g_lock);
	lock.Lock();

	POSITION pos = g_SessionList.GetHeadPosition();
	while(pos != NULL) {
		CBaseData* pData = (CBaseData *)g_SessionList.GetNext(pos);
		if(pData != NULL)
			delete pData;
	}
	g_SessionList.RemoveAll();

	lock.Unlock();
	return TRUE;
}

//运行存储过程，或是sql语句，成功为TRUE,否则为FALSE
BOOL WINAPI RunCmd(long lSession, const TCHAR* strCommand,
				   void*& pOutData, long& lOutSize, BOOL bNeedData)
{
	if(!g_SessionList.Find((void *)lSession))
		return FALSE;

	CBaseData* pData = (CBaseData *)lSession;
	return pData->RunCmd(strCommand, pOutData, lOutSize, bNeedData);
}

BOOL WINAPI RunCmdDbf(long lSession, const TCHAR* strCommand,
				   void*& pOutData, long& lOutSize)
{
	if(!g_SessionList.Find((void *)lSession))
		return FALSE;

	CBaseData* pData = (CBaseData *)lSession;
	return pData->RunCmdDbf(strCommand, pOutData, lOutSize);
}

BOOL WINAPI RunCmdDbf2(long lSession, const TCHAR* strCommand,
				   void*& pOutData, long& lOutSize)
{
	if(!g_SessionList.Find((void *)lSession))
		return FALSE;

	CBaseData* pData = (CBaseData *)lSession;
	return pData->RunCmdDbf2(strCommand, pOutData, lOutSize);
}

BOOL WINAPI SetDbfMap(long lSession, LPCSTR szSQL)
{
	if(!g_SessionList.Find((void *)lSession))
		return FALSE;

	CBaseData* pData = (CBaseData *)lSession;
	pData->SetDbfMap(szSQL);

	return TRUE;
}


//出现错误是得到错误信息
const char*  GetSessionError(long lSession)
{
	if(!g_SessionList.Find((void *)lSession))
		return FALSE;

	CBaseData* pData = (CBaseData *)lSession;
	return pData->GetLastError();
}

#ifdef __cplusplus
}
#endif