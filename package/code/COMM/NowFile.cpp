/////////////////////////////////////////////////////////////////////////////
//实时数据处理
#include "stdafx.h"

#include <windowsx.h>

#include "nowfile.h"
#include "tools.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#undef GlobalAllocPtr
#undef GlobalFreePtr
#define GlobalAllocPtr DebugGlobalAllocPtr
#define GlobalFreePtr  DebugGlobalFreePtr

CBourseInfo::CBourseInfo()
{
	memset(this, 0, sizeof(CBourseInfo));
}

void CBourseInfo::ConvertBourseInfo(BourseInfo* pbiInfo)
{
	if(pbiInfo->m_cVersion == 'A')
	{
		return;
	}
	pbiInfo->m_cVersion = 'A';
	pbiInfo->m_cType    = SC_TOTAL;
	pbiInfo->m_nSize    = sizeof(BourseInfo);

	memcpy(pbiInfo->m_stNewType, &pbiInfo->m_stNewType[6], sizeof(StockType) * 4);
}

CBourseInfo::CBourseInfo(BourseInfo* pInfo, short nTotal)
{
	BuildData(pInfo, nTotal);
}

void CBourseInfo::BuildData(BourseInfo* pInfo, short nTotal)
{
	ConvertBourseInfo(pInfo);
	memcpy(this, pInfo, sizeof(BourseInfo));
	if(nTotal > 0)
	{
		for(int i = m_cType - 1; i > 0; i--)
		{
			m_stNewType[i].m_nTotal = nTotal - m_stNewType[i].m_nOffset;
			if(m_stNewType[i].m_nTotal < 0)
			{
				m_stNewType[i].m_nTotal = 0;
			}
			else
			{
				break;
			}
		}
		if(i <= 0)
		{
			memset(this, 0, sizeof(CBourseInfo));
		}
		/*
		for(i = SC_TOTAL - 1; i > 0; i--)
		{
			m_stType[i].m_nTotal = nTotal - m_stType[i].m_nOffset;
			if(m_stType[i].m_nTotal < 0)
			{
				m_stType[i].m_nTotal = 0;
			}
			else
			{
				break;
			}
		}
		*/
	}
}

CString	CBourseInfo::GetCodeTypeName(char cCodeType)
{
	CString strName = "未知";
	switch(cCodeType & 0x0F)
	{
		case SC_Index:
		{
			strName = "指数";
			break;
		}
		case SC_StockA:
		{
			strName = "Ａ股";
			break;
		}
		case SC_StockB:
		{
			strName = "Ｂ股";
			break;
		}
		case SC_STBA:
		{
			strName = "代Ａ";
			break;
		}
		case SC_STBB:
		{
			strName = "代Ｂ";
			break;
		}
		case SC_Others:
		{
			strName = "债券";
			break;
		}
		case SC_002:
		{
			strName = "中小";
			break;
		}
	}
	return strName;
}

short CBourseInfo::GetTypeIndex(char cCodeType)
{
	if(m_lDate == 0)
	{
		return -1;
	}
	short nIndex = cCodeType & 0x0F;
	if((nIndex < 0) || (nIndex >= m_cType))
		nIndex = 0;
	return nIndex;
}

BOOL CBourseInfo::IsHasType(char cCodeType)
{
	short nIndex = cCodeType & 0x0F;
	if((nIndex < 0) || (nIndex >= m_cType))
	{
		return FALSE;
	}
	return TRUE;
}

StockType* CBourseInfo::GetStockType(char cCodeType)
{
	short nIndex = GetTypeIndex(cCodeType);
	if(nIndex >= 0)
	{
		return &m_stNewType[nIndex];
	}
	return NULL;
}

short CBourseInfo::GetMinuteFromOpen(char cCodeType)
{
	StockType* pstType = GetStockType(cCodeType);
	if(pstType != NULL)
	{
		return pstType->m_nCurTime;
	}
	return -1;
}

short CBourseInfo::ChangeOMinuteToMMinute(char cCodeType, short nMinute)
{
	StockType* pstType = GetStockType(cCodeType);
	if(pstType != NULL)
	{
		nMinute = pstType->m_nAheadOpenTime + nMinute;
		if(nMinute > pstType->m_nAheadCloseTime)
		{
			nMinute -= pstType->m_nAheadCloseTime;
			nMinute += pstType->m_nAfterOpenTime;
			if(nMinute > pstType->m_nAfterCloseTime)
			{
				nMinute = pstType->m_nAfterCloseTime;
			}
		}
		return nMinute;
	}
	return -1;
}

CTime CBourseInfo::ChangeOMinuteToCTime(char cCodeType, short nMinute)
{
	nMinute = ChangeOMinuteToMMinute(cCodeType, nMinute);
	time_t tm = LongToTime(m_lDate);
		
	if(nMinute < 0 || tm < SS_MINTIME)
	{
		return CTime::GetCurrentTime();
	}
	
	CTime cDate(tm);
	
	cDate += CTimeSpan((long)nMinute*60L);
	
	return cDate;
}

short CBourseInfo::ChangeMMinuteToOMinute(char cCodeType, short nMinute)
{
	StockType* pstType = GetStockType(cCodeType);
	if(pstType != NULL)
	{
		if(nMinute <= pstType->m_nAheadOpenTime)
		{
			return 0;
		}
		else if(nMinute <= pstType->m_nAheadCloseTime)
		{
			return nMinute - pstType->m_nAheadOpenTime;
		}
		else if(nMinute <= pstType->m_nAfterOpenTime)
		{
			return pstType->m_nAheadCloseTime - pstType->m_nAheadOpenTime;
		}
		else if(nMinute <= pstType->m_nAfterCloseTime)
		{
			return nMinute - pstType->m_nAfterOpenTime + 
					pstType->m_nAheadCloseTime - pstType->m_nAheadOpenTime;
		}
		else
		{
			return pstType->m_nTotalTime;
		}
	}
	return -1;
}

