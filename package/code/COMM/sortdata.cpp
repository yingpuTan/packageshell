#include "stdafx.h"
#include <windowsx.h>
#include <share.h>
#include <io.h>
#include <direct.h>
#include <dos.h>
#include <sys\stat.h>
#include <afxmt.h>

#include "fileobj.h"
#include "hqmanage.h"
#include "tools.h"

#include "phcomm3.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#undef GlobalAllocPtr
#undef GlobalFreePtr
#define GlobalAllocPtr DebugGlobalAllocPtr
#define GlobalFreePtr  DebugGlobalFreePtr

#define DS_OPENPRICE		1
#define DS_HIGHPRICE		2
#define DS_LOWPRICE 		3
#define DS_CLOSEPRICE		4
#define DS_MONEY			5
#define DS_VOLUME			6

/////////////////////////////////////////////////////////////////////////////
//排名
int CBourseData::ComputerAndSort(short nReport, long lBeginDate, long lEndDate)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(!IsInitDataOK() || m_nCode <= 0)
	{
		m_strErrorMessage = "行情数据没有初始化或代码索引出界";
		lock.Unlock();
		return -1;
	}
	if(lBeginDate > SS_MINDATE && m_biInfo.IsToDay(lBeginDate))
	{
		lBeginDate = 0;
	}
	if(lEndDate > SS_MINDATE && m_biInfo.IsToDay(lEndDate))
	{
		lEndDate = 0;
	}
	int nIndex = FindSortData(nReport, lBeginDate, lEndDate);
	if(nIndex < 0)
	{
		lock.Unlock();
		return nIndex;
	}
	HistroySortData* pSortData = (HistroySortData*)m_aySortData[nIndex];
	if(pSortData == NULL)
	{
		lock.Unlock();
		return -1;
	}
	
	if(m_biInfo.IsPanhouOK() && pSortData->m_dwTime > 0)
	{
		lock.Unlock();
		return nIndex;
	}

	DWORD dwTick = time(NULL);
	if((long)(dwTick - pSortData->m_dwTime) < m_nSortInterval)
	{
		lock.Unlock();
		return nIndex;
	}
	NewSortData* pSort = pSortData->m_sdData;
	StockDay* pDay = (StockDay*)GlobalAllocPtr(GHND, m_nCode * sizeof(StockDay));
	if(pDay == NULL)
	{
		UnlockSortData(nIndex);
		lock.Unlock();
		return -1;
	}
	
	for(int i = 0; i < m_nCode; i++)
	{
		pSort[i].m_nIndex = i;
		pSort[i].m_fValue = HQ_NOUSEVALUE;
	}
	if(!GetStockHistoryData(pDay, m_nCode, lBeginDate, lEndDate))
	{
		GlobalFreePtr(pDay);
		UnlockSortData(nIndex);
		lock.Unlock();
		return -1;
	}
	BOOL bRet = FALSE;
	switch(nReport)
	{
		case NRT_RISE:
		{
			bRet = ComputerRise(pDay, pSort, lBeginDate, lEndDate);  //计算涨跌幅
			break;
		}
		case NRT_COMM:
		{
			bRet = ComputerComm(pDay, pSort, lBeginDate, lEndDate);    //计算委比
			break;
		}
		case NRT_PRICE:
		{
			bRet = ComputerPrice(pDay, pSort, lBeginDate, lEndDate);   //成交价震幅排名
			break;
		}
		case NRT_VOLBI:
		{
			bRet = ComputerVolBi(pDay, pSort, lBeginDate, lEndDate);   //成交量变化(量比)排名
			break;
		}
		case NRT_MONEY:
		{
			bRet = ComputerMoney(pDay, pSort, lBeginDate, lEndDate);   //资金流向排名
			break;
		}
		case NRT_VOLUME:
		{
			bRet = ComputerVolume(pDay, pSort, lBeginDate, lEndDate); //成交量排名
			break;
		}
	}
	GlobalFreePtr(pDay);
	if(!bRet)
	{
		UnlockSortData(nIndex);
		lock.Unlock();
		return -1;
	}
	SortData(pSort);
	pSortData->m_dwTime = time(NULL);
	lock.Unlock();
	return nIndex;
}

