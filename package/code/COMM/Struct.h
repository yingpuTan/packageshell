//struct.h  -- data struct for data file
#ifndef INC_STRUCT_H
#define INC_STRUCT_H
#pragma	pack(1)

/*通信数据包分类
	数据包前两个字节（UNSIGNED SHORT）为通信类型
	0XFFFF：下单数据包
	0XEFFF：转码数据包
	0XDFFF：盘后数据数据包
	其他：  时实行情
*/

#define SH_Bourse			0x10
#define SZ_Bourse			0x20

#define SHBourse			SH_Bourse
#define SZBourse			SZ_Bourse

#define SC_TOTAL			4
#define SC_MAX				10

#define SC_Index			0x00
#define SC_StockA			0x01
#define SC_StockB			0x02
#define SC_Others			0x03
#define SC_STBA				0x04		//代办A股
#define SC_STBB				0x05		//代办B股

#define SS_MINDATE				19800101	//最小日期
#define SS_MAXDATE				20351231	//最大日期

#define SS_MINTIME				100000000	//最小时间
/////////////////////////////////////////////////////////////////////////////
//数据文件数据结构

// data struct in file loninfo.*
struct StockType
{
	short   m_nStockType;	//证券类型
	short   m_nTotal;       //证券总数
	short   m_nOffset;      //偏移量
	short   m_nPriceUnit;	//价格单位
	short   m_nTotalTime;   //总开市时间（分钟）
	short	m_nCurTime;		//现在时间（分钟）
	short	m_nAheadOpenTime;  //前开市时间
	short	m_nAheadCloseTime; //前闭市时间
	short	m_nAfterOpenTime;  //后开市时间
	short	m_nAfterCloseTime; //后闭市时间

	StockType()
	{
		memset(this, 0, sizeof(StockType));
	}
};

/*
struct BourseInfo
{
	long  m_lDate;	//今日日期（19971230）
	long  m_lNewPrice[16];  //预定义16种指数最新价
	long  m_lClosePrice[16];//预定义16种指数收盘价
	StockType  m_stType[4];	//预定义4种证券类型
};
*/

struct BourseInfo
{
	long  m_lDate;				//今日日期（19971230）
	char  m_cVersion;			//版本号，= 'A' 表示本版本，
								//其他	为老版本
	short m_nSize;				//本结构的长度
	char  m_cType;				//有效的证券类型个数
	char  m_szReserved[4];		//保留
	
	StockType  m_stNewType[6];	//预定义6种证券类型
	StockType  m_stType[4];		//预定义4种证券类型，为和老版本兼容而保留

	BourseInfo()
	{
		memset(this, 0, sizeof(BourseInfo));
		m_cVersion = 'A';
		m_nSize    = sizeof(BourseInfo);
	}
};

//stock info in file lonnow.*
struct CodeInfo
{
	unsigned char	m_cCodeType;//证券类型
	char			m_cCode[6]; //证券代码
};

struct StockInfo
{
  char      m_ch1;	//保留
  char      m_cStockName[8]; //证券名称
  CodeInfo  m_ciStockCode;   //证券信息
  long      m_lPrevClose;    //前收盘
};

struct StockNowData
{
  long  m_lOpen;         //今开盘
  long  m_lMaxPrice;     //最高价
  long	m_lMinPrice;     //最低价
  long	m_lNewPrice;     //最新价
  long	m_lTotal;		//成交量(单位:股)
  long	m_fAvgPrice;	//成交金额(单位:元)
  long	m_lBuyPrice1;
  long	m_lBuyCount1;
  long	m_lBuyPrice2;
  long	m_lBuyCount2;
  long	m_lBuyPrice3;
  long	m_lBuyCount3;
  long	m_lSellPrice1;
  long	m_lSellCount1;
  long	m_lSellPrice2;
  long	m_lSellCount2;
  long	m_lSellPrice3;
  long	m_lSellCount3;
  short	m_nHand;      //股/手
};  

struct IndexNowData //指标类NOW数据
{
  long  m_lOpen;
  long  m_lMaxPrice;
  long	m_lMinPrice;	
  long	m_lNewPrice;	
  long	m_lTotal;		//成交量(单位:百股)
  long	m_fAvgPrice;	//成交金额(单位:百元)
  short	m_nRiseCount;	//上涨家数
  short	m_nFallCount;	//下跌家数
  short m_nTotalStock1;	//对于综合指数：所有股票 - 指数
						//对于分类指数：本类股票总数
  long	m_lBuyCount;	//委买数
  long	m_lSellCount;	//委卖数
  short m_nType;		//指数种类：0-综合指数 1-A股 2-B股
  short m_nNo2[7];		//保留
  short m_nTotalStock2;	//对于综合指数：A股 + B股
						//对于分类指数：0
  long	m_lADL;			//ADL 指标
  long	m_lNo3[3];		//保留
  short	m_nHand;        
};  

