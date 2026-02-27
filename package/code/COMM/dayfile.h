/////////////////////////////////////////////////////////////////////////////
//盘后数据处理
#ifndef INC_DAYFILE_H
#define INC_DAYFILE_H

#include "struct3.h"
#include "fileobj.h"


/////////////////////////////////////////////////////////////////////////////
//数据文件虚基类
class CDataFile : public CSupperFileObj
{
public:
	CDataFile();
	CDataFile(LPCTSTR lpszFileName, UINT nOpenFlags);

	virtual BOOL Open(LPCTSTR lpszFileName, UINT nOpenFlags, short nPeriod = 0);
public:
	virtual short HandleData(void* pData, long& lSize, CTime& cBegin, CTime& cEnd) = 0;
							//lSize < 0 : Delete Data
							//lSize = 0 : Exam   Data
							//lSize > 0 : Read	 Data
	virtual long  TimeToLong(CTime ctm) = 0;

	void SetStockCodeInfo(char cCodeType, CBourseInfo* pBourse);

	static CTime  LongToTime(long lDate);
	static int  GetStockHand(int nHand, int cCodeType);
protected:
	short m_nPeriod;
	char  m_cCodeType;

	CBourseInfo* m_pBourse;
};
/////////////////////////////////////////////////////////////////////////////
//5分钟、15分钟、30分钟、60分钟、120分钟、日线、周线、月线、年线数据文件
//日线、周线、月线、年线成交量详细数据文件
//日线、周线、月线、年线历史成交明细数据文件
#define SDF_DAYFILE		0x0000		//K 线数据文件
#define SDF_VOLUMEFILE	0x1000		//成交量明细数据文件
#define SDF_TRACEFILE	0x2000		//历史成交明细数据文件

#define SDF_MINUTE		0x0100		//分钟线，低八位代表分钟数，但必须是五的倍数。
#define SDF_DAY			0x0200		//日线
#define SDF_WEEK		0x0300		//周线
#define SDF_MONTH		0x0400		//月线
#define SDF_YEAR		0x0500		//年线

#define SDF_IGNORE		0		//忽略，不处理
#define SDF_OVERLAY		1		//覆盖
#define SDF_UPDATE		2		//更新，累加成交量
#define SDF_INSERT		3		//插入新K线

class CBourseInfo;
class CStockDayFile : public CDataFile
{
public:
	CStockDayFile();
	CStockDayFile(LPCTSTR lpszFileName, UINT nOpenFlags, short nPeriod);

	virtual short HandleData(void* pData, long& lSize, CTime& cBegin, CTime& cEnd);
	virtual long  TimeToLong(CTime ctm);
	
	long  GetDaySize();
	long  GetRecordSize();
	long  ReadData(void* pData, long lSize, long lFrom = FILE_CURRENT);

	short GetDayFileType() { return (m_nPeriod & 0xF000); }

	BOOL  WriteData(void* pData, long lSize, short nPeriod);
	BOOL  WriteData(FileNowData* pNowData, short nMessageMask = 0, short nVolAmount = 0, long lOpenVolumn = 0, long lZeroVol = 0);
	BOOL  WriteData(StockHistoryData* pHisData, short nSize, short nHand = 100);
	BOOL  WriteData(StockTraceData* pTraceData, short nSize, short nHand = 100);

	void Upgrade();
	void Upgrade(StockDay* pData, long lSize);
	BOOL IsNeedUpgrade();

	int ClearupData();
protected:
	void UpdateData(void* pOld, void* pNew);
	long  FindDate(long lDate);
	short FindDate(char* pData, long lSize, long lDate, short nPeriod, long& lIndex);
	int CompDate(long lDate1, short nPeriod1, long lDate2, short nPeriod2, short& nResult);

	BOOL  WriteDayData(StockTraceData* pTraceData, short nSize, short nHand = 100);
	BOOL  WriteVolumeData(StockTraceData* pTraceData, short nSize, short nHand = 100);
	BOOL  WriteTraceData(StockTraceData* pTraceData, short nSize, short nHand = 100);
};

