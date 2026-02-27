//phcomm.h  -- data struct for panhou
#ifndef INC_PHCOMM_H
#define INC_PHCOMM_H

#include "struct3.h"

#pragma	pack(1)

#define PHCOMM_FLAG			0xdfff

#define PH_REPLY			0x8000		//应答
#define PH_ASK				0x4000		//请求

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
#define PH_CYTEXTDATA			0x0307			//创业板市场公告信息

#define	PH_NEWPROGRAM			0x0800			//新程序

#define PH_START				0x0900			//盘后数据发送开始
#define PH_END					0x0A00			//盘后数据发送结束
#define PH_LENGTH				0x0B00			//盘后数据发送总长度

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

//盘后数据应答数据包
//日线数据,5分钟K线数据
struct CPHLengthData
{
	CPanHouHead		m_phHead;
	long			m_lTotalSize;
	long			m_lTotalTime;
};


struct CPHSingleDayData
{
	CodeInfo	m_ciStockCode;
	short		m_nSize;
	StockDay	m_sdData[1];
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

//运行提示
/*
#define WM_RUNING_PROMPT	WM_USER + 999
struct CRuningPromptData
{
	char	m_strTitle[64];
	char	m_strContent[32];
	long	m_lTotalSize;
	long	m_lDone;
};
*/
#pragma pack()
#endif
