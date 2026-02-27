#include "stdafx.h"

#include "struct3.h"

/////////////////////////////////////////////////////////////////////////////
//数据文件数据结构

// data struct in file loninfo.*
struct StockType4
{
	char	m_szName[8];
	short   m_nTotal;       //证券总数
	short   m_nOffset;      //偏移量
	char	m_cReserved;	//

	short	m_nAheadOpenTime;  //前开市时间
	short	m_nAheadCloseTime; //前闭市时间
	short	m_nAfterOpenTime;  //后开市时间
	short	m_nAfterCloseTime; //后闭市时间
	
	short	m_nReserved[4];	   //
	
	short   m_nHand;			//
	
	char	m_cReserved2;	//
	
	short   m_nTotalTime;   //总开市时间（分钟）
	short	m_nCurTime;		//现在时间（分钟）
	short   m_nPriceUnit;	//价格单位
	
	char	m_cReserved3[26];	//

};

struct BourseInfo4
{
	long  m_lDate;				//今日日期（19971230）
	char  m_szReserved[2];		//保留
	char  m_cTotalType;			//
	char  m_cIndex;				//
	short m_nReserved2[4];		//
	
	StockType4  m_stType[16];		//

	BourseInfo4()
	{
		memset(this, 0, sizeof(BourseInfo4));
	}
};

//stock info in file lonnow.*
struct CodeInfo4
{
	unsigned char	m_cCodeType;//证券类型
	TCHAR			m_cCode[6]; //证券代码
};

struct StockInfo4
{
	CodeInfo  m_ciStockCode;		//证券信息
	char      m_cStockName[8];		//证券名称
	long      m_lPrevClose;			//前收盘
};

struct StockNowData4
{
	long	m_lOpen;         //今开盘
	long	m_lMaxPrice;     //最高价
	long	m_lMinPrice;     //最低价
	
	long	m_lNewPrice;	//最新价

	unsigned long	m_lTotal;		//成交量(单位:股)
	float			m_fAvgPrice;	//成交金额(单位:元)

	long	m_lBuyPrice1;
	long	m_lBuyCount1;
	long	m_lBuyPrice2;
	long	m_lBuyCount2;
	long	m_lBuyPrice3;
	long	m_lBuyCount3;
	long	m_lReserved[4];

	long	m_lSellPrice1;
	long	m_lSellCount1;
	long	m_lSellPrice2;
	long	m_lSellCount2;
	long	m_lSellPrice3;
	long	m_lSellCount3;
	
	long	m_lReserved2[2];
	
	long	m_lOutside;      //外盘
	long	m_lInside;       //内盘

	short	m_nReserved;
	char	m_szReserved[3];
};  

struct IndexNowData4		//指标类NOW数据
{
	long	m_lOpen;
	long	m_lMaxPrice;
	long	m_lMinPrice;	
	long	m_lNewPrice;	

	unsigned long	m_lTotal;		//成交量(单位:百股)
	float			m_fAvgPrice;	//成交金额(单位:百元)
	
	long	m_lBuyCount;		//委买数
	long	m_lSellCount;		//委卖数
	short	m_nLead;            //领先指标
	short	m_nRiseTrend;       //上涨趋势
	short	m_nFallTrend;       //下跌趋势

	short	m_nTotalStock4;		//保留
	short	m_nNo2[2];			//保留
	short	m_nTotalStock2;		//对于综合指数：A股 + B股
								//对于分类指数：0
	short	m_nType;			//指数种类：0-综合指数 1-A股 2-B股
	
	short	m_nTotalStock1;		//对于综合指数：所有股票 - 指数
								//对于分类指数：本类股票总数
	long	m_lADL;				//ADL 指标
	short	m_nTotalStock3;		//对于综合指数：所有股票 - 指数
								//对于分类指数：本类股票总数
	
	short	m_nRiseCount;	//上涨家数
	short	m_nFallCount;	//下跌家数
	
	char	m_szReserved[49];
};  

struct FileNowData4
{
	StockInfo4     m_stStockInfo;
	union
	{
		IndexNowData4  m_stIndexData;
		StockNowData4  m_stStockData;
	};	
};

BOOL ConverBourseInfo(BourseInfo* pBiInfo, char* pBuffer)
{
	if(pBiInfo == NULL || pBuffer == NULL)
	{
		return FALSE;
	}
	
	BourseInfo4* pInfo4 = (BourseInfo4*)pBuffer;

	memset(pBiInfo, 0, sizeof(BourseInfo));

	pBiInfo->m_lDate = pInfo4->m_lDate;

	int nBeg = 6;	//老的数据结构开始
	for(int i = 0; i < 4; i++)
	{
		pBiInfo->m_stNewType[nBeg + i].m_nStockType      = 0;	//证券类型
		pBiInfo->m_stNewType[nBeg + i].m_nTotal          = pInfo4->m_stType[i].m_nTotal;
		pBiInfo->m_stNewType[nBeg + i].m_nOffset         = 0;      //偏移量
		pBiInfo->m_stNewType[nBeg + i].m_nPriceUnit      = pInfo4->m_stType[i].m_nPriceUnit;
		pBiInfo->m_stNewType[nBeg + i].m_nTotalTime      = pInfo4->m_stType[i].m_nTotalTime - 1;
		pBiInfo->m_stNewType[nBeg + i].m_nCurTime        = pInfo4->m_stType[i].m_nCurTime;
		pBiInfo->m_stNewType[nBeg + i].m_nAheadOpenTime  = pInfo4->m_stType[i].m_nAheadOpenTime;
		pBiInfo->m_stNewType[nBeg + i].m_nAheadCloseTime = pInfo4->m_stType[i].m_nAheadCloseTime;
		pBiInfo->m_stNewType[nBeg + i].m_nAfterOpenTime  = pInfo4->m_stType[i].m_nAfterOpenTime;
		pBiInfo->m_stNewType[nBeg + i].m_nAfterCloseTime = pInfo4->m_stType[i].m_nAfterCloseTime;
	}
	
	for(; i < pInfo4->m_cTotalType; i++)
	{
		pBiInfo->m_stNewType[9].m_nTotal += pInfo4->m_stType[i].m_nTotal;
	}
	
	short lOffset = 0;
	for(i = 0; i < 4; i++)
	{
		pBiInfo->m_stNewType[nBeg + i].m_nOffset = lOffset;
		lOffset += pBiInfo->m_stNewType[nBeg + i].m_nTotal;
	}
	
	return TRUE;
}

