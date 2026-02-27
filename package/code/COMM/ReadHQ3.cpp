#include "stdafx.h"
#include <windowsx.h>
#include <share.h>
#include <io.h>
#include <direct.h>
#include <dos.h>
#include <sys\stat.h>
#include <math.h>

/////////////////////////////////////////////////////////////////////////////
#include "tools.h"

#include "nowfile.h"
#include "dayfile.h"
#include "hqmanage.h"
#include "phcomm3.h"
#include "dataserver.h"
#include "readhq3.h"
#include "defines.h"

#include "errormsg.h"

static char szFormat[] = "%-15s %8s ●%-1s\n";

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#undef GlobalAllocPtr
#undef GlobalFreePtr
#define GlobalAllocPtr DebugGlobalAllocPtr
#define GlobalFreePtr  DebugGlobalFreePtr

extern CString GetServerIP();
/////////////////////////////////////////////////////////////////////////////
//CReadHqData Functions
void CReadHqData::MakeHeadData(DataHead  * dhHead, AskData* pAsk)
{
	if(pAsk != NULL)
	{
		dhHead->m_nType  = pAsk->m_nType;
		dhHead->m_nIndex = pAsk->m_nIndex;
	}

 	int nIndex = GetBigMainIndex(SZ_Bourse);
	FileNowData nowData;
	if(m_pHqServer->GetNowData(nowData, SZ_Bourse, nIndex))
	{
 		dhHead->m_lSZNewPrice = nowData.m_stStockData.m_lNewPrice;
		dhHead->m_lSZTotal    = nowData.m_stStockData.m_lTotal;
		dhHead->m_fSZAvgPrice = nowData.m_stStockData.m_fAvgPrice;
	}
	
 	nIndex = GetBigMainIndex(SH_Bourse);
	if(m_pHqServer->GetNowData(nowData, SH_Bourse, nIndex))//上证走势之成交量及成交额
	{
		dhHead->m_lSHTotal    = nowData.m_stStockData.m_lTotal;
		dhHead->m_fSHAvgPrice = nowData.m_stStockData.m_fAvgPrice;
		dhHead->m_lSHNewPrice = nowData.m_stStockData.m_lNewPrice;
	}
}

void CReadHqData::MakeInitData(AskData* pAsk)
{
	m_nVerNo = pAsk->m_nType & 0x0F0F;
	if(m_nVerNo == PARTENVIROMENT)
	{
		m_nVerNo = NEWENVIROMENT;
		if(pAsk->m_nType & NEWMMPDATA)
		{
			m_nVerNo = NEWENVIROMENT2;
		}
		MakePartInitData(pAsk);
		return;
	}
	ResetBigMainIndex();
	long lDate = *(long*)pAsk->m_pCode;

	CBourseInfo SZBourseInfo, SHBourseInfo;
	m_pHqServer->GetBourseInfo(SZBourseInfo, SZ_Bourse);
	m_pHqServer->GetBourseInfo(SHBourseInfo, SH_Bourse);

	if((pAsk->m_nType & RECONNECT) || 
		(SZBourseInfo.IsToDay(lDate) && SHBourseInfo.IsToDay(lDate)))
	{
		if(m_nVerNo == NEWENVIROMENT)
		{
			if(pAsk->m_nType & NEWMMPDATA)
			{
				m_nVerNo = NEWENVIROMENT2;
			}
		}
		SendServerInfoData(pAsk->m_nType == MONENVIROMENT);
		return;
	}

	CBourseData* pSZBourse = m_pHqServer->GetBourseData(SZ_Bourse);
	CBourseData* pSHBourse = m_pHqServer->GetBourseData(SH_Bourse);
	if(pSZBourse == NULL || pSHBourse == NULL)
	{
		return;
	}

	int nSZCode = pSZBourse->GetCodeCount();
	int nSHCode = pSHBourse->GetCodeCount();
	if(nSZCode <= 0 || nSHCode <= 0)
	{
		return;
	}

	long lLen = (long)(sizeof(InitialData) - sizeof(StockInitInfo));
	lLen += (long)(nSZCode + nSHCode)*sizeof(StockInitInfo);
	unsigned char* phBuff;
	phBuff = (unsigned char*)GlobalAllocPtr(GHND, lLen);
	if(phBuff == NULL)
	{
		return;
	}
	
	InitialData* pData = (InitialData*)phBuff;
	MakeHeadData(&pData->m_dhHead, pAsk);
	pData->m_lNowTime = time(NULL);
	memcpy(&pData->m_biSZInfo, &SZBourseInfo, sizeof(BourseInfo));
	memcpy(&pData->m_biSHInfo, &SHBourseInfo,sizeof(BourseInfo));
	
	StockInitInfo* pInfo   = (StockInitInfo*)pData->m_pstInfo;

	pSZBourse->GetStockInitInfo(pInfo, nSZCode);
	pInfo += nSZCode;
	pSHBourse->GetStockInitInfo(pInfo, nSHCode);
	
	if(m_nVerNo == NEWENVIROMENT)
	{
		pData->m_dhHead.m_nType = BAKCENVIROMENT;
		if(pAsk->m_nType & NEWMMPDATA)
		{
			m_nVerNo = NEWENVIROMENT2;
		}
	}
	else if(m_nVerNo == MONENVIROMENT)
	{
		pData->m_dhHead.m_nType = BAKCENVIROMENT;
	}
	else
	{
		pData->m_dhHead.m_nType = BAKCENVIROMENT2;
	}

	Send(phBuff,lLen);
	GlobalFreePtr(phBuff);
	
	SendServerInfoData(pAsk->m_nType == MONENVIROMENT);
}

void CReadHqData::SendServerInfoData(BOOL bMonitor)
{
	ServerInfoData siInfoData;
	m_pHqServer->GetServerInfoData(siInfoData.m_sInfo);
	
	MakeHeadData(&siInfoData.m_dhHead, NULL);
	siInfoData.m_dhHead.m_nType = SERVERINFO;
	if(m_nVerNo == NEWENVIROMENT2)
	{
		siInfoData.m_dhHead.m_nType = SERVERINFO2;
	}

	siInfoData.m_dhHead.m_nIndex = 0;
	Send(&siInfoData, sizeof(ServerInfoData));

	// 2002/9/19 wangchen 增加监控数据，返回客户端资讯的更新时间
	// 2002/12            只有监控去查数据
	if (bMonitor)
	{
		TextUpdateInfoData tiInfoData;
		memset(&tiInfoData, 0 , sizeof(tiInfoData));
		MakeHeadData(&tiInfoData.m_dhHead, NULL);
		tiInfoData.m_dhHead.m_nType = TEXTUPDATEINFO;
		tiInfoData.m_dhHead.m_nIndex = 0;
		tiInfoData.m_sInfo.m_lshnews = GetTextUpdateDate(MS_NEWS | SH_Bourse);
		tiInfoData.m_sInfo.m_lsznews = GetTextUpdateDate(MS_NEWS | SZ_Bourse);
		tiInfoData.m_sInfo.m_lcybxx = GetTextUpdateDate(MS_CYNEWS);
		tiInfoData.m_sInfo.m_lqsxx1 = GetTextUpdateDate(MS_QSXX1);
		tiInfoData.m_sInfo.m_lqsxx2 = GetTextUpdateDate(MS_QSXX2);
		tiInfoData.m_sInfo.m_ljrxx = GetTextUpdateDate(MS_QSZL, TRUE);
		tiInfoData.m_sInfo.m_lshbase = GetTextUpdateDate(MS_BASE | SH_Bourse, TRUE);
		tiInfoData.m_sInfo.m_lszbase = GetTextUpdateDate(MS_BASE | SZ_Bourse, TRUE);
		
		Send(&tiInfoData, sizeof(TextUpdateInfoData));
	}

	CString strText = m_pHqServer->GetNewVersionText((AskData*)m_padAsk);
	if(!strText.IsEmpty())
	{
		SendPrompData(strText);
	}
}

void CReadHqData::MakePartInitData(AskData* pAsk)	//部分初始化数据
{
	if(pAsk == NULL || pAsk->m_nSize < 1)
	{
		return;
	}
	int nSZCode = 0, nSHCode = 0;
	CBourseData* pBourse = m_pHqServer->GetBourseData(SZ_Bourse);
	if(pBourse != NULL)
	{
		nSZCode = pBourse->GetCodeCount();
	}
	pBourse = m_pHqServer->GetBourseData(SH_Bourse);
	if(pBourse != NULL)
	{
		nSHCode = pBourse->GetCodeCount();
	}
	int nCode = max(nSZCode, nSHCode);
	if(nCode <= 0)
	{
		return;
	}

	CStockCodeArray	ayCode;
	CodeInfo* pCode = new CodeInfo[nCode];

	int nSize = 0;
	for(int i = 0; i < pAsk->m_nSize; i++)
	{		
		pBourse = m_pHqServer->GetBourseData(pAsk->m_pCode[i].m_cCodeType);
		if(pBourse != NULL)
		{
			memcpy(pCode, &pAsk->m_pCode[i], sizeof(CodeInfo));
			nSize = pBourse->GetCodeInfo(pCode, nCode);
			if(nSize > 0)
			{
				ayCode.Add(pCode, nSize);
			}
		}
	}
	delete[] pCode;
	nSize = ayCode.GetSize();
	if(nSize <= 0)
	{
		return;
	}

	long lLen = (long)sizeof(PartInitialData) + (nSize - 1) * sizeof(StockInitInfo);
	PartInitialData* pData = (PartInitialData*)GlobalAllocPtr(GHND, lLen);
	if(pData == NULL)
	{
		return;
	}
	MakeHeadData(&pData->m_dhHead, pAsk);
	StockInitInfo* pInfo = (StockInitInfo*)pData->m_pstInfo;

	nCode = 0;
	pBourse = m_pHqServer->GetBourseData(SZ_Bourse);
	if(pBourse != NULL)
	{
		nCode = pBourse->GetStockInitInfo(pInfo, nSize, &ayCode);
		pData->m_nSize = nCode;
		nSize -= nCode;
		pInfo += nCode;
	}
	pBourse = m_pHqServer->GetBourseData(SH_Bourse);
	if(pBourse != NULL && nSize > 0)
	{
		nCode = pBourse->GetStockInitInfo(pInfo, nSize, &ayCode);
		pData->m_nSize += nCode;
		nSize -= nCode;
		pInfo += nCode;
	}
	
	Send(pData,lLen);
	GlobalFreePtr(pData);
}

void CReadHqData::MakeTraceData(AskData* pAsk)
{
	if(pAsk == NULL)
	{
		return;
	}
	switch(pAsk->m_nType)
	{
		case STKTRACEDATA:
		{
			MakeStkTraceData(pAsk);
			break;
		}
		case BIGTRACEDATA:      
		{
			MakeBigTraceData(pAsk);
			break;
		}
		case HISMMPDATA:
		{
			MakeHismmpData(pAsk);
			break;
		}
	}
}

void CReadHqData::MakeStkTraceData(AskData* pAsk)
{
	if(pAsk == NULL)
	{
		return;
	}
	char cBourseCode = pAsk->m_pCode[0].m_cCodeType & 0xF0;
	CBourseData* pBourse = m_pHqServer->GetBourseData(cBourseCode);
	if(pBourse == NULL)
	{
		return;
	}
	StockTraceData* pTrace = new StockTraceData[4800];
	if(pTrace == NULL)
	{
		return;
	}

	int nSize = pBourse->GetTraceData(pTrace, 4800, pAsk->m_pCode);
	if(nSize <= 0)
	{
		delete[] pTrace;
		return;
	}
	for(int i = 0; i < nSize; i++)
	{
		pTrace[i].m_nVolClass = 0;
	}

	long lLen = (long)sizeof(TraceData) + (long)(nSize - 1) * sizeof(StockTraceData);

	TraceData* pData = (TraceData*)GlobalAllocPtr(GHND, lLen);
	MakeHeadData(&pData->m_dhHead, pAsk);
	pData->m_nSize = nSize;
	memcpy(pData->m_traData, pTrace, nSize*sizeof(StockTraceData));
	delete[] pTrace;
	
	Send(pData, lLen);
	GlobalFreePtr(pData);
}

void CReadHqData::MakeBigTraceData(	AskData* pAsk)
{
	if(pAsk == NULL)
	{
		return;
	}
	char cBourseCode = pAsk->m_pCode[0].m_cCodeType & 0xF0;
	CBourseData* pBourse = m_pHqServer->GetBourseData(cBourseCode);
	if(pBourse == NULL)
	{
		return;
	}
	
	StockHistoryData* stHis;
	short nTime = m_pHqServer->GetMinuteFromOpen(pAsk->m_pCode[0].m_cCodeType) + 1;
	if(nTime <= 0)
	{
		return;
	}
	
	stHis = new StockHistoryData[nTime];
	if(stHis == NULL)
	{
		return;
	}
	int nSize = pBourse->GetMinuteData(stHis, nTime, pAsk->m_pCode);
	if(nSize <= 0)
	{
		delete stHis;
		return;
	}

	long lLen = (long)sizeof(BigTraceData) + (nSize - 1) * sizeof(StockNewTolRiseData);

	BigTraceData* pData = (BigTraceData*)GlobalAllocPtr(GHND, lLen);
	if(pData == NULL)
	{
		delete stHis;
		return;
	}
	
	MakeHeadData(&pData->m_dhHead, pAsk);
	pData->m_nSize = nSize;
	StockNewTolRiseData* psnData = (StockNewTolRiseData*)pData->m_ntrData;
 	for(int i=0; i < nSize; i++)
	{
		psnData[i].m_lNewPrice  = stHis[i].m_lNewPrice;
		psnData[i].m_lTotal     = stHis[i].m_lTotal;
		psnData[i].m_fAvgPrice  = stHis[i].m_fAvgPrice;
		psnData[i].m_nRiseCount = stHis[i].m_dmIndex.m_nRiseCount;
		psnData[i].m_nFallCount = stHis[i].m_dmIndex.m_nFallCount;
	}

	Send(pData, lLen);
	delete[] stHis;
	GlobalFreePtr(pData);
}

void CReadHqData::MakeHismmpData(AskData* pAsk)
{
	if(pAsk == NULL)
	{
		return;
	}
	char cBourseCode = pAsk->m_pCode[0].m_cCodeType & 0xF0;
	CBourseData* pBourse = m_pHqServer->GetBourseData(cBourseCode);
	if(pBourse == NULL)
	{
		return;
	}
	StockHisBuySellData* pMmp = new StockHisBuySellData[1000];
	if(pMmp == NULL)
	{
		return;
	}

	int nSize = pBourse->GetHisBuySellData(pMmp, 1000, pAsk->m_pCode);
	if(nSize <= 0)
	{
		delete[] pMmp;
		return;
	}
	long lLen = (long)sizeof(HisBuySellTrace) + (long)(nSize - 1) * sizeof(StockHisBuySellData);

	HisBuySellTrace* pData = (HisBuySellTrace*)GlobalAllocPtr(GHND, lLen);
	MakeHeadData(&pData->m_dhHead, pAsk);
	pData->m_nSize = nSize;
	memcpy(pData->m_traData, pMmp, nSize*sizeof(StockHisBuySellData));
	delete[] pMmp;
	
	Send(pData, lLen);
	GlobalFreePtr(pData);
}

