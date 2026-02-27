#ifndef INC_ZMCOMM_H
#define INC_ZMCOMM_H

#include "struct3.h"

#pragma	pack(1)

#define ZMCOMM_FLAG			0xefff

#define ZM_REPLY			0x8000		//应答
#define ZM_MANUAL			0x4000		//手动的
#define ZM_LOCAL			0x2000		//本地的

#define ZM_INITDATAOLD		0x0001		//初始化

#define ZM_START			0x0002		//启动转码
#define ZM_STOP				0x0003		//停止转码

#define ZM_PRICES			0x0004		//传输实时数据
#define ZM_NEWS				0x0005		//传输实时新闻

#define ZM_PROMPT			0x0006      //提示信息
#define ZM_PANHOU			0x0007		//盘后作业

#define ZM_CYNEWS			0x0008		//传输实时创业板市场公告信息

#define ZM_FILESEND			0x0010		//文件传输
#define ZM_FILESEND2		0x0011		//新文件传输

#define ZM_VERSION		    0x0012		//传递接收端的版本信息

#define ZM_SENDFILE_QSXX1	0x01		//券商信息1
#define ZM_SENDFILE_QSXX2	0x02		//券商信息2
#define ZM_SENDFILE_QSZL	0x04		//券商资料
#define ZM_SENDFILE_SHBASE	0x08		//上海上市公司财务资料
#define ZM_SENDFILE_SZBASE	0x10		//深圳上市公司财务资料

#define ZM_MINUTEDATA		0x0020		//图文分钟数据

#define ZM_INITDATA2		0x0030		//
#define ZM_DISCONNECT		0x0040		// 远程大户室用

#define ZM_INITDATA			0x0050		//初始化

#define ZM_CLOSEDATE		0x0060		//传递停盘日期

#define ZM_DEBTDATA			0x0070		//传递国债利息数据

#define ZM_CORRUPT			0x0080		//读数据发现错误

#define ZM_FILE_QSXX		0x01		//券商信息
#define ZM_FILE_BASE		0x02		//上市公司财务资料
#define ZM_FILE_ZLXX		0x03		//券商自定义资料

#define ZT_Ahead			0x10
#define ZT_After			0x20

#define ZT_Start			0x01
#define ZT_Stop				0x02

//与图文卡通讯消息
#define WM_TW_DATA   (WM_USER + 1112)

//转码请求包
struct CZMRequest
{
	unsigned short	m_nFlag;
	unsigned short	m_nType;
	unsigned long	m_nId;
  	unsigned char	m_cSetCode;
	
	CZMRequest()
	{
		memset(this,'\0',sizeof(CZMRequest));
		m_nFlag = (unsigned short)ZMCOMM_FLAG;
		m_nType = 0;
	}
};

//应答数据头
struct CZMReplyHead
{
	unsigned short	m_nFlag;
	unsigned short	m_nType;
	unsigned long	m_nId;
  	unsigned char	m_cSetCode;
 
	CZMReplyHead()
	{
		memset(this,'\0',sizeof(CZMReplyHead));
		m_nFlag = (unsigned short)ZMCOMM_FLAG;
		m_nType = ZM_REPLY;
	}
};

//初始化

/////////////////////////////////////////////////////////////////////////////
//旧版本数据结构
#ifdef SUPPORT_OLD
struct ZMInitialDataOld
{
	CZMReplyHead	m_dhHead;
	time_t			m_lNowTime;
	BourseInfo		m_biInfo;
	FileNowDataOld	m_pstInfo[1];	
};
#endif

struct ZMInitialData
{
	CZMReplyHead	m_dhHead;
	time_t			m_lNowTime;
	BourseInfo		m_biInfo;
	FileNowData		m_pstInfo[1];	
};

//传输实时数据
#define	ZD_PrevClose		0x00000001
#define	ZD_Open				0x00000002			//1
#define	ZD_MaxPrice			0x00000004			//2
#define	ZD_MinPrice			0x00000008			//3
#define	ZD_NewPrice			0x00000010			//4
#define	ZD_Total			0x00000020			//5
#define	ZD_AvgPrice			0x00000040			//6  成交额(单位:元)

