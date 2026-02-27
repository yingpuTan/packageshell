// SqliteWrapper.cpp: implementation of the CSqliteWrapper class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SqliteWrapper.h"
#include "SqliteAux.h"
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
#define  TEST_TIME 10

CMutex	CSqliteDB::m_GlobalMutex;

CSqliteDB::CSqliteDB()
{
	m_pDB = NULL;
	m_pDBMutex = NULL;
}

CSqliteDB::~CSqliteDB()
{
	if(m_pDBMutex)
	{
		Close();
		delete m_pDBMutex;
	}
}

BOOL CSqliteDB::IsOpen()
{
	return m_pDB != NULL;
}

bool CSqliteDB::Close()
{
	if(!IsOpen())
		return true;

	CSingleLock lock(m_pDBMutex, TRUE);
	int nRet = SQLITE_OK;
	long lCount = 0;

	while(m_pDB)
	{
		nRet = sqlite3_close(m_pDB);
		if(nRet != SQLITE_OK)	
		{
			CString strMsg;
			strMsg.Format(_T("sqlite close失败(%d):[%d]%s"), lCount, nRet, sqlite3_errmsg(m_pDB));			
			OutputDebugString(strMsg);			
		}

		if(nRet == SQLITE_BUSY || nRet == SQLITE_LOCKED)
		{
			lCount ++;
			if(lCount > TEST_TIME * 10)
				break;

			Sleep(30);
			continue;
		}
		break;			
	}

	if(m_pDB && nRet == SQLITE_OK)
		m_pDB = NULL;
	else if(m_pDB)
		return false;

	return true;
}

bool CSqliteDB::Open(LPCTSTR lpszFilename)
{
	if(lpszFilename != NULL)
		m_strDBName = lpszFilename;

	if(!m_pDBMutex)
	{
		CString strUnique(m_strDBName);
		strUnique.Replace(_T('\\'), _T('-'));
		m_pDBMutex = new CMutex(FALSE, strUnique);
	}

	return sqlite3_open(m_strDBName, &m_pDB) == SQLITE_OK;
}

bool CSqliteDB::Reopen()
{	
	Close();
	return Open(NULL);
}

bool CSqliteDB::Exec(LPCTSTR lpszSQL)
{
	CSingleLock lock(m_pDBMutex, TRUE);

	//OutputDebugString(lpszSQL);
	int  nRet = SQLITE_OK;
	long lCount = 0;
	while(1)
	{
		nRet = sqlite3_exec(m_pDB, lpszSQL, NULL, NULL, NULL);

		if(nRet != SQLITE_OK)	
		{
			CString strMsg;
			strMsg.Format(_T("sqlite ***执行失败***(%d):%s  => [%d]%s"), lCount, lpszSQL, nRet, sqlite3_errmsg(m_pDB));			
			OutputDebugString(strMsg);			
		}
		else
			break;

		if(nRet == SQLITE_LOCKED)
		{
			lCount ++;
			if(lCount > TEST_TIME)
				break;

			Sleep(30);
			continue;
		}

		break;		
	}

//	CString strMsg;
//	strMsg.Format(_T("sqlite 执行成功(%d):%s"), lCount, lpszSQL);
//	OutputDebugString(strMsg);

	return nRet == SQLITE_OK;
}

bool CSqliteDB::ExecFormat(LPCTSTR lpszFormat, ...)
{
	va_list value;

	va_start( value, lpszFormat);     /* Initialize variable arguments. */
	char *lpszSql = sqlite3_vmprintf(lpszFormat, value);
	va_end( value );  
	
	bool bRet = Exec(lpszSql);		
	sqlite3_free(lpszSql);

	return bRet;
}

int CSqliteDB::Exec(LPCTSTR lpszSQL, CHDTable& table, int nTop)
{	
	CString strSQL, strAdd;
	if(nTop > 0)
	{
		strSQL = lpszSQL;
		strSQL.TrimRight(';');
		strAdd.Format(" LIMIT %d", nTop);
		strSQL += strAdd;
		lpszSQL = strSQL;
	}
	return Exec(lpszSQL, table);
}