short CBourseInfo::GetBourseTotalTime(char cCodeType)
{
	StockType* pstType = GetStockType(cCodeType);
	if(pstType != NULL)
	{
		return pstType->m_nTotalTime;
	}
	return -1;
}

short CBourseInfo::GetStockBegin(char cCodeType)
{
	StockType* pstType = GetStockType(cCodeType);
	if(pstType != NULL)
	{
		return pstType->m_nOffset;
	}
	return -1;
}

short CBourseInfo::GetStockTotal(char cCodeType)
{
	if(m_lDate == 0)
	{
		return -1;
	}
	int nIndex = cCodeType & 0x0F;
	if(nIndex < 0)
		nIndex = 0;
	if(nIndex >= m_cType)
	{
		nIndex = m_cType - 1;
		return m_stNewType[nIndex].m_nOffset + m_stNewType[nIndex].m_nTotal;
	}
	else
		return m_stNewType[nIndex].m_nTotal;
}

long CBourseInfo::GetStockOffsetInHistory(short nStockIndex)
{
	short nTotal;
	long lRet = 0; 
	for(int i=0 ; i < m_cType; i++)
	{
		nTotal = nStockIndex > m_stNewType[i].m_nTotal ? m_stNewType[i].m_nTotal : nStockIndex;
 		lRet += ((long)m_stNewType[i].m_nTotalTime + 1) * nTotal;
		nStockIndex -= m_stNewType[i].m_nTotal;
		if(nStockIndex <= 0)
		{
			break;
		}
 	}
	return lRet;
}

short CBourseInfo::GetPriceUnit(char cCodeType)
{
	StockType* pstType = GetStockType(cCodeType);
	if(pstType != NULL)
	{
		return pstType->m_nPriceUnit;
	}
	return -1;
}

void CBourseInfo::SetTime(long lCurTime/* = -1*/, char cType/* = -1*/)
{
	if(lCurTime < 0)
	{
		CTime curTime = CTime::GetCurrentTime();
		short nowTime = curTime.GetHour()*60 + curTime.GetMinute();
	
		char strDate[9];
		sprintf(strDate,"%d%02d%02d",curTime.GetYear(),
	                 curTime.GetMonth(),curTime.GetDay());
		if(m_lDate == atol(strDate))
		{
		 	if(cType >= 0 && cType < m_cType)
			{
				int nCurTime = ChangeMMinuteToOMinute(cType, nowTime);
				if(m_stNewType[cType].m_nCurTime < nCurTime)
				{
					m_stNewType[cType].m_nCurTime = nCurTime;
				}
			}
			else
			{
				for(int i = 0; i < m_cType; i++)
				{
					int nCurTime = ChangeMMinuteToOMinute((char)i, nowTime);
					if(m_stNewType[i].m_nCurTime < nCurTime)
					{
						m_stNewType[i].m_nCurTime = nCurTime;
					}
				}
			}
		}
	}
	else
	{
		short nowTime = (short)((lCurTime / 10000) * 60 + (lCurTime / 100) % 100);
		if(cType >= 0 && cType < m_cType)
		{
			int nCurTime = ChangeMMinuteToOMinute(cType, nowTime);
			if(m_stNewType[cType].m_nCurTime < nCurTime)
			{
				m_stNewType[cType].m_nCurTime = nCurTime;
			}
		}
		else
		{
			for(int i= 0; i < m_cType; i++)
			{
				int nCurTime = ChangeMMinuteToOMinute((char)i, nowTime);
				if(m_stNewType[i].m_nCurTime < nCurTime)
				{
					m_stNewType[i].m_nCurTime = nCurTime;
				}
			}
		}
	}
	/*
	for(int i= 0; i < SC_TOTAL; i++)
	{
		m_stType[i].m_nCurTime = m_stNewType[i].m_nCurTime;
	}
	*/
}

BOOL CBourseInfo::CanDoPanhou(short nMinute)
{
	if(m_lDate == 0)
	{
		return FALSE;
	}
	if((nMinute > (m_stNewType[0].m_nAfterCloseTime + 10)) ||
	   ((nMinute < (m_stNewType[0].m_nAheadOpenTime - 60)) && 
	    (m_stNewType[0].m_nCurTime >= m_stNewType[0].m_nTotalTime)))
	{
		return TRUE;
	}
	return FALSE;
}

BOOL CBourseInfo::IsClosed()
{
	if(m_lDate == 0 || IsPanhouOK())
	{
		return TRUE;
	}
	if(m_stNewType[0].m_nCurTime < m_stNewType[0].m_nTotalTime)
	{
		return FALSE;
	}
	
	CTime curTime = CTime::GetCurrentTime();
	CString strTime = curTime.Format("%Y%m%d");
	
	if(atol(strTime) != m_lDate)
	{
		return TRUE;
	}	
	short nowTime = curTime.GetHour() * 60 + curTime.GetMinute();
	return nowTime > m_stNewType[0].m_nAfterCloseTime ? TRUE : FALSE;
}

void CBourseInfo::SetPanhouOK()		//标志收盘作业已完成
{
	m_cPanhouOK = 'P';
}

