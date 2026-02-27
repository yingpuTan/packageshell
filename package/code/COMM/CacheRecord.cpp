// CacheRecord.cpp: implementation of the CCacheRecord class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "..\comm\struct3.h"
#include "CacheRecord.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CCacheRecord::CCacheRecord()
{
//	m_pData = NULL;
	m_iSize = m_iMaxSize = 0;
	m_iGrowBy = 10;
//	m_i
}

CCacheRecord::~CCacheRecord()
{
	ASSERT_VALID(this);

//	delete[] m_pData;
}

BOOL CCacheRecord::Add(RecordData data)
{
	RecordData *pData = new RecordData;
	ASSERT(pData);

	pData->date[0] = data.date[0];
	pData->date[1] = data.date[1];

	memcpy(pData->szCode[0],data.szCode[0],8);
	memcpy(pData->szCode[1],data.szCode[1],8);

	pData->type[0] = data.type[0];
	pData->type[1] = data.type[1];

	m_pData.AddTail(pData);

	return true;
}

int CCacheRecord::GetSize()
{
	return m_pData.GetCount();
}

BOOL CCacheRecord::Add(const StockFinanceKey *pData)
{

}