struct FileNowData
{
  StockInfo     m_stStockInfo;
  union
  {
  	IndexNowData  m_stIndexData;
  	StockNowData  m_stStockData;
  };	
};

// data struct in file lonhis.*
struct StockHistoryData
{
  long	m_lNewPrice;
  long	m_lTotal;		//成交量 //对于股票(单位:股)
								 //对于指数(单位:百股)
  long	m_fAvgPrice;	//成交金额  //对于股票(单位:元)
									//对于指数(单位:百元)
  long	m_lBuyCount;        //委买量
  long	m_lSellCount;       //委卖量
  short	m_nRiseCount;       //上涨家数
  short	m_nFallCount;       //下跌家数
  short	m_nLead;            //领先指标
  short	m_nRiseTrend;       //上涨趋势
  short	m_nFallTrend;       //下跌趋势
  long	m_lADL;             //ADL指标
};

// data struct in file lontra.*
struct StockTraceData
{
	short	m_nTime;	//当前时间（距开盘分钟数）
	long	m_lNewPrice;   //最新价
	long	m_lCurrent;    //现在总手
	long	m_lBuyPrice;   //委买价
	long	m_lSellPrice;  //委卖价
};

struct StockTrace
{
	short	m_nTotal;      //实际总数
	long	m_lNextPoint; //-1:no next else:next block file point
	StockTraceData	m_stData[1000];
};

//
struct StockDebt				//国债利息
{
	CodeInfo	m_ciInfo;		//代码
	long		m_lDebt;		//国债利息
};

struct StockDebt2				//国债利息
{
	CodeInfo	m_ciInfo;		//代码
	char		m_szName[9];	//国债名称
	long		m_lDebt;		//国债利息
};

////////////////////////////////////////////////////////////////
#define SD_NEWS				0x0001	//重要新闻
#define SD_BULLETIN			0x0002	//公告信息
#define SD_SPECIFICATION	0x0004	//上市通知
#define SD_MIDREPORT		0x0008	//中报摘要
#define SD_ANNALS			0x0010	//年报摘要
#define SD_SPSCHEME			0x0020	//送配方案
#define SD_REVIEW			0x0040	//股市评说

#define MS_HTML			0x0100		//超文本，否则普通文本
#define MS_URL			0x0200		//请求文本的URL

#define MS_QSXX1		0x0001		//券商信息1
#define MS_QSXX2		0x0002		//券商信息2
#define MS_QSZL			0x0003		//金融资讯
#define MS_NEWS			0x0004		//交易所新闻
#define MS_BASE			0x0005		//个股资料

#define MS_JJGG			0x0006		//紧急公告

#define MS_CYNEWS		0x0007		//创业板公告信息

#define MS_AMBIGUOUS	0x1000		//不明确对原文件如何操作（添加、覆盖）
#define MS_APPEND		0x2000		//在原文件后部添加，否则覆盖原文件
#define MS_CAPTION		0x4000		//将收到的文件分为标题和正文，并以超文本的形式存盘。
#define MS_COMBO		0x8000		//在发送端是若干个小文件，接收端将其组合成一个文件。

// data struct in file *.day 
// * -- stock code 
struct StockDay
{
	long	m_lDate;  //year-month-day ,example: 19960616
	long	m_lOpenPrice;
	long	m_lMaxPrice;
	long	m_lMinPrice;
	long	m_lClosePrice;
	long	m_lMoney;			//成交金额
								//单位：千元
	long	m_lTotal;	//成交量
	long	m_lNO2[3];  //保留
};

// data struct in file loncdp.*
struct StockCdp
{
	char	m_cCode[6];	//证券代码
	long	m_lNoUse[5];  //保留
	long	m_l5DayVol;   //五日平均总手
};

// data struct in file *.ten
// * -- stock code 
struct StockCompHistoryData
{
  long	m_lNewPrice;
  long	m_lTotal;		//成交量 //对于股票(单位:股)
								 //对于指数(单位:百股)
  long	m_fAvgPrice;	//成交金额  //对于股票(单位:元)
									//对于指数(单位:百元)
  long	m_lBuyCount;        //委买量
  long	m_lSellCount;       //委卖量
};

struct StockHistoryTendHead
{
	long	m_lDate;		//year-month-day ,example: 19960616
	long	m_lPrevClose;
	short	m_nSize;		//每天数据总个数
};
struct StockHistoryTend
{
	StockHistoryTendHead	m_shHead;	
	StockCompHistoryData	m_shData[1];	//分种历史数据
};

//data struct in file ??mmp.dat
struct StockHisBuySellData
{
	short	m_nTime;		//当前时间（距开盘分钟数）
	long	m_lPrice;		//委托买卖价
	long	m_lVolume;		//委托买卖量
};

struct StockHisBuySell
{
	short				m_nTotal;      //实际总数
	long				m_lNextPoint; //-1:no next else:next block file point
	StockHisBuySellData	m_sbData[100];
};

#pragma pack()
#endif