BOOL CBourseInfo::IsPanhouOK()		//收盘作业是否已完成
{
	return m_cPanhouOK == 'P' ? TRUE : FALSE;
}

/////////////////////////////////////////////////////////////////////////////
//实时数据文件
CNowDataFile::CNowDataFile()
			: CSupperFileObj()
{
	m_cVersion = (char)SI_VERSION;
}

CNowDataFile::CNowDataFile(LPCTSTR lpszFileName, UINT nOpenFlags, char cVersion)
			: CSupperFileObj(lpszFileName, nOpenFlags)
{
	m_cVersion = cVersion;
	GetVersion();
}

BOOL CNowDataFile::Open(LPCTSTR lpszFileName, UINT nOpenFlags, char cVersion)
{
	if(!CSupperFileObj::Open(lpszFileName, nOpenFlags))
	{
		return FALSE;
	}
	m_cVersion = cVersion;
	GetVersion();
	return TRUE;
}

void CNowDataFile::GetVersion()
{
	if(IsOpen())
	{
		char cVersion = 0;
		SeekToBegin();
		if(Read(&cVersion, 1) == 1)
		{
			if(cVersion < 0)
			{
				m_cVersion = cVersion;
			}
			return;
		}
	}
	m_cVersion = (char)SI_VERSION;
}

short CNowDataFile::GetCodeAmount()
{
	return (short)(GetLength() / GetRecordLength());
}

short CNowDataFile::GetRecordLength()
{
	short nLen = 0;
	if(m_cVersion < 0)
	{
		if(m_cVersion == (char)SI_VERSION_OLD)
		{
			nLen = (short)sizeof(FileNowDataOld);
		}
		else
		{
			nLen = (short)sizeof(FileNowData);
		}
	}
	else
	{
		int nOffset = m_cVersion;
		if(m_cVersion == 8)
		{
			nOffset = 4;
		}
		nLen = (short)(sizeof(FileNowDataBase) + nOffset);
	}
	return nLen;
}

BOOL CNowDataFile::ClassVolumn(FileNowData* pNew, const FileNowData* pOld)
{
	if(pNew == NULL || 
		(pOld != NULL && pNew->m_stStockData.m_lTotal <= pOld->m_stStockData.m_lTotal) ||
		(pNew->m_stStockInfo.m_ciStockCode.m_cCodeType & 0x0F) == SC_Index)
	{
		return FALSE;
	}
	if(pOld == NULL || pOld->m_stStockData.m_lTotal == 0)
	{
		pOld = pNew;
	}
	
	if(pNew->m_stStockData.m_lNewPrice <= pOld->m_stStockData.m_lBuyPrice3)
	{
		pNew->m_stStockData.m_nVolClass = STD_BUY  | STD_VOLUME3;
	}
	else if(pNew->m_stStockData.m_lNewPrice <= pOld->m_stStockData.m_lBuyPrice2)
	{
		pNew->m_stStockData.m_nVolClass = STD_BUY  | STD_VOLUME2;
	}
	else if(pNew->m_stStockData.m_lNewPrice <= pOld->m_stStockData.m_lBuyPrice1)
	{
		pNew->m_stStockData.m_nVolClass = STD_BUY  | STD_VOLUME1;
	}
	else if(pNew->m_stStockData.m_lNewPrice >= pOld->m_stStockData.m_lSellPrice3)
	{
		pNew->m_stStockData.m_nVolClass = STD_SELL | STD_VOLUME3;
	}
	else if(pNew->m_stStockData.m_lNewPrice >= pOld->m_stStockData.m_lSellPrice2)
	{
		pNew->m_stStockData.m_nVolClass = STD_SELL | STD_VOLUME2;
	}
	else if(pNew->m_stStockData.m_lNewPrice >= pOld->m_stStockData.m_lSellPrice1)
	{
		pNew->m_stStockData.m_nVolClass = STD_SELL | STD_VOLUME1;
	}
	else
	{
		long lMidlePrice = (pOld->m_stStockData.m_lBuyPrice1 + 
						    pOld->m_stStockData.m_lSellPrice1) / 2;
		if(pNew->m_stStockData.m_lNewPrice > lMidlePrice)
		{
			pNew->m_stStockData.m_nVolClass = STD_SELL | STD_VOLUME1;
		}
		else if(pNew->m_stStockData.m_lNewPrice < lMidlePrice)
		{
			pNew->m_stStockData.m_nVolClass = STD_BUY  | STD_VOLUME1;
		}
		else
		{
			pNew->m_stStockData.m_nVolClass = STD_VOLUME0;
		}
	}
	if((pNew->m_stStockData.m_nVolClass & STD_SELL) ||
	    pNew->m_stStockData.m_nVolClass == STD_VOLUME0)
	{
		return TRUE;
	}
	return FALSE;
}