/////////////////////////////////////////////////////////////////////////////
//历史分时数据文件
class CStockTrendFile : public CDataFile
{
public:
	CStockTrendFile();
	CStockTrendFile(LPCTSTR lpszFileName, UINT nOpenFlags);
	
	virtual short HandleData(void* pData, long& lSize, CTime& cBegin, CTime& cEnd);
	virtual long  TimeToLong(CTime ctm);

	BOOL  WriteData(StockHistoryTend* pData);
	BOOL  WriteData(StockHistoryData* pHisData, StockHistoryTendHead* pHead);

protected:
	short FindDate(long& lDate, long& lPos, short& nSize);
};

/////////////////////////////////////////////////////////////////////////////
//硬盘缓冲索引文件
#define DC_LASTTIME			0x0001
#define DC_FILENAME			0x0002
#define DC_CODEINFO			0x0004
#define DC_DATATYPE			0x0008
#define DC_BEGINTIME		0x0010
#define DC_ENDTIME			0x0020

#define DC_NOT_CREATE_ZIP		0x0001
#define DC_NOT_CREATE_UNZIP		0x0002

class CDiskCacheIndexFile;
class CDiskCacheIndex
{
public:
	CDiskCacheIndex();
	CDiskCacheIndex(unsigned short nDataType, long lBegin, long lEnd, CodeInfo* pciInfo);
	CDiskCacheIndex(const CDiskCacheIndex& value);

	int Compare(const CDiskCacheIndex&  dataSrc) const;       
	const CDiskCacheIndex& operator=(const CDiskCacheIndex& dataSrc);
	
	CString GetFileName(BOOL &bZip);
	void    SetFileName(const char* pszName, int nMode = 0);
	void    SetLastTime(long lLastTime = -1);
protected:
	unsigned short	m_nDataType;
	long			m_lBeginTime;	//CTime
	long			m_lEndTime;		//CTime
	CodeInfo		m_ciInfo;
	long			m_lLastTime;	//CTime
	char			m_szFileName[16];		//only file name;

	friend class CDiskCacheIndexFile;
};
// Compare helpers
//operator '=='
inline BOOL AFXAPI operator==(const CDiskCacheIndex& data1, const CDiskCacheIndex& data2)
       {  return data1.Compare(data2) == 0; }
//operator '!='
inline BOOL AFXAPI operator!=(const CDiskCacheIndex& data1, const CDiskCacheIndex& data2)
       {  return data1.Compare(data2) != 0; }
//operator '<'
inline BOOL AFXAPI operator<(const CDiskCacheIndex& data1, const CDiskCacheIndex& data2)
       {  return data1.Compare(data2) < 0; }
//operator '>'
inline BOOL AFXAPI operator>(const CDiskCacheIndex& data1, const CDiskCacheIndex& data2)
       {  return data1.Compare(data2) > 0; }
//operator '<='
inline BOOL AFXAPI operator<=(const CDiskCacheIndex& data1, const CDiskCacheIndex& data2)
       {  return data1.Compare(data2) <= 0; }
//operator '>='
inline BOOL AFXAPI operator>=(const CDiskCacheIndex& data1, const CDiskCacheIndex& data2)
       {  return data1.Compare(data2) >= 0; }

/////////////////////////////////////////////////////////////////////////////
class CDiskCacheIndexFile : public CSupperFileObj
{
public:
	CDiskCacheIndexFile();
	CDiskCacheIndexFile(LPCTSTR lpszFileName, UINT nOpenFlags);
	
	BOOL FindCacheIndex(CDiskCacheIndex* pkey, long& lIndex, CString& strFileName, BOOL& bZip);

	BOOL InsertCacheIndex(CDiskCacheIndex* pInsert, long lIndex);
	BOOL UpdateCacheIndex(CDiskCacheIndex* pUpdate, long lIndex, short nMode = (short)0x0FFFF);
	int  DeleteCacheIndex(const char* pszPath, const char* pszCacheName, int nHoldDay = 30);
};

#endif