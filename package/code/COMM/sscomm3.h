//sscomm.h  -- data struct for communitcate
#ifndef INC_SSCOMM_H
#define INC_SSCOMM_H

#include "struct3.h"

#pragma	pack(1)

//实时数据请求包各位含义
// -----------------------------------------------------------------------
// | 15 | 14 | 13 | 12 | 11 | 10 | 9 | 8 | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 |
// -----------------------------------------------------------------------
// |<-->|<-->|<-->|<-------------------->|<----------------------------->|
//   0    @1   @2       请求包各大类              请求包各小类

//  @1：压缩标志
//  @2：JAVA程序

#define SSCOMM_BEGIN			0x0100

#define JAVADATA				0x2000		//JAVA程序的请求包

#define ENVIROMENT  			0x0100		//初始化				
#define NEWENVIROMENT	  		0x0101		//初始化包含拼音简称
#define BAKCENVIROMENT	  		0x0102		//初始化包含拼音简称返回
#define NEWENVIROMENT2	  		0x0103		//新版本初始化包(包含五档买卖盘)
#define BAKCENVIROMENT2	  		0x0104		//新版本初始化包返回(包含五档买卖盘)

#define PARTENVIROMENT	  		0x0105		//请求部分初始化数据
#define MONENVIROMENT  			0x0106		//监控初并发初始化数据				

#define RECONNECT				0x0010		//从新连接				
#define NEWMMPDATA				0x0020		//包含五档买卖盘的请求

#define TRACEDATA				0x0200		//所有的成交明细
#define STKTRACEDATA			0x0201		//个股成交明细
#define BIGTRACEDATA            0x0202      //大盘成交明细
#define HISMMPDATA		        0x0203      //历史买卖盘明细数据

#define NOWDATA					0x0300   	//报价表：当前的数据

#define CHANGECODELIST			0x03D0		//修改股票列表			

#define HISTRANOWDATA			0x0400   	//个股分析：HIS数据、11笔的TRACE数据，NOW数据
#define HISDATA					0x0401		//个股分析：HIS数据
#define BUYSELLDATA				0x0402		//个股分析：买卖力道
#define HISBUYSELLDATA          0x0403		//个股分析：HIS数据、买卖力道

#define EVERYTIMEDATA			0x0500		//主机实时发送的数据

#define BIGDATA					0x0600		//大盘数据
#define BIGDUOKONG				0x0601		//多空指标
#define BIGDATAADL				0x0602		//大盘ADL
#define BIGBUYSELL				0x0603		//大盘买卖力道

#define LEADDATA				0x0700		//领先指标

#define REPORTDATA				0x0800		//特别报导
#define	REPORTRISE				0x0801		//涨跌幅排名
#define	REPORTPRICE				0x0802		//成交价震幅排名
#define	REPORTVOLBI				0x0803		//成交量变化(量比)排名
#define	REPORTVOLUME			0x0804		//成交量排名
#define	REPORTMONEY				0x0808		//资金流向排名
#define REPORTCOMM				0x0809		//买卖量差(委比)排名
#define REPORTTOTAL				0x080A		//综合排名

#define	RT_RISE					0x0001		//涨幅排名
#define	RT_FALL					0x0002		//跌幅排名
#define	RT_5_RISE				0x0004		//5分钟涨幅排名
#define	RT_5_FALL				0x0008		//5分钟跌幅排名
#define RT_AHEAD_COMM			0x0010		//买卖量差(委比)正序排名
#define RT_AFTER_COMM			0x0020		//买卖量差(委比)倒序排名
#define	RT_AHEAD_PRICE			0x0040		//成交价震幅正序排名
#define	RT_AHEAD_VOLBI			0x0080		//成交量变化(量比)正序排名
#define	RT_AHEAD_MONEY			0x0100		//资金流向正序排名

#define	RT_AFTER_PRICE			0x0200		//成交价震幅倒序排名
#define	RT_AFTER_VOLBI			0x0400		//成交量变化(量比)倒序排名
#define	RT_AHEAD_VOLUME			0x0800		//成交量正序排名
#define	RT_AFTER_VOLUME			0x1000		//成交量倒序排名
#define	RT_AFTER_MONEY			0x2000		//资金流向倒序排名