void CReadHqData::MakeNowData(AskData* pAsk)
{
	if(pAsk == NULL || pAsk->m_nSize <= 0)
	{
		return;
	}
	
	long lLen = (long)sizeof(NowData) + (pAsk->m_nSize - 1) * sizeof(SendNowData);
	NowData* pData = (NowData*)GlobalAllocPtr(GHND, lLen);
	
	MakeHeadData(&pData->m_dhHead, pAsk);
	pData->m_nSize = pAsk->m_nSize;

	CodeInfo* pciInfo = (CodeInfo*)pAsk->m_pCode;
	FileNowDataBase	fNowDataBase;
	FileNowData		fNowData;
	
	SendNowData*	psNowData = pData->m_pnowData;
	
	for(int i=0; i < pAsk->m_nSize; i++)
	{
		psNowData->m_nIndex = i;
		psNowData->m_lCurrent = m_pHqServer->GetCurrentVolumn(pciInfo);
		if(m_pHqServer->GetNowData(fNowData, pciInfo))
		{
			CNowDataFile::ConvertVersionData(&fNowData, &fNowDataBase, TRUE);
			memcpy(&psNowData->m_nowData, &fNowDataBase.m_stStockData, sizeof(StockNowDataBase));
		}
		else
		{
			memset(&psNowData->m_nowData, 0, sizeof(StockNowDataBase));
		}
		pciInfo++;
		psNowData++;		
	}
	
	Send(pData, lLen);
	GlobalFreePtr(pData);
}

void CReadHqData::MakeHisTraNowData(AskData* pAsk)
{
	if(pAsk == NULL)
		return;
 	switch(pAsk->m_nType)
	{
		case HISDATA:
			MakeNewTolData(pAsk);
			break;
		case BUYSELLDATA:
			MakeBuySellData(pAsk);
			break;
		case HISBUYSELLDATA:
			MakeNewBuySellData(pAsk);
			break;
	}
}

void CReadHqData::MakeNewTolData(AskData* pAsk)
{
	if(pAsk == NULL || pAsk->m_nSize <= 0)
	{
		return;
	}
	char cBourseCode = pAsk->m_pCode[0].m_cCodeType & 0xF0;
	CBourseData* pBourse = m_pHqServer->GetBourseData(cBourseCode);
	if(pBourse == NULL)
	{
		return;
	}
	int nIndex = pBourse->FindStockIndex(pAsk->m_pCode);
	if(nIndex < 0)
	{
		return;
	}
	
	StockHistoryData* stHis;
	short nTime = m_pHqServer->GetMinuteFromOpen(pAsk->m_pCode[0].m_cCodeType) + 1;
	if(nTime <= 0)
	{
		return;
	}
	
	stHis = new StockHistoryData[nTime];
	int nSize = pBourse->GetMinuteData(stHis, nTime, nIndex);
	if(nSize <= 0)
	{
		delete stHis;
		return;
	}
	long lLen = (long)sizeof(HisTraNowData) + (nSize - 1) * sizeof(StockNewTolData);
	
	HisTraNowData* pData = (HisTraNowData*)GlobalAllocPtr(GHND, lLen);

	MakeHeadData(&pData->m_dhHead, pAsk);
    pData->m_nHisLen = nSize;
    pBourse->GetCurrentTraceData(pData->m_traData, 11, pAsk->m_pCode);
	for(int i = 0; i < 11; i++)
	{
		pData->m_traData[i].m_nVolClass = 0;
	}

    FileNowData	fNowData;
    if(pBourse->GetNowData(fNowData, nIndex))
	{
		memcpy(&pData->m_nowData, &fNowData.m_stStockData, sizeof(StockNowData));
	}
	
	pData->m_othData.m_lCurrent = pBourse->GetCurrentVolumn(nIndex);
	pData->m_othData.m_nTime    = nTime - 1;
	pData->m_othData.m_lOutside = fNowData.m_stStockData.m_lOutside;
	pData->m_othData.m_lInside  = fNowData.m_stStockData.m_lTotal - fNowData.m_stStockData.m_lOutside; 
	
	StockNewTolData* pNewTol = (StockNewTolData*)pData->m_pHisData;
	for(i = 0; i < nSize; i++)
	{
		pNewTol[i].m_lNewPrice = stHis[i].m_lNewPrice;	
		pNewTol[i].m_lTotal    = stHis[i].m_lTotal;	
	}
	delete[] stHis;
	
	Send(pData, lLen);
	GlobalFreePtr(pData);
}

void CReadHqData::MakeBuySellData(AskData* pAsk)
{
	if(pAsk == NULL || pAsk->m_nSize <= 0)
	{
		return;
	}
	char cBourseCode = pAsk->m_pCode[0].m_cCodeType & 0xF0;
	CBourseData* pBourse = m_pHqServer->GetBourseData(cBourseCode);
	if(pBourse == NULL)
	{
		return;
	}
	StockHistoryData* stHis;
	short nTime = m_pHqServer->GetMinuteFromOpen(pAsk->m_pCode[0].m_cCodeType) + 1;
	if(nTime <= 0)
	{
		return;
	}
	
	stHis = new StockHistoryData[nTime];
	if(stHis == NULL)
	{
		return;
	}
	int nSize = pBourse->GetMinuteData(stHis, nTime, pAsk->m_pCode);
	if(nSize <= 0)
	{
		delete stHis;
		return;
	}
	long lLen = (long)sizeof(BuySellData) + (nSize - 1) * sizeof(StockBuySellData);
	BuySellData* pData = (BuySellData*)GlobalAllocPtr(GHND, lLen);
	MakeHeadData(&pData->m_dhHead, pAsk);
    pData->m_nHisLen = nSize;
	
	StockBuySellData* pBuySell = (StockBuySellData*)pData->m_pHisData;
	for(int i = 0; i < nSize; i++)
	{
		pBuySell[i].m_lBuyCount  = stHis[i].m_lBuyCount;	
		pBuySell[i].m_lSellCount = stHis[i].m_lSellCount;	
	}
	delete[] stHis;
	
	Send(pData, lLen);
	GlobalFreePtr(pData);
}

void CReadHqData::MakeNewBuySellData(AskData* pAsk)
{
	if(pAsk == NULL || pAsk->m_nSize <= 0)
	{
		return;
	}
	char cBourseCode = pAsk->m_pCode[0].m_cCodeType & 0xF0;
	CBourseData* pBourse = m_pHqServer->GetBourseData(cBourseCode);
	if(pBourse == NULL)
	{
		return;
	}
	int nIndex = pBourse->FindStockIndex(pAsk->m_pCode);
	if(nIndex < 0)
	{
		return;
	}
	
	StockHistoryData* stHis;
	short nTime = m_pHqServer->GetMinuteFromOpen(pAsk->m_pCode[0].m_cCodeType) + 1;
	if(nTime <= 0)
	{
		return;
	}
	
	stHis = new StockHistoryData[nTime];
	int nSize = pBourse->GetMinuteData(stHis, nTime, nIndex);
	if(nSize <= 0)
	{
		delete stHis;
		return;
	}
	long lLen = (long)sizeof(NewBuySellData) + (nSize - 1) * sizeof(StockNewBuySellData);
	
	NewBuySellData* pData = (NewBuySellData*)GlobalAllocPtr(GHND, lLen);

	MakeHeadData(&pData->m_dhHead, pAsk);
    pData->m_nHisLen = nSize;
    pBourse->GetCurrentTraceData(pData->m_traData, 11, pAsk->m_pCode);
	for(int i = 0; i < 11; i++)
	{
		pData->m_traData[i].m_nVolClass = 0;
	}
  
	FileNowData		fNowData;
    if(pBourse->GetNowData(fNowData, nIndex))
	{
		memcpy(&pData->m_nowData, &fNowData.m_stStockData, sizeof(StockNowData));
	}
	
	pData->m_othData.m_lCurrent = pBourse->GetCurrentVolumn(nIndex);
	pData->m_othData.m_nTime    = nTime - 1;
	pData->m_othData.m_lOutside = fNowData.m_stStockData.m_lOutside;
	pData->m_othData.m_lInside  = fNowData.m_stStockData.m_lTotal - fNowData.m_stStockData.m_lOutside; 
	
	StockNewBuySellData* pNewBuySell = (StockNewBuySellData*)pData->m_pHisData;
	for(i = 0; i < nSize; i++)
	{
		pNewBuySell[i].m_lNewPrice  = stHis[i].m_lNewPrice;	
		pNewBuySell[i].m_lTotal     = stHis[i].m_lTotal;	
		pNewBuySell[i].m_lBuyCount  = stHis[i].m_lBuyCount;	
		pNewBuySell[i].m_lSellCount = stHis[i].m_lSellCount;	
	}
	delete[] stHis;
	
	Send(pData, lLen);
	GlobalFreePtr(pData);
}

void CReadHqData::MakeMultiStockHisData(AskData* pAsk)
{
	if(pAsk == NULL || pAsk->m_nSize <= 0)
	{
		return;
	}
	
	MultiStockHisData*	   pData;
	FileNowData				fNowData;
	FileNowDataBase			fNowDataOld;
	CBourseData*			pBourse;
	StockHistoryData*		stHis;
	int nIndex;
	short nTime;
	for(int i = 0; i < pAsk->m_nSize; i++)
	{
		char cBourseCode = pAsk->m_pCode[i].m_cCodeType & 0xF0;
		pBourse = m_pHqServer->GetBourseData(cBourseCode);
		if(pBourse == NULL)
		{
			continue;
		}
		nIndex = pBourse->FindStockIndex(&pAsk->m_pCode[i]);
		if(nIndex < 0)
		{
			continue;
		}
	
		nTime = m_pHqServer->GetMinuteFromOpen(pAsk->m_pCode[i].m_cCodeType) + 1;
		if(nTime <= 0)
		{
			continue;
		}
	
		stHis = new StockHistoryData[nTime];
		int nSize = pBourse->GetMinuteData(stHis, nTime, nIndex);
		if(nSize <= 0)
		{
			delete stHis;
			continue;
		}
		long lLen = (long)sizeof(MultiStockHisData) + (nSize - 1) * sizeof(StockNewTolData);
		
		pData = (MultiStockHisData*)GlobalAllocPtr(GHND, lLen);
		MakeHeadData(&pData->m_dhHead, pAsk);
		pData->m_nHisLen = nSize;
		pData->m_nIndex  = i;
	
		if(pBourse->GetNowData(fNowData, nIndex))
		{
			CNowDataFile::ConvertVersionData(&fNowData, &fNowDataOld, TRUE);
			memcpy(&pData->m_nowData, &fNowDataOld.m_stStockData, sizeof(StockNowDataBase));
		}
	
		pData->m_othData.m_lCurrent = pBourse->GetCurrentVolumn(nIndex);
		pData->m_othData.m_nTime    = nTime - 1;
		pData->m_othData.m_lOutside = fNowData.m_stStockData.m_lOutside;
		pData->m_othData.m_lInside  = fNowData.m_stStockData.m_lTotal - fNowData.m_stStockData.m_lOutside; 
		
		StockNewTolData* pNewTol = (StockNewTolData*)pData->m_pHisData;
		for(int j = 0; j < nSize; j++)
		{
			pNewTol[j].m_lNewPrice = stHis[j].m_lNewPrice;	
			pNewTol[j].m_lTotal    = stHis[j].m_lTotal;	
		}
		delete[] stHis;
	
		Send(pData, lLen);
		GlobalFreePtr(pData);
	}
}

int CReadHqData::MakeEverytimeData(char cBourseCode/* = 0 */, int nIndex/* = -1 */)
{
	CSingleLock lock(&m_AccessDataMutex);
	if(!lock.Lock(100))
	{
		#ifdef _DEBUG
			TRACE("Can't Lock MakeEverytimeData \n");
		#else
			OutputDebugString("Can't Lock MakeEverytimeData \n");
		#endif
		return ME_ERROR_UNLOCK;
	}
	if(m_pHqServer->IsNeedInitData() || cBourseCode == (char)RE_INITDATA)
	{
		if(m_padAsk != NULL)
		{
			delete[] m_padAsk;
			m_padAsk = NULL;
		}
		EmptyCodeList(-1);
		/*
		m_padAsk = new unsigned char[sizeof(AskData)];
 		AskData* pAsk = (AskData*)m_padAsk;
		pAsk->m_nType = m_nVerNo;
		pAsk->m_nIndex = 0;
		pAsk->m_nSize = 0;
		MakeInitData(pAsk);
		*/

		CString strText;
		strText.LoadString(IDS_SERVER_DISCONNECT);
		SendPrompData(strText);
		lock.Unlock();
		return ME_ERROR_DISCONNECT;
	}
	if(m_pHqServer->IsNeedSendNoticeText())
	{
		SendPrompData(m_pHqServer->GetCurrentNoticeText());
		lock.Unlock();
		return ME_SEND_NOTICE;
	}
	
	if(cBourseCode != 0)
	{
		int nRet = MakeNowDataChanged(cBourseCode, nIndex);
		lock.Unlock();
		return nRet;
	}
	CodeInfo* pciInfo = NULL;
 	int nSize = 0;
	AskData* pAsk = (AskData*)m_padAsk;
	if(pAsk != NULL && pAsk->m_nSize > 0)
	{
		nSize = pAsk->m_nSize;
		pciInfo = new CodeInfo[nSize];
		memcpy(pciInfo, pAsk->m_pCode, sizeof(CodeInfo) * nSize);
	}
	
	int* pChanged = NULL;
	if(nSize > 0)
	{
		pChanged = new int[nSize];
		memset(pChanged , 0, sizeof(int)*nSize);
	} 

	int nTotal = 0;
	CBourseData* pBourse;
	for(int i = 0; i < nSize; i++)
	{
		pBourse = m_pHqServer->GetBourseData(pciInfo[i].m_cCodeType & 0xF0);
		if(pBourse != NULL)
		{
			pChanged[i] = pBourse->FindChangedStockIndex(&pciInfo[i]);
			if(pChanged[i] != -1)
			{
				nTotal++;
			}
		}
	}
	if(nTotal == 0 && !m_pHqServer->IsBigDataChanged())
	{
 		if(pChanged != NULL)
		{
			delete[] pChanged;
		}
		if(pciInfo != NULL)
		{
			delete[] pciInfo;
		}
		lock.Unlock();
		return ME_NODATA;
	}
	
	if(m_nVerNo < NEWENVIROMENT2)
	{
	#ifdef SUPPORT_OLD
		long lLen = (long)sizeof(EverytimeDataOld) + (nTotal - 1) * sizeof(StockDataOld);
	
		EverytimeDataOld* pData = (EverytimeDataOld*)GlobalAllocPtr(GHND, lLen);
		if(pData != NULL)
		{
			MakeHeadData(&pData->m_dhHead, (AskData*)m_padAsk);
			pData->m_dhHead.m_nType  = EVERYTIMEDATA;
			pData->m_nSize = nTotal;

 			if(nTotal > 0 && pciInfo != NULL)
			{
				StockDataOld* psdData = (StockDataOld*)pData->m_pstData;
			
				FileNowData		nowData;
				FileNowDataBase	nowDataOld;
				nTotal = 0;
				for(int i = 0; i < nSize; i++)
				{
					if(pChanged[i] >= 0)
					{
						pBourse = m_pHqServer->GetBourseData(pciInfo[i].m_cCodeType & 0xF0);
						if(pBourse != NULL)
						{
							pBourse->GetNowData(nowData, pChanged[i]);
							psdData[nTotal].m_nIndex = i;
							CNowDataFile::ConvertVersionData(&nowData, &nowDataOld, TRUE);
							memcpy(&psdData[nTotal].m_nowData, &nowDataOld.m_stStockData, sizeof(StockNowDataBase));
							psdData[nTotal].m_othData.m_lCurrent = pBourse->GetCurrentVolumn(pChanged[i]);
							psdData[nTotal].m_othData.m_nTime    = m_pHqServer->GetMinuteFromOpen(pciInfo[i].m_cCodeType);
							psdData[nTotal].m_othData.m_lOutside = nowData.m_stStockData.m_lOutside;
							psdData[nTotal].m_othData.m_lInside  = nowData.m_stStockData.m_lTotal - nowData.m_stStockData.m_lOutside; 
							nTotal++;
						}
					}
				}
			}
			Send(pData, lLen);
			GlobalFreePtr(pData);
		}
	#endif
	}
	else
	{
		long lLen = (long)sizeof(EverytimeData) + (nTotal - 1) * sizeof(StockData);
	
		EverytimeData* pData = (EverytimeData*)GlobalAllocPtr(GHND, lLen);
		if(pData != NULL)
		{
			MakeHeadData(&pData->m_dhHead, (AskData*)m_padAsk);
			pData->m_dhHead.m_nType  = EVERYTIMEDATA;
			pData->m_nSize = nTotal;

 			if(nTotal > 0 && pciInfo != NULL)
			{
				StockData* psdData = (StockData*)pData->m_pstData;
			
				FileNowData		nowData;
				nTotal = 0;
				for(int i = 0; i < nSize; i++)
				{
					if(pChanged[i] >= 0)
					{
						pBourse = m_pHqServer->GetBourseData(pciInfo[i].m_cCodeType & 0xF0);
						if(pBourse != NULL)
						{
							pBourse->GetNowData(nowData, pChanged[i]);
							psdData[nTotal].m_nIndex = i;
							memcpy(&psdData[nTotal].m_nowData, &nowData.m_stStockData, sizeof(StockNowData));
							psdData[nTotal].m_othData.m_lCurrent = pBourse->GetCurrentVolumn(pChanged[i]);
							psdData[nTotal].m_othData.m_nTime    = m_pHqServer->GetMinuteFromOpen(pciInfo[i].m_cCodeType);
							psdData[nTotal].m_othData.m_lOutside = nowData.m_stStockData.m_lOutside;
							psdData[nTotal].m_othData.m_lInside  = nowData.m_stStockData.m_lTotal - nowData.m_stStockData.m_lOutside; 
							nTotal++;
						}
					}
				}
			}
			Send(pData, lLen);
			GlobalFreePtr(pData);
		}
	}
	if(pChanged != NULL)
	{
		delete[] pChanged;
	}
	if(pciInfo != NULL)
	{
		delete[] pciInfo;
	}
	lock.Unlock();
	return ME_SUCCESS;
}