#define	ZD_BuyPrice1		0x00000080			//7
#define	ZD_BuyCount1		0x00000100			//8
#define	ZD_BuyPrice2		0x00000200			//9
#define	ZD_BuyCount2		0x00000400			//10
#define	ZD_BuyPrice3		0x00000800			//11
#define	ZD_BuyCount3		0x00001000			//12
#define	ZD_SellPrice1		0x00002000			//13
#define	ZD_SellCount1		0x00004000			//14
#define	ZD_SellPrice2		0x00008000			//15
#define	ZD_SellCount2		0x00010000			//16
#define	ZD_SellPrice3		0x00020000			//17
#define	ZD_SellCount3		0x00040000			//18

#define	ZD_BuyPrice4		0x00080000			//19
#define	ZD_BuyCount4		0x00100000			//20
#define	ZD_BuyPrice5		0x00200000			//21
#define	ZD_BuyCount5		0x00400000			//22

#define	ZD_SellPrice4		0x00800000			//23
#define	ZD_SellCount4		0x01000000			//24
#define	ZD_SellPrice5		0x02000000			//25
#define	ZD_SellCount5		0x04000000			//26

struct ZMStockNowData
{
  unsigned long m_lPrevClose;
  unsigned long m_lOpen;			//1
  unsigned long m_lMaxPrice;		//2
  unsigned long	m_lMinPrice;		//3
  unsigned long	m_lNewPrice;		//4
  unsigned long	m_lTotal;			//5
  unsigned long	m_fAvgPrice;		//6  成交额(单位:百元)

  unsigned long	m_lBuyPrice1;		//7
  unsigned long	m_lBuyCount1;		//8
  unsigned long	m_lBuyPrice2;		//9
  unsigned long	m_lBuyCount2;		//10
  unsigned long	m_lBuyPrice3;		//11
  unsigned long	m_lBuyCount3;		//12
  unsigned long	m_lSellPrice1;		//13
  unsigned long	m_lSellCount1;		//14
  unsigned long	m_lSellPrice2;		//15
  unsigned long	m_lSellCount2;		//16
  unsigned long	m_lSellPrice3;		//17
  unsigned long	m_lSellCount3;		//18

  unsigned long	m_lBuyPrice4;		//19
  unsigned long	m_lBuyCount4;		//20
  unsigned long	m_lBuyPrice5;		//21
  unsigned long	m_lBuyCount5;		//22

  unsigned long	m_lSellPrice4;		//23
  unsigned long	m_lSellCount4;		//24
  unsigned long	m_lSellPrice5;		//25
  unsigned long	m_lSellCount5;		//26
};

struct ZMCompressedNowData
{
	CZMReplyHead	m_dhHead;
	CodeInfo		m_ciStockCode;
	unsigned long	m_lChangedData;
	unsigned long	m_lData[1];
};

//传输实时新闻
struct ZMNewsData
{
	CZMReplyHead	m_dhHead;
	unsigned long	m_lSize;
	char			m_cText[1];
};

struct ZMDebtsData			//传递国债利息数据
{
	CZMReplyHead	m_dhHead;
	short			m_nDebtSize;	//结构 StockDebt 的长度
	unsigned long	m_lSize;		//代码个数
	StockDebt		m_sdDebt[1];
};

//文件传输
struct ZMFileData
{
	CZMReplyHead	m_dhHead;
	unsigned char	m_cFileType;
	char			m_strFileName[32];
	unsigned long	m_lSize;
	char			m_cText[1];
};

struct ZMNewFileData
{
	CZMReplyHead		m_dhHead;
	MessageInfoTransfer	m_miInfo;
};

//传递停盘日期
struct ZMCloseData
{
	CZMReplyHead	m_dhHead;
	unsigned long	m_lDate;
};


//提示信息
//结构等同于实时新闻

//图文分钟数据
struct ZMMinuteData
{
	CZMReplyHead	m_dhHead;
	char			m_szCode[7];
	unsigned short  m_nCount;
	DWORD			m_nMask;
	struct 
	{
		time_t			m_nTime;
		ZMStockNowData  m_StockData;
	} m_MinData[1];
}; 
#pragma pack()

#endif