int CSqliteDB::Exec(LPCTSTR lpszSQL, CHDTable& table)
{
	table.Empty();
	CSingleLock lock(m_pDBMutex, TRUE);
	sqlite3_stmt* pStmt = NULL;

	//OutputDebugString(lpszSQL);

	int  nRet = SQLITE_OK;
	long lCount = 0;

	while(1)
	{

		nRet = sqlite3_prepare(m_pDB, lpszSQL, strlen(lpszSQL), &pStmt, NULL);

		
		if(nRet != SQLITE_OK)	
		{
			CString strMsg;
			strMsg.Format(_T("sqlite ***执行失败***(%d):%s  => [%d]%s"), lCount, lpszSQL, nRet, sqlite3_errmsg(m_pDB));			
			OutputDebugString(strMsg);
		}
		else
			break;


		if(nRet == SQLITE_LOCKED)
		{
			lCount ++;
			if(lCount > TEST_TIME)
				break;

			Sleep(30);
			continue;
		}
		break;
	}

	if(nRet != SQLITE_OK)
		return -1;

	int nColumn = sqlite3_column_count(pStmt);
	if(nColumn <= 0)
	{
		sqlite3_finalize(pStmt);
		return -2;
	}

	table.SetColumnNumber(nColumn);

	int  nIndex = 0;

	for(int i = 0; i < nColumn; i++)	//Read Header
		table.SetColumnProperty(i, NS_NAME, sqlite3_column_name(pStmt, i));

//#ifdef _DEBUG
	DWORD dwBegin = GetTickCount();
//#endif
	while(sqlite3_step(pStmt) == SQLITE_ROW)
	{
		nIndex = table.InsertItem();
		if(nIndex < 0)
			continue;

		for(int i = 0; i < nColumn; i ++)
		{
			const unsigned char* pszData = sqlite3_column_text(pStmt, i);
			if(pszData == NULL)
				table.SetItemText(nIndex, i, "");
			else
				table.SetItemText(nIndex, i, (LPCTSTR)pszData);
		}
		table.SetItemProperty(nIndex, "chk", 1);
	}	
	
	sqlite3_finalize(pStmt);

	/*
#ifdef _DEBUG
	TRACE("Exec SQL.行数:%d 列数：%d 时间：%d\n", table.GetItemCount(), nColumn, GetTickCount() - dwBegin);
#else
	CString strTrace;
	strTrace.Format("Exec SQL.行数:%d 列数：%d 时间：%d\n", table.GetItemCount(), nColumn, GetTickCount() - dwBegin);
	OutputDebugString(strTrace);
#endif
	*/

	return table.GetItemCount();
}

bool CSqliteDB::Insert(const CHDTable& table, int nIndex, LPCTSTR strTablename)	//insert one row into table
{
	ASSERT(nIndex >= 0);
	ASSERT(strTablename != NULL);

	if(nIndex >= table.GetItemCount())
		return false;

	CString strSQL;
	strSQL.Format("INSERT INTO %s(%s)VALUES(%s);", strTablename, GetColumnNameString(table), GetValueString(table, nIndex));

	return Exec(strSQL);
}

bool CSqliteDB::Insert(const CHDTable &table, LPCTSTR strTablename)
{
	Exec("BEGIN TRANSACTION;");
	for(int i = 0;i < table.GetItemCount();i++)
		Insert(table, i, strTablename);
	return Exec("COMMIT;");
}

bool CSqliteDB::InsertTable(const CHDTable &table, LPCTSTR strTablename, bool bTempTable, bool bAddUID)
{
	CString strSQL;
	CString strName = GetColumnNameString(table);
	if(bAddUID)
		strName = _T("UID INTEGER PRIMARY KEY,") + strName;
	if(bTempTable)
		strSQL.Format("CREATE TEMP TABLE %s(%s)", strTablename, strName);
	else
		strSQL.Format("CREATE TABLE %s(%s)", strTablename, strName);

	Exec(strSQL);
	return Insert(table, strTablename);
}