int CReadHqData::MakeNowDataChanged(char cBourseCode, int nIndex)
{
	if(cBourseCode == 0 || nIndex < 0)
	{
		return ME_ERROR_PARAM;
	}

	FileNowData	nowData;
	CBourseData* pBourse = m_pHqServer->GetBourseData(cBourseCode);
	if(pBourse == NULL || !pBourse->GetNowData(nowData, nIndex))
	{
		return ME_ERROR_STOCK;
	}
	CodeInfo* pCode = &nowData.m_stStockInfo.m_ciStockCode;
	if(m_nVerNo < NEWENVIROMENT2)
	{
	#ifdef SUPPORT_OLD
		AskData* pAsk = (AskData*)m_padAsk;
		if(pAsk == NULL)
		{
			return ME_ERROR_ASK;
		}
 		int nSize = 1;
		if(pAsk->m_nSize >= 0)
		{
			nSize = pAsk->m_nSize;
		}
	
		CodeInfo* pciInfo = (CodeInfo*)pAsk->m_pCode;
		for(int i=0; i < nSize; i++)
		{
			if(CNowDataFile::cmpcode(&pciInfo[i], pCode) == 0)
			{
				break;
			}
		}
		if((i >= nSize) && ((pCode->m_cCodeType & 0xF0) != SC_Index))
		{
			return ME_ERROR_CODE;
		}
	
		int nTotal = 0;
		if(i < nSize)
		{
			nTotal = 1;
		}
		long lLen = (long)sizeof(EverytimeDataOld) + (nTotal - 1) * sizeof(StockDataOld);
	
		EverytimeDataOld* pData = (EverytimeDataOld*)GlobalAllocPtr(GHND, lLen);
		MakeHeadData(&pData->m_dhHead, pAsk);
		pData->m_dhHead.m_nType  = EVERYTIMEDATA;
		pData->m_nSize = nTotal;

 		if(nTotal != 0)
		{
			StockDataOld* psdData = (StockDataOld*)pData->m_pstData;
			psdData->m_nIndex = i;
			
			FileNowDataBase nowDataOld;
			CNowDataFile::ConvertVersionData(&nowData, &nowDataOld, TRUE);
			memcpy(&psdData->m_nowData, &nowDataOld.m_stStockData, sizeof(StockNowDataBase));
			
			psdData->m_othData.m_lCurrent = pBourse->GetCurrentVolumn(nIndex);
			psdData->m_othData.m_nTime    = m_pHqServer->GetMinuteFromOpen(pCode->m_cCodeType);
			psdData->m_othData.m_lOutside = nowData.m_stStockData.m_lOutside;
			psdData->m_othData.m_lInside  = nowData.m_stStockData.m_lTotal - nowData.m_stStockData.m_lOutside; 
		}
	
		Send(pData, lLen);
		GlobalFreePtr(pData);
	#endif
	}
	else
	{
		AskData* pAsk = (AskData*)m_padAsk;
		if(pAsk == NULL)
		{
			return ME_ERROR_ASK;
		}
 		int nSize = 1;
		if(pAsk->m_nSize >= 0)
		{
			nSize = pAsk->m_nSize;
		}
	
		CodeInfo* pciInfo = (CodeInfo*)pAsk->m_pCode;
		for(int i=0; i < nSize; i++)
		{
			if(CNowDataFile::cmpcode(&pciInfo[i], pCode) == 0)
			{
				break;
			}
		}
		if((i >= nSize) && ((pCode->m_cCodeType & 0xF0) != SC_Index))
		{
			return ME_ERROR_CODE;
		}
	
		int nTotal = 0;
		if(i < nSize)
		{
			nTotal = 1;
		}
		long lLen = (long)sizeof(EverytimeData) + (nTotal - 1) * sizeof(StockData);
	
		EverytimeData* pData = (EverytimeData*)GlobalAllocPtr(GHND, lLen);
		MakeHeadData(&pData->m_dhHead, pAsk);
		pData->m_dhHead.m_nType  = EVERYTIMEDATA;
		pData->m_nSize = nTotal;

 		if(nTotal != 0)
		{
			StockData* psdData = (StockData*)pData->m_pstData;
			psdData->m_nIndex = i;
			
			memcpy(&psdData->m_nowData, &nowData.m_stStockData, sizeof(StockNowData));
			
			psdData->m_othData.m_lCurrent = pBourse->GetCurrentVolumn(nIndex);
			psdData->m_othData.m_nTime    = m_pHqServer->GetMinuteFromOpen(pCode->m_cCodeType);
			psdData->m_othData.m_lOutside = nowData.m_stStockData.m_lOutside;
			psdData->m_othData.m_lInside  = nowData.m_stStockData.m_lTotal - nowData.m_stStockData.m_lOutside; 
		}
	
		Send(pData, lLen);
		GlobalFreePtr(pData);
	}
	return ME_SUCCESS;
}

void CReadHqData::MakeDebtData(AskData* pAsk)
{
	if(pAsk == NULL)
		return;
	
	CBourseData* pSHBourse = m_pHqServer->GetBourseData(SH_Bourse);
	CBourseData* pSZBourse = m_pHqServer->GetBourseData(SZ_Bourse);
	if(pSHBourse == NULL || pSZBourse == NULL)
	{
		return;
	}

	long lSHSize = 0;
	short nSHDebtSize = 0;
	StockDebt* pSHDebt = pSHBourse->GetAllDebtData(lSHSize, nSHDebtSize);
	
	long lSZSize = 0;
	short nSZDebtSize = 0;
	StockDebt* pSZDebt = pSZBourse->GetAllDebtData(lSZSize, nSZDebtSize);
		
	long lSize = lSHSize + lSZSize; 
	if(lSize <= 0)
	{
		return;
	}

	long lTotal = sizeof(SendDebtsData) + (lSize - 1) * sizeof(StockDebt2);	
	SendDebtsData* pData = (SendDebtsData*)GlobalAllocPtr(GHND, lTotal);
	
	MakeHeadData(&pData->m_dhHead, pAsk);
	pData->m_lSize = lSize;
	pData->m_nDebtSize = sizeof(StockDebt2);
	
	StockDebt2* pDebt2 = pData->m_sdDebt;
	FileNowData nowData;
	
	if(pSHDebt != NULL && lSHSize > 0 && nSHDebtSize > 0)
	{
		for(int i = 0; i < lSHSize; i++)
		{
			memcpy(&pDebt2->m_ciInfo, &pSHDebt->m_ciInfo, sizeof(pSHDebt->m_ciInfo));
			pDebt2->m_lDebt = pSHDebt->m_lDebt;

			if(pSHBourse->GetNowData(nowData, &pSHDebt->m_ciInfo))
			{
				memcpy(pDebt2->m_szName, nowData.m_stStockInfo.m_cStockName, 
							sizeof(nowData.m_stStockInfo.m_cStockName));
			}
			
			pDebt2   = (StockDebt2*)((char*)pDebt2 + pData->m_nDebtSize);
			pSHDebt  = (StockDebt*)((char*)pSHDebt + nSHDebtSize);
		}
	}
	
	if(pSZDebt != NULL && lSZSize > 0 && nSZDebtSize > 0)
	{
		for(int i = 0; i < lSZSize; i++)
		{
			memcpy(&pDebt2->m_ciInfo, &pSZDebt->m_ciInfo, sizeof(pSZDebt->m_ciInfo));
			pDebt2->m_lDebt = pSZDebt->m_lDebt;

			if(pSZBourse->GetNowData(nowData, &pSZDebt->m_ciInfo))
			{
				memcpy(pDebt2->m_szName, nowData.m_stStockInfo.m_cStockName, 
							sizeof(nowData.m_stStockInfo.m_cStockName));
			}
			
			pDebt2  = (StockDebt2*)((char*)pDebt2 + pData->m_nDebtSize);
			pSZDebt = (StockDebt*)((char*)pSZDebt + nSZDebtSize);
		}
	}

	Send(pData, lTotal);
	GlobalFreePtr(pData);
}

void CReadHqData::MakeBigData(AskData* pAsk)
{
	if((pAsk == NULL) || (pAsk->m_nSize <= 0))
		return;
	
	char cBourseCode = pAsk->m_pCode[0].m_cCodeType & 0xF0;
	CBourseData* pBourse = m_pHqServer->GetBourseData(cBourseCode);
	if(pBourse == NULL)
	{
		return;
	}
	
	int nHisIndex = pBourse->FindStockIndex(pAsk->m_pCode);
	if(nHisIndex < 0)
	{
		return;
	}
	FileNowData   fNowData;
 	int nNowIndex;
	int nAIndex = 1, nBIndex = 2;
	if(pAsk->m_nSize == 1)
	{
		nNowIndex = MakeOldBigCodeList(pAsk);
	}
	else if(pAsk->m_nSize == 4)
	{
		nNowIndex = pBourse->FindStockIndex(&pAsk->m_pCode[1]);
		nAIndex   = pBourse->FindStockIndex(&pAsk->m_pCode[2]);
		nBIndex   = pBourse->FindStockIndex(&pAsk->m_pCode[3]);
	}

	StockHistoryData* pHisData;
	short nTime = m_pHqServer->GetMinuteFromOpen(pAsk->m_pCode[0].m_cCodeType) + 1;
	if(nTime <= 0)
	{
		return;
	}
	
	pHisData = new StockHistoryData[nTime];
	int nSize = pBourse->GetMinuteData(pHisData, nTime, nHisIndex);
	if(nSize <= 0)
	{
		delete pHisData;
		return;
	}
	long lLen = (long)sizeof(BigData) - sizeof(StockNewTolData);
	long lHis = (long)nSize * sizeof(StockNewBuySellData);
	
	BigData* pData = (BigData*)GlobalAllocPtr(GHND, lLen + lHis);
	
	MakeHeadData(&pData->m_dhHead, pAsk);
	if(pBourse->GetNowData(fNowData, nAIndex))
	{
		pData->m_lANewPrice = fNowData.m_stStockData.m_lNewPrice;
	}
	if(pBourse->GetNowData(fNowData, nBIndex))
	{
		pData->m_lBNewPrice = fNowData.m_stStockData.m_lNewPrice;
	}
	if(pBourse->GetNowData(fNowData, nNowIndex))
	{
		FileNowDataBase fNowDataOld;
		CNowDataFile::ConvertVersionData(&fNowData, &fNowDataOld, TRUE);
		memcpy(&pData->m_indData, &fNowDataOld.m_stIndexData,sizeof(StockNowDataBase));
	}
	
	pData->m_nHisLen = nSize;
	
	switch(pAsk->m_nType)
	{
		case BIGDATA:
		{
			StockNewTolData* pNewTol = (StockNewTolData*)pData->m_pHisData;
			for(int i = 0; i < nSize; i++)
			{
				pNewTol[i].m_lNewPrice = pHisData[i].m_lNewPrice;	
				pNewTol[i].m_lTotal    = pHisData[i].m_lTotal;	
			}
			lHis = (long)nSize * sizeof(StockNewTolData);
			break;
		}
		case BIGDUOKONG:
		{
			StockLeadData* pNewTol = (StockLeadData*)pData->m_pHisData;
			for(int i=0; i < nSize; i++)
			{
				pNewTol[i].m_lNewPrice  = pHisData[i].m_lNewPrice;	
				pNewTol[i].m_lTotal     = pHisData[i].m_lTotal;	
				pNewTol[i].m_nLead      = pHisData[i].m_dmIndex.m_nLead;	
				pNewTol[i].m_nRiseTrend = pHisData[i].m_dmIndex.m_nRiseTrend;	
				pNewTol[i].m_nFallTrend = pHisData[i].m_dmIndex.m_nFallTrend;	
			}
			lHis = (long)nSize * sizeof(StockLeadData);
			break;
		}
		case BIGDATAADL:
		{
			StockNewTolADLData* pNewTol = (StockNewTolADLData*)pData->m_pHisData;
			for(int i=0; i < nSize; i++)
			{
				pNewTol[i].m_lNewPrice = pHisData[i].m_lNewPrice;	
				pNewTol[i].m_lTotal    = pHisData[i].m_lTotal;	
				pNewTol[i].m_lADL      = pHisData[i].m_dmIndex.m_lADL;	
			}
			lHis = (long)nSize * sizeof(StockNewTolADLData);
			break;
		}
		case BIGBUYSELL:
		{
			StockNewBuySellData* pNewTol = (StockNewBuySellData*)pData->m_pHisData;
			for(int i = 0; i < nSize; i++)
			{
				pNewTol[i].m_lNewPrice  = pHisData[i].m_lNewPrice;	
				pNewTol[i].m_lTotal     = pHisData[i].m_lTotal;	
				pNewTol[i].m_lBuyCount  = pHisData[i].m_lBuyCount;	
				pNewTol[i].m_lSellCount = pHisData[i].m_lSellCount;	
			}
			lHis = (long)nSize * sizeof(StockNewBuySellData);
			break;
		}
		default:
		{
			delete[] pHisData;
			GlobalFreePtr(pData);
			return;
		}
	}
	delete[] pHisData;
	
	Send(pData,lLen+lHis);
	GlobalFreePtr(pData);
}

