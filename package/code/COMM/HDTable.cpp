// HDTable.cpp: implementation of the CHDTable class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "HDTable.h"
#include "libutil.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////////
CString  GetValue(CDataField& data, LPCTSTR lpszID, LPCTSTR lpszSep/* = _T(";")*/)
{
	CString strPattern;
	strPattern.Format(_T("%s=([^=%s]+)%s"), lpszID, lpszSep, lpszSep);
	CRegExp exObj(strPattern);
	if(exObj.Exec((LPCTSTR)data))
	{
		return exObj.GetMatch(1);
	}
	return _T("");
}

bool SetValue(CDataField& data, LPCTSTR lpszID, LPCTSTR lpszValue, LPCTSTR lpszSep/* = _T(";")*/)
{
	CString strPattern;
	strPattern.Format(_T("%s=(.+)%s"), lpszID, lpszSep);

	CString strNew;
	strNew.Format(_T("%s=%s%s"), lpszID, lpszValue, lpszSep);

	CString strOld = (LPCTSTR)data;

	CRegExp exObj(strPattern);
	if(exObj.Exec(strOld))
	{
		strOld.Replace(exObj.GetMatch(0), strNew);			
	}
	else
		strOld += strNew;

	data = strOld;
	return true;
}

//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CHDTable::CHDTable()
{
	m_nColumn = 0;
	Empty();
}

CHDTable::~CHDTable()
{
	Empty();
}

int CHDTable::dump(FILE* outs)
{
	if(outs == 0)
		outs = stdout;

	
	int nItemCount = GetItemCount();
	fprintf(outs, "table: %p\r\n", this);
	fprintf(outs, "column: %d  items: %d \r\n", m_nColumn, nItemCount);
	for(int i = 0; i < m_nColumn; i ++)
		fprintf(outs, "%s\t", GetColumnProperty(i, NS_NAME));

	fprintf(outs, "\r\n------------------------------------------------\r\n");
	for(int j = 0; j < nItemCount; j++)
	{
		for(i = 0; i < m_nColumn; i++)
		{
			fprintf(outs, "%s\t", GetItemText(j, i));
		}
		fprintf(outs, "\r\n");
	}

	return nItemCount;
}
