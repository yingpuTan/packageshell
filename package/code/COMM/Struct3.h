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
#define SC_Fund				0x04		//基金
#define SC_StockQ			0x05		//退市
#define SC_StockH			0x06		//B转H
#define SC_OTC				0x29
#define SC_HKMarketBourse	0x48		//港股大市场
#define SC_HKBourse_HG		0x49		//沪港通代码
#define SC_HKBourse_SG		0x99		//深港通代码

#define SC_SB_MARKET		0x90		//三板市场
#define SC_XD_SB_MARKET_A	0x27		//三板市场
#define SC_XD_SB_MARKET_B	0x28		//三板市场

#define SC_ALL				0x0A	 //修改-冯 中信建投-#721# 2011/12/10

#define SC_GGQQ_SH			0xE8		// 个股期权上海
#define SC_GGQQ_SZ			0x38		// 个股期权深圳
#define SC_MARKET_TYPE(x)	(x & 0xF8)

#define SC_MARKET(x)      (x & 0xF0)
#define SC_STOCK(x)       (x & 0x0F)

#define HK_MARKET			0xB0	//行情客户端的港股市场实时港股
#define MC_MARKET(x)	  (x & 0xF8)

#define	STD_SELL		0x4
#define	STD_BUY			0x0

#define STD_VOLUME0		0x0

#define STD_VOLUME1		0x1
#define STD_VOLUME2		0x2
#define STD_VOLUME3		0x3

#define	STD_VSELL1		STD_SELL | STD_VOLUME1
#define	STD_VBUY1		STD_BUY  | STD_VOLUME1
#define	STD_VSELL2		STD_SELL | STD_VOLUME2
#define	STD_VBUY2		STD_BUY  | STD_VOLUME2
#define	STD_VSELL3		STD_SELL | STD_VOLUME3
#define	STD_VBUY3		STD_BUY  | STD_VOLUME3

#define SI_VERSION_OLD		0xFF			//原来的实时数据的版本
#define SI_VERSION			0xFD			//新的实时数据版本，支持买盘盘4 5

#define SD_VERSION	1
//历史分时图使用固定长度241，如果不使用固定长度，去掉此定义。
#define SHT_FIXSIZE		241

//传输数据时，不压缩传输的最大长度，超过此长度后，尽量压缩。
#define TS_MAXUNZIPSIZE			1024 * 5

#define SV_SSDATA			1		//实时数据
#define SV_PHDATA			2		//盘后数据
#define SV_MSGDATA			3		//资料信息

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
	char  m_cPanhouOK;			//收盘作业完成标志
	char  m_szReserved[3];		//保留
	
	StockType  m_stNewType[10];	//预定义10种证券类型
	//StockType  m_stType[4];		//预定义4种证券类型，为和老版本兼容而保留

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
	TCHAR			m_cCode[6]; //证券代码
};

struct StockInfoBase
{
  char      m_cVersion;			//保留 版本号（0XFD：本版本；其他：旧版本）
  char      m_cStockName[8];	//证券名称
  CodeInfo  m_ciStockCode;		//证券信息
  long      m_lPrevClose;		//前收盘
};

struct StockInfo : public StockInfoBase
{
  char 		m_cPYJC[4];		    //证券名称的拼音简称
};

struct StockNowDataBase
{
	long	m_lOpen;         //今开盘
	long	m_lMaxPrice;     //最高价
	long	m_lMinPrice;     //最低价
	
	long	m_lNewPrice : 28;	//最新价
	long	m_nVolClass : 4;	//成交量分类：卖盘3、卖盘2、卖盘1、对倒、买盘1、买盘2、买盘3。
									//指明最近一笔成交的分类情况

	unsigned long	m_lTotal;		//成交量(单位:股)
	unsigned long	m_fAvgPrice;	//成交金额(单位:元)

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
	short	m_nHand;		//股/手
};

struct StockNowDataOld : public StockNowDataBase
{
	long	m_lOutside;    //外盘成交量
};  

struct StockNowData : public StockNowDataOld		//新版本支持五档买卖盘
{
	long	m_lBuyPrice4;
	long	m_lBuyCount4;
	long	m_lBuyPrice5;
	long	m_lBuyCount5;
	long	m_lSellPrice4;
	long	m_lSellCount4;
	long	m_lSellPrice5;
	long	m_lSellCount5;

	long	m_lYJLX;//利息
};

struct IndexNowDataBase			//指标类NOW数据
{
	long	m_lOpen;
	long	m_lMaxPrice;
	long	m_lMinPrice;	
	long	m_lNewPrice;	

	unsigned long	m_lTotal;		//成交量(单位:百股)
	unsigned long	m_fAvgPrice;	//成交金额(单位:百元)