void CReadHqData::MakeLeadData(AskData* pAsk)
{
	if((pAsk == NULL) || (pAsk->m_nSize != 1))
	{
		return;
	}

	char cBourseCode = pAsk->m_pCode[0].m_cCodeType & 0xF0;
	CBourseData* pBourse = m_pHqServer->GetBourseData(cBourseCode);
	if(pBourse == NULL)
	{
		return;
	}
	
	int nHisIndex = pBourse->FindStockIndex(pAsk->m_pCode);
	if(nHisIndex < 0)
	{
		return;
	}
	StockHistoryData* stHis;
	short nTime = m_pHqServer->GetMinuteFromOpen(pAsk->m_pCode[0].m_cCodeType) + 1;
	if(nTime <= 0)
	{
		return;
	}
	stHis = new StockHistoryData[nTime];
	int nSize = pBourse->GetMinuteData(stHis, nTime, nHisIndex);
	if(nSize <= 0)
	{
		delete stHis;
		return;
	}
	
	long lLen = (long)sizeof(LeadData) + (nSize - 1) * sizeof(StockLeadData);
	LeadData* pData = (LeadData*)GlobalAllocPtr(GHND, lLen);
	
	MakeHeadData(&pData->m_dhHead, pAsk);
	FileNowData   fNowData;
	if(pBourse->GetNowData(fNowData, 0))
	{
		FileNowDataBase fNowDataOld;
		CNowDataFile::ConvertVersionData(&fNowData, &fNowDataOld, TRUE);
		memcpy(&pData->m_indData, &fNowDataOld.m_stIndexData,sizeof(StockNowDataBase));
	}
	
	pData->m_nHisLen = nSize;
	
	StockLeadData* pLead = (StockLeadData*)pData->m_pHisData;
	for(int i = 0; i < nSize; i++)
	{
		pLead[i].m_lNewPrice	= stHis[i].m_lNewPrice;	
		pLead[i].m_lTotal		= stHis[i].m_lTotal;	
		pLead[i].m_nLead		= stHis[i].m_dmIndex.m_nLead;	
		pLead[i].m_nRiseTrend	= stHis[i].m_dmIndex.m_nRiseTrend;	
		pLead[i].m_nFallTrend	= stHis[i].m_dmIndex.m_nFallTrend;	
	}
	
	delete[] stHis;
	
	Send(pData, lLen);
	GlobalFreePtr(pData);
}

void CReadHqData::MakeReportData(AskData* pCurAsk)
{	
	if(m_padAsk == NULL)
	{
		return;
	}
	AskData* pAsk = (AskData*)m_padAsk;
	if(pAsk->m_nType == REPORTTOTAL)
	{
		MakeReportTotalData(pAsk);
		return;
	}

	short* pRange = (short*)pAsk->m_pCode[0].m_cCode;
	if((pRange[0] < 0) || (pRange[1] <= 0))
	{
	    pAsk->m_nSize = 0;
		return;
	}

	char cBourseCode = pAsk->m_pCode[0].m_cCodeType & 0xF0;
	CBourseData* pBourse = m_pHqServer->GetBourseData(cBourseCode);
	if(pBourse == NULL)
	{
	    pAsk->m_nSize = 0;
		return;
	}
	short nReport = 0;
	switch(pAsk->m_nType)
	{
		case REPORTRISE:
			nReport = NRT_RISE;
			break;
		case REPORTCOMM:
			nReport = NRT_COMM;
			break;
		case REPORTPRICE:  //成交价震幅排名
			nReport = NRT_PRICE;
			break;
		case REPORTVOLBI:	//成交量变化(量比)排名
			nReport = NRT_VOLBI;
			break;
		case REPORTVOLUME: //成交量排名
			nReport = NRT_VOLUME;
			break;
		case REPORTMONEY: //资金流向排名
			nReport = NRT_MONEY;
			break;
	}
	int nIndex = pBourse->ComputerAndSort(nReport, 0, 0);
	if(nIndex < 0)
	{
	    pAsk->m_nSize = 0;
		return;
	}
	short nBegin = pRange[0];
	short nEnd   = pRange[1];
	NewSortData* pSort = pBourse->GetSortData(nIndex, pAsk->m_pCode[0].m_cCodeType, nBegin, nEnd);
	if(pSort == NULL || nBegin < 0 || nEnd < 0 || nBegin > nEnd)
	{
	    pAsk->m_nSize = 0;
		pBourse->UnlockSortData(nIndex);
		return;
	}
	pAsk->m_nSize = nEnd - nBegin + 1;
	
	int nLen = pAsk->m_nSize*sizeof(CodeInfo) + sizeof(short)*3;
	unsigned char* pcAsk = new unsigned char[nLen];
	memset(pcAsk,'\0',nLen);
	memcpy(pcAsk,pAsk,sizeof(AskData));
	delete[] m_padAsk;
	m_padAsk = pcAsk;
	pAsk = (AskData*)m_padAsk;
	CodeInfo* pciInfo = (CodeInfo*)pAsk->m_pCode;
	
	long lLen = (long)sizeof(ReportData) + (pAsk->m_nSize - 1) *sizeof(SendReportData);

	ReportData* pData = (ReportData*)GlobalAllocPtr(GHND, lLen);
	SendReportData*	 psRptData = pData->m_prptData;
	
	MakeHeadData(&pData->m_dhHead, pAsk);
    pData->m_nSize = pAsk->m_nSize;
	pData->m_nTime = m_pHqServer->GetMinuteFromOpen(pciInfo->m_cCodeType);

	FileNowData      fNowData;
	FileNowDataBase  fNowDataOld;
	for(int i = nBegin; i <= nEnd; i++)
	{
		if(pBourse->GetNowData(fNowData, pSort[i].m_nIndex))
		{
			memcpy(pciInfo, &fNowData.m_stStockInfo.m_ciStockCode, sizeof(CodeInfo));
			memcpy(&psRptData->m_ciStockCode, pciInfo, sizeof(CodeInfo));
			CNowDataFile::ConvertVersionData(&fNowData, &fNowDataOld, TRUE);
			memcpy(&psRptData->m_nowData, &fNowDataOld.m_stStockData, sizeof(StockNowDataBase));
		}
		psRptData->m_lCurrent = pBourse->GetCurrentVolumn(pSort[i].m_nIndex);
		pciInfo++;
		psRptData++;		
	}	
	
	pBourse->UnlockSortData(nIndex);
	Send(pData, lLen);
	GlobalFreePtr(pData);
}

static short nOldReport[] = {RT_RISE,  RT_FALL, RT_5_RISE, RT_5_FALL, RT_AHEAD_COMM, RT_AFTER_COMM, RT_AHEAD_PRICE, RT_AHEAD_VOLBI, RT_AHEAD_MONEY};
void CReadHqData::MakeReportTotalData(AskData* pCurAsk)
{
	if(m_padAsk == NULL)
	{
		return;
	}
	AskData* pAsk = (AskData*)m_padAsk;
	if(pAsk->m_nType != REPORTTOTAL)
	{
	    pAsk->m_nSize = 0;
		return;
	}

	short nTotalType = -pAsk->m_nSize;
	short nNumber = *(short*)pAsk->m_pCode[0].m_cCode;
	long  lType   = *(long*)(pAsk->m_pCode[0].m_cCode + sizeof(short));
	lType = 0x1FF;
	if((nNumber <= 0) || (lType == 0) || (nTotalType != sizeof(nOldReport) / sizeof(short)))
	{
	    pAsk->m_nSize = 0;
		return;
	} 

	char cCodeType = pAsk->m_pCode[0].m_cCodeType;
	CBourseData* pBourse = m_pHqServer->GetBourseData(cCodeType & 0xF0);
	if(pBourse == NULL)
	{
	    pAsk->m_nSize = 0;
		return;
	}
	
	short nTotal = pBourse->GetStockTotal(cCodeType);
	if(nTotal <= 0)
	{
	    pAsk->m_nSize = 0;
		return;
	}
	if(nNumber > nTotal)
	{
		nNumber = nTotal;
	}
		
	int nLen = nNumber * nTotalType * sizeof(CodeInfo) + sizeof(short)*3;
	unsigned char* pcAsk = new unsigned char[nLen];
	memset(pcAsk,'\0',nLen);
	memcpy(pcAsk,pAsk,sizeof(AskData));
	delete[] m_padAsk;
	m_padAsk = pcAsk;
	pAsk = (AskData*)m_padAsk;
	pAsk->m_nSize = nNumber * nTotalType;
	CodeInfo* pciInfo = (CodeInfo*)pAsk->m_pCode;

	long lLen = (long)(sizeof(ReportTotalData) + (nNumber - 1) * sizeof(SendReportTotalData));
	
	ReportTotalData* pData = (ReportTotalData*)GlobalAllocPtr(GHND, lLen);
	MakeHeadData(&pData->m_dhHead, pAsk);
    pData->m_nSize = nNumber;
	pData->m_nTime = m_pHqServer->GetMinuteFromOpen(pciInfo->m_cCodeType);
	
	short nReport = 0;
	short nBegin = 0, nEnd = 0;
	long lBeginDate = 0;
	NewSortData* pSort;
	FileNowData fNowData;
	SendReportTotalData* psRptData = pData->m_prptData;
	for(int i = 0; i < nTotalType; i++)
	{
		nReport = 0;
		nBegin = 0;
		nEnd = nNumber;
		lBeginDate = 0;
		memset(psRptData, 0, sizeof(SendReportTotalData) * nNumber);
		switch(nOldReport[i])
		{
			case RT_RISE:
			{
				nReport = NRT_RISE;
				break;
			}
			case RT_FALL:
			{
				nReport = NRT_RISE;
				nBegin  = -1;
				nEnd    = -nEnd;
				break;
			}
			case RT_5_RISE:
			{
				nReport = NRT_RISE;
				lBeginDate = 5;
				break;
			}
			case RT_5_FALL:
			{
				nReport    = NRT_RISE;
				nBegin     = -1;
				nEnd       = -nEnd;
				lBeginDate = 5;
				break;
			}
			case RT_AHEAD_COMM:
			{
				nReport = NRT_COMM;
				break;
			}
			case RT_AFTER_COMM:
			{
				nReport = NRT_COMM;
				nBegin  = -1;
				nEnd    = -nEnd;
				break;
			}
			case RT_AHEAD_PRICE:
			{
				nReport = NRT_PRICE;
				break;
			}
			case RT_AHEAD_VOLBI:
			{
				nReport = NRT_VOLBI;
				break;
			}
			case RT_AHEAD_MONEY:
			{
				nReport = NRT_MONEY;
				break;
			}
		}
		pData->m_lType = nOldReport[i];
		pData->m_nSize = 0;
		if(nReport == 0)
		{
			Send(pData, sizeof(ReportTotalData));
			continue;
		}
		int nIndex = pBourse->ComputerAndSort(nReport, lBeginDate, 0);
		if(nIndex < 0)
		{
			Send(pData, sizeof(ReportTotalData));
			continue;
		}
		pSort = pBourse->GetSortData(nIndex, cCodeType, nBegin, nEnd);
		if(pSort == NULL || nBegin < 0)
		{
			Send(pData, sizeof(ReportTotalData));
			pBourse->UnlockSortData(nIndex);
			continue;
		}
		int nStep = 1;
		if(nBegin > nEnd)
		{
			nStep = -1;
		}
		pData->m_lType = nOldReport[i];
		pData->m_nSize = (short)min(abs(nBegin - nEnd) + 1, nNumber);
		for(int j = 0, k = nBegin; j < pData->m_nSize; j++, k += nStep)
		{
			if(pBourse->GetNowData(fNowData, pSort[k].m_nIndex))
			{
				memcpy(pciInfo, &fNowData.m_stStockInfo.m_ciStockCode, sizeof(CodeInfo));
				memcpy(&psRptData[j].m_ciStockCode,pciInfo,sizeof(CodeInfo));
				psRptData[j].m_lNewPrice = fNowData.m_stStockData.m_lNewPrice;
				if(pData->m_lType == RT_AHEAD_VOLBI)
				{
					psRptData[j].m_lValue = (long)pSort[k].m_fValue;
				}
				else if(pData->m_lType == RT_AHEAD_MONEY)
				{
					psRptData[j].m_lValue = (long)pSort[k].m_fValue * 1000;
				}
				else
				{
					psRptData[j].m_lValue = (long)(pSort[k].m_fValue * 10000);
				}
			}
			pciInfo++;
		}
		pBourse->UnlockSortData(nIndex);
		Send(pData,lLen);
	}
	GlobalFreePtr(pData);
}

void CReadHqData::MakeDayData(AskData* pCurAsk)
{
	if(m_padAsk == NULL)
	{
		return;
	}
	AskData* pAsk = (AskData*)m_padAsk;

	short nMode   = pAsk->m_nType & 0x000F;
	short nPeriod = pAsk->m_nType & 0x00F0;
	if((pAsk->m_nType == HISDAYDATAFIRST) || (nMode == HISKDATAFIRST))
	{
		switch(nPeriod)
		{
		case MINUTE5:
			MakeHisDayData(SDF_MINUTE);
			break;
		case MINUTE15:
			MakeHisDayData(SDF_MINUTE | 15);
			break;
		case MINUTE30:
			MakeHisDayData(SDF_MINUTE | 30);
			break;
		case MINUTE60:
			MakeHisDayData(SDF_MINUTE | 60);
			break;
		case MINUTE120:
			MakeHisDayData(SDF_MINUTE | 120);
			break;
		case DAY:
		case HISDAY:
			MakeHisDayData(SDF_DAY);
			break;
		case WEEK:
			MakeHisDayData(SDF_WEEK);
			break;
		case MONTH:
			MakeHisDayData(SDF_MONTH);
			break;
		}
	}
	else
	{
		switch(nPeriod)
		{
		case MINUTE5:
			MakeOnlyDayData(SDF_MINUTE);
			break;
		case MINUTE15:
			MakeOnlyDayData(SDF_MINUTE | 15);
			break;
		case MINUTE30:
			MakeOnlyDayData(SDF_MINUTE | 30);
			break;
		case MINUTE60:
			MakeOnlyDayData(SDF_MINUTE | 60);
			break;
		case MINUTE120:
			MakeOnlyDayData(SDF_MINUTE | 120);
			break;
		case DAY:
		case HISDAY:
			MakeOnlyDayData(SDF_DAY);
			break;
		case WEEK:
			MakeOnlyDayData(SDF_WEEK);
			break;
		case MONTH:
			MakeOnlyDayData(SDF_MONTH);
			break;
		}
	}
}

