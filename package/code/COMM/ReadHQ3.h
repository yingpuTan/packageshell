#ifndef _INC_READHQ_H
#define _INC_READHQ_H

#include "afxmt.h"
/////////////////////////////////////////////////////////////////////////////
#pragma pack(1)
struct SortData
{
	short	m_nIndex;
	long	m_lData;
};
#pragma pack()
/////////////////////////////////////////////////////////////////////////////
//CReadHqData
#include "struct3.h"
#include "sscomm3.h"
#include "readph.h"

//发送实时数据返回值
#define ME_NODATA				0		//无实时数据
#define ME_SEND_NOTICE			2		//发送紧急公告
#define ME_SUCCESS				3		//成功发送

#define ME_ERROR_DISCONNECT		-1		//需要断开连接
#define ME_ERROR_UNLOCK			-2		//加锁超时
#define ME_ERROR_PARAM			-3		//输入参数错误
#define ME_ERROR_STOCK			-4		//股票数据不存在
#define ME_ERROR_ASK			-5		//请求包数据不存在
#define ME_ERROR_CODE			-6		//股票代码不存在
/////////////////////////////////////////////////////////////////////////////
//CReadHqData
class CHqDataServer;
class CBourseData;
class CStockCodeArray;
class CStockDayFile;
struct KQuickSort;
class CReadHqData : public CReadPanhouData
{
public:
	CReadHqData(CHqDataServer* pHqServer = NULL);
	~CReadHqData();

//实时数据处理
	void OnUserStateChange(AskData* pAsk, long lSize, short* pNotDo = NULL, int nCount = 0);
	int  MakeEverytimeData(char cBourseCode = 0, int nIndex = -1);
	virtual void SendPrompData(const char* strText, unsigned short nType = PROMPTDATA);
	BOOL IsMarketClosed(char cBourseCode = SH_Bourse);

//盘后数据处理
	//void OnReceivedPanHouAsk(void* pAsk, CWnd* pMessageWnd);
public:
	int m_nMaxCodeCount;
protected:
	CString OnUserAskData(AskData* pAsk, long lSize);
	
	CHqDataServer*	m_pHqServer;

	//
	unsigned char*	m_padAsk;
	CPtrArray		m_askArray;
	CByteArray		m_byIndex;
	short			m_nVerNo;
	BOOL			m_bJava;
	//
	CMutex			m_AccessDataMutex;
protected:
	virtual BOOL Send(void* lpszBuffer, long cbBuffer) = 0;
	int GetCodeSize(short nGroup);
	int GetAllCodeInfo(CodeInfo* pCode, int nSize);
	
	void EmptyCodeList(short nGroup);

	int FindStockCodeArrayIndex(short nGroup);
	
	CStockCodeArray* FindStockCodeArray(short nGroup);

	BOOL FindStockCodeInfo(CodeInfo* pCode, short nGroup);
	void UpdateStockCodeList();
//内部数据处理
protected:
	void MakeHeadData(DataHead* dhHead, AskData* pAsk);	//数据头
	
	void MakeInitData(AskData* pAsk);			//初始化数据
	void MakePartInitData(AskData* pAsk);		//部分初始化数据

	int  MakeNowDataChanged(char cBourseCode, int nIndex);

	void MakeTraceData(AskData* pAsk);		
	void MakeStkTraceData(AskData* pAsk);		
	void MakeBigTraceData(AskData* pAsk);		
	void MakeHismmpData(AskData* pAsk);		
	
	void MakeNowData(AskData* pAsk);
	void MakeHisTraNowData(AskData* pAsk);
	
	void MakeNewTolData(AskData* pAsk);
	void MakeBuySellData(AskData* pAsk);
	void MakeNewBuySellData(AskData* pAsk);
	
	void MakeMultiStockHisData(AskData* pAsk);
	
	void MakeBigData(AskData* pAsk);
	void MakeLeadData(AskData* pAsk);

	void MakeDebtData(AskData* pAsk);
	
	void MakeReportData(AskData* pAsk);
	void MakeReportTotalData(AskData* pAsk);

	void MakeTextData(AskData* pAsk);

	void MakeDayData(AskData* pAsk);
	void MakeOnlyDayData(short nPeriod);
	void MakeHisDayData(short nPeriod);
	void MakeIndHisDayData(short nPeriod);
	
	void MakeTodayData(CodeInfo* pCode, CStockDayFile* pfTemp, short nPeriod);
	
	void MakeHistoryTendData(AskData* pAsk);
	
	void MakeFinanceData(FinanceAskData* pAsk);
	void MakeChuQuanData(FinanceAskData* pAsk);

	void OnChangeBigInfo(AskData* pAsk);

	void OnReceivedNoticeText(AskData* pAsk);
		
	void UpdateCodeList(AskData* pAsk, short nDir);
	void AddCodeList(AskData* pAsk, short nDir);
	void ResetCodeList(AskData* pAsk);

	void SendServerInfoData(BOOL bMonitor = FALSE);

	void ResetBigMainIndex();
	void SetBigMainIndex(char cBourse, char cIndex);
	char GetBigMainIndex(char cBourse);
	int  FindBigMainIndex(char cBourse);

	CString MakeFileDirList(CString strParentPath, CStringArray& ayFileName, BOOL bHtml);
	long GetTextUpdateDate(char cMessageCode, BOOL bDir = FALSE);
	
	void MakeHisTraNowDataOld(AskData* pAsk);
	void MakeNewTolDataOld(AskData* pAsk);
	void MakeNewBuySellDataOld(AskData* pAsk);

	int  MakeOldBigCodeList(AskData*& pAsk);
		
	CStockDayFile*	m_fpDay;
};

#endif