void CBourseData::UnlockSortData(int nIndex)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(nIndex >= 0 && nIndex < m_aySortData.GetSize())
	{
		HistroySortData* pSortData = (HistroySortData*)m_aySortData[nIndex];
		if(pSortData != NULL && pSortData->m_nReference > 0)
		{
			pSortData->m_nReference--;
		}
	}
	lock.Unlock();
}

NewSortData* CBourseData::GetSortData(int nIndex, char cCodeType, short& nFirst, short& nAmount)
									//返回时，nFirst 代表实际的起点（含），nAmount 代表实际的终点（含）
									//当nFirst > nAmount 时，表示倒序。
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(nIndex < 0 || nIndex >= m_aySortData.GetSize() || nAmount == 0)
	{
		return NULL;
	}
	HistroySortData* pSortData = (HistroySortData*)m_aySortData[nIndex];
	if(pSortData == NULL)
	{
		return NULL;
	}
	short nBegin = GetStockBegin(cCodeType);
	short nTotal = GetStockTotal(cCodeType);
	if(nBegin < 0 || nTotal <= 0 || (nBegin + nTotal) > m_nCode)
	{
		return NULL;
	}

  	NewSortData* pData = &pSortData->m_sdData[nBegin];
	for(short i = nTotal - 1; i >= 0 && pData[i].m_fValue == HQ_NOUSEVALUE; i--);
	nTotal = i + 1;
	if(nTotal <= 0 || nFirst >= nTotal)
	{
		return NULL;
	}

	if(nFirst < 0)
	{
		nFirst = nTotal - 1;
	}
	if(nAmount < 0)
	{
		nAmount++;
	}
	else 
	{
		nAmount--;
	}
	nAmount = nFirst + nAmount;
	if(nAmount < 0)
	{
		nAmount = 0;
	}
	if(nAmount >= nTotal)
	{
		nAmount = nTotal - 1;
	}
	lock.Unlock();
	return pData;
}

void CBourseData::DeleteAllSortData()
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	int nSize = m_aySortData.GetSize();
	HistroySortData* pSortData = NULL;
	for(int i = 0; i < nSize; i++)
	{
		pSortData = (HistroySortData*)m_aySortData[i];
		if(pSortData != NULL)
		{
			GlobalFreePtr(pSortData);
		}
	}
	m_aySortData.SetSize(0);
	lock.Unlock();
}

int CBourseData::FindSortData(short nReport, long lBeginDate, long lEndDate)
{
	int nSize = m_aySortData.GetSize();
	HistroySortData* pSortData = NULL;
	DWORD dwLastTime = time(NULL);
	int nIdle = -1;
	for(int i = 0; i < nSize; i++)
	{
		pSortData = (HistroySortData*)m_aySortData[i];
		if(pSortData != NULL)
		{
			if(pSortData->m_nReference <= 0 && pSortData->m_nReport == nReport && 
				pSortData->m_lBeginDate == lBeginDate && pSortData->m_lEndDate == lEndDate)
			{
				pSortData->m_nReference = 1;
				return i;
			}
			else if(pSortData->m_nReference <= 0 && (dwLastTime > pSortData->m_dwTime))
			{
				dwLastTime = pSortData->m_dwTime;
				nIdle = i;
			}
		}
	}
	
	pSortData = NULL;
	if(nSize >= m_nMaxData)
	{
		if(nIdle >= 0)
		{
			pSortData = (HistroySortData*)m_aySortData[nIdle];
		}
	}
	else
	{
		long lSize = sizeof(HistroySortData) + (m_nCode - 1) * sizeof(NewSortData);
		if(lSize > 0)
		{
			pSortData = (HistroySortData*)GlobalAllocPtr(GHND, lSize);
			nIdle = m_aySortData.Add(pSortData);
		}
	}
	if(pSortData != NULL)
	{
		pSortData->m_nReport    = nReport;
		pSortData->m_nReference = 1;
		pSortData->m_lBeginDate = lBeginDate;
		pSortData->m_lEndDate   = lEndDate;
		pSortData->m_dwTime	    = 0;
	}
	return nIdle;
}