#define DAY						0x0010		//分析周期：日
#define HISDAY					0x0020		//分析周期：日
#define MINUTE5					0x0030		//分析周期：5分钟
#define MINUTE15				0x0040		//分析周期：15分钟
#define MINUTE30				0x0050		//分析周期：30分钟
#define MINUTE60				0x0060		//分析周期：60分钟
#define MINUTE120				0x0070		//分析周期：120分钟
#define WEEK					0x0080		//分析周期：周
#define MONTH					0x0090		//分析周期：月

#define ONLYKDATAFIRST			0x0001		//只传K线数据第一次
#define ONLYKDATANEXT			0x0002		//只传K线数据下一次
#define HISKDATAFIRST			0x0003		//K线, HIS数据第一次

#define DAYDATA					0x0900		//日线数据
#define ONLYDAYDATAFIRST		0x0911		//只传日线数据第一次
#define ONLYDAYDATANEXT			0x0912		//只传日线数据下一次
#define HISDAYDATAFIRST			0x0920		//日线, HIS数据第一次

#define TEXTDATA				0x0B00		//文本信息
#define SHATEXTDATA				0x0B01		//上海证交所信息
#define SZNTEXTDATA				0x0B02		//深圳证交所信息
#define QLTEXTDATA				0x0B03		//乾隆信息
#define QSTEXTDATA				0x0B04		//券商信息
#define ZLTEXTDATA				0x0B05		//个股资料
#define QTTEXTDATA				0x0B06		//其他资料
#define JJTEXTDATA				0x0B07		//紧急公告
#define CYTEXTDATA				0x0B08		//创业板市场公告信息

#define PROMPTDATA              0x0C00      //提示信息
#define SCROLLTEXT              0x0C01      //滚动的提示信息
#define ADDRESSLIST             0x0C02      //优化的主站地址表

#define DISKDATA				0x0C10		//用户端传给DISK的数据结构
#define WRITEDATA				0x0C11		//用户端接收到主站数据后，传给DISK的数据结构
#define ASKDATA					0x0C12		//用户端向DISK请求数据
#define PREASKDATA				0x0C13		//在有主站连接的情况下, 用户端向DISK请求数据

#define SERVERINFO              0x0CC0      //主站信息
#define TEXTUPDATEINFO          0x0CC1      //主站资讯更新信息
#define SERVERINFO2             0x0CC2      //新主站信息(包含五档买卖盘)

#define CHANGEPWD	            0x0CD0      //修改密码

#define CHATLOGIN				0x0CE0		//聊天登录
#define CHAT					0x0CE1		//聊天
#define CHATLOGOUT				0x0CE2		//聊天退出

#define MESSAGEINFO				0x0CF0		//主站信息源信息

#define MULTISTOCKHISDATA		0x0D00		//多股同列, 大盘分类
#define CHANGEBIGINFO			0x0E00		//更换大盘显示信息
#define HISTEND					0x0F00		//历史分时图

#define FINANCEDATA				0x1000		//财经资料数据
#define CHUQUANDATA				0x1001		//除权数据

#define VOLUMEDATA				0x1100		//历史明细成交量数据
#define HISTRACE				0x1200		//历史成交明细数据
#define TOTALDATA				0x1300		//当日全部实时数据

#define DEBTDATA				0x1400		//国债利息数据

#define SSCOMM_END				0x7FFF		//

#define SERVER_DISCONNECT		0x8001		//主站端主动断开，不允许用户端继续自动重新连接

#define COMPASKDATA				SSCOMM_END	//复合请求包

#define AK_CHANGEALL			0x0000		//请求数据完全改变股票列表，并删除所有组。
#define AK_CHANGE				0xE000		//请求数据完全改变某组的股票列表		
#define AK_NOTCHANGE			0xC000		//请求数据不改变某组的股票列表			
#define AK_ADD					0xA000		//请求数据增加股某组的票列表			
#define AK_DELETE				0x8000		//请求数据删除股某组的票列表			
#define AK_UPDATE				0x6000		//请求数据修改股某组的票列表			

#define RE_INITDATA				0xFF		//重新发送初始化数据					

