#ifndef _INC_READPANHOU_H
#define _INC_READPANHOU_H

#include "sscomm3.h"
////////////////////////////////////////////////////////////////////////////
struct CPHReplyDayData;
class CHqDataServer;

class CReadPanhouData : public CObject
{
public:
	CReadPanhouData(CHqDataServer* pHqServer = NULL);
	~CReadPanhouData();

	virtual void SendPrompData(const char* strText, unsigned short nType = PROMPTDATA) = 0;
//盘后数据处理
	void OnReceivedPanHouAsk(void* pAsk, CWnd* pMessageWnd, BOOL bAnytime = FALSE);
protected:
	virtual BOOL Send(void* lpszBuffer, long cbBuffer) = 0;
#ifdef SUPPORT_OLD
	void ConvertPhMinuteDayData(CPHReplyDayData* pBuffer);
#endif
protected:
	CHqDataServer*	m_pHqServer;
	short			m_nVerNo;
};

#endif
///////////////////////////////////////////////////////////////////