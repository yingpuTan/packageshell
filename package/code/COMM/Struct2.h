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

#define SC_Index			0x00
#define SC_StockA			0x01
#define SC_StockB			0x02
#define SC_Others			0x03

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

struct BourseInfo
{
	long  m_lDate;	//今日日期（19971230）
	long  m_lNewPrice[16];  //预定义16种指数最新价
	long  m_lClosePrice[16];//预定义16种指数收盘价
	StockType  m_stType[4];	//预定义4种证券类型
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

// data struct in file *.day 
//  -- stock code 
#define SD_NEWS				0x0001	//重要新闻
#define SD_BULLETIN			0x0002	//上市公告书
#define SD_SPECIFICATION	0x0004	//招股说明书
#define SD_MIDREPORT		0x0008	//中报
#define SD_ANNALS			0x0010	//年报
#define SD_SPSCHEME			0x0020	//送配方案

struct StockDay
{
	long	m_lDate;  //year-month-day ,example: 19960616
	long	m_lOpenPrice;
	long	m_lMaxPrice;
	long	m_lMinPrice;
	long	m_lClosePrice;
	long	m_lMoney;			//成交金额
								//大盘单位：百元    个股单位：元
	long	m_lTotal;			//成交量   单位：百股（手）
	long	m_lOutSide;			//外盘成交量
	long	m_lMessageMask;		//资料信息掩码
	long	m_lPointer;			//财经资料指针
};

// data struct in file loncdp.*
struct StockCdp
{
	char	m_cCode[6];	//证券代码
	long	m_lNoUse[5];  //保留
	long	m_l5DayVol;   //五日平均总手
};

// data struct in file *.ten
//  -- stock code 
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

//实时信息文件传输
/////////////////////////////////////////////////////////////////////////////
//文件类型
#define MS_HTML		0x0100		//超文本，否则普通文本

#define MS_QSXX1		0x0001		//券商信息1
#define MS_QSXX2		0x0002		//券商信息2
#define MS_QSZL			0x0003		//金融资讯
#define MS_NEWS			0x0004		//交易所新闻
#define MS_BASE			0x0005		//个股资料

#define MS_JJGG			0x0006		//紧急公告

#define MS_MULTIFILE	0x1000		//多文件
#define MS_APPEND		0x2000		//在原文件后部添加

struct MessageInfoTransfer
{
	char		m_szMessageName[32];	//信息源名称
	char		m_szFileName[32];		//文件名
	short		m_nFileType;			//文件类型
	CodeInfo	m_ciInfo;				//证券代码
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
	long	m_lBuyCount;        //委买量
	long	m_lSellCount;       //委卖量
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
// 高八位：提示类型
	#define PM_DOPANHOU		0x0100		//处理盘后数据
	#define PM_DOXIAZAI		0x0200		//处理用户数据下载请求
	#define PM_HQSEND		0x0400		//行情发送
	#define PM_HQRECEIVE	0x0800		//行情接收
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

#pragma pack()
#endif