	short	m_nRiseCount;	//上涨家数
	short	m_nFallCount;	//下跌家数
	short	m_nTotalStock1;	//对于综合指数：所有股票 - 指数
							//对于分类指数：本类股票总数
	long	m_lBuyCount;	//委买数
	long	m_lSellCount;	//委卖数
	short	m_nType;		//指数种类：0-综合指数 1-A股 2-B股
	short	m_nLead;            //领先指标
	short	m_nRiseTrend;       //上涨趋势
	short	m_nFallTrend;       //下跌趋势
	short	m_nNo2[3];			//保留
	short	m_nVolClass;	//成交量分类：卖盘3、卖盘2、卖盘1、对倒、买盘1、买盘2、买盘3。
								//指明最近一笔成交的分类情况
	short	m_nTotalStock2;	//对于综合指数：A股 + B股
							//对于分类指数：0
	long	m_lADL;			//ADL 指标
	long	m_lNo3[3];		//保留
	short	m_nHand;        
};

struct IndexNowDataOld : public IndexNowDataBase
{
	long	m_lOutside;    //外盘成交量
};  

struct IndexNowData : public IndexNowDataOld
{
	long	m_lNo4[8];		//保留
};

struct FileNowDataBase
{
	StockInfoBase     m_stStockInfo;
	union
	{
		IndexNowDataBase  m_stIndexData;
		StockNowDataBase  m_stStockData;
	};	
};

struct FileNowDataOld
{
	StockInfo     m_stStockInfo;
	union
	{
		IndexNowDataOld  m_stIndexData;
		StockNowDataOld  m_stStockData;
	};	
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
struct StockDetailedMinuteData
{
	short	m_nReserved[5];    //保留
	long	m_lOutside;        //外盘成交量
};

struct IndexDetailedMinuteData
{
	short	m_nRiseCount;       //上涨家数
	short	m_nFallCount;       //下跌家数
	short	m_nLead;            //领先指标
	short	m_nRiseTrend;       //上涨趋势
	short	m_nFallTrend;       //下跌趋势
	long	m_lADL;             //ADL指标
};

struct StockHistoryData
{
	long	m_lNewPrice;
	unsigned long	m_lTotal;  //成交量 //对于股票(单位:股)
											//对于指数(单位:百股)
	unsigned long	m_fAvgPrice;	//成交金额  //对于股票(单位:元)
									//对于指数(单位:百元)
	long	m_lBuyCount;        //委买量
	long	m_lSellCount;       //委卖量
	union
	{
		StockDetailedMinuteData	m_dmStock;
		IndexDetailedMinuteData	m_dmIndex;
	};
};

// data struct in file lontra.*
struct StockTraceData
{
	short	m_nTime;	//当前时间（距开盘分钟数）
	
	long	m_lNewPrice : 28;	//最新价
	long	m_nVolClass : 4;	//成交量分类：卖盘3、卖盘2、卖盘1、对倒、买盘1、买盘2、买盘3。
									//指明最近一笔成交的分类情况	
	long	m_lCurrent;				//成交量	
	long	m_lBuyPrice;			//委买价
	long	m_lSellPrice;			//委卖价
};

#define ST_BUCKETSIZE		1000
struct StockTrace
{
	short	m_nTotal;      //实际总数
	long	m_lNextPoint; //-1:no next else:next block file point
	StockTraceData	m_stData[1000];
};

#define HBS_BUCKETSIZE		100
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
	StockHisBuySell()
	{
		memset(this, 0, sizeof(StockHisBuySell));
		m_lNextPoint = -1;
	}
};
// data struct in file *.day 
// * -- stock code 
#define SD_NEWS				0x0001	//重要新闻
#define SD_BULLETIN			0x0002	//公告信息
#define SD_SPECIFICATION	0x0004	//上市通知
#define SD_MIDREPORT		0x0008	//中报摘要
#define SD_ANNALS			0x0010	//年报摘要
#define SD_SPSCHEME			0x0020	//送配方案
#define SD_REVIEW			0x0040	//股市评说

struct StockDay
{
	long	m_lDate;  //year-month-day ,example: 19960616
						//分钟数据的表示方法如下：yymmddhhnn(年月日时分)
						//yy指的是year - 1990，故年份表达范围：1990 - 2011
						//如0905131045，指的是：1999年5月13号10点45分。
	long	m_lOpenPrice;
	long	m_lMaxPrice;
	long	m_lMinPrice;
	long	m_lClosePrice;
	long	m_lMoney;			//成交金额
								//单位：千元
	long	m_lTotal;			//成交量   单位：百股（手）
	
	union
	{
		long	m_lPrevClose;
		struct
		{
			short	m_nMessageMask;		//资料信息掩码
			short	m_nOpenVolumn;  //开盘成交量
		};
	};
	unsigned  m_lOutside : 28;			//外盘成交量
	unsigned  m_nVersion : 4;    //版本号，0：旧版本，1：新版本
	
	short  m_nVolAmount;   //成交次数
	short  m_nZeroVol;			//对倒成交量。
};