void CBourseData::SortData(NewSortData* pSort)
{
	KQuickSort qkSort;
	qkSort.m_pData = pSort;
	qkSort.m_nDataLen = sizeof(NewSortData);
	qkSort.m_nKeyOffset = sizeof(short);
	qkSort.m_nKeyLen = QS_DOUBLE;
	qkSort.m_nLow = 0;
	qkSort.m_nHigh = 0;
	for(char i = SC_Index; i < m_biInfo.GetTypeCount(); i++)
	{
		qkSort.m_nLow = GetStockBegin(i);
		qkSort.m_nHigh = GetStockTotal(i, (short)qkSort.m_nLow) - 1;
		QuickSortDescend(&qkSort);
	}
}

BOOL CBourseData::ComputerRise(StockDay* pDay, NewSortData* pSort, long lBeginDate, long lEndDate)  //计算涨跌幅
{
	if(lBeginDate < SS_MINDATE && lBeginDate > 0)
	{
		short nTime = m_biInfo.GetMinuteFromOpen(0) - (short)lBeginDate;
		StockHistoryData* stHis = new StockHistoryData[m_nCode];
		int nCode = GetAllMinuteData(stHis, m_nCode, nTime);
		for(int i = 0; i < nCode; i++)
		{
			pDay[i].m_lPrevClose = stHis[i].m_lNewPrice;
		}
		delete stHis;
	}
	for(int i = 0; i < m_nCode; i++)
	{
		if((pDay[i].m_lPrevClose > 0) && (pDay[i].m_lClosePrice > 0))
		{
			pSort[i].m_fValue = (double)(pDay[i].m_lClosePrice - pDay[i].m_lPrevClose) / pDay[i].m_lPrevClose;
 		}
	}
	return TRUE;
}

BOOL CBourseData::ComputerPrice(StockDay* pDay, NewSortData* pSort, long lBeginDate, long lEndDate)   //成交价震幅排名
{
	for(int i = 0; i < m_nCode; i++)
	{
		pSort[i].m_fValue = pDay[i].m_lPrevClose;
		if(pSort[i].m_fValue > 0)
		{
			pSort[i].m_fValue = (double)(pDay[i].m_lMaxPrice - pDay[i].m_lMinPrice) / pSort[i].m_fValue;
		}
	}
	return TRUE;
}

BOOL CBourseData::ComputerVolBi(StockDay* pDay, NewSortData* pSort, long lBeginDate, long lEndDate)   //成交量变化(量比)排名
{
	double A;
	short nTime = m_biInfo.GetMinuteFromOpen(0);
	short nTotalTime = m_biInfo.GetBourseTotalTime(0);
	if(nTotalTime <= 0)
	{
		return FALSE;
	}
	for(int i = 0; i < m_nCode; i++)
	{
		A = (double)m_phInfoBuff[i].m_l5DayVol * nTime / (nTotalTime * 100);
 		if((A != 0) && (m_phNewBuff[i].m_stStockData.m_lNewPrice > 0))
		{
			pSort[i].m_fValue = (double)m_phNewBuff[i].m_stStockData.m_lTotal / A;
		}
	}
	return TRUE;
}

BOOL CBourseData::ComputerVolume(StockDay* pDay, NewSortData* pSort, long lBeginDate, long lEndDate) //成交量排名
{
	for(int i = 0; i < m_nCode; i++)
	{
		if(pDay[i].m_lClosePrice > 0)
		{
			pSort[i].m_fValue = pDay[i].m_lTotal;
		}
	}
	return TRUE;
}

BOOL CBourseData::ComputerMoney(StockDay* pDay, NewSortData* pSort, long lBeginDate, long lEndDate)   //资金流向排名
{
	for(int i = 0; i < m_nCode; i++)
	{
		if(pDay[i].m_lClosePrice > 0)
		{
			pSort[i].m_fValue = pDay[i].m_lMoney;
		}
	}
	return TRUE;
}

