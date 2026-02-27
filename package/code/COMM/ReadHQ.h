#ifndef _INC_READHQ_H
#define _INC_READHQ_H

#ifdef _WIN32
#include "afxmt.h"
#endif

#include "sscomm3.h"
#include "phcomm.h"
#include <windowsx.h>

#define WM_SEND_DATA	(WM_USER + 888)

#define RH_SERVER	1
#define RH_CLIENT	2

#if defined(_WIN32)
#define _huge  
#endif

struct CHqDataBuffer
{
	void _huge *m_lpszBuffer;
	long m_cbBuffer;
	CHqDataBuffer()
	{
		m_lpszBuffer = NULL;
		m_cbBuffer = 0;
	}
	void Alloc(long cbBuffer)
	{
		if (cbBuffer > 20000)
		{
			m_lpszBuffer = (void _huge *)GlobalAllocPtr(GMEM_MOVEABLE, cbBuffer);
		}
		else
		{
			m_lpszBuffer = (void _huge *)new char[cbBuffer];
		}
		if (m_lpszBuffer)
		{
			m_cbBuffer = cbBuffer;
		}
	}
	~CHqDataBuffer()
	{
		if (m_lpszBuffer)
		{
			if (m_cbBuffer > 20000)
			{
				GlobalFreePtr(m_lpszBuffer);
			}
			else
			{
				delete [] (char *)m_lpszBuffer;
			}
			m_cbBuffer = 0;
			m_lpszBuffer = NULL;
		}
	}
};

class CReadHqData : public CObject
{
public:
	CReadHqData();
	~CReadHqData();

	int OnUserStateChange(AskData* pAsk, int nLen);
	void MakeEverytimeData();
	void MakeNowDataChanged(FileNowData* pNowData, StockOtherData* pOther);
	void MakeInitData(AskData* pAsk);		//初始化数据
////盘后数据处理
	void OnReceivedPanHouAsk(void* pAsk);
	void SendPrompData(const char* strText, unsigned short nType = PROMPTDATA);
public:
	HWND m_hWnd;
	HWND m_hMsgWnd;
	UINT m_nPosition;
	CPtrList m_lsSendData;
	HINSTANCE m_hDllInstance;
	
	BOOL m_bDontSend;
protected:
	void MakeHeadData(DataHead* dhHead, AskData* pAsk);	//数据头
	
	void MakePartInitData(AskData* pAsk);
	
	void MakeTraceData(AskData* pAsk);		
	void MakeStkTraceData(AskData* pAsk);		
	void MakeBigTraceData(AskData* pAsk);		
	
	void MakeStkHisMmpTraceData(AskData* pAsk);
	
	void MakeNowData(AskData* pAsk);
	void MakeHisTraNowData(AskData* pAsk);
	
	void MakeNewTolData(AskData* pAsk);
	void MakeBuySellData(AskData* pAsk);
	void MakeNewBuySellData(AskData* pAsk);
	
	void MakeMultiStockHisData(AskData* pAsk);
	
	void MakeDebtData(AskData* pAsk);
	
	void MakeBigData(AskData* pAsk);
	void MakeLeadData(AskData* pAsk);

	void MakeReportData(AskData* pAsk);
	void MakeReportTotalData(AskData* pAsk);

	void MakeTextData(AskData* pAsk);

	void MakeDayData(AskData* pAsk);
	void MakeOnlyDayData(int nPeriod);
	void MakeHisDayData(int nPeriod);
	void MakeIndHisDayData(int nPeriod);
	
	int MakeMinuteData(StockDay* pDay, int nSize, int nPeriod, char cCodeType);
	int MakeTodayData(StockCompDayDataEx* pDay, int nPeriod, long lDate, char cCodeType, int nHisIndex);

	void MakeHistoryTendData(AskData* pAsk);
	
	void OnChangeBigInfo(AskData* pAsk);

	virtual void Send(void _huge *lpszBuffer, long cbBuffer);
	
	int ReadTraceData11(const char* ptraFile, int nTraIndex, StockTraceData* stTraceData);

	void OnReceivedNoticeText(AskData* pAsk);
	void MakeSingleReportData(long lAheadType, long lAfterType, ReportTotalData* pData, 
					CodeInfo* &pciInfo, int nNumber, FileNowData* pfNowData, char cCodeType,
					int nFirst, int nTotal, long* plResult, short* pIndex, long lSize);
	
	void UpdateCodeList(AskData* pAsk, short nDir);
	void AddCodeList(AskData* pAsk, short nDir);
	void ResetCodeList(AskData* pAsk, int nLen);

	void SendServerInfoData();
	BOOL IsNewNoticeText();
protected:
//	BOOL m_bGetReplyData;
	//
	unsigned char*	m_padAsk;
	HFILE			m_fpDay;
	int				m_nSHIndex;
	int				m_nSZIndex;
	short			m_nVerNo;
	//
	//
#ifdef _WIN32
	CMutex			m_AccessDataMutex;
	CMutex			m_AccessDataMutex2;
	int				m_nReadThreadNum;
#endif
};

#endif