BOOL ConverFileNowData(FileNowDataBase* pOldNow, char* pBuffer)
{
	if(pOldNow == NULL || pBuffer == NULL)
	{
		return FALSE;
	}
	
	memset(pOldNow, 0, sizeof(FileNowDataBase));
	
	FileNowData4* pData4 = (FileNowData4*)pBuffer;
	memcpy(&pOldNow->m_stStockInfo.m_ciStockCode, &pData4->m_stStockInfo.m_ciStockCode, 
						sizeof(pData4->m_stStockInfo.m_ciStockCode));
	memcpy(pOldNow->m_stStockInfo.m_cStockName, pData4->m_stStockInfo.m_cStockName, 
						sizeof(pData4->m_stStockInfo.m_cStockName));
					
	pOldNow->m_stStockInfo.m_lPrevClose = pData4->m_stStockInfo.m_lPrevClose;

	char cCodeType = pOldNow->m_stStockInfo.m_ciStockCode.m_cCodeType & 0x0F;
	if(cCodeType == SC_Index)
	{
		pOldNow->m_stIndexData.m_lOpen       = pData4->m_stIndexData.m_lOpen;
		pOldNow->m_stIndexData.m_lMaxPrice   = pData4->m_stIndexData.m_lMaxPrice;
		pOldNow->m_stIndexData.m_lMinPrice   = pData4->m_stIndexData.m_lMinPrice;
		
		pOldNow->m_stIndexData.m_lNewPrice   = pData4->m_stIndexData.m_lNewPrice;

		pOldNow->m_stIndexData.m_lTotal      = pData4->m_stIndexData.m_lTotal;
		pOldNow->m_stIndexData.m_fAvgPrice   = (long)pData4->m_stIndexData.m_fAvgPrice;

		pOldNow->m_stIndexData.m_nRiseCount  = pData4->m_stIndexData.m_nRiseCount;
		pOldNow->m_stIndexData.m_nFallCount  = pData4->m_stIndexData.m_nFallCount;
		pOldNow->m_stIndexData.m_lBuyCount   = pData4->m_stIndexData.m_lBuyCount;
		pOldNow->m_stIndexData.m_lSellCount  = pData4->m_stIndexData.m_lSellCount;
		pOldNow->m_stIndexData.m_nLead       = pData4->m_stIndexData.m_nLead;
		pOldNow->m_stIndexData.m_nRiseTrend  = pData4->m_stIndexData.m_nRiseTrend;
		pOldNow->m_stIndexData.m_nFallTrend  = pData4->m_stIndexData.m_nFallTrend;
		pOldNow->m_stIndexData.m_lADL        = pData4->m_stIndexData.m_lADL;
	}
	else
	{
		pOldNow->m_stStockData.m_lOpen       = pData4->m_stStockData.m_lOpen;
		pOldNow->m_stStockData.m_lMaxPrice   = pData4->m_stStockData.m_lMaxPrice;
		pOldNow->m_stStockData.m_lMinPrice   = pData4->m_stStockData.m_lMinPrice;
		
		pOldNow->m_stStockData.m_lNewPrice   = pData4->m_stStockData.m_lNewPrice;

		pOldNow->m_stStockData.m_lTotal      = pData4->m_stStockData.m_lTotal;
		pOldNow->m_stStockData.m_fAvgPrice   = (long)pData4->m_stStockData.m_fAvgPrice;

		pOldNow->m_stStockData.m_lBuyPrice1  = pData4->m_stStockData.m_lBuyPrice1;
		pOldNow->m_stStockData.m_lBuyCount1  = pData4->m_stStockData.m_lBuyCount1;
		pOldNow->m_stStockData.m_lBuyPrice2  = pData4->m_stStockData.m_lBuyPrice2;
		pOldNow->m_stStockData.m_lBuyCount2  = pData4->m_stStockData.m_lBuyCount2;
		pOldNow->m_stStockData.m_lBuyPrice3  = pData4->m_stStockData.m_lBuyPrice3;
		pOldNow->m_stStockData.m_lBuyCount3  = pData4->m_stStockData.m_lBuyCount3;
		pOldNow->m_stStockData.m_lSellPrice1 = pData4->m_stStockData.m_lSellPrice1;
		pOldNow->m_stStockData.m_lSellCount1 = pData4->m_stStockData.m_lSellCount1;
		pOldNow->m_stStockData.m_lSellPrice2 = pData4->m_stStockData.m_lSellPrice2;
		pOldNow->m_stStockData.m_lSellCount2 = pData4->m_stStockData.m_lSellCount2;
		pOldNow->m_stStockData.m_lSellPrice3 = pData4->m_stStockData.m_lSellPrice3;
		pOldNow->m_stStockData.m_lSellCount3 = pData4->m_stStockData.m_lSellCount3;
	}
	return TRUE;
}