BOOL CBourseData::ComputerComm(StockDay* pDay, NewSortData* pSort, long lBeginDate, long lEndDate)    //计算委比
{
	long A,B;
	for(int i = 0; i < m_nCode; i++)
	{
		pSort[i].m_nIndex = i;
		if((m_phNewBuff[i].m_stStockInfo.m_ciStockCode.m_cCodeType & 0x0F) == SC_Index)
		{
			A = m_phNewBuff[i].m_stIndexData.m_lBuyCount;
			B = m_phNewBuff[i].m_stIndexData.m_lSellCount;
		}
		else
		{
			A = m_phNewBuff[i].m_stStockData.m_lBuyCount1 + 
				m_phNewBuff[i].m_stStockData.m_lBuyCount2 + 
				m_phNewBuff[i].m_stStockData.m_lBuyCount3; 
			B = m_phNewBuff[i].m_stStockData.m_lSellCount1 + 
				m_phNewBuff[i].m_stStockData.m_lSellCount2 + 
				m_phNewBuff[i].m_stStockData.m_lSellCount3; 
		}
 		if(((A + B) > 0) && (m_phNewBuff[i].m_stStockData.m_lNewPrice > 0))
		{
			pSort[i].m_fValue = (double)(A - B)/(double)(A +B);
		}
		else
		{
			pSort[i].m_fValue = HQ_NOUSEVALUE;
		}
	}
	return TRUE;
}

/*
函数 GetStockHistoryData 返回一段时期的股票K 线数据。
这里借用 StockDay 的数据结构，但有些变动，说明如下
struct StockDay
{
	long	m_lDate;			//日期
	long	m_lOpenPrice;		//第一天的开盘价
	long	m_lMaxPrice;		//时期内的最高价
	long	m_lMinPrice;		//时期内的最低价	
	long	m_lClosePrice;		//最后一天的收盘价
	long	m_lMoney;			//时期内的总成交金额，单位：千元
	long	m_lTotal;			//时期内的总成交量   单位：百股（手）
	long	m_lMessageMask;		//第一天的收盘价

	unsigned  m_lOutside : 28;			//时期内的总外盘成交量
	unsigned  m_nVersion : 4;    //版本号，0：旧版本，1：新版本
	
	short  m_nVolAmount;   //时期内的总成交次数
	short  m_nOpenVolumn;  //开盘成交量。
};
*/

