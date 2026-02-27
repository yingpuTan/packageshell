#ifndef _INC_HQMANAGE_H
#define _INC_HQMANAGE_H

#include "struct3.h"
#include "sscomm3.h"
#include "nowfile.h"
#include "dayfile.h"
/////////////////////////////////////////////////////////////////////////////
class CWordVoice : public CObject
{
public:
	CWordVoice();
	~CWordVoice();
	BOOL ReadVoiceLib(const char* fileName = NULL);
	void End();
	BOOL WordToPYJC(const char* pcWord, char* pcVoice, int nSize);
	BOOL WordToVoice(const char* pcWord,char* pcVoice);
	CString GetLastErrorMessage() { return m_strErrorMessage; }
protected:
	int BinarySearch(unsigned short searchVal);
protected:
	struct WordVoice
	{
		unsigned short  uWord;
		char			cVoice[8];
	};
	
	int			m_nTotalWord;
	WordVoice*	m_pWordVoice;
	CString		m_strErrorMessage;
};

/////////////////////////////////////////////////////////////////////////////
//CStockCodeArray
class CStockDayFile;
class CStockCodeArray : public CPtrArray
{
	DECLARE_SERIAL(CStockCodeArray)
public:
	CStockCodeArray();
	~CStockCodeArray();
	CodeInfo*  GetAt(int nIndex) const;        
	CodeInfo*  operator[](int nIndex) const;        

	void DeleteAll();
	int Add(CodeInfo* pCode, int nSize = 1);
	int Delete(CodeInfo* pCode, int nSize = 1);
	int CompCodeArray(CodeInfo* pCode, int nSize, CodeInfo* pSelected, int nMode);
								//nMode = -1: 返回数组中有，而pCode中没有的股票代码。
								//nMode =  0: 返回数组中、pCode中都有的股票代码。
								//nMode =  1: 返回数组中没有，而pCode中有的股票代码。
	CStockDayFile*	GetStockDayFile() { return m_fpDay; }
	void SetStockDayFile(CStockDayFile* pfDay) { m_fpDay = pfDay; }

	BOOL FindCodeInfo(CodeInfo* pCode);
protected:
	int  FindCodeInfo(CodeInfo* pCode, int& nIndex);
	CStockDayFile*	m_fpDay;
public:
	unsigned short	m_nType;	//请求类型
	short			m_nIndex;   //请求索引,高八位为请求数据对股票列表的操作
							    //其中高三位为操作类型，低五位为所操作的股票组。
};

/////////////////////////////////////////////////////////////////////////////
#define MP_HQ_INFO			1
#define MP_HQ_NOW			2
#define MP_HQ_MINUTE		3
#define MP_HQ_TRACE			4
#define MP_HQ_NEWS			5
#define MP_HQ_PYJC			6
#define MP_HQ_HISMMP		8

#define HQ_NOUSEVALUE		LONG_MIN
/////////////////////////////////////////////////////////////////////////////
struct IndexCompuData
{
	double long	m_lTotal;		//成交量
	double long	m_lOutside;		//外盘成交量
	double long	m_fAvgPrice;	//成交金额
	double long	m_lBuyCount;	//委买数
	double long	m_lSellCount;	//委卖数
	long		m_lADL;			//ADL 指标
};

struct CalcLeadData
{
	short	m_nOldTime;
	long	m_lOldPrice;
};

#define SN_Changed		0x10
#define SN_DChanged		0x20
#define SN_Level		0x00
#define SN_Rise			0x01
#define SN_Fall			0x02

#define HQ_READNOW		0x01
#define HQ_DOPANHOU		0x02
#define HQ_DOXIAZAI		0x04
#define HQ_SUNDAYDOPH	0x08	//休息日做收盘作业

#define HQ_INITDATAOK		0x01	//初始化数据成功
#define HQ_INITINGDATA		0x02	//正在初始化数据

#define HQ_INITDATACHANGED		0x01
#define HQ_INITDATANEEDSEND		0x02

#define HQ_DOPANHOUOK			0x10
#define HQ_DOINGPANHOU			0x20
#define HQ_DOPANHOUSTOP			0x40

#define PH_ERROR_DONE			1000
#define PH_ERROR_DEALTIME		1001
#define PH_ERROR_STOP			1002

#define PH_ERROR_DOING			-1
#define PH_ERROR_NODATA			-2
/////////////////////////////////////////////////////////////////////////////
//procedure for write database
typedef void (WINAPI *PF_UPDATEDATABASE)(FileNowData*, long);
typedef BOOL (WINAPI *PF_INITDATABASE)();
typedef void (WINAPI *PF_ENDDATABASE)();
typedef void (WINAPI *PF_SETUPDATABASE)();

