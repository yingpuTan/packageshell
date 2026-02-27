#ifndef __ADOLIB__H
#define __ADOLIB__H

#include "stdafx.h"
#ifdef __cplusplus
extern "C" {
#endif
//特殊处理标志定义
#define		UPBINARY		_T("#upbinary#")				//更新二进制数据
#define		GETBINARY		_T("#getbinary#")				//得到二进制数据
//数据公共基类
class CBaseData
{
public:
	virtual ~CBaseData(){};
	virtual BOOL Open(const TCHAR* pszConnection) = 0;
	virtual BOOL IsOpen() = 0;
	virtual BOOL RunCmd(const TCHAR* strCommand, void*& pOutData, long& lOutSize, BOOL bNeedData = TRUE) = 0;
	virtual BOOL RunCmdDbf(const TCHAR* strCommand, void*& pOutData, long& lOutSize) = 0;
	virtual BOOL RunCmdDbf2(const TCHAR* strCommand, void*& pOutData, long& lOutSize) = 0;
	virtual BOOL SetDbfMap(LPCSTR str) = 0;
	virtual const TCHAR*   GetLastError() = 0;	
	virtual BOOL UpdateBinary(const TCHAR* pszTable, const TCHAR* pszFilter, 
		const TCHAR* pszField, char* pData, long lSize, void*& pOutData, long& lOutSize) = 0;
	virtual BOOL GetBinaryData(const TCHAR* pszTable, const TCHAR* pszFilter, 
		const TCHAR* pszField, char* pData, long lSize, void*& pOutData, long& lOutSize) = 0;
};


BOOL WINAPI Init();

//创建一个到数据库的连接
long WINAPI CreateDBSession(const CHAR* pszConnection);	

//删除一个或全部数据库连接
BOOL WINAPI	FreeDBSession(long lSession);
BOOL WINAPI FreeAllDBSession();

//运行存储过程，或是sql语句，成功为TRUE,否则为FALSE
//成功之后数据存放在pOutData
BOOL WINAPI RunCmd(long lSession, const TCHAR* strCommand, 
				   void*& pOutData, long& lOutSize, BOOL bNeedData = TRUE);
				   
//运行查询请求。返回单表的记录
BOOL WINAPI RunCmdDbf(long lSession, const TCHAR* strCommand, 
				   void*& pOutData, long& lOutSize);

//运行存储过程，存储过程第一个集合是返回吗
BOOL WINAPI RunCmdDbf2(long lSession, const TCHAR* strCommand, 
				   void*& pOutData, long& lOutSize);

BOOL WINAPI SetDbfMap(long lSession, LPCSTR szSQL);

BOOL WINAPI UpdateBinary(long lSession, const TCHAR* pszTable, const TCHAR* pszFilter, 
		const TCHAR* pszField, char* pData, long lSize, void*& pOutData, long& lOutSize);

BOOL WINAPI GetBinaryData(long lSession, const TCHAR* pszTable, const TCHAR* pszFilter, 
		const TCHAR* pszField, char* pData, long lSize, void*& pOutData, long& lOutSize);
//出现错误是得到错误信息
const char* GetSessionError(long lSession);

#ifdef __cplusplus
}
#endif

#endif