BOOL CBourseData::GetStockHistoryData(StockDay* pDay, int nCode, long lBeginDate, long lEndDate)
{
	if(pDay == NULL || nCode != m_nCode)
	{
		return FALSE;
	}
	memset(pDay, 0, sizeof(StockDay) * nCode);
	if(lEndDate <= SS_MINDATE)
	{
		lEndDate = m_biInfo.GetDate();
	}
	if(lBeginDate > SS_MINDATE)
	{
		unsigned short nDataType = PH_DAYDATA | PH_DAY;
		short nStatus = 0;
		CodeInfo ciInfo;
		memset(&ciInfo, 0, sizeof(CodeInfo));
		CString strFileName = WriteXiazaiDataFile(nDataType, nStatus, lBeginDate, lEndDate, &ciInfo);
		if(nStatus & PHX_ERROR_MSG)
		{
			return FALSE;
		}
		CSupperFileObj tempFile;
		if(!tempFile.Open(strFileName, m_nPhOpenFileType | PF_READ_ONLY | PF_OPEN_ONLY))
		{
			return FALSE;
		}
		long lSize = tempFile.GetLength();
		if(lSize <= 0)
		{
			tempFile.Close();
			return FALSE;
		}
	
		lSize += sizeof(CPanHouHead);
		CPHReplyDayData* pDayData = (CPHReplyDayData*)GlobalAllocPtr(GHND, lSize);
		tempFile.Read(&pDayData->m_nCode, lSize - sizeof(CPanHouHead));
		tempFile.Close();
		if(nStatus & PHX_DELETE_FILE)
		{
			remove(strFileName);
		}
		
		int nIndex;
		CPHSingleDayData* pSingleDayData = NULL;
		char* pBuffer = (char*)pDayData->m_phDayData;
		for(int i = 0; i < pDayData->m_nCode; i++)
		{
			pSingleDayData = (CPHSingleDayData*)pBuffer;
			nIndex = FindStockIndex(&pSingleDayData->m_ciStockCode);
			if(nIndex >= 0 && pSingleDayData->m_nSize > 0)
			{
				memcpy(&pDay[nIndex], &pSingleDayData->m_sdData[0], sizeof(StockDay));
				pDay[nIndex].m_lPrevClose = pSingleDayData->m_sdData[0].m_lClosePrice;
				for(int j = 1; j < pSingleDayData->m_nSize; j++)
				{
					if(pDay[nIndex].m_lMaxPrice < pSingleDayData->m_sdData[j].m_lMaxPrice)
					{
						pDay[nIndex].m_lMaxPrice = pSingleDayData->m_sdData[j].m_lMaxPrice;
					}
					if(pDay[nIndex].m_lMinPrice > pSingleDayData->m_sdData[j].m_lMinPrice)
					{
						pDay[nIndex].m_lMinPrice = pSingleDayData->m_sdData[j].m_lMinPrice;
					}
					pDay[nIndex].m_lDate        = pSingleDayData->m_sdData[j].m_lDate;
					pDay[nIndex].m_lClosePrice  = pSingleDayData->m_sdData[j].m_lClosePrice;
					pDay[nIndex].m_lOutside    += pSingleDayData->m_sdData[j].m_lOutside;
					pDay[nIndex].m_lTotal      += pSingleDayData->m_sdData[j].m_lTotal;
					pDay[nIndex].m_nVolAmount  += pSingleDayData->m_sdData[j].m_nVolAmount;
					if(pSingleDayData->m_sdData[j].m_lMoney > 0)
					{
						pDay[nIndex].m_lMoney += pSingleDayData->m_sdData[j].m_lMoney;
					}
					else
					{
						double fMoney = (double)(pSingleDayData->m_sdData[j].m_lOpenPrice +
								               pSingleDayData->m_sdData[j].m_lMaxPrice  +
							                   pSingleDayData->m_sdData[j].m_lMinPrice  +
							                   pSingleDayData->m_sdData[j].m_lClosePrice) / 4.0;
						fMoney = fMoney * pSingleDayData->m_sdData[j].m_lTotal / 10000.0;
						pDay[nIndex].m_lMoney += (long)fMoney;
					}
				}
			}
			pBuffer += sizeof(CPHSingleDayData) + (pSingleDayData->m_nSize - 1) * sizeof(StockDay);
		}
		GlobalFreePtr(pDayData);
	}
	if((lEndDate == m_biInfo.GetDate() && !m_biInfo.IsPanhouOK()) || lBeginDate < SS_MINDATE)
	{
		for(int i = 0; i < m_nCode; i++)
		{
			if(pDay[i].m_lDate != lEndDate)
			{
				pDay[i].m_lDate = lEndDate;
				if(pDay[i].m_lOpenPrice == 0)
				{
					pDay[i].m_lOpenPrice = m_phNewBuff[i].m_stStockData.m_lOpen;
				}
				if(pDay[i].m_lMaxPrice == 0 || pDay[i].m_lMaxPrice < m_phNewBuff[i].m_stStockData.m_lMaxPrice)
				{
					pDay[i].m_lMaxPrice = m_phNewBuff[i].m_stStockData.m_lMaxPrice;
				}
				if(pDay[i].m_lMinPrice == 0 || pDay[i].m_lMinPrice > m_phNewBuff[i].m_stStockData.m_lMinPrice)
				{
					pDay[i].m_lMinPrice = m_phNewBuff[i].m_stStockData.m_lMinPrice;
				}
				pDay[i].m_lClosePrice  = m_phNewBuff[i].m_stStockData.m_lNewPrice;
				char cCodeType = m_phNewBuff[i].m_stStockInfo.m_ciStockCode.m_cCodeType;
				if((cCodeType & 0x0F) == SC_Index)
				{
					pDay[i].m_lMoney += m_phNewBuff[i].m_stStockData.m_fAvgPrice / 10;
				}
				else
				{
					pDay[i].m_lMoney += m_phNewBuff[i].m_stStockData.m_fAvgPrice / 1000;
				}
				int nHand = CDataFile::GetStockHand(m_phNewBuff[i].m_stStockData.m_nHand, cCodeType);
				pDay[i].m_lTotal   += (m_phNewBuff[i].m_stStockData.m_lTotal / nHand);
				pDay[i].m_lOutside += (m_phNewBuff[i].m_stStockData.m_lOutside / nHand);
	
				if(pDay[i].m_lPrevClose == 0)
				{
					pDay[i].m_lPrevClose = m_phNewBuff[i].m_stStockInfo.m_lPrevClose;
				}
			}
		}
	}
	return TRUE;
}

void CBourseData::SetSortParam(short nMaxData, short nInterval)
{
	m_nMaxData      = nMaxData;
	m_nSortInterval = nInterval;
}