//排名
/////////////////////////////////////////////////////////////////////////////
struct NewSortData
{
	short	m_nIndex;
	double	m_fValue;
};

struct HistroySortData
{
	short		m_nReport;		//排名的类型
	short		m_nReference;	//引用次数
	DWORD		m_dwTime;		//上次排名的时间
	long		m_lBeginDate;	//起始日期
	long		m_lEndDate;		//终止日期
	NewSortData	m_sdData[1];
};
/////////////////////////////////////////////////////////////////////////////
//CBourseData
#define OT_PART_CREAT	0x0010		//不完全创建实时数据文件
class CMutex;
class CMessageGroup;
class CBourseData : public CObject
{
public:
	CBourseData();
	~CBourseData();
	BOOL Create(char cBourseCode, const char* szPath, const char* szVersion, 
				   CWordVoice* pWordVoice, int nOpenFileType = PF_DISK_FILE, BOOL bInit = TRUE);
	void SetPriceRate(double fRate, short nIndex);
	
	BOOL InitData2();
	BOOL InitData();
	void OnTimer(CWnd* pMessageWnd = NULL, CMessageGroup* pMessage = NULL, long lMode = HQ_DOPANHOU);
	int  BeforeSendData(BOOL bReadNow = FALSE);
	char GetBourseCode() { return m_cBourseCode; }
	char GetDefaultBigMainIndex() { return m_cBourseCode | m_cBigMainIndex; }
	void SetTime(long nCurTime = -1, char cType = -1);

	void SetOpenFileType(int nMode, int nOpenFileType);
	int  GetOpenFileType(int nMode = SV_PHDATA);

	CString GetBourseName() { return m_strBourseName; }
	CString GetVersion() { return m_strVersion; }
	CString GetLastErrorMessage() { return m_strErrorMessage; }

	static short CommPeriodToData(short nPeriod);

	BOOL ComputerRise(short nFirst,short nTotal, long* plResult);   //计算涨跌幅
	BOOL ComputerMinuteRise(short nFirst,short nTotal, long* plResult, int nMinute);
															//计算距现在nMinute分钟涨跌幅
	BOOL ComputerPrice(short nFirst,short nTotal,long* plResult);   //成交价震幅排名
	BOOL ComputerVolBi(short nFirst,short nTotal,long* plResult);   //成交量变化(量比)排名
	BOOL ComputerVolume(short nFirst,short nTotal,long* plResult); //成交量排名
	BOOL ComputerMoney(short nFirst,short nTotal,long* plResult);   //资金流向排名
	BOOL ComputerComm(short nFirst,short nTotal,long* plResult);    //计算委比
//排名
public:
	int ComputerAndSort(short nReport, long lBeginDate, long lEndDate);
	NewSortData* GetSortData(int nIndex, char cCodeType, short& nFirst, short& nAmount);
									//返回时，nFirst 代表实际的起点（含），nAmount 代表实际的终点（含）
									//当nFirst > nAmount 时，表示倒序。
	void UnlockSortData(int nIndex);
	void SetSortParam(short nMaxData, short nInterval);
protected:
	void DeleteAllSortData();
	int  FindSortData(short nReport, long lBeginDate, long lEndDate);
	void SortData(NewSortData* pSort);
	
	BOOL ComputerRise(StockDay* pDay, NewSortData* pSort, long lBeginDate, long lEndDate);  //计算涨跌幅
	BOOL ComputerPrice(StockDay* pDay, NewSortData* pSort, long lBeginDate, long lEndDate);   //成交价震幅排名
	BOOL ComputerVolBi(StockDay* pDay, NewSortData* pSort, long lBeginDate, long lEndDate);   //成交量变化(量比)排名
	BOOL ComputerVolume(StockDay* pDay, NewSortData* pSort, long lBeginDate, long lEndDate); //成交量排名
	BOOL ComputerMoney(StockDay* pDay, NewSortData* pSort, long lBeginDate, long lEndDate);   //资金流向排名
	BOOL ComputerComm(StockDay* pDay, NewSortData* pSort, long lBeginDate, long lEndDate);    //计算委比
	
