/************************************************************************/
/* sqlite 一些有用的函数的封装                                           */
/************************************************************************/
#ifndef __SQLITE_AUX_H__
#define __SQLITE_AUX_H__
#include <sqlite3.h>

/**Dump 一个数据表 **/
template <class T>
int sqlite_DumpTable(sqlite3* pDB, const char* pszName, T Output)
{
	ASSERT(pDB);
	char szBuf[4096];
	char szQuotes[2048];
	char szItem[128];
	char szItems[1024];

	sprintf(szBuf, "pragma table_info('%s');", pszName);
	sqlite3_stmt* pTableInfo = NULL;
	if(SQLITE_OK != sqlite3_prepare(pDB, szBuf, -1, &pTableInfo, NULL))
		return -1;

	strcpy(szBuf, "insert into '%s' (%s) values (%s);");
	szItems[0] = 0;
	szItem[0] = 0;
	szQuotes[0] = 0;
	int nColumn = sqlite3_column_count(pTableInfo);
	while(sqlite3_step(pTableInfo) == SQLITE_ROW)
	{
		strcat(szItems, (const char*)sqlite3_column_text(pTableInfo, 1));
		strcat(szItems, ",");

		sprintf(szItem, "quote(\"%s\")", (const char*)sqlite3_column_text(pTableInfo, 1));
		strcat(szQuotes, szItem);
		strcat(szQuotes, " || ', ' || ");
	}

	szItems[strlen(szItems) - 1 ] = 0;
	szQuotes[strlen(szQuotes) - 11] = 0;
	sqlite3_finalize(pTableInfo);
	sprintf(szBuf, "'INSERT INTO \"%s\" (%s) VALUES (' || %s || ');' ", pszName, szItems, szQuotes);
	sprintf(szQuotes, "select %s from %s;", szBuf, pszName);

	if(SQLITE_OK != sqlite3_prepare(pDB, szQuotes, -1, &pTableInfo, NULL))
		return -1;

	if(sqlite3_step(pTableInfo) == SQLITE_ROW)
	{
		sprintf(szBuf, "DELETE FROM %s;\r\n", pszName);
		Output(szBuf);
	}
	sqlite3_reset(pTableInfo);

	while(SQLITE_ROW == sqlite3_step(pTableInfo))
	{
		Output((const char*)sqlite3_column_text(pTableInfo, 0));
		Output("\r\n");
	}
	sqlite3_finalize(pTableInfo);
	return 0;
}

/**Dump整个数据库**/
template <class T>
int sqlite_Dump(sqlite3* pDB, bool bDumpCreate, T Output)
{
	ASSERT(pDB);
	const char* pszCreate = "select * from sqlite_master;";
	sqlite3_stmt* pStmt = NULL;
	if(SQLITE_OK != sqlite3_prepare(pDB, pszCreate, -1, &pStmt, NULL))
		return -1;

	Output("BEGIN TRANSACTION;\r\n");
	while(sqlite3_step(pStmt) == SQLITE_ROW)
	{		
		if(strcmp("table", (const char*)sqlite3_column_text(pStmt, 0)) == 0) 
		{
			if(strcmp("sqlite_sequence", (const char*)sqlite3_column_text(pStmt, 1)) == 0)
			{
				Output("DELETE FROM sqlite_sequence;\r\n");
			}
			else if(bDumpCreate)
			{
				Output((const char *)sqlite3_column_text(pStmt, 4));
				Output(";\r\n");
			}

			sqlite_DumpTable(pDB, (const char*)sqlite3_column_text(pStmt, 1), Output);
		}
	}
	sqlite3_finalize(pStmt);

	Output("COMMIT;\r\n");
	return 0;
}

char* GetSql(const char* pszBuf, int nStart, int& nLen, char cSep=';')
{
	char* pData= (char *)pszBuf + nStart;
	char* pRet = pData;
	nLen = 0;

	while(*pData != '\0')
	{
		nLen ++;
		if(*pData == cSep)
		{
			*pData = '\0';
			break;
		}
		pData++;
	}
	return pRet;
}

int sqlite_RunBuffer(sqlite3* pDB, const char* pszBuf)
{
	int count = 0;
	int nLen = 0;
	int nStart = 0;
	while(1)
	{
		nLen = 0;
		char* pszSql = GetSql(pszBuf, nStart, nLen, ';');
		if(nLen <= 0)
			break;
	
		nStart += nLen;
		if(SQLITE_OK == sqlite3_exec(pDB, pszSql, NULL, NULL, NULL))
			count ++;
	}
	return count;
}

#endif //__SQLITE_AUX_H__