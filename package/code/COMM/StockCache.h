// StockCache.h: interface for the StockCache class.
//
#include "struct3.h"
#include "DataType.h"
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_STOCKCACHE_H__94265616_64B2_11D0_AD84_0000210E2661__INCLUDED_)
#define AFX_STOCKCACHE_H__94265616_64B2_11D0_AD84_0000210E2661__INCLUDED_
#pragma	pack(1)

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

struct CacheIndex{
	union
	{
		short		type;
		char		code[8];
		long		date;
	};
	long	no;
};

class CacheData{
public:
	StockFinanceKey m_sfKey;
	CDataType data;
};

class CStockCache : public CObject  
{
public:
	CStockCache();
	virtual ~CStockCache();
	
	BOOL	SetProFile(CString sFile);
	BOOL	Add(CacheData *pData,int nCount,BOOL bSort = TRUE);
	
//	UINT	Delete(StockFinanceKey *pData);
//	UINT	Delete(UINT uNum);
	
	void	SortIndex();
	void	Update(UINT uNum,const CacheData* pData);
	void	FreeMemory();
	
	virtual BOOL	Search(const StockFinanceKey *pData,CPtrArray& resultData);
	//virtual BOOL	Search(const StockFinanceKey *pData,CDWordArray& result);
	
	int	GetSize();
	const	CacheData* GetValue(UINT uNum);
protected:
	//void	CreateIndex();
	
	BOOL	LoadCacheFromFile();
	BOOL	SaveCacheToFile();
	
	void Compact(CPtrArray& ptrData);
	void QSort(struct KQuickSort* pQSData);
private:
	CPtrArray	m_ptrData;
	CString	m_sFilename;
	BOOL		m_dirtyFlag;
	int		m_nSize;
	int		m_nGrowBy;
	
	CPtrArray		m_ptrIndexType;
	CPtrArray		m_ptrIndexCode;
	CPtrArray		m_ptrIndexDate;
	CPtrArray		m_ptrIndexDeleteData;
	CPtrArray		m_ptrDeleteData;
};

#pragma pack()
#endif // !defined(AFX_STOCKCACHE_H__94265616_64B2_11D0_AD84_0000210E2661__INCLUDED_)
