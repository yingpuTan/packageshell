#define SH_Bourse			0x10	//上海交易所
#define SZ_Bourse			0x20	//深圳交易所

#define SHBourse			SH_Bourse
#define SZBourse			SZ_Bourse

#define SC_TOTAL			4

#define SC_Index			0x00	//指数
#define SC_StockA			0x01	//A股
#define SC_StockB			0x02	//B股
#define SC_Others			0x03	//其他股票

/////////////////////////////////////////////////////////////////////////////
//数据文件数据结构

// data struct in file shinfo.dat szinfo.dat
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

//stock info in file shnow.dat sznow.dat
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