void CReadHqData::MakeOnlyDayData(short nPeriod)
{
	AskData* pAsk = (AskData*)m_padAsk;
	if(m_padAsk == NULL)
	{
		return;
	}
	int nOldSize = pAsk->m_nSize;
	if(nOldSize >= 0)
	{
		return;
	}

	if((nPeriod & 0xFF00) == SDF_MINUTE)
	{		
		int nMinute = nPeriod & 0xFF;
		if(nMinute > 0)
		{
			nOldSize *= nMinute / 5;
		}
	}
	
	char cBourseCode = pAsk->m_pCode[0].m_cCodeType & 0xF0;
	CBourseData* pBourse = m_pHqServer->GetBourseData(cBourseCode);
	if(pBourse == NULL)
	{
		return;
	}
	
	int nHisIndex = pBourse->FindStockIndex(pAsk->m_pCode);
	if(nHisIndex < 0)
	{
		return;
	}

	CStockDayFile fpTemp;
	if(!fpTemp.Open(NULL, PF_MEM_FILE, nPeriod))
	{
		return;
	}
	
	CBourseInfo biInfo;
	pBourse->GetBourseInfo(biInfo);
	fpTemp.SetStockCodeInfo(pAsk->m_pCode[0].m_cCodeType, &biInfo);
	
   	int nType = pAsk->m_pCode[0].m_cCodeType & 0x0F;
	FileNowData fNowData;
	if((pAsk->m_nType == ONLYDAYDATAFIRST) || ((pAsk->m_nType & 0x000F) == ONLYKDATAFIRST))
	{
		CString strDayFile = pBourse->GetPhDataFile(pAsk->m_nType & 0x1FFF, pAsk->m_pCode);
		if(m_fpDay == NULL)
		{
			m_fpDay = new CStockDayFile;
		}
		m_fpDay->Close();
		if(m_fpDay->Open(strDayFile, PF_OPEN_ONLY | pBourse->GetOpenFileType(), nPeriod & 0xFF00))
		{
			m_fpDay->SeekToEnd();
			StockDay* pDay = new StockDay[-nOldSize];
			long lSize = m_fpDay->ReadData(pDay, nOldSize);
			fpTemp.WriteData(pDay, lSize, nPeriod & 0xFF00);
			delete[] pDay;
		}
		if(pBourse->GetNowData(fNowData, nHisIndex))
		{
			if((nPeriod & 0xFF00) == SDF_MINUTE)
			{
				if(nType == SC_Index)
				{
					StockHistoryData* stHis = NULL;
					short nHisSize = m_pHqServer->GetMinuteFromOpen(pAsk->m_pCode[0].m_cCodeType) + 1;
					if(nHisSize > 0)
					{
						stHis = new StockHistoryData[nHisSize];
						nHisSize = pBourse->GetMinuteData(stHis, nHisSize, nHisIndex);
						fpTemp.WriteData(stHis, nHisSize, fNowData.m_stIndexData.m_nHand);
						delete[] stHis;
					}
				}
				else
				{
					StockTraceData* pTrace = new StockTraceData[4800];
					int nTraSize = pBourse->GetTraceData(pTrace, 4800, pAsk->m_pCode);
					fpTemp.WriteData(pTrace, nTraSize, fNowData.m_stStockData.m_nHand);
					delete[] pTrace;
				}
			}
			else
			{
				fpTemp.WriteData(&fNowData);
			}
		}
	}
	else if(m_fpDay != NULL && m_fpDay->IsOpen())
	{
		StockDay* pDay = new StockDay[-nOldSize];
		long lSize = m_fpDay->ReadData(pDay, nOldSize);
		fpTemp.WriteData(pDay, lSize, nPeriod & 0xFF00);
		delete[] pDay;
	}
	long lDaySize = fpTemp.GetDaySize();
	if(lDaySize <= 0)
	{
		pAsk->m_nSize = 0;
		return;
	}
	if(nType == SC_Index)
    {
 		MakeOldBigCodeList(pAsk);
 	}
	else
	{
		pAsk->m_nSize = 1;
	}

	long lLen = (long)sizeof(OnlyDayData) + (lDaySize - 1) * sizeof(StockCompDayData) +
		                  lDaySize * sizeof(long);
	
	OnlyDayData* pData = (OnlyDayData*)GlobalAllocPtr(GHND, lLen);
	MakeHeadData(&pData->m_dhHead, pAsk);
	StockDay* pDay = (StockDay*)fpTemp.GetDataBuffer();
	if(pDay != NULL)
	{
		StockCompDayData* pComp = pData->m_sdData;
		for(int i = 0; i < lDaySize; i++)
		{
			pComp[i].m_lDate	   = pDay[i].m_lDate % (long)1E8;
			pComp[i].m_lOpenPrice  = pDay[i].m_lOpenPrice;
 			pComp[i].m_lMaxPrice   = pDay[i].m_lMaxPrice;
			pComp[i].m_lMinPrice   = pDay[i].m_lMinPrice;
			pComp[i].m_lClosePrice = pDay[i].m_lClosePrice;
 			pComp[i].m_lTotal	   = pDay[i].m_lTotal;
 		}
		long* lMoney = (long*)&pComp[lDaySize];
		for(i = 0; i < lDaySize; i++)
		{
			lMoney[i] = pDay[i].m_lMoney;
 		}
	}
    pData->m_nSize = (short)lDaySize;

	Send(pData, lLen);
	GlobalFreePtr(pData);
}

void CReadHqData::MakeHisDayData(short nPeriod)
{
	if(m_padAsk == NULL)
	{
		return;
	}
	AskData* pAsk = (AskData*)m_padAsk;

	int nType = pAsk->m_pCode[0].m_cCodeType & 0x0F;
	if(nType == SC_Index)
	{
		MakeIndHisDayData(nPeriod);
		return;
	}

	int nOldSize = pAsk->m_nSize;
	if(nOldSize >= 0)
		return;

	if((nPeriod & 0xFF00) == SDF_MINUTE)
	{		
		int nMinute = nPeriod & 0xFF;
		if(nMinute > 0)
		{
			nOldSize *= nMinute / 5;
		}
	}
	pAsk->m_nSize = 1;
	
	char cBourseCode = pAsk->m_pCode[0].m_cCodeType & 0xF0;
	CBourseData* pBourse = m_pHqServer->GetBourseData(cBourseCode);
	if(pBourse == NULL)
	{
		return;
	}
	
	int nHisIndex = pBourse->FindStockIndex(pAsk->m_pCode);
	if(nHisIndex < 0)
	{
		return;
	}

	CString strDayFile = pBourse->GetPhDataFile(pAsk->m_nType & 0x1FFF, pAsk->m_pCode);
	if(m_fpDay == NULL)
	{
		m_fpDay = new CStockDayFile;
	}
	m_fpDay->Close();
	
	CStockDayFile fpTemp;
	if(!fpTemp.Open(NULL, PF_MEM_FILE, nPeriod))
	{
		return;
	}
	
	CBourseInfo biInfo;
	pBourse->GetBourseInfo(biInfo);
	fpTemp.SetStockCodeInfo(pAsk->m_pCode[0].m_cCodeType, &biInfo);
	
	if(m_fpDay->Open(strDayFile, PF_OPEN_ONLY | pBourse->GetOpenFileType(), nPeriod & 0xFF00))
	{
		m_fpDay->SeekToEnd();
		StockDay* pDay = new StockDay[-nOldSize];
		long lSize = m_fpDay->ReadData(pDay, nOldSize);
		fpTemp.WriteData(pDay, lSize, nPeriod & 0xFF00);
		delete[] pDay;
	}
	
	StockHistoryData* stHis = NULL;
	short nHisSize = m_pHqServer->GetMinuteFromOpen(pAsk->m_pCode[0].m_cCodeType) + 1;
	if(nHisSize > 0)
	{
		stHis = new StockHistoryData[nHisSize];
		nHisSize = pBourse->GetMinuteData(stHis, nHisSize, nHisIndex);
	}
	
	FileNowData		fNowData;
	pBourse->GetNowData(fNowData, nHisIndex);

	if((nPeriod & 0xFF00) == SDF_MINUTE)
	{		
		StockTraceData* pTrace = new StockTraceData[4800];
		if(pTrace != NULL)
		{
			int nTraSize = pBourse->GetTraceData(pTrace, 4800, pAsk->m_pCode);
			fpTemp.WriteData(pTrace, nTraSize, fNowData.m_stStockData.m_nHand);
			delete[] pTrace;
		}
	}
	else
	{
		fpTemp.WriteData(&fNowData);
	}
	long lDaySize = fpTemp.GetDaySize();
	if(nHisSize < 0)
	{
		nHisSize = 0;
	}
	if(lDaySize < 0)
	{
		lDaySize = 0;
	}

	long lLen = (long)sizeof(HisDayData) + (nHisSize - 1) * sizeof(StockNewTolData) +
				                   lDaySize * (sizeof(StockCompDayData) + sizeof(long));
	
	HisDayData* pData = (HisDayData*)GlobalAllocPtr(GHND, lLen);
	
	MakeHeadData(&pData->m_dhHead, pAsk);
    pData->m_lCurrent = m_pHqServer->GetCurrentVolumn(pAsk->m_pCode);
    
    pBourse->GetCurrentTraceData(pData->m_traData, 11, pAsk->m_pCode);
	for(int i = 0; i < 11; i++)
	{
		pData->m_traData[i].m_nVolClass = 0;
	}
	
	StockNewTolData* pNewTol = (StockNewTolData*)pData->m_pHisData;
	StockCompDayData* pComp  = (StockCompDayData*)&pData->m_pHisData[nHisSize];
	
	if(m_nVerNo < NEWENVIROMENT2)		//老版本
	{
		FileNowDataBase fNowDataOld;
		CNowDataFile::ConvertVersionData(&fNowData, &fNowDataOld, TRUE);
		HisDayDataOld* pOldData = (HisDayDataOld*)pData;
		
		pOldData->m_nHisLen = nHisSize;
		pOldData->m_nDayLen = (short)lDaySize;
		memcpy(&pOldData->m_nowData, &fNowDataOld.m_stStockData, sizeof(StockNowDataBase));
		
		pNewTol = (StockNewTolData*)pOldData->m_pHisData;
		pComp   = (StockCompDayData*)&pOldData->m_pHisData[nHisSize];
	}
	else
	{
		pData->m_nHisLen = nHisSize;
		pData->m_nDayLen = (short)lDaySize;
		
		memcpy(&pData->m_nowData, &fNowData.m_stStockData, sizeof(StockNowData));
	}
	
	if(stHis != NULL)
	{
		for(int i=0; i < nHisSize; i++)
		{
			pNewTol[i].m_lNewPrice = stHis[i].m_lNewPrice;	
			pNewTol[i].m_lTotal    = stHis[i].m_lTotal;	
		}
		delete[] stHis;
	}
	
	if(lDaySize > 0)
	{
		StockDay* pDay = (StockDay*)fpTemp.GetDataBuffer();
		if(pDay != NULL)
		{
			for(long i=0; i < lDaySize; i++)
			{
				pComp[i].m_lDate	   = pDay[i].m_lDate % (long)1E8;
				pComp[i].m_lOpenPrice  = pDay[i].m_lOpenPrice;
 				pComp[i].m_lMaxPrice   = pDay[i].m_lMaxPrice;
				pComp[i].m_lMinPrice   = pDay[i].m_lMinPrice;
				pComp[i].m_lClosePrice = pDay[i].m_lClosePrice;
				pComp[i].m_lTotal	   = pDay[i].m_lTotal;
			}
			long* lMoney = (long*)&pComp[lDaySize];
			for(i = 0; i < lDaySize; i++)
			{
				lMoney[i] = pDay[i].m_lMoney;
 			}
 		}
    }
		
	Send(pData, lLen);
	GlobalFreePtr(pData);
}

void CReadHqData::MakeIndHisDayData(short nPeriod)
{
	AskData* pAsk = (AskData*)m_padAsk;
	int nOldSize = pAsk->m_nSize;
	if((pAsk == NULL) || (nOldSize >= 0))
	{
		return;
	}
	if((nPeriod & 0xFF00) == SDF_MINUTE)
	{		
		int nMinute = nPeriod & 0xFF;
		if(nMinute > 0)
		{
			nOldSize *= nMinute / 5;
		}
	}
	
	char cBourseCode = pAsk->m_pCode[0].m_cCodeType & 0xF0;
	CBourseData* pBourse = m_pHqServer->GetBourseData(cBourseCode);
	if(pBourse == NULL)
	{
		return;
	}
	
	int nHisIndex = pBourse->FindStockIndex(pAsk->m_pCode);
	if(nHisIndex < 0)
	{
		return;
	}
	FileNowData   fNowData;
 	int nNowIndex;
	int nAIndex = 1, nBIndex = 2;
	nNowIndex = MakeOldBigCodeList(pAsk);
	
	CString strDayFile = pBourse->GetPhDataFile(pAsk->m_nType & 0x1FFF, pAsk->m_pCode);
	if(m_fpDay == NULL)
	{
		m_fpDay = new CStockDayFile;
	}
	m_fpDay->Close();
	
	CStockDayFile fpTemp;
	if(!fpTemp.Open(NULL, PF_MEM_FILE, nPeriod))
	{
		return;
	}
	
	CBourseInfo biInfo;
	pBourse->GetBourseInfo(biInfo);
	fpTemp.SetStockCodeInfo(pAsk->m_pCode[0].m_cCodeType, &biInfo);
	
	if(m_fpDay->Open(strDayFile, PF_OPEN_ONLY | pBourse->GetOpenFileType(), nPeriod & 0xFF00))
	{
		m_fpDay->SeekToEnd();
		StockDay* pDay = new StockDay[-nOldSize];
		long lSize = m_fpDay->ReadData(pDay, nOldSize);
		fpTemp.WriteData(pDay, lSize, nPeriod & 0xFF00);
		delete[] pDay;
	}
	
	pBourse->GetNowData(fNowData, pAsk->m_pCode);
	if((nPeriod & 0xFF00) == SDF_MINUTE)
	{		
		short nHisSize = m_pHqServer->GetMinuteFromOpen(pAsk->m_pCode[0].m_cCodeType) + 1;
		if(nHisSize > 0)
		{
			StockHistoryData* stHis = new StockHistoryData[nHisSize];
			if(stHis != NULL)
			{
				nHisSize = pBourse->GetMinuteData(stHis, nHisSize, nHisIndex);
				fpTemp.WriteData(stHis, nHisSize, fNowData.m_stIndexData.m_nHand);
				delete[] stHis;
			}
		}
	}
	else
	{
		fpTemp.WriteData(&fNowData);
	}

	long lDaySize = fpTemp.GetDaySize();
	if(lDaySize < 0)
	{
		lDaySize = 0;
	}

	long lLen = (long)sizeof(IndHisDayData) + (lDaySize - 1) * sizeof(StockCompDayData) +
		                      lDaySize * sizeof(long);
	
	IndHisDayData* pData = (IndHisDayData*)GlobalAllocPtr(GHND, lLen);
	MakeHeadData(&pData->m_dhHead, pAsk);
	if(pBourse->GetNowData(fNowData, nAIndex))
	{
		pData->m_lANewPrice = fNowData.m_stStockData.m_lNewPrice;
	}
	if(pBourse->GetNowData(fNowData, nBIndex))
	{
		pData->m_lBNewPrice = fNowData.m_stStockData.m_lNewPrice;
	}
	if(pBourse->GetNowData(fNowData, nNowIndex))
	{
		FileNowDataBase fNowDataOld;
		CNowDataFile::ConvertVersionData(&fNowData, &fNowDataOld, TRUE);
		memcpy(&pData->m_indData, &fNowDataOld.m_stStockData,sizeof(StockNowDataBase));
	}
	
	StockDay* pDay = (StockDay*)fpTemp.GetDataBuffer();
	if(pDay != NULL)
	{
		StockCompDayData* pComp = (StockCompDayData*)pData->m_sdData;
		for(long i = 0; i < lDaySize; i++)
		{			
			pComp[i].m_lDate	   = pDay[i].m_lDate % (long)1E8;
			pComp[i].m_lOpenPrice  = pDay[i].m_lOpenPrice;
			pComp[i].m_lMaxPrice   = pDay[i].m_lMaxPrice;
			pComp[i].m_lMinPrice   = pDay[i].m_lMinPrice;
			pComp[i].m_lClosePrice = pDay[i].m_lClosePrice;
			pComp[i].m_lTotal	   = pDay[i].m_lTotal;
		}
		long* lMoney = (long*)&pComp[lDaySize];
		for(i = 0; i < lDaySize; i++)
		{
			lMoney[i] = pDay[i].m_lMoney;
 		}
	}
	pData->m_nDayLen = (short)lDaySize;
	
	Send(pData, lLen);
	GlobalFreePtr(pData);
}