	BOOL GetStockHistoryData(StockDay* pDay, int nCode, long lBeginDate, long lEndDate);
protected:
	CPtrArray	m_aySortData;
	short		m_nMaxData;			//保留历史排名的最大数目
	short		m_nSortInterval;	//重新排名的最短时间间隔(秒)
//读行情数据
public:
	void GetBourseInfo(CBourseInfo& biInfo);
	short GetBourseStockTypeCount();
	BOOL GetNowData(FileNowData& nowData, int nIndex);	//读取实时数据
	BOOL GetNowData(FileNowData& nowData, const CodeInfo* pCode);	//读取实时数据
	long GetCurrentVolumn(int nIndex);  //读取股票当前成交量
	long GetCurrentVolumn(const CodeInfo* pCode);  //读取股票当前成交量
	int  GetMinuteData(StockHistoryData* pData, int nTotal, short nIndex);  //读取分钟数据
	int  GetMinuteData(StockHistoryData* pData, int nTotal, const CodeInfo* pCode);  //读取分钟数据
	int  GetAllMinuteData(StockHistoryData* pData, int nTotal, short nTime);  //读取所有股票的某分钟数据
	int  GetTraceData(StockTraceData* pData, int nTotal, const CodeInfo* pCode); //读取成交明细
	int  GetCurrentTraceData(StockTraceData* pData, int nTotal, const CodeInfo* pCode); //读取最近nTotal笔成交明细
	int  GetHisBuySellData(StockHisBuySellData* pData, int nTotal, const CodeInfo* pCode); //历史委托买卖盘明细数据文件

	int GetStockInitInfo(StockInitInfo* psiInfo, int nCode, CStockCodeArray* payCode = NULL);
	int GetCodeCount() { return m_nCode; }
	
	short	GetStockTotal(char cCodeType, short nLow = 0);	  //某类股票的总数

	int FindStockIndex(const CodeInfo* pCode);
	int FindChangedStockIndex(const CodeInfo* pCode);

	BOOL IsNeedInitData();
	BOOL IsInitDataOK();
	BOOL IsBigDataChanged();
	
	BOOL IsMarketDataNormal(long lDate, int nMinute, int nInitLimit, int nBreakLimit);
	BOOL IsTradeTime();

	StockDebt* GetAllDebtData(long& lSize, short& nDebtSize);
	StockDebt* GetDebtData(const CodeInfo* pCode);
//写数据
	BOOL WriteInitData(BourseInfo* pbInfo, FileNowData* pData, 
		               BOOL bManual = FALSE, CWnd* pMessageWnd = NULL, int nCode = -1);
	BOOL WriteTotalInitData(MarketTotalData* pData);
	int  WritePriceData(CodeInfo* pciInfo, unsigned long lChanged, unsigned long* plData);
	int  CheckPriceData(CodeInfo* pciInfo, unsigned long lChanged, unsigned long* plData);
	int  WritePriceData(FileNowData* pNowData, BOOL bCalc = TRUE);

	BOOL WriteMinuteData(const CodeInfo* pCode, StockHistoryData* pData, int nTotal, short* pTime = NULL);
	BOOL WriteTraceData(const CodeInfo* pCode, StockTraceData* pData, int nTotal); //写成交明细
	BOOL WriteHisBuySellData(const CodeInfo* pCode, StockHisBuySellData* pData, int nTotal); //写历史委托买卖盘明细数据文件
	
	BOOL WriteDayData(void* pData, long lSize, short nPeriod, CodeInfo* pciInfo, BOOL bOther);
	BOOL WriteTendData(StockHistoryTend* pData, long lSize, CodeInfo* pciInfo);

	long GetLastSession() { return m_lLastSession; }
	void SetLastSession(long lSession) { m_lLastSession = lSession; }

	BOOL CanWritePriceData(long lSession);

	void WriteDebtData(StockDebt* pDebt, long lSize, short nDebtSize);
//收盘作业
	int CanDoPanHou();
	int DoPanHou(CWnd* pMessageWnd = NULL, BOOL bForce = FALSE, CMessageGroup* pMessage = NULL, BOOL bSunDayDo = FALSE);
	BOOL DeletePanhouData(CodeInfo* pciInfo, CTime cBegin, CTime cEnd, CWnd* pMessageWnd = NULL);
	BOOL ClearupPanhouData(CodeInfo* pciInfo, CWnd* pMessageWnd = NULL);
	BOOL ConvertDayData(CodeInfo* pciInfo, short nPeriod, CTime cBegin, CTime cEnd, CWnd* pMessageWnd = NULL);
	
