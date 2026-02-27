/////////////////////////////////////////////////////////////////////////////
//实时数据处理
#ifndef INC_NOWFILE_H
#define INC_NOWFILE_H

#include "struct3.h"
#include "fileobj.h"

/////////////////////////////////////////////////////////////////////////////
//交易所信息
class CBourseInfo : protected BourseInfo
{
public:
	CBourseInfo();
	CBourseInfo(BourseInfo* pInfo, short nTotal = -1);
	void BuildData(BourseInfo* pInfo, short nTotal = -1);

	short	GetMinuteFromOpen(char cCodeType);	//取从开盘到现在共多少分钟
	short	ChangeOMinuteToMMinute(char cCodeType, short nMinute);
			//距开盘的分钟数转换到距午夜的分钟数
	CTime	ChangeOMinuteToCTime(char cCodeType, short nMinute);
			//距开盘的分钟数转换到当前时间
	short	ChangeMMinuteToOMinute(char cCodeType, short nMinute);
			//距午夜的分钟数数转换到距开盘的分钟
	short	GetBourseTotalTime(char cCodeType);		//交易总分钟数
	short	GetStockBegin(char cCodeType);	  //某类股票的起始偏移量
	short	GetStockTotal(char cCodeType);	  //某类股票的总数
	short	GetTypeIndex(char cCodeType);	  //取某种股票的类型索引
	BOOL	IsHasType(char cCodeType);
	
	static CString	GetCodeTypeName(char cCodeType);	//取某种股票类型类型的名称
	
	long	GetStockOffsetInHistory(short nStockIndex);
				//索引为nStockIndex的股票在历史数据文件中的位置
	short	GetPriceUnit(char cCodeType);
	long	GetDate() { return m_lDate; }
	short	GetTypeCount() { return m_cType; }
	void	SetTime(long lCurTime = -1, char cType = -1);	//设置时间
	BOOL	CanDoPanhou(short nMinute);	//是否能做收盘作业
	BOOL	IsClosed();		//是否已收盘
	BOOL	IsToDay(long lDate) { return lDate == m_lDate ? TRUE : FALSE; }

	void	SetPanhouOK();		//标志收盘作业已完成
	BOOL	IsPanhouOK();		//收盘作业是否已完成
	
	static void ConvertBourseInfo(BourseInfo* pbiInfo);

	StockType* GetStockType(char cCodeType);
};

/////////////////////////////////////////////////////////////////////////////
//实时数据文件
class CNowDataFile : public CSupperFileObj
{
public:
	CNowDataFile();
	CNowDataFile(LPCTSTR lpszFileName, UINT nOpenFlags, char cVersion);

	virtual BOOL Open(LPCTSTR lpszFileName, UINT nOpenFlags, char cVersion);
	short ReadAllNowData(FileNowData* pData, short nCode);
	BOOL  ReadData(FileNowData* pData, short nIndex);
	BOOL  WriteData(FileNowData* pData, short nIndex);
	short GetCodeAmount();
	short GetRecordLength();
	BOOL  BuildEmptyFile(int nCode);
	static BOOL ClassVolumn(FileNowData* pNew, const FileNowData* pOld);
	static void ConvertVersionData(FileNowData* pNew, FileNowDataBase* pBase, BOOL bDirect);
						//bDirect = TRUE:  convert from new to old
						//bDirect = FALSE: convert from old to new
	static void ConvertVersionData(FileNowData* pNew, FileNowDataOld* pOld, BOOL bDirect);
						//bDirect = TRUE:  convert from new to old
						//bDirect = FALSE: convert from old to new
	static int cmpcode(const CodeInfo* pcode1, const CodeInfo* pcode2);
protected:
	void GetVersion();
protected:
	char	m_cVersion;
};

/////////////////////////////////////////////////////////////////////////////
//分钟数据文件
class CMinuteDataFile : public CSupperFileObj
{
public:
	BOOL  BuildEmptyFile(CBourseInfo* pbInfo);
	BOOL  WriteData(FileNowData* pData, long lOffset, short nCurTime);
	BOOL  WriteData(StockHistoryData* pData, long lOffset, short nTime, short nBegin = 0);
	BOOL  WriteData(StockExTraceData* pData, long lOffset, short nTrace, short nTotalTime);
};
/////////////////////////////////////////////////////////////////////////////
//成交明细数据文件
class CTraceDataFile : public CSupperFileObj
{
public:
	int ReadTraceData(StockTraceData* pTrace, int nTotal, short nIndex);
	int ReadCurTraceData(StockTraceData* pTrace, int nTotal, short nIndex);
	BOOL  WriteData(FileNowData* pData, short nIndex, short nCurTime);
	BOOL  WriteData(StockTraceData* pTrace, short nTotal, short nIndex);
	BOOL  BuildEmptyFile(int nCode);
};

/////////////////////////////////////////////////////////////////////////////
//历史委托买卖盘明细数据文件
class CHisBuySellDataFile : public CSupperFileObj
{
public:
	int ReadHisBuySellData(StockHisBuySellData* pHisbs, int nTotal, short nIndex);
	BOOL  WriteData(FileNowData* pData, short nIndex, short nCurTime);
	BOOL  WriteData(StockHisBuySellData* pHisbs, short nTotal, short nIndex);
	BOOL  BuildEmptyFile(int nCode);
};

#endif