void CReadHqData::MakeTodayData(CodeInfo* pCode, CStockDayFile* pfTemp, short nPeriod)
{
	if(pCode == NULL || pfTemp == NULL)
	{
		return;
	}
	CBourseData* pBourse = m_pHqServer->GetBourseData(pCode->m_cCodeType);
	if(pBourse == NULL)
	{
		return;
	}
	
	int nHisIndex = pBourse->FindStockIndex(pCode);
	if(nHisIndex < 0)
	{
		return;
	}
	FileNowData fNowData;
	pBourse->GetNowData(fNowData, nHisIndex);
	if((pCode->m_cCodeType & 0x0F) == SC_Index)
	{
		StockHistoryData* stHis = NULL;
		short nHisSize = m_pHqServer->GetMinuteFromOpen(pCode->m_cCodeType) + 1;
		if(nHisSize > 0)
		{
			stHis = new StockHistoryData[nHisSize];
			nHisSize = pBourse->GetMinuteData(stHis, nHisSize, nHisIndex);
			if((nPeriod & 0xFF00) == SDF_MINUTE)
			{
				pfTemp->WriteData(stHis, nHisSize, fNowData.m_stIndexData.m_nHand);
			}
			else
			{
				pfTemp->WriteData(&fNowData, 0, 0, stHis[0].m_lTotal);
			}
			delete[] stHis;
		}
	}
	else
	{
		StockTraceData* pTrace = new StockTraceData[4800];
		int nTraSize = pBourse->GetTraceData(pTrace, 4800, pCode);
		short nFileType = pfTemp->GetDayFileType();
		if((nPeriod & 0xFF00) == SDF_MINUTE || 
			   nFileType == SDF_VOLUMEFILE || nFileType == SDF_TRACEFILE)
		{
			pfTemp->WriteData(pTrace, nTraSize, fNowData.m_stStockData.m_nHand);
		}
		else
		{
			pfTemp->WriteData(&fNowData, 0, nTraSize, pTrace[0].m_lCurrent);
		}
		delete[] pTrace;
	}
}

void CReadHqData::MakeTextData(AskData* pCurAsk)
{
	if(m_padAsk == NULL)
	{
		return;
	}
	AskData* pAsk = (AskData*)m_padAsk;
	pAsk->m_nSize = 0;

	char szInfo[128];
	memset(szInfo, 0 ,128);
	char cMessageCode = 0;
	switch(pAsk->m_nType)
	{
		case SHATEXTDATA:	//上海证交所信息
			cMessageCode = MS_NEWS | SH_Bourse;
			break;
		case SZNTEXTDATA:	//深圳证交所信息
			cMessageCode = MS_NEWS | SZ_Bourse;
			break;
		case CYTEXTDATA:	//二板市场公告信息
			cMessageCode = MS_CYNEWS;
			break;
		case QLTEXTDATA:   //乾隆信息、券商信息1
			cMessageCode = MS_QSXX2;
			break;
		case QSTEXTDATA:   //券商信息1
			cMessageCode = MS_QSXX1;
			break;
		case ZLTEXTDATA:   //上市公司资料信息
		{
			cMessageCode = MS_BASE | (pAsk->m_pCode[0].m_cCodeType & 0xF0);
			memcpy(szInfo, pAsk->m_pCode[0].m_cCode, sizeof(pAsk->m_pCode[0].m_cCode));
			break;
 		}
		case QTTEXTDATA:   //券商提供的内部资料
		{
			cMessageCode = MS_QSZL;
 			char* pFile = (char*)&pAsk->m_pCode[0];
			if(*pFile == '@')
			{
				*pFile = '\0';
				strcpy(szInfo, pFile + 1);
			}
			else if(isprint(*pFile))
			{
				strcpy(szInfo, pFile);
				*pFile = '\0';
			}
			else
			{
				strcpy(szInfo, pFile + 1);
			}
			break;
		}
		case JJTEXTDATA:   //紧急公告
			cMessageCode = MS_JJGG;
			break;
	}

	int nMode = MI_READ | MI_NODIR;
	CStringArray ayFileName;
	if(!m_pHqServer->GetMessageFileName(0, cMessageCode, szInfo, nMode, ayFileName))
	{
		return;
	}
	int nSize = ayFileName.GetSize();
	if(nSize <= 0)
	{
		return;
	}
	
	long lLen = 0;
	TextData* pData = NULL;
	CString strParentPath;	
	CMessageGroup mgMessage;
	if(m_pHqServer->GetMessageGroup(0, mgMessage))
	{
		CMessageInfo* pMessageInfo = mgMessage.FindMessageInfo(cMessageCode);
		if(pMessageInfo != NULL)
		{
			strParentPath = pMessageInfo->GetMessageParentPath();
		}
	}


	if(nSize > 1)
	{
		CString strText = MakeFileDirList(strParentPath, ayFileName, FALSE);
		lLen = (long)sizeof(TextData) + strText.GetLength();
		
		pData = (TextData*)GlobalAllocPtr(GHND, lLen);
		MakeHeadData(&pData->m_dhHead, pAsk);
		memcpy(pData->m_cData, strText, strText.GetLength());
		pData->m_cData[strText.GetLength()] = '\0';
 		pData->m_nSize = strText.GetLength() + 1;
 	}
	else
	{
		CString strFileName = strParentPath + ayFileName[0];
		CSupperFileObj sFile;
		int nOpenFileType = m_pHqServer->GetOpenFileType(SV_MSGDATA);
		BOOL bOpen = sFile.Open(strFileName, PF_OPEN_ONLY | PF_READ_ONLY | nOpenFileType);
  		CString strMsg;
		long lText;
		if(bOpen)
		{
 			lText = sFile.GetLength();
		}
		else
		{
			strMsg = "无此文件";
			lText = strMsg.GetLength();
		}
 		lLen = (long)sizeof(TextData) + lText;
		
		pData = (TextData*)GlobalAllocPtr(GHND, lLen);
		MakeHeadData(&pData->m_dhHead, pAsk);
		if(bOpen)
		{
			sFile.Read(pData->m_cData, lText);
			sFile.Close();
			for(int i = 0; i < (lText - 1); i++)
			{
				if(pData->m_cData[i] == '\0')
				{
					pData->m_cData[i] = '\r';
				}
			}
		}
		else
		{
			memcpy(pData->m_cData, strMsg, lText);
		}
		pData->m_cData[lText] = '\0';
  		pData->m_nSize = lText + 1;
	}

	Send(pData, lLen);
	GlobalFreePtr(pData);
}

void CReadHqData::SendPrompData(const char* strText, unsigned short nType)
{
	short nLen = strlen(strText) + 1;
	TextData* pData = (TextData*)new char[sizeof(TextData)+nLen];
	MakeHeadData(&pData->m_dhHead, NULL);
	pData->m_dhHead.m_nType = nType;
	pData->m_dhHead.m_nIndex = 0;
	pData->m_nSize = nLen;
	memcpy(pData->m_cData,strText, nLen);
	Send(pData,sizeof(TextData)+nLen);
	delete[] (BYTE*)pData;
}

BOOL CReadHqData::IsMarketClosed(char cBourseCode)
{
	if(m_pHqServer == NULL)
	{
		return TRUE;
	}
	return m_pHqServer->IsMarketClosed(cBourseCode);
}

void CReadHqData::OnChangeBigInfo(AskData* pAsk)
{
 	if((pAsk == NULL) || ((pAsk->m_pCode[0].m_cCodeType & 0x0F) != SC_Index))
	{
		return;
	}
	
	char cBourseCode = pAsk->m_pCode[0].m_cCodeType & 0xF0;
	CBourseData* pBourse = m_pHqServer->GetBourseData(cBourseCode);
	if(pBourse == NULL)
	{
		return;
	}

	char cIndex = (char)pBourse->FindStockIndex(pAsk->m_pCode);
	if(cIndex < 0)
	{
		return;
	}
	SetBigMainIndex(cBourseCode, cIndex);
	
	ChangeBigInfo cbInfo;
	MakeHeadData(&cbInfo.m_dhHead, pAsk);
	cbInfo.m_dhHead.m_nType  = CHANGEBIGINFO;
	cbInfo.m_dhHead.m_nIndex = 0;
	memcpy(&cbInfo.m_ciStockCode, pAsk->m_pCode, sizeof(CodeInfo));
	Send(&cbInfo,sizeof(ChangeBigInfo));
}

void CReadHqData::MakeHistoryTendData(AskData* pCurAsk)
{
	if(pCurAsk == NULL)
	{
		return;
	}
	TendAskData* pAsk = (TendAskData*)pCurAsk;
	pAsk->m_nSize = 1;
	
	char cBourseCode = pAsk->m_pCode.m_cCodeType & 0xF0;
	CBourseData* pBourse = m_pHqServer->GetBourseData(cBourseCode);
	if(pBourse == NULL)
	{
		return;
	}
	
	CBourseInfo BourseInfo;
	pBourse->GetBourseInfo(BourseInfo);
	if(BourseInfo.IsToDay(pAsk->m_lDate))
	{
		int nHisIndex = pBourse->FindStockIndex(&pAsk->m_pCode);
		if(nHisIndex < 0)
		{
			return;
		}
		StockHistoryData* pHisData;
		short nTime = m_pHqServer->GetMinuteFromOpen(pAsk->m_pCode.m_cCodeType) + 1;
		if(nTime <= 0)
		{
			return;
		}
	
		pHisData = new StockHistoryData[nTime];
		nTime = pBourse->GetMinuteData(pHisData, nTime, nHisIndex);
		if(nTime <= 0)
		{
			delete pHisData;
			return;
		}
		long lSize = sizeof(StockHistoryTendHead) + sizeof(StockCompHistoryData) * nTime +
					 sizeof(DataHead);
		HistoryTendData* pData = (HistoryTendData*)GlobalAllocPtr(GHND, lSize);
		MakeHeadData(&pData->m_dhHead, (AskData*)pAsk);
		pData->m_dhHead.m_nType  = pAsk->m_nType;
		pData->m_dhHead.m_nIndex = pAsk->m_nIndex;
		pData->m_shTend.m_shHead.m_lDate = pAsk->m_lDate;
		FileNowData fNowData;
		if(pBourse->GetNowData(fNowData, nHisIndex))
		{
			pData->m_shTend.m_shHead.m_lPrevClose = fNowData.m_stStockInfo.m_lPrevClose;
		}
		else
		{
			pData->m_shTend.m_shHead.m_lPrevClose = pHisData[0].m_lNewPrice;
		}
		pData->m_shTend.m_shHead.m_nSize = nTime;
		CStockTrendFile stFile;
		if(!stFile.Open(NULL, PF_MEM_FILE))
		{
			delete[] pHisData;
			return;
		}
		stFile.WriteData(pHisData, &pData->m_shTend.m_shHead);
		delete[] pHisData;
		void* pBuffer = stFile.GetDataBuffer();
		if(pBuffer != NULL)
		{
			long lTendSize = stFile.GetLength();
			memcpy(&pData->m_shTend, pBuffer, lTendSize);
			Send(pData, lSize);
		}
		GlobalFreePtr(pData);
		return;
	}
	else
	{
		CString strTrendFile = pBourse->GetPhDataFile(pAsk->m_nType & 0x1FFF, &pAsk->m_pCode);
		CStockTrendFile stFile;
		if(stFile.Open(strTrendFile, PF_OPEN_ONLY | pBourse->GetOpenFileType()))
		{
			time_t tm = ::LongToTime(pAsk->m_lDate);
			if(tm < SS_MINTIME)
			{
				tm = time(NULL);
			}
			CTime cDate(tm);
			short nSize = BourseInfo.GetBourseTotalTime(pAsk->m_pCode.m_cCodeType) + 1;
			long lSize = sizeof(StockHistoryTendHead) + sizeof(StockCompHistoryData) * nSize;
			HistoryTendData* pData = (HistoryTendData*)GlobalAllocPtr(GHND, lSize + sizeof(DataHead));
			MakeHeadData(&pData->m_dhHead, (AskData*)pAsk);
			pData->m_dhHead.m_nType  = pAsk->m_nType;
			pData->m_dhHead.m_nIndex = pAsk->m_nIndex;

			nSize = stFile.HandleData(&pData->m_shTend, lSize, cDate, cDate);
			if(nSize > 0)
			{
				Send(pData, lSize + sizeof(DataHead));
			}
			GlobalFreePtr(pData);
		}
	}
}


void CReadHqData::MakeFinanceData(FinanceAskData* pAsk)
{
	if(pAsk == NULL || (pAsk->m_nType & 0x1F00) != FINANCEDATA)
	{
		return;
	}
	if(pAsk->m_nType == CHUQUANDATA)
	{
		MakeChuQuanData(pAsk);
	}
}

struct StockChuQuanData
{
	long*	m_plDate;	//0 除权日
	
	double*	m_pfValue[4];	//0送股比率 1配股比率 2配股价 3现金红利

	StockChuQuanData()
	{
		memset(this, 0, sizeof(StockChuQuanData));
	}
	void Offset(int nLen)
	{
		if(m_plDate != NULL)
		{
			m_plDate = (long*)((char*)m_plDate + nLen);
		}
		for(int i = 0; i < 4; i++)
		{
			if(m_pfValue[i] != NULL)
			{
				m_pfValue[i] = (double*)((char*)m_pfValue[i] + nLen);
			}
		}
	}
};

static double DTE_Double(double f)
{
	if(fabs(f) > 1e20 || f == DTE_DOUBLE_NULL)
	{
		f = 0.0;
	}
	return f;
}