void CNowDataFile::ConvertVersionData(FileNowData* pNew, FileNowDataBase* pBase, BOOL bDirect)
{
	if(bDirect)
	{
		memset(pBase, 0, sizeof(FileNowDataBase));
		memcpy(&pBase->m_stStockInfo, &pNew->m_stStockInfo, sizeof(StockInfoBase));
		memcpy(&pBase->m_stStockData, &pNew->m_stStockData, sizeof(StockNowDataBase));
		if((pBase->m_stStockInfo.m_ciStockCode.m_cCodeType & 0x0F) != SC_Index)
		{
			//pBase->m_stStockData.m_lBuyCount3 += pNew->m_stStockData.m_lBuyCount4;
			//pBase->m_stStockData.m_lBuyCount3 += pNew->m_stStockData.m_lBuyCount5;

			//pBase->m_stStockData.m_lSellCount3 += pNew->m_stStockData.m_lSellCount4;
			//pBase->m_stStockData.m_lSellCount3 += pNew->m_stStockData.m_lSellCount5;
		}
		pBase->m_stStockData.m_nVolClass = 0;
	}
	else
	{
		memset(pNew, 0, sizeof(FileNowData));
		memcpy(&pNew->m_stStockInfo, &pBase->m_stStockInfo, sizeof(StockInfoBase));
		memcpy(&pNew->m_stStockData, &pBase->m_stStockData, sizeof(StockNowDataBase));
		pNew->m_stStockInfo.m_cVersion = (char)SI_VERSION;
	}

}

void CNowDataFile::ConvertVersionData(FileNowData* pNew, FileNowDataOld* pOld, BOOL bDirect)
{
	if(bDirect)
	{
		//memset(pOld, 0, sizeof(FileNowDataOld));
		memcpy(pOld, pNew, sizeof(FileNowDataOld));
		if((pOld->m_stStockInfo.m_ciStockCode.m_cCodeType & 0x0F) != SC_Index)
		{
			//pOld->m_stStockData.m_lBuyCount3 += pNew->m_stStockData.m_lBuyCount4;
			//pOld->m_stStockData.m_lBuyCount3 += pNew->m_stStockData.m_lBuyCount5;

			//pOld->m_stStockData.m_lSellCount3 += pNew->m_stStockData.m_lSellCount4;
			//pOld->m_stStockData.m_lSellCount3 += pNew->m_stStockData.m_lSellCount5;
		}
		pOld->m_stStockInfo.m_cVersion = (char)SI_VERSION_OLD;
	}
	else
	{
		memset(pNew, 0, sizeof(FileNowData));
		memcpy(pNew, pOld, sizeof(FileNowDataOld));
		pNew->m_stStockInfo.m_cVersion = (char)SI_VERSION;
	}
}

int CNowDataFile::cmpcode(const CodeInfo* pcode1, const CodeInfo* pcode2)
{
	if(pcode1 == NULL || pcode2 == NULL)
	{
		return 0;
	}
	if(pcode1->m_cCodeType == pcode2->m_cCodeType)
	{
		for(int i = 0; i < sizeof(pcode1->m_cCode); i++)
		{
			if((pcode1->m_cCode[i] != pcode2->m_cCode[i]) &&
				(isgraph(pcode1->m_cCode[i]) || isgraph(pcode2->m_cCode[i])))
			{
				return (int)(pcode1->m_cCode[i] - pcode2->m_cCode[i]);
			}
			else if(pcode1->m_cCode[i] == '\0' && pcode2->m_cCode[i] == '\0')
			{
				break;
			}
		}
	}
	else
	{
		return (int)(pcode1->m_cCodeType - pcode2->m_cCodeType);
	}
	return 0;
}

extern BOOL ConverFileNowData(FileNowDataBase* pOldNow, char* pBuffer);

short CNowDataFile::ReadAllNowData(FileNowData* pData, short nCode)
{
	if(!IsOpen() || pData == NULL || nCode <= 0)
	{
		return 0;
	}
	
	nCode = min(GetCodeAmount(), nCode);
	if(nCode <= 0)
	{
		return 0;
	}
    long lFileLen = GetLength();
	if(lFileLen <= 0)
	{
		return 0;
	}
	SeekToBegin();
	if(m_cVersion < 0)
	{
		if(m_cVersion == (char)SI_VERSION_OLD)
		{
			unsigned char* pBuffer = (unsigned char*)GlobalAllocPtr(GHND, lFileLen);
			Read(pBuffer, lFileLen);
			FileNowDataOld* pOldNow = (FileNowDataOld*)pBuffer;
			for(int i = 0; i < nCode; i++)
			{
				ConvertVersionData(&pData[i], &pOldNow[i], FALSE);
			}
			GlobalFreePtr(pBuffer);
		}
		else
		{
			lFileLen = (long)nCode * GetRecordLength();
			Read(pData, lFileLen);
		}
	}
	else
	{
		int nOffset = m_cVersion;
		if(m_cVersion == 8)
		{
			nOffset = 4;
		}
		FileNowDataBase fOldNow;
		memset(&fOldNow, 0, sizeof(FileNowDataBase));

		unsigned char* pBuffer = (unsigned char*)GlobalAllocPtr(GHND, lFileLen);
		Read(pBuffer, lFileLen);
		unsigned char* p = pBuffer;
		for(int i = 0 ; i < nCode; i++)
		{
			FileNowDataBase* pOldNow = (FileNowDataBase*)p;
			if(m_cVersion == 8)
			{
				pOldNow->m_stStockData.m_fAvgPrice = (long)(*(float*)&pOldNow->m_stStockData.m_fAvgPrice);
			}
			else if(m_cVersion == 34)
			{
				ConverFileNowData(&fOldNow, (char*)p);
				pOldNow = &fOldNow;
			}
			ConvertVersionData(&pData[i], pOldNow, FALSE);
			p += sizeof(FileNowDataBase) + nOffset;
		}
		GlobalFreePtr(pBuffer);
	}
	return nCode;
}

