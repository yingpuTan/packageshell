//xbase.h
#ifndef INC_XBASE_H
#define INC_XBASE_H
#pragma	pack(1)
//支持XBASE数据库(dBase、Foxpro 2.6 以下版本)各版本的简单操作。
//支持增加、删除、修改、插入、查找、比较记录。
//不支持SQL语言
//不支持多条记录查询
//记录号从1开始

#include "fileobj.h"
#include "dbf.h"

//struct for xbase
#define DBF_TOP				0		//数据库记录在第一条记录以前
#define DBF_EOF				-1		//数据库记录在最后一条记录以后

#define DBF_NORMAL_RECORD	0x20		//正常记录标志
#define DBF_DELETE_RECORD	0x2A		//已删除的记录
#define DBF_FILE_END		0x1A		//数据库文件结束符

#define DBF_DELETED_ON		0x10000		//有删除标志的记录不可见

#define FieldFlag FileFlag

class CDataBaseFile : public CSupperFileObj
{
public:
	CDataBaseFile();
	CDataBaseFile(LPCTSTR lpszFileName, UINT nOpenFlags);
	
	virtual BOOL Open(LPCTSTR lpszFileName, UINT nOpenFlags);
	virtual void Close();

	long	Append(long lCount = 1, const char* pData = NULL);
	long	Update(const char* pData, BOOL bSubmit = TRUE);
	long	Update(const char* pData, const char* strFieName);
	long	Update(double dData, const char* strFieName);
	long	Update(long   lData, const char* strFieName);
	long	Delete();
	long	DeleteAll(BOOL bCheck = FALSE);
	long	Submit();
	long	Pack();

	char*	LocateFor(const char* strKey, const char* strValue, int nValLen);
	char*	Continue();
	char*	GoTop();
	char*	GoBottom();
	char*	GoTo(long nRecord, BOOL bRefresh = TRUE);
	char*	Skip(long nStep = 1);

	char*	GetFieldBuffer(int nFieCode,int& nFieLen);
	char*	GetFieldBuffer(const char* strFieName,int& nFieLen);

	char*	CompFieldBuffer(int nFieCode,const char* pRecord,int& nFieLen, int nCount = 0);
	char*	CompFieldBuffer(const char* strFieName,const char* pRecord,int& nFieLen, int nCount = 0);

	int		CompRecord(const char* pRecord, int nCount = 0);
	long	CopyToMemory(char* pMemory,long nFirst = -1,long nCount = -1);
	
	long	GetRecordAmount();
	int		GetRecordLength();
	long	GetTotalLength();
	long	GetCurrentRecord();
	int		GetFieldAmount();

	FieldDescr* GetFieldDescr(int nFieCode);
	FieldDescr* GetFieldDescr(const char* strFieName);

	CString GetLastErrorMessage() { return m_strErrorMessage; }

	BOOL  ReadFromDisk();
	BOOL  WriteToDisk();
protected:
	BOOL BuildDataBaseInfo();
	void InitResourceHandle();
public:
	virtual ~CDataBaseFile();
protected:
	FieldFlag	m_FieldHead;

	CString m_strValue;
	int		m_nOffset;

	int*	m_pCompCount;
	int*	m_pSendCount;

	char*	m_szCurRecord;

	CString m_strErrorMessage;

	FieldDescr*	m_pFieDescr;

	CFile*	m_pFile;
};

#pragma pack()
#endif