void CReadHqData::MakeChuQuanData(FinanceAskData* pAsk)
{
	if(pAsk == NULL || pAsk->m_nType != CHUQUANDATA)
	{
		return;
	}
	
	char szTemp[1024];
	CString strSQL;
	strSQL.Format("select [%d],[%d],[%d],[%d],[%d] ", 
		            CJ_CQR, CJ_SGBL, CJ_PGBL, CJ_PGJ, CJ_XJHL);
	CString strWhere = "where";
	if(pAsk->m_lBeginDate > SS_MINDATE && pAsk->m_lEndDate > SS_MINDATE)
	{
		sprintf(szTemp, " [%d] >= %ld and [%d] <= %ld", 
			CJ_CQR, pAsk->m_lBeginDate, CJ_CQR, pAsk->m_lEndDate);
		strWhere += szTemp;
	}
	else if(pAsk->m_lBeginDate > SS_MINDATE)
	{
		sprintf(szTemp, " [%d] = %ld", CJ_CQR, pAsk->m_lBeginDate);
		strWhere += szTemp;
	}
	else if(pAsk->m_lEndDate > SS_MINDATE)
	{
		sprintf(szTemp, " [%d] <= %ld", CJ_CQR, pAsk->m_lEndDate);
		strWhere += szTemp;
	}
	if(pAsk->m_nCode > 0)
	{
		if(strWhere.GetLength() > 6)
		{
			strWhere += " and";
		}
		memset(szTemp, 0, sizeof(szTemp));
		memcpy(szTemp, pAsk->m_pCode->m_cCode, sizeof(pAsk->m_pCode->m_cCode));
		sprintf(&szTemp[10], " [%d] = '%s'", CJ_ZQDM, szTemp);
		strWhere += &szTemp[10];
	}
	if(strWhere.GetLength() > 6)
	{
		strSQL += strWhere;
	}
	
	long lSize = 0;
	void* pBuffer = m_pHqServer->ExecuteFinanceSQL(strSQL, lSize);
	if(lSize <= 0 || pBuffer == NULL)
	{
		return;
	}
		
	DbFileFlag* pHead = (DbFileFlag*)pBuffer;
	
	if(memcmp(pHead->m_szFlag, "hd1.0", sizeof(pHead->m_szFlag)))
	{
		m_pHqServer->ReleaseFinanceBuffer(pBuffer);
		return;
	}
	int nTotalSize = pHead->m_nHeadSize + pHead->m_lRecordSum * pHead->m_nRecordLen;
	if(nTotalSize > lSize || pHead->m_nField <= 0)
	{
		m_pHqServer->ReleaseFinanceBuffer(pBuffer);
		return;
	}

	lSize = sizeof(SendChuQuanData) + (pHead->m_lRecordSum - 1) * sizeof(ChuQuanData);
	SendChuQuanData* pSendData = (SendChuQuanData*)GlobalAllocPtr(GHND, lSize);
	if(pSendData == NULL)
	{
		m_pHqServer->ReleaseFinanceBuffer(pBuffer);
		return;
	}

	MakeHeadData(&pSendData->m_dhHead, (AskData*)pAsk);
	
	StockChuQuanData spData;
	char* pData = (char*)pBuffer + pHead->m_nHeadSize;
	
	int nOffset = 0, nFieldLen = 0;
	for(int i = 0; i < pHead->m_nField; i++)
	{
		short nType = pHead->m_dfDescr[i].m_nType & SF_TYPE_MASK;
		if((nType == DTE_LONG) || (nType == DTE_DATETIME))
		{
			nFieldLen = 4;
		}
		else if((nType == DTE_DOUBLE) || (nType == DTE_MEMO))
		{
			nFieldLen = 8;
		}
		else
		{
			nFieldLen = pHead->m_dfDescr[i].m_cLength;
		}
		switch(pHead->m_dfDescr[i].m_nType)
		{
			case CJ_CQR | DTE_LONG:
			{
				spData.m_plDate = (long*)(pData + nOffset);
				break;
			}
			case CJ_SGBL | DTE_DOUBLE:
			{
				spData.m_pfValue[0] = (double*)(pData + nOffset);
				break;
			}
			case CJ_PGBL | DTE_DOUBLE:
			{
				spData.m_pfValue[1] = (double*)(pData + nOffset);
				break;
			}
			case CJ_PGJ | DTE_DOUBLE:
			{
				spData.m_pfValue[2] = (double*)(pData + nOffset);
				break;
			}
			case CJ_XJHL | DTE_DOUBLE:
			{
				spData.m_pfValue[3] = (double*)(pData + nOffset);
				break;
			}
		}
		nOffset += nFieldLen;
	}
	
	pSendData->m_nSize = (short)pHead->m_lRecordSum;	
	for(i = 0; i < pSendData->m_nSize; i++)
	{
		pSendData->m_cqData[i].m_lDate = *spData.m_plDate;
		pSendData->m_cqData[i].m_fSGBL = DTE_Double(*spData.m_pfValue[0]);
		pSendData->m_cqData[i].m_fPGBL = DTE_Double(*spData.m_pfValue[1]);
		pSendData->m_cqData[i].m_fPGJ  = DTE_Double(*spData.m_pfValue[2]);
		pSendData->m_cqData[i].m_fXJHL = DTE_Double(*spData.m_pfValue[3]);
	
		pSendData->m_cqData[i].m_fMulit = 1 + pSendData->m_cqData[i].m_fPGBL + pSendData->m_cqData[i].m_fSGBL;
		pSendData->m_cqData[i].m_fAdd   = pSendData->m_cqData[i].m_fXJHL - 
			                              pSendData->m_cqData[i].m_fPGBL * pSendData->m_cqData[i].m_fPGJ;
		
		spData.Offset(pHead->m_nRecordLen);
	}

	m_pHqServer->ReleaseFinanceBuffer(pBuffer);
	
	Send(pSendData, lSize);
	GlobalFreePtr(pSendData);
}

void CReadHqData::OnUserStateChange(AskData* pAsk, long lSize, short* pNotDo, int nCount)
{
	CSingleLock lock(&m_AccessDataMutex);
	if(!lock.Lock(1000))
	{
		#ifdef _DEBUG
			TRACE("Can't Lock OnUserStateChange \n");
		#else
			OutputDebugString("Can't Lock OnUserStateChange \n");
		#endif
		return;
	}
		
	CString strErrorMessage;
	try 
	{
		if(m_pHqServer == NULL)
		{
			strErrorMessage = "主机不提供股票行情数据。";
			throw strErrorMessage;
		}
		if(!m_pHqServer->IsInitDataOK())
		{
			strErrorMessage = m_pHqServer->GetLastErrorMessage();
			throw strErrorMessage;
		}
 		if(pAsk->m_nType == PROMPTDATA)
 		{
 			OnReceivedNoticeText(pAsk);
			throw strErrorMessage;
		}
		if(pAsk->m_nType != COMPASKDATA)
		{
			int nType = pAsk->m_nType & 0x1F00;
			if(pNotDo != NULL && nCount > 0)
			{
				for(int i = 0; i < nCount; i++)
				{
					if(nType == pNotDo[i])
					{
						throw strErrorMessage;
					}
				}
			}
			strErrorMessage = OnUserAskData(pAsk, lSize);
			if(!strErrorMessage.IsEmpty())
			{
				throw strErrorMessage;
			}
		}
		else
		{
			CompAskData* pComp = (CompAskData*)pAsk;
			long lAskSize = sizeof(CompAskData) + (pComp->m_nAsk - 1) * sizeof(short);
			char* pAskData = (char*)pComp + lAskSize;
			for(int i = 0; i < pComp->m_nAsk; i++)
			{
				lAskSize += pComp->m_nLength[i];
			}
			if(lAskSize > lSize)
			{
				strErrorMessage = "内存错误";
				throw strErrorMessage;
			}
			for(i = 0; i < pComp->m_nAsk; i++)
			{
				int nType = ((AskData*)pAskData)->m_nType & 0x1F00;
				strErrorMessage.Empty();
				if(pNotDo != NULL && nCount > 0)
				{
					for(int i = 0; i < nCount; i++)
					{
						if(nType == pNotDo[i])
						{
							strErrorMessage = "NOT";
						}
					}
				}
				if(strErrorMessage.IsEmpty())
				{
					strErrorMessage = OnUserAskData((AskData*)pAskData, pComp->m_nLength[i]);
					if(!strErrorMessage.IsEmpty())
					{
						throw strErrorMessage;
					}
				}
				pAskData += pComp->m_nLength[i];
			}
		}
	}
	catch(CString strMsg)
	{
		int nPosition = HS_REMOTE;
		if(m_pHqServer != NULL)
		{
			nPosition = m_pHqServer->GetServerPosition();
		}
		//if(!strMsg.IsEmpty() && (nPosition == HS_REMOTE))
		if(!strMsg.IsEmpty())
		{
			SendPrompData(strMsg);
		}
		#ifdef _DEBUG
			TRACE("OnUserStateChange Catch");
		#else
			OutputDebugString("OnUserStateChange Catch");
		#endif
	}
	lock.Unlock();
}

CString CReadHqData::OnUserAskData(AskData* pAsk, long lSize)
{
	long lAskSize = 0;
	if(pAsk->m_nSize >= 0)
	{
		lAskSize = sizeof(CodeInfo) * pAsk->m_nSize + sizeof(short) * 3;
		if(pAsk->m_nSize > 100 || (m_nMaxCodeCount > 0 && pAsk->m_nSize >= m_nMaxCodeCount))
		{
			return _T("");
		}
	}
	else
	{
		lAskSize = sizeof(AskData);
	}
	if(lAskSize > lSize)
	{
		return CString("内存错误");
	}
	if(pAsk->m_nType & JAVADATA)
	{
		m_bJava = TRUE;
	}
	else
	{
		m_bJava = FALSE;
	}
	//srand(time(NULL));
	//Sleep(rand() % 3000);
	pAsk->m_nType &= 0x1FFF;
	
	if((pAsk->m_nType & 0xFF00) != DEBTDATA)
	{
		if(m_padAsk != NULL)
		{
			delete[] m_padAsk;
		}
		m_padAsk = (unsigned char*) new char[lAskSize];
		memcpy(m_padAsk, pAsk, lAskSize);
	}

	if(m_nVerNo < NEWENVIROMENT2)
	{
	#ifdef SUPPORT_OLD
		switch(pAsk->m_nType & 0xFF00)
		{
			case ENVIROMENT:
				MakeInitData(pAsk);
	  			break;
			case TRACEDATA:      
	  			MakeTraceData(pAsk);
	  			break;
			case NOWDATA: 
	  			MakeNowData(pAsk);
	  			break;
			case HISTRANOWDATA:
	  			MakeHisTraNowDataOld(pAsk);
		  		break;
			case BIGDATA:
		  		MakeBigData(pAsk);
		  		break;
			case LEADDATA:
				MakeLeadData(pAsk);
		  		break;
			case DAYDATA:
		  		MakeDayData(pAsk);
		  		break;
			case TEXTDATA:
		  		MakeTextData(pAsk);
		  		break;
			case REPORTDATA:
		 		MakeReportData(pAsk);
		  		break;
			case MULTISTOCKHISDATA:
				MakeMultiStockHisData(pAsk);
				break;
			case CHANGEBIGINFO:
				OnChangeBigInfo(pAsk);
				break;
			case HISTEND:
				MakeHistoryTendData(pAsk);			
				break;
			case FINANCEDATA:
				MakeFinanceData((FinanceAskData*)pAsk);
				break;
			case DEBTDATA:
				MakeDebtData(pAsk);
				break;
		}
	#else
		return CString("本主站不再支持旧版本的用户端程序，请升级用户端！");
	#endif
	}
	else
	{
		switch(pAsk->m_nType & 0x1F00)
		{
			case ENVIROMENT:
		  		MakeInitData(pAsk);
		  		break;
			case TRACEDATA:      
		  		MakeTraceData(pAsk);
		  		break;
			case NOWDATA: 
		  		MakeNowData(pAsk);
		  		break;
			case HISTRANOWDATA:
		  		MakeHisTraNowData(pAsk);
		  		break;
			case BIGDATA:
		  		MakeBigData(pAsk);
		  		break;
			case LEADDATA:
		  		MakeLeadData(pAsk);
		  		break;
			case DAYDATA:
			case HISTRACE:
			case VOLUMEDATA:
				MakeDayData(pAsk);
				break;
			case TEXTDATA:
				MakeTextData(pAsk);
				break;
			case REPORTDATA:
				MakeReportData(pAsk);
				break;
			case MULTISTOCKHISDATA:
				MakeMultiStockHisData(pAsk);
				break;
			case CHANGEBIGINFO:
				OnChangeBigInfo(pAsk);
				break;
			case HISTEND:
				MakeHistoryTendData(pAsk);			
				break;
			case FINANCEDATA:
				MakeFinanceData((FinanceAskData*)pAsk);
				break;
			case DEBTDATA:
				MakeDebtData(pAsk);
				break;
		}
	}
	return CString("");
}

CReadHqData::CReadHqData(CHqDataServer* pHqServer)
			: CReadPanhouData(pHqServer)
{
	m_padAsk = NULL;
	m_nVerNo = NEWENVIROMENT2;
	m_pHqServer = pHqServer;
	m_bJava = FALSE;

	m_fpDay = NULL;

	m_nMaxCodeCount = 0;
}

CReadHqData::~CReadHqData()
{
	if (m_padAsk)
	{
		delete [] m_padAsk;
	}
	if (m_fpDay)
	{
		m_fpDay->Close();
		delete m_fpDay;
	}
	EmptyCodeList(-1);
}

void CReadHqData::OnReceivedNoticeText(AskData* pAsk)
{
	if(pAsk == NULL || pAsk->m_nSize <= 0)
	{
		return;
	}
	m_pHqServer->OnReceivedNoticeText((const char*)pAsk->m_pCode, pAsk->m_nSize, pAsk->m_nIndex);	
}

int CReadHqData::FindBigMainIndex(char cBourse)
{
	cBourse = cBourse & 0xF0;
	for(int i = 0; i < m_byIndex.GetSize(); i++)
	{
		if(cBourse == (m_byIndex[i] & 0xF0))
		{
			return i;
		}
	}
	return -1;
}

char CReadHqData::GetBigMainIndex(char cBourse)
{
	int nIndex = FindBigMainIndex(cBourse);
	if(nIndex < 0)
	{
		return 0;
	}
	return m_byIndex[nIndex] & 0x0F;
}

void CReadHqData::SetBigMainIndex(char cBourse, char cIndex)
{
	int nIndex = FindBigMainIndex(cBourse);
	if(nIndex >= 0)
	{
		m_byIndex[nIndex] = (m_byIndex[nIndex] & 0xF0) | (cIndex & 0x0F);
	}
}

void CReadHqData::ResetBigMainIndex()
{
	if(m_pHqServer != NULL)
	{
		m_pHqServer->GetDefaultBigMainIndex(m_byIndex);
	}
}


int CReadHqData::GetCodeSize(short nGroup)
{
	CStockCodeArray* pCodeArray;
	int nSize = 0;
	if(nGroup == -1)
	{
		for(int i = 0; i < m_askArray.GetSize(); i++)
		{
			pCodeArray = (CStockCodeArray*)m_askArray.GetAt(i);
			if(pCodeArray != NULL)
			{
				nSize += pCodeArray->GetSize();
			}
		}
	}
	else
	{
		int nIndex = FindStockCodeArrayIndex(nGroup);
		if(nIndex >= 0)
		{
			pCodeArray = (CStockCodeArray*)m_askArray.GetAt(nIndex);
			if(pCodeArray != NULL)
			{
				nSize = pCodeArray->GetSize();
			}
		}
	}
	return nSize;
}

int CReadHqData::GetAllCodeInfo(CodeInfo* pCode, int nSize)
{
	if(pCode == NULL || nSize <= 0)
	{
		return 0;
	}
	int nCopyed = 0;
	int nGroupSize = m_askArray.GetSize();
	CStockCodeArray* pCodeArray;
	for(int i = 0; i < nGroupSize; i++)
	{
		pCodeArray = (CStockCodeArray*)m_askArray.GetAt(i);
		if(pCodeArray != NULL)
		{
			int nCodeSize = pCodeArray->GetSize();
			for(int j = 0; j < nCodeSize; j++)
			{
				memcpy(&pCode[nCopyed++], pCodeArray->GetAt(j), sizeof(CodeInfo));
				if(nCopyed >= nSize)
				{
					return nSize;
				}
			}
		}
	}
	return nCopyed;
}

void CReadHqData::EmptyCodeList(short nGroup)
{
	CStockCodeArray* pCodeArray;
	if(nGroup == -1)
	{
		for(int i = 0; i < m_askArray.GetSize(); i++)
		{
			pCodeArray = (CStockCodeArray*)m_askArray.GetAt(i);
			if(pCodeArray != NULL)
			{
				m_askArray.RemoveAt(i);
				delete pCodeArray;
			}
		}
		m_askArray.SetSize(0);
	}
	else
	{
		int nIndex = FindStockCodeArrayIndex(nGroup);
		if(nIndex >= 0)
		{
			pCodeArray = (CStockCodeArray*)m_askArray.GetAt(nIndex);
			if(pCodeArray != NULL)
			{
				m_askArray.RemoveAt(nIndex);
				delete pCodeArray;
			}
		}
	}
}