bool CSqliteDB::IsTableExist(LPCTSTR strTablename, bool bIncludeTemp)
{
	CString strSQL;
	CHDTable tmptable;
	strSQL.Format("SELECT name FROM sqlite_master WHERE type='table' AND name='%s'", strTablename);
	if(Exec(strSQL, tmptable) > 0)
		return true;

	if(bIncludeTemp)
	{
		strSQL.Format("SELECT name FROM sqlite_temp_master WHERE type='table' AND name='%s'", strTablename);
		if(Exec(strSQL, tmptable) > 0)
			return true;
	}

	return false;
}

bool CSqliteDB::InsertTableEx(const CHDTable &table, LPCTSTR strTablename, bool bAddUID)
{
	if(!IsTableExist(strTablename))	//没有该表格，需要创建
		return InsertTable(table, strTablename, false, bAddUID);
	else	//检查是否有需要增加的列
	{
		if(!ExpandTable(table, strTablename))
			return false;
		return Insert(table, strTablename);
	}
}

bool CSqliteDB::ExpandTable(const CHDTable &table, LPCTSTR strTablename)
{
	bool res = false;
	int nCol = table.GetColumnNumber();
	int nAddCol = 0;	//需要添加的表列数量
	CString* strAddColname = new CString[nCol];	//需要添加的表列
	CString strCurAddColname;
	for(int i = 0;i < nCol;i++)
	{
		strCurAddColname = table.GetColumnProperty(i, NS_NAME);;
		if(!ExecFormat("SELECT %s FROM %s WHERE 1>2", strCurAddColname, strTablename))	//如果表列不存在则创建
		{
			strAddColname[nAddCol] = strCurAddColname;
			nAddCol++;
		}
	}
	res = InsertTableCols(strTablename, strAddColname, nAddCol);
	delete[] strAddColname;
	return res;
}

bool CSqliteDB::InsertTableCols(LPCTSTR strTablename, CString *strAddColname, int nAddCol)
{
	if(nAddCol <= 0)
		return true;
	int i;
	CString strSQL ,strTableHeader, strOldTableHeader;
	CHDTable table;
	strSQL.Format("SELECT * FROM %s WHERE 2>1;", strTablename);
	Exec(strSQL, table);
	int nOldCol = table.GetColumnNumber();
	for(i=0;i<nOldCol;i++)
		strTableHeader += table.GetColumnProperty(i, NS_NAME) + ",";
	strTableHeader.TrimRight(',');
	strOldTableHeader = strTableHeader;
	Exec("BEGIN TRANSACTION;");

	ExecFormat("CREATE TEMP TABLE %s_backup(%s);", strTablename, strTableHeader);
	ExecFormat("INSERT INTO %s_backup SELECT * FROM %s;", strTablename, strTablename);
	ExecFormat("DROP TABLE %s;", strTablename);

	for(i=0;i<nAddCol;i++)
		strTableHeader += "," + strAddColname[i];

	ExecFormat("CREATE TABLE %s(%s);", strTablename, strTableHeader);
	ExecFormat("INSERT INTO %s(%s) SELECT * FROM %s_backup;", strTablename, strOldTableHeader, strTablename);
	ExecFormat("DROP TABLE %s_backup;", strTablename);

	Exec("COMMIT;");

	return true;
}

bool CSqliteDB::DropTable(LPCTSTR strTablename)
{
	CString strSQL;
	strSQL.Format("DROP TABLE %s", strTablename);
	return Exec(strSQL);
}

CString CSqliteDB::GetColumnNameString(const CHDTable &table)
{
	CString strName;
	for(int i = 0;i < table.GetColumnNumber();i++)
	{
		strName += table.GetColumnProperty(i, NS_NAME);
		strName += ",";
	}
	strName.TrimRight(',');
	return strName;
}

CString CSqliteDB::GetValueString(const CHDTable &table, int nIndex)
{
	CString strValue;
	for(int i = 0;i < table.GetColumnNumber();i++)
	{
		strValue += "'";
		strValue += table.GetItemText(nIndex, i);
		strValue += "',";
	}
	strValue.TrimRight(',');
	return strValue;
}

bool CSqliteDB::UpdateTable(const CHDTable &table, LPCTSTR strTablename, LPCTSTR strColname)
{
	if(!IsTableExist(strTablename))	//没有该表格，需要创建
		return InsertTable(table, strTablename, false);
	else	//检查是否有需要增加的列
	{
		if(!ExpandTable(table, strTablename))
			return false;
		return Update(table, strTablename, strColname);
	}
}