	CString BuildTotalData();
protected:
	BOOL InitData(BourseInfo* pbInfo, FileNowData* pData, int nCode = -1);
	short GetStockStatus(unsigned char cCodeType,int nStatus);
	BOOL WritePriceData(FileNowData* pNowData, short nStock, long ldelTotal, BOOL bCalc = TRUE);
	void End();
	void BuildMessageMask(short* pMessageMask, int nCode, CMessageGroup* pMessage);
	void CopyMinuteData(StockHistoryData* pNewData, StockHistoryData* pOldData, char cCodeType);

	BOOL ReadBourseInfo(BourseInfo* pBiInfo);

	short	GetStockBegin(char cCodeType);	  //某类股票的起始偏移量
//Lead
	double  GetLeadPrice(int nMode, short nCurTime);
//Debt
	
	CString GetDebtFile();
	void InitDebtData();
	void EmptyDebtData();

protected:
	long GetIndexRiseFallCount(int nStatus);
	long GetIndexBuyCount();
	long GetIndexSellCount();
	long GetIndexOutside();
	long GetIndexTotal();
	long GetIndexAvgPrice();
protected:
	CNowDataFile		m_fNow;
	CSupperFileObj		m_fInfo;
	CTraceDataFile		m_fTrace;
	CMinuteDataFile		m_fMinute;
	CHisBuySellDataFile	m_fHismmp;

	FileNowData* m_phOldBuff;
	FileNowData* m_phNewBuff;

	StockInitInfo*  m_phInfoBuff;
	unsigned char*  m_pNowChangeFlag;
	long*			m_plCurrent;
	CalcLeadData*	m_pLead;

	CBourseInfo m_biInfo;
	int m_nCode;

	int	m_nStockInfoFlag;
	int	m_nInitDataFlag;
	int	m_nSteps;
	
	CString m_strBourseName;
	CString m_strVersion;
	char	m_cBourseCode;
	int		m_nCodeLen;
	int		m_nOpenFileType;
	int		m_nPhOpenFileType;
	char	m_cBigMainIndex;
	CWordVoice*	m_pWordVoice;

	IndexCompuData	m_icData[SC_MAX];
	double			m_fPriceRate[SC_MAX];

	CMutex*	m_pDataMutex;

	int m_nReceivedTotal;
	int	m_nErrorCount;

	long	m_lLastReceived;
	long	m_lLastSession;

	BOOL m_bLocalTime;

	StockDebt*	m_pDebtData;
	long		m_lDebtSize;
	short		m_nDebtStructSize;

//盘后数据下载
public:
	CString WriteXiazaiDataFile(unsigned short& nDataType, short& nStatus, long lBegin, long lEnd, CodeInfo* pciInfo);
	int GetCodeInfo(CodeInfo* pciInfo, int nSize);
	int GetCodeInfo(CodeInfo* pciInfo, CString& strCode);
	void SetDiskCacheParentPath(const char* pszPath);
	
	CString GetDiskCacheParentPath() { return m_strDiskCacheParentPath; }

	int DeleteDiskCache();

	int	m_nCacheHoldDay;
	int m_nMaxDownloadSize;
protected:
	CString GetDiskCachePath();
	CString GetDiskCacheFileName();
	CString GetTotalDataFileName();
protected:
	CDiskCacheIndexFile	m_fCache;
	CString m_strDiskCacheParentPath;
public:

	CString GetHqDataPath() { return m_strHqDataPath; }
	CString GetHqDataFile(int nMode);

	void SetPhParentDataPath(const char* pszPath);
	
	CString GetPhDataPath() { return m_strPhParentDataPath + m_strPhPathName; }
	CString GetPhParentDataPath() { return m_strPhParentDataPath; }
	CString GetPhDataFile(short nPeriod, CodeInfo* pciInfo);
	CString GetCdpFile();
		
	void WriteCdpFile(StockCdp* psCdp, short nCode);
	BOOL    m_bCorrupt;
protected:
	CString	m_strHqDataPath;
	CString m_strPhParentDataPath;
	CString m_strPhPathName;
	CString	m_strErrorMessage;
};

////////////////////////////////////////////////////////////////////////////
// CBourseDataArray - base class 
class CBourseDataArray : public  CObArray
{
	DECLARE_SERIAL(CBourseDataArray)
public:
	CBourseDataArray() : CObArray() {}
	~CBourseDataArray();
	CBourseData* operator[](int nIndex) const
	{ 
		return (CBourseData*)GetAt(nIndex); 
	}
	CBourseData*& operator[](int nIndex) 
	{ 
		return (CBourseData*&)ElementAt(nIndex); 
	}
    void DeleteAll();
	CBourseData* FindBourse(char cBourseCode);
};

#endif