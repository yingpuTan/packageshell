//twcomm.h  -- data struct for data file
#ifndef INC_TWCOMM_H
#define INC_TWCOMM_H
#pragma	pack(1)
#include "struct3.h"

#define WM_TW_DATA   (WM_USER + 1112)		//

#define TWCOMM_FLAG			0xcfff

#define TW_NOWDATA			0x0010			//实时数据
#define TW_MINDATA			0x0020			//分时数据
#define TW_DAYDATA			0x0030			//日线数据
#define TW_TEXTDATA			0x0040			//文本数据
#define TW_FINADATA			0x0050			//财经数据

//图文通讯数据包头
struct TWCommHead
{
	unsigned short	m_nFlag;		//标记
	unsigned short	m_nType;		//数据类型
	unsigned long	m_lSize;		//数据包总长度
	TWCommHead()
	{
		memset(this, 0, sizeof(TWCommHead));
		m_nFlag = TWCOMM_FLAG;
	}
};

//实时数据	TW_NOWDATA
struct SendTwNowData
{
	TWCommHead	m_twHead;			//包头
	long		m_lDate;			//日期 19990814
	short		m_nCount;			//数据个数
	FileNowData	m_fnNowData[1];		//数据
};

//分时数据	TW_MINDATA
struct SendTwMinuteData
{
	TWCommHead			m_twHead;			//包头
	long				m_lDate;			//日期 19990814
	CodeInfo			m_ciInfo;			//证券代码
	short				m_nCount;			//数据个数
	StockHistoryData	m_stHis[1];			//数据
};

//日线数据 TW_DAYDATA
struct SendTwDayData
{
	TWCommHead		m_twHead;			//包头
	CodeInfo		m_ciInfo;			//证券代码
	short			m_nCount;			//数据个数
	StockDay		m_sdData[1];		//数据
};

//文本数据 TW_TEXTDATA
struct SendTwTextData
{
	TWCommHead			m_twHead;			//包头
	MessageInfoTransfer	m_miInfo;			//文本数据
};

//财经数据 TW_FINADATA
struct SendTwFinanceData
{
	TWCommHead			m_twHead;			//包头
	short				m_nCount;			//数据个数
	StockFinanceData	m_sfData[1];		//财经数据
	//char				m_cBuffer[1];		//文字型财经数据
};

#pragma pack()
#endif
