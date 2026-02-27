//phcomm.h  -- data struct for panhou
#ifndef INC_PHCOMM_H
#define INC_PHCOMM_H
#include "struct3.h"

#pragma	pack(1)
#define PHCOMM_FLAGOLD		0xdfff
#define PHCOMM_FLAG			0xdffe

#define PH_REPLY			0x8000		//应答
#define PH_ASK				0x4000		//请求
#define PH_ZIP				0x2000		//压缩数据
#define PH_HTML				0x1000		//超文本

//盘后数据类型
#define	PH_DAYDATA				0x0100		//日线数据
#define PH_DAY					0x0010		//分析周期：日
#define PH_HISDAY				0x0020		//分析周期：日
#define PH_MINUTE5				0x0030		//分析周期：5分钟
#define PH_MINUTE15				0x0040		//分析周期：15分钟
#define PH_MINUTE30				0x0050		//分析周期：30分钟
#define PH_MINUTE60				0x0060		//分析周期：60分钟
#define PH_MINUTE120			0x0070		//分析周期：120分钟
#define PH_WEEK					0x0080		//分析周期：周
#define PH_MONTH				0x0090		//分析周期：月

#define PH_HISTEND				0x0200			//历史分时数据

#define PH_TEXTDATA				0x0300			//文本信息
#define PH_SHATEXTDATA			0x0301			//上海证交所信息
#define PH_SZNTEXTDATA			0x0302			//深圳证交所信息
#define PH_QLTEXTDATA			0x0303			//乾隆信息
#define PH_QSTEXTDATA			0x0304			//券商信息
#define PH_ZLTEXTDATA			0x0305			//个股资料
#define PH_QTTEXTDATA			0x0306			//其他资料

#define PH_TOTALDATA			0x0400			//当日全部实时行情数据
												//底八位指定交易所
#define PH_NEWTEXTDATA			0x0500			//新版文本信息
												//底八位指定信息类型
#define PH_VOLUMEDATA			0x0600			//历史明细成交量数据
#define PH_HISTRACE				0x0700			//历史成交明细数据结构
#define	PH_NEWPROGRAM			0x0800			//新程序

#define PH_START				0x0900			//盘后数据发送开始
#define PH_END					0x0A00			//盘后数据发送结束
#define PH_LENGTH				0x0B00			//盘后数据发送总长度
#define PH_NEWLENGTH			0x0B01			//新版盘后数据发送总长度(带断点续传信息)
#define PH_STOP					0x0C00			//终止发送盘后数据

#define PH_RETRANS				0x0D00			//断点续传

//盘后数据头
struct CPanHouHead
{
	unsigned short	m_nFlag;
	unsigned short	m_nType;
	unsigned long	m_lId;
	CPanHouHead()
	{
		memset(this,'\0',sizeof(CPanHouHead));
		m_nFlag = (unsigned short)PHCOMM_FLAG;
		m_nType = PH_ASK;
	}
};

//盘后数据请求数据包
struct CPHSingleRequest
{
	unsigned short	m_nDataType;		//数据类型
	long			m_lBeginDate;       //起始日期（含）
	long			m_lEndDate;         //终止日期（含）
	short			m_nCode;			//请求证券总数
	CodeInfo		m_ciStockCode[1];   //证券代码（可含统配符*和？）
};

struct CPHRequest
{
	CPanHouHead			m_phHead;
	short				m_nSize;
	CPHSingleRequest	m_phRequest[1];	
};

//断点续传请求包
struct CPHSingleReTrans
{
	short	m_nSize;			//数据包长度
	long	m_lTransed;			//已传输字节数
	long	m_lLength;			//数据总长度
	short	m_nHeadLen;			//数据包包头长度
	char	m_szBuffer[1];		//数据(包头和文件名)
	
	CPHSingleReTrans()
	{
		memset(this, 0, sizeof(CPHSingleReTrans));
	}
};

struct CPHReTrans
{
	CPanHouHead			m_phHead;
	short				m_nSize;
	CPHSingleReTrans	m_phRequest[1];	
};

//盘后数据应答数据包
struct CPHLengthData
{
	CPanHouHead			m_phHead;
	long				m_lTotalSize;
	long				m_lTotalTime;
	short				m_nSize;
	CPHSingleReTrans	m_rtInfo[1];
};


//日线数据,5分钟K线数据
//历史明细成交量数据
//历史成交明细数据结构
struct CPHSingleDayData
{
	CodeInfo	m_ciStockCode;
	short		m_nSize;
	StockDay	m_sdData[1];
	//StockStatVolumeData	m_sdData[1];
	//StockHistoryTraceData	m_sdData[1];
};

struct CPHReplyDayData
{
	CPanHouHead			m_phHead;
	short				m_nCode;
	CPHSingleDayData	m_phDayData[1];
};

//历史分时数据
struct CPHSingleTendData
{
	CodeInfo			m_ciStockCode;
	short				m_nSize;
	StockHistoryTend	m_shData[1];
};

struct CPHReplyTendData
{
	CPanHouHead			m_phHead;
	short				m_nCode;
	CPHSingleTendData	m_phTendData[1];
};

//个股基本资料
//新闻
struct CFormatTextData
{
	CodeInfo	m_ciStockCode;
	short		m_nType;
	long		m_lDate;
	long		m_lSize;
	char		m_cData[1];
};

struct CPHReplyTextData
{
	CPanHouHead			m_phHead;
	short				m_nSize;
	CFormatTextData		m_phTextData[1];
};

//新版下载文本信息
#define PH_TEXTHEAD		5
//请求包前 PH_TEXTHEAD 个 CodeInfo 结构存放信息源名称，不代表实际的股票代码。
struct CPHReplyNewTextData
{
	CPanHouHead			m_phHead;
	MessageInfoTransfer	m_miMessage;
};

//新程序

//安装目录
#define PH_PROGRAM_PATH_CURRENT			0		//当前可执行程序所在的目录
#define PH_PROGRAM_PATH_WINDOWS			1		//WINDOWS目录
#define PH_PROGRAM_PATH_SYSTEM			2		//系统目录

//操作
#define PH_PROGRAM_OPERATOR_OVERLAP		0		//覆盖
#define PH_PROGRAM_OPERATOR_UPDATE		1		//更新

//请求包中，每个CodeInfo中放一个程序的版本号
struct CPHReplyProgramData
{
	CPanHouHead	m_phHead;
	short		m_nInstallPath;			//安装目录
	short		m_nOperator;			//操作
	char		m_szFileName[64];		//文件名，可以包含子目录。	
	char		m_szReserved[64];		//保留
	long        m_lSize;				//程序数据的长度
	char        m_cText[1];				//程序数据
};

//当日全部实时行情数据
struct CPHReplyTotalData
{
	CPanHouHead		m_phHead;
	MarketTotalData	m_mtData;
};

//数据下载信息结构
#define PHX_DELETE_HEAD			0x0001
#define PHX_DELETE_FILE			0x0002
#define PHX_ERROR_MSG			0x0004

struct CPHXiazaiInfo
{
	CPanHouHead*	m_pHead;
	int				m_nHeadLen;
	long			m_lTransed;
	short			m_nStatus;
	CString			m_strFileName;
	CPHXiazaiInfo()
	{
		m_pHead = NULL;
		m_nHeadLen = 0;
		m_lTransed = 0;
		m_nStatus  = PHX_DELETE_HEAD;
	}
	~CPHXiazaiInfo()
	{
		if(m_pHead != NULL && (m_nStatus & PHX_DELETE_HEAD))
		{
			delete m_pHead;
		}
	}
};

#pragma pack()
#endif
