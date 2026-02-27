// CacheRecord.h: interface for the CCacheRecord class.
//
#include "struct3.h"
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CACHERECORD_H__94BD47A4_95A2_11D3_8F92_0000210E2661__INCLUDED_)
#define AFX_CACHERECORD_H__94BD47A4_95A2_11D3_8F92_0000210E2661__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

struct RecordData{
		char	szCode[2][8];
		short	type[2];
		long	date[2];
};

class CCacheRecord : public CObject  
{
public:
	BOOL Add(const StockFinanceKey *pData);
	int GetSize();
	BOOL Add(RecordData data);
	CCacheRecord();
	virtual ~CCacheRecord();

protected:

private:
	int m_iSize;
	int m_iGrowBy;
	int m_iMaxSize;

	CPtrList m_pData;
};

#endif // !defined(AFX_CACHERECORD_H__94BD47A4_95A2_11D3_8F92_0000210E2661__INCLUDED_)