#define	NRT_RISE				0x0001		//涨跌幅排名
#define NRT_COMM				0x0002		//买卖量差(委比)排名
#define	NRT_PRICE				0x0003		//成交价震幅排名
#define	NRT_VOLBI				0x0004		//成交量变化(量比)排名
#define	NRT_MONEY				0x0005		//资金流向(成交金额)排名
#define	NRT_VOLUME				0x0006		//成交量排名

/////////////////////////////////////////////////////////////////////////////
//用户请求数据包
struct AskData
{
	unsigned short	m_nType;	//请求类型
	short		m_nIndex;      //请求索引,高八位为请求数据对股票列表的操作
						       //其中高三位为操作类型，低五位为所操作的股票组。
	short   	m_nSize;       //请求证券总数，小于零时，其绝对值代表后面的字节数
	CodeInfo	m_pCode[1];    //证券信息
};

//复合请求数据包
struct CompAskData
{
	unsigned short	m_nType;		//请求类型 = COMPASKDATA
	short			m_nAsk;			//请求数据包的个数
	short			m_nLength[1];	//每个请求数据包的长度，共有 m_nAsk 个
	//AskData		m_pAskData;		//各请求数据包，按长度的顺序排列
};

/////////////////////////////////////////////////////////////////////////////
//主机数据处理数据结构

//主机发送数据的数据头
struct DataHead
{
	unsigned short	m_nType;       //请求类型，与请求数据包一致
	short	m_nIndex;      //请求索引，与请求数据包一致
	long	m_lSZNewPrice;	//深证指数最新价
	long	m_lSZTotal;     //深证指数总手
	long	m_fSZAvgPrice;  //深证指数成交金额
	long	m_lSHNewPrice;  //上证指数最新价
	long	m_lSHTotal;     //上证指数总手
	long	m_fSHAvgPrice;  //上证指数成交金额
};

//各股票其他数据
struct StockOtherData
{
   short m_nTime;		//现在时间
   long  m_lCurrent;    //现在总手
   long  m_lOutside;    //外盘
   long  m_lInside;     //内盘
};

/////////////////////////////////////////////////////////////////////////////
//用户各状态数据结构

//初始化数据
struct InitAskData				//初始化请求包
{
	unsigned short	m_nType;	//请求类型
	short		m_nIndex;   //请求索引,高八位为请求数据对股票列表的操作
						    //其中高三位为操作类型，低五位为所操作的股票组。
	short   	m_nSize;    //请求证券总数，小于零时，其绝对值代表后面的字节数
	long		m_lDate;	//用户端数据的日期
};

struct StockInitInfo
{
	char		m_ch1;
	char		m_cStockName[8];
	CodeInfo	m_ciStockCode;
	long		m_lPrevClose;
	long		m_l5DayVol;
	char		m_cPyjc[4];
};
struct  InitialData
{
	DataHead		m_dhHead;
	long			m_lNowTime;
	BourseInfo		m_biSZInfo;
	BourseInfo		m_biSHInfo;
	StockInitInfo	m_pstInfo[1];	
};

struct  PartInitialData
{
	DataHead		m_dhHead;
	short			m_nSize;		//返回的股票个数
	StockInitInfo	m_pstInfo[1];	
};

//个股分析
struct StockNewTolData
{
  long	m_lNewPrice;
  long	m_lTotal;
};
struct StockBuySellData
{
  long	m_lBuyCount;
  long	m_lSellCount;
};

struct StockNewBuySellData
{
  long	m_lNewPrice;
  long	m_lTotal;
  long	m_lBuyCount;
  long	m_lSellCount;
};

struct StockNewTolADLData
{
  long	m_lNewPrice;
  long	m_lTotal;
  long  m_lADL;
};

struct HisTraNowData
{
	DataHead			m_dhHead;
	short				m_nHisLen;
	StockTraceData		m_traData[11];	
	StockOtherData		m_othData;
	StockNowData		m_nowData;	
	StockNewTolData		m_pHisData[1];
};

struct BuySellData
{
	DataHead			m_dhHead;
	short				m_nHisLen;
 	StockBuySellData	m_pHisData[1];
};

struct NewBuySellData
{
	DataHead			m_dhHead;
	short				m_nHisLen;
	StockTraceData		m_traData[11];	
	StockOtherData		m_othData;
	StockNowData		m_nowData;	
	StockNewBuySellData	m_pHisData[1];
};
//报价表
struct SendNowData
{
	short				m_nIndex;	//证券索引值
	long				m_lCurrent;
	StockNowDataBase	m_nowData;
};