BOOL CReadHqData::FindStockCodeInfo(CodeInfo* pCode, short nGroup)
{
	CStockCodeArray* pCodeArray;
	if(nGroup == -1)
	{
		for(int i = 0; i < m_askArray.GetSize(); i++)
		{
			pCodeArray = (CStockCodeArray*)m_askArray.GetAt(i);
			if(pCodeArray != NULL)
			{
				if(pCodeArray->FindCodeInfo(pCode))
				{
					return TRUE;
				}
			}
		}
	}
	else
	{
		int nIndex = FindStockCodeArrayIndex(nGroup);
		if(nIndex >= 0)
		{
			pCodeArray = (CStockCodeArray*)m_askArray.GetAt(nIndex);
			if(pCodeArray != NULL)
			{
				return pCodeArray->FindCodeInfo(pCode);
			}
		}
	}
	return FALSE;
}

CStockCodeArray* CReadHqData::FindStockCodeArray(short nGroup)
{
	int nIndex = FindStockCodeArrayIndex(nGroup);
	if(nIndex >= 0)
	{
		return (CStockCodeArray*)m_askArray.GetAt(nIndex);
	}
	return NULL;
}

int CReadHqData::FindStockCodeArrayIndex(short nGroup)
{
	nGroup &= 0x1F00;
	int nSize = m_askArray.GetSize();
	CStockCodeArray* pCodeArray;
	for(int i = 0; i < nSize; i++)
	{
		pCodeArray = (CStockCodeArray*)m_askArray.GetAt(i);
		if(pCodeArray != NULL && (pCodeArray->m_nIndex & 0x1F00) == nGroup)
		{
			return i;
		}
	}
	return -1;
}

void CReadHqData::UpdateStockCodeList()
{
	AskData* pAsk = (AskData*)m_padAsk;
	if(pAsk == NULL)
	{
		return;
	}
	short nOperate = pAsk->m_nIndex & 0xE000;
	if(pAsk->m_nSize <= 0 || nOperate == AK_NOTCHANGE)
	{
		delete[] m_padAsk;
		m_padAsk = NULL;
		return;
	}
	int nIndex = -1;
	if(nOperate == AK_CHANGEALL)
	{
		EmptyCodeList(-1);
	}
	else
	{
		nIndex = FindStockCodeArrayIndex(pAsk->m_nIndex);
	}
	CStockCodeArray* pCodeArray = NULL;
	if(nIndex < 0)
	{
		if(nOperate != AK_DELETE)
		{
			pCodeArray = new CStockCodeArray;
			pCodeArray->m_nType  = pAsk->m_nType;
			pCodeArray->m_nIndex = pAsk->m_nIndex;
			pCodeArray->Add(pAsk->m_pCode, pAsk->m_nSize);
			m_askArray.Add(pCodeArray);
		}
	}
	else
	{
		pCodeArray = (CStockCodeArray*)m_askArray.GetAt(nIndex);
		switch(nOperate)
		{
			case AK_UPDATE:
			case AK_CHANGE:
				pCodeArray->DeleteAll();
			case AK_ADD:
			{
				pCodeArray->Add(pAsk->m_pCode, pAsk->m_nSize);
				break;
			}
			case AK_DELETE:
			{
				pCodeArray->Delete(pAsk->m_pCode, pAsk->m_nSize);
				break;
			}
		}
		if(pCodeArray->GetSize() <= 0)
		{
			m_askArray.RemoveAt(nIndex);
			delete pCodeArray;
		}
	}
	delete[] m_padAsk;
	m_padAsk = NULL;
}

void CReadHqData::MakeHisTraNowDataOld(AskData* pAsk)
{
	if(pAsk == NULL)
		return;
 	switch(pAsk->m_nType)
	{
		case HISDATA:
			MakeNewTolDataOld(pAsk);
			break;
		case BUYSELLDATA:
			MakeBuySellData(pAsk);
			break;
		case HISBUYSELLDATA:
			MakeNewBuySellDataOld(pAsk);
			break;
	}
}

void CReadHqData::MakeNewTolDataOld(AskData* pAsk)
{
	if(pAsk == NULL || pAsk->m_nSize <= 0)
	{
		return;
	}
	char cBourseCode = pAsk->m_pCode[0].m_cCodeType & 0xF0;
	CBourseData* pBourse = m_pHqServer->GetBourseData(cBourseCode);
	if(pBourse == NULL)
	{
		return;
	}
	int nIndex = pBourse->FindStockIndex(pAsk->m_pCode);
	if(nIndex < 0)
	{
		return;
	}
	
	StockHistoryData* stHis;
	short nTime = m_pHqServer->GetMinuteFromOpen(pAsk->m_pCode[0].m_cCodeType) + 1;
	if(nTime <= 0)
	{
		return;
	}
	
	stHis = new StockHistoryData[nTime];
	int nSize = pBourse->GetMinuteData(stHis, nTime, nIndex);
	if(nSize <= 0)
	{
		delete stHis;
		return;
	}
	long lLen = (long)sizeof(HisTraNowDataOld) + (nSize - 1) * sizeof(StockNewTolData);
	
	HisTraNowDataOld* pData = (HisTraNowDataOld*)GlobalAllocPtr(GHND, lLen);

	MakeHeadData(&pData->m_dhHead, pAsk);
    pData->m_nHisLen = nSize;
    pBourse->GetCurrentTraceData(pData->m_traData, 11, pAsk->m_pCode);
	for(int i = 0; i < 11; i++)
	{
		pData->m_traData[i].m_nVolClass = 0;
	}

    FileNowData	fNowData;
    if(pBourse->GetNowData(fNowData, nIndex))
	{
		FileNowDataBase fNowDataOld;
		CNowDataFile::ConvertVersionData(&fNowData, &fNowDataOld, TRUE);
		memcpy(&pData->m_nowData, &fNowDataOld.m_stStockData, sizeof(StockNowDataBase));
	}
	
	pData->m_othData.m_lCurrent = pBourse->GetCurrentVolumn(nIndex);
	pData->m_othData.m_nTime    = nTime - 1;
	pData->m_othData.m_lOutside = fNowData.m_stStockData.m_lOutside;
	pData->m_othData.m_lInside  = fNowData.m_stStockData.m_lTotal - fNowData.m_stStockData.m_lOutside; 
	
	StockNewTolData* pNewTol = (StockNewTolData*)pData->m_pHisData;
	for(i = 0; i < nSize; i++)
	{
		pNewTol[i].m_lNewPrice = stHis[i].m_lNewPrice;	
		pNewTol[i].m_lTotal    = stHis[i].m_lTotal;	
	}
	delete[] stHis;
	
	Send(pData, lLen);
	GlobalFreePtr(pData);
}

void CReadHqData::MakeNewBuySellDataOld(AskData* pAsk)
{
	if(pAsk == NULL || pAsk->m_nSize <= 0)
	{
		return;
	}
	char cBourseCode = pAsk->m_pCode[0].m_cCodeType & 0xF0;
	CBourseData* pBourse = m_pHqServer->GetBourseData(cBourseCode);
	if(pBourse == NULL)
	{
		return;
	}
	int nIndex = pBourse->FindStockIndex(pAsk->m_pCode);
	if(nIndex < 0)
	{
		return;
	}
	
	StockHistoryData* stHis;
	short nTime = m_pHqServer->GetMinuteFromOpen(pAsk->m_pCode[0].m_cCodeType) + 1;
	if(nTime <= 0)
	{
		return;
	}
	
	stHis = new StockHistoryData[nTime];
	int nSize = pBourse->GetMinuteData(stHis, nTime, nIndex);
	if(nSize <= 0)
	{
		delete stHis;
		return;
	}
	long lLen = (long)sizeof(NewBuySellDataOld) + (nSize - 1) * sizeof(StockNewBuySellData);
	
	NewBuySellDataOld* pData = (NewBuySellDataOld*)GlobalAllocPtr(GHND, lLen);

	MakeHeadData(&pData->m_dhHead, pAsk);
    pData->m_nHisLen = nSize;
    pBourse->GetCurrentTraceData(pData->m_traData, 11, pAsk->m_pCode);
	for(int i = 0; i < 11; i++)
	{
		pData->m_traData[i].m_nVolClass = 0;
	}
  
	FileNowData		fNowData;
    if(pBourse->GetNowData(fNowData, nIndex))
	{
		FileNowDataBase fNowDataOld;
		CNowDataFile::ConvertVersionData(&fNowData, &fNowDataOld, TRUE);
		memcpy(&pData->m_nowData, &fNowDataOld.m_stStockData, sizeof(StockNowDataBase));
	}
	
	pData->m_othData.m_lCurrent = pBourse->GetCurrentVolumn(nIndex);
	pData->m_othData.m_nTime    = nTime - 1;
	pData->m_othData.m_lOutside = fNowData.m_stStockData.m_lOutside;
	pData->m_othData.m_lInside  = fNowData.m_stStockData.m_lTotal - fNowData.m_stStockData.m_lOutside; 
	
	StockNewBuySellData* pNewBuySell = (StockNewBuySellData*)pData->m_pHisData;
	for(i = 0; i < nSize; i++)
	{
		pNewBuySell[i].m_lNewPrice  = stHis[i].m_lNewPrice;	
		pNewBuySell[i].m_lTotal     = stHis[i].m_lTotal;	
		pNewBuySell[i].m_lBuyCount  = stHis[i].m_lBuyCount;	
		pNewBuySell[i].m_lSellCount = stHis[i].m_lSellCount;	
	}
	delete[] stHis;
	
	Send(pData, lLen);
	GlobalFreePtr(pData);
}

int CReadHqData::MakeOldBigCodeList(AskData*& pAsk)
{
	if((pAsk == NULL) || (pAsk->m_nSize <= 0))
	{
		return 0;
	}
	
	char cBourseCode = pAsk->m_pCode[0].m_cCodeType & 0xF0;
	CBourseData* pBourse = m_pHqServer->GetBourseData(cBourseCode);
	if(pBourse == NULL)
	{
		return 0;
	}
	
	unsigned char* pcAsk = new unsigned char[sizeof(CodeInfo)*4+sizeof(short)*3];
 	memset(pcAsk, 0, sizeof(CodeInfo)*4+sizeof(short)*3);
	memcpy(pcAsk, pAsk, sizeof(AskData));
	if(m_padAsk != NULL)
	{
		delete[] m_padAsk;
	}
	m_padAsk = pcAsk;
	pAsk = (AskData*)m_padAsk;
	pAsk->m_nSize = 4;
	
	FileNowData fNowData;
	int nNowIndex;
	if(m_nVerNo == ENVIROMENT)
	{
		if(pBourse->GetNowData(fNowData, 0))
		{
			memcpy(&pAsk->m_pCode[0],
					&fNowData.m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
		}
		if(pBourse->GetNowData(fNowData, 1))
		{
 			memcpy(&pAsk->m_pCode[1],
						&fNowData.m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
		}
		if(pBourse->GetNowData(fNowData, 2))
		{
 			memcpy(&pAsk->m_pCode[2],
					&fNowData.m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
		}
		if(cBourseCode == SZ_Bourse)
		{
			nNowIndex = 0;
			pAsk->m_nSize = 3;
		}
		else
		{
			if(pBourse->GetNowData(fNowData, 8))
			{
				memcpy(&pAsk->m_pCode[3],
						&fNowData.m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
			}
 	 		pAsk->m_nSize = 4;
			nNowIndex = 8;
		}
	}
	else
	{
 		nNowIndex = GetBigMainIndex(cBourseCode);
		if(pBourse->GetNowData(fNowData, nNowIndex))
		{
 			memcpy(&pAsk->m_pCode[1],
					&fNowData.m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
		}
		if(pBourse->GetNowData(fNowData, 1))
		{
 			memcpy(&pAsk->m_pCode[2],
						&fNowData.m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
		}
		if(pBourse->GetNowData(fNowData, 2))
		{
 			memcpy(&pAsk->m_pCode[3],
					&fNowData.m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
		}
	}
	return nNowIndex;
}

long CReadHqData::GetTextUpdateDate(char cMessageCode, BOOL bDir)
{
	char szInfo[128];
	memset(szInfo, 0 ,128);

	int nMode = MI_READ | MI_NODIR;
	CStringArray ayFileName;
	if(!m_pHqServer->GetMessageFileName(0, cMessageCode, szInfo, nMode, ayFileName))
	{
		return 0;
	}
	int nSize = ayFileName.GetSize();
	if(nSize != 1 && !bDir)
	{
		return 0;
	}
	
	long lLen = 0;
	TextData* pData = NULL;
	CString strParentPath;	
	CMessageGroup mgMessage;
	if(m_pHqServer->GetMessageGroup(0, mgMessage))
	{
		CMessageInfo* pMessageInfo = mgMessage.FindMessageInfo(cMessageCode);
		if(pMessageInfo != NULL)
		{
			strParentPath = pMessageInfo->GetMessageParentPath();
		}
	}


	
	if (!bDir)
	{
		CString strFileName = strParentPath + ayFileName[0];

		CFile theFile;
		CFileStatus status;
		if(!CFile::GetStatus( strFileName, status ))
			return 0;
		return status.m_mtime.GetTime();
	}
	else
	{
		CFileFind finder; 
		long      nUpdate = 0;
		CTime     tmToday(CTime::GetCurrentTime());
		CTime     tm;
//		FILE *fp;

//		fp = fopen("c:\\debug.txt", "a+");
		
		CString strFileName = strParentPath + "*.*";
//		fprintf(fp, "file=%s, today=%d%02d%02d\n", 
//				strFileName,
//				tmToday.GetYear(), tmToday.GetMonth(), tmToday.GetDay());
		BOOL bWorking = finder.FindFile(strFileName); 
		while(bWorking) 
		{ 
			bWorking=finder.FindNextFile(); 

			if (finder.GetFileName() == "." ||
				finder.GetFileName() == "..")
				continue;

		 	finder.GetLastWriteTime(tm);
			if (tm.GetDay() == tmToday.GetDay()  &&
				tm.GetMonth() == tmToday.GetMonth()  &&
				tm.GetYear() == tmToday.GetYear())
			{
				nUpdate++;
			}
//			fprintf(fp, "%d,file=%s, time=%d%02d%02d\n", 
//				nUpdate,
//				finder.GetFileName(),
//				tm.GetYear(), tm.GetMonth(), tm.GetDay());

		} 
//		fclose(fp);
		return nUpdate;
	}
}

CString CReadHqData::MakeFileDirList(CString strParentPath, CStringArray& ayFileName, BOOL bHtml)
{
	int nSize = ayFileName.GetSize();
	CString strText;
	if(bHtml)
	{
	}
	else
	{
		CString strFileName;
		CString strLine;
		strLine.Format(szFormat, "修改时间", "大小", "文件名");
		strText += strLine;
		strText += "\n";
		for(int i = 0; i < nSize; i++)
		{
			strFileName = strParentPath + ayFileName[i];
			struct _stat st;
			if(!_stat(strFileName, &st))
			{
				CTime timeFile( st.st_mtime );
				CString strSize;
				if(st.st_mode & _S_IFDIR)
				{
					strSize = "文件夹";
				}
				else if ( st.st_size < 1024 )
				{
					strSize = "< 1K";
				}
				else
				{
					strSize.Format( "%7dK", st.st_size / 1024 );
				}
				strLine.Format(szFormat,
						timeFile.Format("%y-%m-%d %H:%M"), strSize, ayFileName[i]);
				strText += strLine;
				strText += "\n";
			}
		}
	}
	return strText;
}