// data struct in file loncdp.*
struct StockCdp
{
	char	m_cCode[6];	//证券代码
	long	m_lNoUse[5];  //保留
	long	m_l5DayVol;   //五日平均总手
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

// data struct in file *.ten
// * -- stock code 
struct StockCompHistoryData
{
  long	m_lNewPrice;
  unsigned long	m_lTotal;		//成交量 //对于股票(单位:股)
								 //对于指数(单位:百股)
  unsigned long	m_fAvgPrice;	//成交金额  //对于股票(单位:元)
									//对于指数(单位:百元)
  long	m_lBuyCount;        //委买量
  long	m_lSellCount;       //委卖量
};

struct StockHistoryTendHead
{
	long	m_lDate;		//year-month-day ,example: 19960616
	long	m_lPrevClose;
	short	m_nSize;		//每天数据总个数=241
};
struct StockHistoryTend
{
	StockHistoryTendHead	m_shHead;	
	StockCompHistoryData	m_shData[1];	//分种历史数据
};

//实时信息文件传输
/////////////////////////////////////////////////////////////////////////////
//文件类型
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

struct MessageInfoTransfer
{
	char		m_szMessageName[32];	//信息源名称
	char		m_szFileName[64];		//文件名
	short		m_nFileType;			//文件类型
	long		m_lDate;				//文件修改日期
	long		m_lSize;				//文件长度
	char		m_cText[1];				//文件内容
	MessageInfoTransfer()
	{
		memset(this, 0, sizeof(MessageInfoTransfer));
	}
};

//实时行情数据
struct StockExTraceData : public StockTraceData
{
	union
	{
		struct			//成交明细
		{
			long	m_lBuyCount;        //委买量
			long	m_lSellCount;       //委卖量
		};
		struct			//历史委托买卖盘
		{
			long	m_lPrice;		//委托买卖价
			long	m_lVolume;		//委托买卖量
		};
	};
};

struct StockTotalData
{
	FileNowData			m_nowData;
	short				m_nSize;
	union
	{
		StockExTraceData	m_traData[1];
		StockHistoryData	m_hisData[1];
	};	
};

struct MarketTotalData
{
	BourseInfo		m_biInfo;
	StockTotalData	m_stkData[1];
};

//提示窗口消息
#define WM_PROMPT_MESSAGE	WM_USER + 20
//wParam：
// 底八位：操作类型
	#define PM_START		0x0001		//开始
	#define PM_DOING		0x0002		//正在进行
	#define PM_END			0x0003		//结束
	#define PM_MESSAGE		0x0004		//信息
	#define PM_INIT			0x0005		//初始化
	#define PM_INIT2		0x0006		//初始化，但不显示窗口
// 高八位：提示类型
	#define PM_DOPANHOU		0x0100		//处理盘后数据
	#define PM_DOXIAZAI		0x0200		//处理用户数据下载请求
	#define PM_HQSEND		0x0400		//行情发送
	#define PM_HQRECEIVE	0x0800		//行情接收
	#define PM_DELETEPH		0x1000		//删除盘后数据
	#define PM_CONVERTPH	0x2000		//转换盘后数据

//lParam：因操作类型不同而代表不同的数据类型
// PM_START：	处理总长度
// PM_DOING：	已处理的长度
// PM_END：		不用
// PM_MESSAGE：	字符串指针
// PM_INIT：	对话框标题

//运行提示
#define WM_RUNING_PROMPT	WM_USER + 21
struct CRuningPromptData
{
	char	m_strTitle[64];
	char	m_strContent[32];
	long	m_lTotalSize;
	long	m_lDone;
};

//股票财经资料数据结构
struct  StockFinanceKey
{
	short		m_nType;		//数据类型，高四位表示数据类型，低十二位表示栏编号
	char		m_szCode[8];	//证券代码
	long		m_lDate;		//日期，19990726。
};

struct  StockFinanceData
{
	StockFinanceKey	m_sfKey;
	union
	{
		double	m_fData;	//符点型数据
		long	m_lData[2];		//整数型数据，
						//对于SF_STRING数据，m_lData[0]指向字符缓冲区的偏移量，m_lData[1]代表长度。
						//对于SF_DATETIME数据，m_lData[0]代表日期，m_lData[1]代表时间。
		char	m_cData[8];		//字符型数据，SF_CHAR。
	};
};

//成交量详细数据结构
//文件：*.?vl
struct DetailedVolume
{
	short	m_nVolMount;	//成交次数
	long	m_lVolume;		//成交量
	short	m_nVolClass;	//成交量分类：卖盘3、卖盘2、卖盘1、对倒、买盘1、买盘2、买盘3。
};

struct StockStatVolumeData
{
	long			m_lDate;		//日期，同日线数据
	DetailedVolume	m_dvVol[7];		//7 种成交量分类数据
};

//历史成交明细数据结构
//文件：*.?tr
#define MAX_TRACE	10
struct StockHistoryTraceData
{
	long			m_lDate;				//日期，同日线数据
	StockTraceData	m_stTrace[MAX_TRACE];	//每笔成交最大前十名
};

#pragma pack()
#endif