struct NowData
{
	DataHead		m_dhHead;
	short			m_nSize;
	SendNowData		m_pnowData[1];		
};  

//成交明细
//个股成交明细
struct TraceData
{
	DataHead		m_dhHead;
	short			m_nSize;
	StockTraceData	m_traData[1];
};

//个股历史买卖盘明细
struct HisBuySellTrace
{
	DataHead			m_dhHead;
	short				m_nSize;
	StockHisBuySellData	m_traData[1];
};

struct StockNewTolRiseData
{
	long	m_lNewPrice;
	unsigned long	m_lTotal;
	unsigned long	m_fAvgPrice;
	short	m_nRiseCount;
	short	m_nFallCount;
};

//大盘成交明细
struct BigTraceData
{
	DataHead			m_dhHead;
	short				m_nSize;
	StockNewTolRiseData	m_ntrData[1];
};

//多股同列, 大盘分类
struct MultiStockHisData
{
	DataHead			m_dhHead;
	short 				m_nIndex;
	short				m_nHisLen;
	StockOtherData		m_othData;
	StockNowDataBase	m_nowData;	
	StockNewTolData		m_pHisData[1];
};


//主机实时发送的数据

struct StockData
{
	short			m_nIndex;
	StockOtherData	m_othData;
	union
	{
		StockNowData	m_nowData;
		IndexNowData 	m_indData;
	};	
};

struct EverytimeData
{
	DataHead	m_dhHead;
	short		m_nSize;
	StockData	m_pstData[1];
};
//大盘分析
struct BigData
{
	DataHead			m_dhHead;
	long				m_lANewPrice;	//A股现价
	long				m_lBNewPrice;	//B股现价
	IndexNowDataBase	m_indData;		//上证30或深证指数NOW数据
	short				m_nHisLen;
	StockNewTolData		m_pHisData[1];
};
//大盘ADL
struct BigDataADL
{
	DataHead			m_dhHead;
	long				m_lANewPrice;	//A股现价
	long				m_lBNewPrice;	//B股现价
	IndexNowDataBase	m_indData;		//上证30或深证指数NOW数据
	short				m_nHisLen;
	StockNewTolADLData	m_pHisData[1];
};
//大盘买卖力道
struct BigDataBuySell
{
	DataHead			m_dhHead;
	long				m_lANewPrice;	//A股现价
	long				m_lBNewPrice;	//B股现价
	IndexNowDataBase	m_indData;		//上证30或深证指数NOW数据
	short				m_nHisLen;
	StockNewBuySellData	m_pHisData[1];
};
//领先指标
struct StockLeadData
{
  long	m_lNewPrice;
  long	m_lTotal;
  short	m_nLead;
  short	m_nRiseTrend;
  short	m_nFallTrend;
};

struct LeadData
{
	DataHead			m_dhHead;
	IndexNowDataBase	m_indData;
	short				m_nHisLen;
	StockLeadData		m_pHisData[1];
};

struct SendDebtsData	//国债利息数据
{
	DataHead		m_dhHead;
	short			m_nDebtSize;	//结构 StockDebt2 的长度
	unsigned long	m_lSize;		//代码个数
	StockDebt2		m_sdDebt[1];
};

//多空指标
struct BigDataDuoKong
{
	DataHead			m_dhHead;
	long				m_lANewPrice;	//A股现价
	long				m_lBNewPrice;	//B股现价
	IndexNowDataBase	m_indData;		//上证30或深证指数NOW数据
	short				m_nHisLen;
	StockLeadData		m_pHisData[1];
};

//更换大盘显示信息: 返回已更换的大盘代码
struct ChangeBigInfo
{
	DataHead		m_dhHead;
	CodeInfo		m_ciStockCode;
};
//特别报导
struct SendReportData
{
	CodeInfo			m_ciStockCode;
	long				m_lCurrent;
	StockNowDataBase	m_nowData;
};

struct ReportData
{
	DataHead		m_dhHead;
	short			m_nTime;
	short			m_nSize;
	SendReportData	m_prptData[1];		
};  
//用户所发请求包，结构同ASKDATA但内容不同，可视为联合

