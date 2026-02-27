// SqliteWrapper.h: interface for the CSqliteWrapper class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(_SQLITEWRAPPER_H_)
#define _SQLITEWRAPPER_H_

#include "sqlite3.h"
#include "HDTable.h"
#include <afxmt.h>

#define  NS_INSERT	_T("insert")	///< 内容是否需要插入到数据库

class CSqliteDB  
{
public:
	CSqliteDB();
	virtual ~CSqliteDB();
	CString GetDBFile() const { return m_strDBName; }

protected:
	sqlite3* m_pDB;
	CMutex*  m_pDBMutex;
	CString  m_strDBName;
public:
	BOOL    IsOpen();
	CString GetColumnNameString(const CHDTable& table);
	CString GetValueString(const CHDTable& table, int nIndex);
	bool OpenMem();
	static CMutex* GetGlobalMutex() { return &m_GlobalMutex; }
	CMutex* GetLocalMutex() { return &m_LocalMutex; }
	bool ReplaceTable(const CHDTable& table, LPCTSTR strTablename, CString *strColname, int nCol = 1);
	bool Replace(const CHDTable& table, int nIndex, LPCTSTR strTablename, CString *strColname, int nCol = 1);
	bool Update(const CHDTable &table, LPCTSTR strTablename, LPCTSTR strColname);
	bool Update(const CHDTable& table, int nIndex, LPCTSTR strTablename, LPCTSTR strColname);
	bool UpdateTable(const CHDTable &table, LPCTSTR strTablename, LPCTSTR strColname);
	bool ExpandTable(const CHDTable &table, LPCTSTR strTablename);
	bool IsTableExist(LPCTSTR strTablename, bool bIncludeTemp = false);
	bool InsertTableCols(LPCTSTR strTablename, CString *strAddColname, int nAddCol);
	bool InsertTableEx(const CHDTable &table, LPCTSTR strTablename, bool bAddUID = false);
	bool Insert(const CHDTable& table, LPCTSTR strTablename);
	bool DropTable(LPCTSTR strTablename);
	bool InsertTable(const CHDTable& table, LPCTSTR strTablename, bool bTempTable = true, bool bAddUID = false);
	bool Insert(const CHDTable& table, int nIndex, LPCTSTR strTablename);
	bool Close();
	bool Open(LPCTSTR lpszFilename);

	bool ExecFormat(LPCTSTR lpszFormat, ...);
	bool Exec(LPCTSTR lpszSQL);
	int  Exec(LPCTSTR lpszSQL, CHDTable& table);
	int  Exec(LPCTSTR lpszSQL, CHDTable& table, int nTop);

	const char* GetLastError() {
		return sqlite3_errmsg(m_pDB);
	}

	bool Reopen();	

	//将数据dump到一个数据缓冲中
	bool Dump(CSmartBuffer& buffer, bool bOnlyData = false);
	bool DumpTable(CSmartBuffer& buffer, LPCTSTR lpszName);
	
	//
	int BatchRun(LPCTSTR lpszSqls);
private:
	CMutex	m_LocalMutex;
	static	CMutex	m_GlobalMutex;
};

#endif // !defined(_SQLITEWRAPPER_H_)