bool CSqliteDB::Update(const CHDTable &table, int nIndex, LPCTSTR strTablename, LPCTSTR strColname)
{
	ASSERT(nIndex >= 0);
	ASSERT(strTablename != NULL);

	if(nIndex >= table.GetItemCount())
		return false;

	CString strSQL;
	CHDTable tmp;
	strSQL.Format("SELECT %s FROM %s WHERE %s='%s'", strColname, strTablename, strColname, table.GetItemText(nIndex, strColname));
	if(Exec(strSQL, tmp) == 0)
		return Insert(table, nIndex, strTablename);

	strSQL.Format("UPDATE %s SET ", strTablename);

	CString strTemp;
	for(int i = 0;i < table.GetColumnNumber();i++)
	{
		strTemp.Format("%s='%s',", table.GetColumnProperty(i, NS_NAME), table.GetItemText(nIndex, i));
		strSQL += strTemp;
	}
	strSQL.TrimRight(',');

	strTemp.Format(" WHERE %s='%s'", strColname, table.GetItemText(nIndex, strColname));
	strSQL += strTemp;
	return Exec(strSQL);
}

bool CSqliteDB::Update(const CHDTable &table, LPCTSTR strTablename, LPCTSTR strColname)
{
	Exec("BEGIN TRANSACTION;");
	for(int i = 0;i < table.GetItemCount();i++)
		Update(table, i, strTablename, strColname);
	return Exec("COMMIT;");
}

bool CSqliteDB::ReplaceTable(const CHDTable &table, LPCTSTR strTablename, CString *strColname, int nCol)
{
	if(!IsTableExist(strTablename))	//没有该表格，需要创建
		return InsertTable(table, strTablename, false, true);
	else	//检查是否有需要增加的列
	{
		if(!ExpandTable(table, strTablename))
			return false;
		Exec("BEGIN TRANSACTION;");
		for(int i = 0;i < table.GetItemCount();i++)
			Replace(table, i, strTablename, strColname, nCol);
		return Exec("COMMIT;");
	}
}

bool CSqliteDB::Replace(const CHDTable& table, int nIndex, LPCTSTR strTablename, CString *strColname, int nCol)
{
	ASSERT(nIndex >= 0);
	ASSERT(strTablename != NULL);
	ASSERT(strColname != NULL);

	if(nIndex >= table.GetItemCount())
		return false;

	CString strSQL, strTemp;
	strSQL.Format("DELETE FROM %s WHERE ", strTablename, GetColumnNameString(table), GetValueString(table, nIndex));
	for(int i = 0;i < nCol;i++)
	{
		strTemp.Format("%s='%s'", strColname[i], table.GetItemText(nIndex, strColname[i]));
		strSQL += strTemp;
		if(i < nCol - 1)
			strSQL += _T(" AND ");
	}

	Exec(strSQL);

	return Insert(table, nIndex, strTablename);
}

bool CSqliteDB::OpenMem()
{
	if(m_pDBMutex == NULL)
		m_pDBMutex = new CMutex;
	return sqlite3_open(_T(":memory:"), &m_pDB) == SQLITE_OK;
}

class DumpOut
{
public:
	DumpOut(CSmartBuffer* pBuffer)
		:m_pBuffer(pBuffer)
	{
	}

	int operator() (LPCTSTR lpszText) {
		m_pBuffer->Append(lpszText);
		return 0;
	}
protected:
	CSmartBuffer* m_pBuffer;
};

bool CSqliteDB::Dump(CSmartBuffer& buffer, bool bOnlyData)
{
	sqlite_Dump(this->m_pDB, !bOnlyData, DumpOut(&buffer));
	return true;
}

int CSqliteDB::BatchRun(LPCTSTR lpszSqls)
{
	return sqlite_RunBuffer(this->m_pDB, lpszSqls);
}

bool CSqliteDB::DumpTable(CSmartBuffer& buffer, LPCTSTR lpszName)
{
	sqlite_DumpTable(this->m_pDB, lpszName, DumpOut(&buffer));
	return true;
}