/*struct AskData
{
	short		m_nType;
	short		m_nIndex;
	short   	m_nSize;  小于零
	char		m_ch1;
	short		m_nFirst;  //起始名次, 从零开始
	short		m_nEnd;		//总共多少名.
	short		m_nNo;
};*/


//特别报导之综合排名
struct SendReportTotalData
{
	CodeInfo	m_ciStockCode;
	long		m_lNewPrice;
	long		m_lValue;
};

struct ReportTotalData
{
	DataHead				m_dhHead;
	long					m_lType;
	short					m_nTime;
	short					m_nSize;
	SendReportTotalData		m_prptData[1];		
};  
//用户所发请求包，结构同ASKDATA但内容不同，可视为联合
/*
struct AskData
{
	short		m_nType;
	short		m_nIndex;
	short   	m_nSize;    小于零:类型总数
	char		m_ch1;
	short		m_nFirst;  //总共多少名.
	long		m_lType;  //排名类型掩码
};
*/

//日线数据
//用户所发请求包，结构同ASKDATA但内容不同，可视为联合
/*
struct AskData
{
	short		m_nType;
	short		m_nIndex;
	short   	m_nSize; // 小于零,指所传的天数
	CodeInfo	m_pCode[1];
};
*/

//只传日线数据

struct StockCompDayData
{
	long	m_lDate;		//year-month-day ,example: 19960616
	long	m_lOpenPrice;
	long	m_lMaxPrice;	//
	long	m_lMinPrice;	//
	long	m_lClosePrice;	//
	long	m_lTotal;
};

struct StockCompDayDataEx : public StockCompDayData
{
	long	m_lMoney;		//成交金额
};

struct OnlyDayData
{
	DataHead			m_dhHead;
	short				m_nSize;
	StockCompDayData	m_sdData[1];
};

//日线, HIS数据第一次
//股票类
struct HisDayData
{
	DataHead			m_dhHead;
	long				m_lCurrent;
	StockTraceData		m_traData[11];	
	StockNowData		m_nowData;	
	short				m_nHisLen;
	short				m_nDayLen;
 	StockNewTolData		m_pHisData[1];
	//StockCompDayData	m_sdData[1];
};
//指数类
struct IndHisDayData
{
	DataHead			m_dhHead;
	long				m_lANewPrice;	//A股现价
	long				m_lBNewPrice;	//B股现价
	IndexNowDataBase	m_indData;		//上证30或深证指数NOW数据
	short				m_nDayLen;
	StockCompDayData	m_sdData[1];
};
            
//分钟数据
//数据类型同日线数据 

//文本信息
struct TextData
{
	DataHead			m_dhHead;
 	unsigned long		m_nSize;
 	char				m_cData[1];
};
//用户所发请求包，结构同ASKDATA但内容不同，可视为联合
/*
struct AskData
{
	short		m_nType;
	short		m_nIndex;
	short   	m_nSize = 0;
	char		m_cName[1];
};
*/
//提示信息
//数据结构同文本信息

//HISTEND  历史分时图
struct HistoryTendData
{
	DataHead			m_dhHead;
	StockHistoryTend	m_shTend;
};

struct TendAskData
{
	short		m_nType;
	short		m_nIndex;
	short   	m_nSize;	//小于零，后续包的长度
	CodeInfo	m_pCode;  //证券信息
	long		m_lDate;  //请求日期
};

//SERVERINFO  主站信息
#define SI_JJTEXT	0x0001		// 有紧急公告
#define SI_HTTP		0x0002		// 有WEB服务
#define SI_CHAT		0x0004		// 有聊天室
struct ServerInfo
{
	char	m_pName[32];
	char	m_pWebPort[5];
	char	m_pChatPort[5];
	long	m_lTotalCount;
	long	m_lToDayCount;
	long	m_lNowCount;
	long	m_lOtherInfo;
	long	m_lMaxOnline;			//今日最大在线
};

struct ServerInfoData
{
	DataHead	m_dhHead;
	ServerInfo	m_sInfo;
};


struct TextUpdateInfo
{
	long        m_lshnews;
	long        m_lsznews;
	long        m_lqsxx1;
	long        m_lqsxx2;
	long        m_ljrxx;
	long        m_lcybxx;
	long        m_lshbase;  
	long        m_lszbase;  
	char        m_reserved[48];
};