BOOL CNowDataFile::ReadData(FileNowData* pData, short nIndex)
{
	if(pData == NULL)
	{
		return FALSE;
	}
	memset(pData, 0, sizeof(FileNowData));
	if(!IsOpen())
	{
		return FALSE;
	}
	short nRecordLen = GetRecordLength();
	Seek((long)nRecordLen * nIndex, FILE_BEGIN);
	if(Read(pData, nRecordLen) == nRecordLen)
	{
		if(m_cVersion >= 0)
		{
			FileNowData fnTemp;
			FileNowDataBase* pOldNow = (FileNowDataBase*)pData;
			if(m_cVersion == 8)
			{
				pOldNow->m_stStockData.m_fAvgPrice = (long)(*(float*)&pOldNow->m_stStockData.m_fAvgPrice);
			}
			ConvertVersionData(&fnTemp, pOldNow, FALSE);
			memcpy(pData, &fnTemp, sizeof(FileNowData));
		}
		return TRUE;
	}
	return FALSE;
}

BOOL CNowDataFile::WriteData(FileNowData* pData, short nIndex)
{
	if(!IsOpen() || pData == NULL || m_cVersion >= 0)
	{
		return FALSE;
	}
	short nRecordLen = GetRecordLength();
	Seek((long)nRecordLen * nIndex, FILE_BEGIN);
	return Write(pData, nRecordLen) == nRecordLen ? TRUE : FALSE;
}