struct TextUpdateInfoData
{
	DataHead	    m_dhHead;
	TextUpdateInfo	m_sInfo;
};

//FINANCEDATA  财经资料数据
struct SendStockFinanceData
{
	DataHead	m_dhHead;
	short		m_nSize;				//数据总数
	long		m_lText;				//文本数据长度
	StockFinanceData	m_sfData[1];	//
	//char				m_cTextData[1];	//文本数据
};
//请求包
struct FinanceAskData
{
	unsigned short	m_nType;		//请求类型 = 0x1000
	short			m_nIndex;		//请求索引
	short			m_nSize;		//小于零，其绝对值代表后面的字节数
	long			m_lBeginDate;	//起始日期	
	long			m_lEndDate;		//终止日期	
	short			m_nFinace;		//财经资料数据类型
	short			m_nCode;		//证券总数
	CodeInfo		m_pCode[1];		//证券信息
};
//如果请求多种数据类型，可以用复合请求包

//CHUQUANDATA 除权数据
//除权后价格 = 除权前价格 * m_fMulit + m_fAdd
struct ChuQuanData
{
	long	m_lDate;		//除权日
	double	m_fMulit;		//相乘的数据
	double	m_fAdd;			//相加的数据
	double	m_fSGBL;		//送股比率
	double	m_fPGBL;		//配股比率
	double	m_fPGJ;			//配股价
	double	m_fXJHL;		//现金红利
};

struct SendChuQuanData
{
	DataHead	m_dhHead;
	short		m_nSize;		//除权数据的个数
	ChuQuanData	m_cqData[1];
};


//当日全部实时数据 TOTALDATA
struct SendMarketTotalData
{
	DataHead		m_dhHead;
	MarketTotalData	m_mtData;
};

//用户端传给DISK的数据结构(包括接收到的主站数据) WRITEDATA  ##
struct LocalAskData
{
	short	m_nType;		//=WRITEDATA ASKDATA PREASKDATA
	long	m_lDate;		//日期
	long	m_lSize;		//收到主站数据的长度
	void*	m_pBuffer;		//数据缓冲区指针
	long	m_lTrans;		//已传输的数据长度
};

//扩展的数据类型，暂时不用

#define WM_STOCKINITINFO	WM_USER + 30
//wParam：不用
//lParam: StockInitInfo 结构指针
/////////////////////////////////////////////////////////////////////////////
//旧版本数据结构
struct HisTraNowDataOld
{
	DataHead			m_dhHead;
	short				m_nHisLen;
	StockTraceData		m_traData[11];	
	StockOtherData		m_othData;
	StockNowDataBase	m_nowData;	
	StockNewTolData		m_pHisData[1];
};

struct NewBuySellDataOld
{
	DataHead			m_dhHead;
	short				m_nHisLen;
	StockTraceData		m_traData[11];	
	StockOtherData		m_othData;
	StockNowDataBase	m_nowData;	
	StockNewBuySellData	m_pHisData[1];
};

//主机实时发送的数据
struct StockDataOld
{
	short			m_nIndex;
	StockOtherData	m_othData;
	union
	{
		StockNowDataBase	m_nowData;
		IndexNowDataBase 	m_indData;
	};	
};

struct EverytimeDataOld
{
	DataHead		m_dhHead;
	short			m_nSize;
	StockDataOld	m_pstData[1];
};

//日线, HIS数据第一次
//股票类
struct HisDayDataOld
{
	DataHead			m_dhHead;
	long				m_lCurrent;
	StockTraceData		m_traData[11];	
	StockNowDataBase	m_nowData;	
	short				m_nHisLen;
	short				m_nDayLen;
 	StockNewTolData		m_pHisData[1];
	//StockCompDayData	m_sdData[1];
};

struct QXSMData
{
	long		tmDate;
	void*		m_pTextQXSM;
};

struct GBData
{
	long		tmDate;
	double		lfGBValue;
};

struct tagQXSM
{
	DataHead	m_dhHead;
	DWORD		m_dwTypeID;
	WORD		m_wPeriod;
	long		m_nSize;
	QXSMData	m_pQXSMData[1];
};

///////////////////////////////////////////////////////////////////////////////////////////
#pragma pack()
#endif