BOOL CNowDataFile::BuildEmptyFile(int nCode)
{
	if(!IsOpen())
	{
		return FALSE;
	}
	SetLength(0);
	FileNowData fnData;
	memset(&fnData, 0, sizeof(FileNowData));
	m_cVersion = (char)SI_VERSION;
	fnData.m_stStockInfo.m_cVersion = (char)SI_VERSION;
/*
	for(int i = 0; i < nCode; i++)
	{
		if(Write(&fnData, sizeof(FileNowData)) != sizeof(FileNowData))
		{
			return FALSE;
		}
	}
*/
	if(Write(&fnData, sizeof(FileNowData), nCode) != (int)sizeof(FileNowData) * nCode)
	{
		return FALSE;
	}
	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
//分钟数据文件
BOOL CMinuteDataFile::BuildEmptyFile(CBourseInfo* pbInfo)
{
	if(!IsOpen() || pbInfo == NULL)
	{
		return FALSE;
	}
	SetLength(0);
	StockHistoryData stData;
	memset(&stData, 0, sizeof(StockHistoryData));
	
	int nTime, nTotal;
	for(int i = 0; i < pbInfo->GetTypeCount(); i++)
	{
		nTime  = pbInfo->GetBourseTotalTime(i) + 1;		//交易总分钟数
		nTotal = pbInfo->GetStockTotal(i);	  //某类股票的总数
		if(nTotal > 0)
		{
			long lRepeat = nTime * nTotal;
			if(Write(&stData, sizeof(StockHistoryData), lRepeat) != (int)sizeof(StockHistoryData) * lRepeat)
			{
				return FALSE;
			}
		}
	}
	return TRUE;
}

BOOL CMinuteDataFile::WriteData(FileNowData* pData, long lOffset, short nCurTime)
{
	if(pData == NULL || lOffset < 0 || nCurTime < 0)
	{
		return FALSE;
	}
	unsigned char cCodeType = pData->m_stStockInfo.m_ciStockCode.m_cCodeType;
	StockHistoryData hisData;
	hisData.m_lNewPrice = pData->m_stStockData.m_lNewPrice;
	hisData.m_lTotal    = pData->m_stStockData.m_lTotal;
	hisData.m_fAvgPrice = pData->m_stStockData.m_fAvgPrice;
	if(( cCodeType& 0x0F) == SC_Index)
	{
		//大盘处理 缺领先指
		hisData.m_lBuyCount  = pData->m_stIndexData.m_lBuyCount;
		hisData.m_lSellCount = pData->m_stIndexData.m_lSellCount;
		
		hisData.m_dmIndex.m_nRiseCount = pData->m_stIndexData.m_nRiseCount;
		hisData.m_dmIndex.m_nFallCount = pData->m_stIndexData.m_nFallCount;
		hisData.m_dmIndex.m_lADL       = pData->m_stIndexData.m_lADL;		
		hisData.m_dmIndex.m_nLead      = pData->m_stIndexData.m_nLead;		
		hisData.m_dmIndex.m_nRiseTrend = pData->m_stIndexData.m_nRiseTrend;		
		hisData.m_dmIndex.m_nFallTrend = pData->m_stIndexData.m_nFallTrend;		
	}
	else
	{
		hisData.m_lBuyCount  = pData->m_stStockData.m_lBuyCount1 +
							    pData->m_stStockData.m_lBuyCount2 +
							    pData->m_stStockData.m_lBuyCount3 +
								pData->m_stStockData.m_lBuyCount4 +
								pData->m_stStockData.m_lBuyCount5;
		hisData.m_lSellCount = pData->m_stStockData.m_lSellCount1 +
								pData->m_stStockData.m_lSellCount2 +
								pData->m_stStockData.m_lSellCount3 +
								pData->m_stStockData.m_lSellCount4 +
								pData->m_stStockData.m_lSellCount5;

		hisData.m_dmStock.m_lOutside = pData->m_stStockData.m_lOutside;
	}
	Seek((lOffset + nCurTime) * sizeof(StockHistoryData), FILE_BEGIN);
	return Write(&hisData, sizeof(StockHistoryData)) == sizeof(StockHistoryData) ? TRUE : FALSE;
}

BOOL CMinuteDataFile::WriteData(StockHistoryData* pData, long lOffset, short nTime, short nBegin)
{
	if(pData == NULL || lOffset < 0 || nTime <= 0)
	{
		return FALSE;
	}
	if(nBegin < 0)
	{
		nBegin = 0;
	}
	Seek((lOffset + nBegin) * sizeof(StockHistoryData), FILE_BEGIN);
	long lWrite = (long)sizeof(StockHistoryData) * nTime;
	return Write(pData, lWrite) == lWrite ? TRUE : FALSE;
}

BOOL CMinuteDataFile::WriteData(StockExTraceData* pData, long lOffset, short nTrace, short nTotalTime)
{
	if(pData == NULL || lOffset < 0 || nTrace <= 0 || nTotalTime <= 0)
	{
		return FALSE;
	}
	StockHistoryData* hisData = new StockHistoryData[nTotalTime];
	memset(hisData, 0, sizeof(StockHistoryData) * nTotalTime);
	short nTime = 0;
	long  lAvg = 0;
	long  lCurrent = 0;
	long  lOutside = 0;
	for(int i = 0; i < nTrace; i++)
	{
		if(pData[i].m_nTime >= 0 && pData[i].m_nTime < nTotalTime)
		{
			if(i > 0)
			{
				lCurrent = pData[i].m_lCurrent - pData[i - 1].m_lCurrent;
			}
			else
			{
				lCurrent = pData[i].m_lCurrent;
			}
			lAvg += pData[i].m_lNewPrice * lCurrent;
			//lOutside += (pData[i].m_nVolClass & STD_SELL) ? lCurrent : 0;
			if((pData[i].m_nVolClass & STD_SELL) ||
				pData[i].m_nVolClass == STD_VOLUME0)
			{
				lOutside += lCurrent;
			}
			hisData[pData[i].m_nTime].m_lNewPrice  = pData[i].m_lNewPrice;
			hisData[pData[i].m_nTime].m_lTotal     = pData[i].m_lCurrent;
			hisData[pData[i].m_nTime].m_fAvgPrice  = lAvg;
			hisData[pData[i].m_nTime].m_lBuyCount  = pData[i].m_lBuyCount;
			hisData[pData[i].m_nTime].m_lSellCount = pData[i].m_lSellCount;

			hisData[pData[i].m_nTime].m_dmStock.m_lOutside = lOutside;

			if(pData[i].m_nTime > nTime)
			{
				nTime = pData[i].m_nTime;
			}
		}
	}
	BOOL bRet = WriteData(hisData, lOffset, nTime);
	delete[] hisData;
	return bRet;
}

/////////////////////////////////////////////////////////////////////////////
//成交明细数据文件
int CTraceDataFile::ReadTraceData(StockTraceData* pTrace, int nTotal, short nIndex)
{
	if(!IsOpen() || pTrace == NULL || nTotal <= 0)
	{
		return 0;
	}
	
	int nRet = 0;
	long lOffset = (long)nIndex * sizeof(StockTrace);
	StockTrace* stTrace = (StockTrace*)new BYTE[sizeof(StockTrace)];
	memset(stTrace, 0, sizeof(StockTrace));
	do
	{
		Seek(lOffset, FILE_BEGIN);
		if(Read(stTrace, sizeof(StockTrace)) != sizeof(StockTrace))
		{
			break;
		}
		if(stTrace->m_nTotal <= 0)
		{
			break;
		}
		if((nRet + stTrace->m_nTotal) > nTotal)
		{
			stTrace->m_nTotal = nTotal - nRet;
		}
		memcpy(&pTrace[nRet], stTrace->m_stData, sizeof(StockTraceData) * stTrace->m_nTotal);
		nRet += stTrace->m_nTotal;
		if((stTrace->m_lNextPoint != -1) && (stTrace->m_lNextPoint > lOffset))
		{
			lOffset = stTrace->m_lNextPoint;
		}
		else
		{
			lOffset = -1;
		}
	}while((nRet < nTotal) && (lOffset >= 0));
	delete[] stTrace;
	return nRet;
}

int CTraceDataFile::ReadCurTraceData(StockTraceData* pTrace, int nTotal, short nIndex)
{
	if(!IsOpen() || pTrace == NULL || nTotal <= 0)
	{
		return 0;
	}
	
	memset(pTrace, 0, sizeof(StockTraceData)*nTotal);
	StockTraceData* pTempData = new StockTraceData[4800];
	if(pTempData == NULL)
	{
		return 0;
	}
	int nTotalTrace = ReadTraceData(pTempData, 4800, nIndex);
	int nBegin = nTotalTrace - nTotal;
	if(nBegin < 0)
	{
		nBegin = 0;
		nTotal = nTotalTrace;
	}
	memcpy(pTrace, &pTempData[nBegin], sizeof(StockTraceData) * nTotal);
	delete[] pTempData;
	return nTotal;
}

BOOL CTraceDataFile::WriteData(FileNowData* pData, short nIndex, short nCurTime)
{
	if(!IsOpen() || pData == NULL || nIndex < 0)
	{
		return FALSE;
	}
	long lOffset = (long)nIndex * sizeof(StockTrace);
	short nTotal = 0;
	long lNewOffset = -1;
 	do
	{
		Seek(lOffset, FILE_BEGIN);
		Read(&nTotal,sizeof(short));
		Read(&lNewOffset, sizeof(long));
		if(lNewOffset == -1 || lNewOffset <= lOffset)
		{
			break;
		}
		lOffset = lNewOffset;
	}while(1);

	if(nTotal >= 1000)
	{
		if(lNewOffset != -1 && -lNewOffset > lOffset)
		{
			lOffset = -lNewOffset;
		}
		else
		{
			lOffset = GetLength();
		}
		Seek(-(long)sizeof(long), FILE_CURRENT);
		Write(&lOffset, sizeof(long));
			
		StockTrace* pstTrace = new StockTrace[1];
		memset(pstTrace,0,sizeof(StockTrace));
		pstTrace->m_nTotal                 = 1;
		pstTrace->m_lNextPoint             = -1;
 		pstTrace->m_stData[0].m_nTime      = nCurTime;
		pstTrace->m_stData[0].m_lNewPrice  = pData->m_stStockData.m_lNewPrice;
		pstTrace->m_stData[0].m_lCurrent   = pData->m_stStockData.m_lTotal;
		pstTrace->m_stData[0].m_nVolClass  = pData->m_stStockData.m_nVolClass;
		pstTrace->m_stData[0].m_lBuyPrice  = pData->m_stStockData.m_lBuyPrice1;
		pstTrace->m_stData[0].m_lSellPrice = pData->m_stStockData.m_lSellPrice1;
			
		Seek(lOffset, FILE_BEGIN);
		Write(pstTrace, sizeof(StockTrace));
		delete[] pstTrace;
 	}
	else
	{
		Seek(-(long)(sizeof(long) + sizeof(short)), FILE_CURRENT);
		nTotal++;
		Write(&nTotal, sizeof(short));
		Seek(sizeof(long), FILE_CURRENT);
 		Seek((long)sizeof(StockTraceData)*(long)(nTotal-1), FILE_CURRENT);
 		
		StockTraceData stData;
		stData.m_nTime      = nCurTime;
		stData.m_lNewPrice  = pData->m_stStockData.m_lNewPrice;
		stData.m_lCurrent   = pData->m_stStockData.m_lTotal;
		stData.m_nVolClass  = pData->m_stStockData.m_nVolClass;
		stData.m_lBuyPrice  = pData->m_stStockData.m_lBuyPrice1;
		stData.m_lSellPrice = pData->m_stStockData.m_lSellPrice1;
 		
		Write(&stData, sizeof(StockTraceData));
 	}
	return TRUE;
}

BOOL CTraceDataFile::BuildEmptyFile(int nCode)
{
	if(!IsOpen())
	{
		return FALSE;
	}
	SetLength(0);
	StockTrace* pstTrace = new StockTrace[1];
	memset(pstTrace,0,sizeof(StockTrace));
	pstTrace->m_lNextPoint = -1;
/*
	for(int i = 0; i < nCode; i++)
	{
		if(Write(pstTrace, sizeof(StockTrace)) != sizeof(StockTrace))
		{
			delete[] pstTrace;
			return FALSE;
		}
	}
*/
	if(Write(pstTrace, sizeof(StockTrace), nCode) != (int)sizeof(StockTrace) * nCode)
	{
		delete[] pstTrace;
		return FALSE;
	}
	delete[] pstTrace;
	return TRUE;
}

BOOL CTraceDataFile::WriteData(StockTraceData* pTrace, short nTotal, short nIndex)
{
	if(!IsOpen() || pTrace == NULL || nIndex < 0 || nTotal <= 0)
	{
		return FALSE;
	}
	long lOffset = (long)nIndex * sizeof(StockTrace);
	short nWrite;
	short nLeft = nTotal;
	long lOldOffset = -1;
 	while(nLeft > 0)
	{
		Seek(lOffset, FILE_BEGIN);
		Seek(sizeof(short), FILE_CURRENT);
		Read(&lOldOffset, sizeof(long));
		Seek(-(long)(long)(sizeof(short) + sizeof(long)), FILE_CURRENT);
		
		if(nLeft > 1000)
		{
			if(lOldOffset != -1 && -lOldOffset > lOffset)
			{
				lOffset = -lOldOffset;
			}
			else
			{
				lOffset = GetLength();
			}
			nWrite = 1000;
		}
		else
		{
			if(lOldOffset > lOffset)
			{
				lOffset = -lOldOffset;
			}
			else
			{
				lOffset = -1;
			}
			nWrite = nLeft;
		}
		Write(&nWrite,sizeof(short));
		Write(&lOffset,sizeof(long));
		Write(&pTrace[nTotal - nLeft], sizeof(StockTraceData) * nWrite);

		if(lOffset > 0)
		{
			Seek(lOffset, FILE_BEGIN);
			StockTrace* pstTrace = new StockTrace[1];
			memset(pstTrace,0,sizeof(StockTrace));
			pstTrace->m_nTotal     = 0;
			pstTrace->m_lNextPoint = -1;
			Write(pstTrace, sizeof(StockTrace));
			delete[] pstTrace;
		}
		nLeft -= nWrite;
	}
	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
//历史委托买卖盘明细数据文件
int CHisBuySellDataFile::ReadHisBuySellData(StockHisBuySellData* pHisbs, int nTotal, short nIndex)
{
	if(!IsOpen() || pHisbs == NULL || nTotal <= 0)
	{
		return 0;
	}
	
	int nRet = 0;
	long lOffset = (long)nIndex * sizeof(StockHisBuySell);
	StockHisBuySell* shHisbs = (StockHisBuySell*)new BYTE[sizeof(StockHisBuySell)];
	do
	{
		Seek(lOffset, FILE_BEGIN);
		if(Read(shHisbs, sizeof(StockHisBuySell)) != sizeof(StockHisBuySell))
		{
			break;
		}
		if((nRet + shHisbs->m_nTotal) > nTotal)
		{
			shHisbs->m_nTotal = nTotal - nRet;
		}
		memcpy(&pHisbs[nRet], shHisbs->m_sbData, sizeof(StockHisBuySellData) * shHisbs->m_nTotal);
		nRet += shHisbs->m_nTotal;
		if((shHisbs->m_lNextPoint != -1) && (shHisbs->m_lNextPoint > lOffset))
		{
			lOffset = shHisbs->m_lNextPoint;
		}
		else
		{
			lOffset = -1;
		}
	}while((nRet < nTotal) && (lOffset >= 0));
	delete[] shHisbs;
	return nRet;
}

BOOL CHisBuySellDataFile::WriteData(FileNowData* pfNowData, short nIndex, short nCurTime)
{
	if(!IsOpen() || pfNowData == NULL || nIndex < 0)
	{
		return FALSE;
	}
  	long lOffset = (long)sizeof(StockHisBuySell) * nIndex;
	long* lPrice = &pfNowData->m_stStockData.m_lBuyPrice1;
	StockHisBuySell  sbData;
	int i = 0;
 	BOOL bRet = TRUE;
	while(1)
	{
		BOOL bWrite = FALSE;
		Seek(lOffset, FILE_BEGIN);
		if(Read(&sbData, sizeof(sbData)) != sizeof(sbData))
		{
			bRet = FALSE;
			break;
		}
		if(sbData.m_nTotal < HBS_BUCKETSIZE)
		{
			for(; i < 12; i += 2)
			{
				if(lPrice[i] > 0)
				{
					for(int j = 0; j < sbData.m_nTotal; j++)
					{
						if(lPrice[i] == sbData.m_sbData[j].m_lPrice)
						{
							break;
						}
					}
					if(sbData.m_nTotal < HBS_BUCKETSIZE)
					{
						bWrite = TRUE;
						sbData.m_sbData[j].m_lPrice  = lPrice[i];
						sbData.m_sbData[j].m_lVolume = lPrice[i + 1];
						sbData.m_sbData[j].m_nTime   = nCurTime;
						if(j >= sbData.m_nTotal)
						{
							sbData.m_nTotal++;
						}
					}
					else
					{
						break;
					}
				}
			}
		}
		if(i < 12)
		{
			if(sbData.m_lNextPoint == -1)
			{
				bWrite = TRUE;
				sbData.m_lNextPoint = GetLength();
					
				StockHisBuySell sbTemp;			
				Seek(0, FILE_END);
				Write(&sbTemp, sizeof(sbTemp));
			}
		}
		if(bWrite)
		{
			Seek(lOffset, FILE_BEGIN);
			Write(&sbData, sizeof(sbData));
		}
		lOffset = sbData.m_lNextPoint;
		if(i >= 12 || lOffset == -1)
		{
			break;
		}
	}
	return bRet;
}

BOOL CHisBuySellDataFile::WriteData(StockHisBuySellData* pHisbs, short nTotal, short nIndex)
{
	if(!IsOpen() || pHisbs == NULL || nIndex < 0 || nTotal <= 0)
	{
		return FALSE;
	}
	long lOffset = (long)nIndex * sizeof(StockHisBuySell);
	short nLeft = nTotal;
	short nWrite;
	long lOldOffset = -1;
 	while(nLeft > 0)
	{
		Seek(lOffset, FILE_BEGIN);
		Seek(sizeof(short), FILE_CURRENT);
		Read(&lOldOffset, sizeof(long));
		Seek(-(long)(sizeof(short) + sizeof(long)), FILE_CURRENT);
		
		if(nLeft > HBS_BUCKETSIZE)
		{
			if(lOldOffset != -1 && -lOldOffset > lOffset)
			{
				lOffset = -lOldOffset;
			}
			else
			{
				lOffset = GetLength();
			}
			nWrite = HBS_BUCKETSIZE;
		}
		else
		{
			if(lOldOffset > lOffset)
			{
				lOffset = -lOldOffset;
			}
			else
			{
				lOffset = -1;
			}
			nWrite = nLeft;
		}
		Write(&nWrite,sizeof(short));
		Write(&lOffset,sizeof(long));
		Write(&pHisbs[nTotal - nLeft], sizeof(StockHisBuySellData) * nWrite);

		if(lOffset > 0)
		{
			Seek(lOffset, FILE_BEGIN);
			StockHisBuySell* pshHisbs = new StockHisBuySell[1];
			memset(pshHisbs, 0, sizeof(StockHisBuySell));
			pshHisbs->m_nTotal     = 0;
			pshHisbs->m_lNextPoint = -1;
			Write(pshHisbs, sizeof(StockHisBuySell));
			delete[] pshHisbs;
		}
		nLeft -= nWrite;
	}
	return TRUE;
}

BOOL CHisBuySellDataFile::BuildEmptyFile(int nCode)
{
	if(!IsOpen())
	{
		return FALSE;
	}
	SetLength(0);
	StockHisBuySell* pshHisbs = new StockHisBuySell[1];
	memset(pshHisbs,0,sizeof(StockHisBuySell));
	pshHisbs->m_lNextPoint = -1;
	for(int i = 0; i < nCode; i++)
	{
		if(Write(pshHisbs, sizeof(StockHisBuySell)) != sizeof(StockHisBuySell))
		{
			delete[] pshHisbs;
			return FALSE;
		}
	}
	delete[] pshHisbs;
	return TRUE;
}
