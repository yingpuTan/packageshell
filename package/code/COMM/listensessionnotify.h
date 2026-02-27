//ListenSessionNotify.h  -- 
#ifndef INC_LISTENSESSIONNOTIFY_H
#define INC_LISTENSESSIONNOTIFY_H

#include "scommapi.h"


#define LS_ALL			0
#define LS_UID			1
#define LS_PEERNAME		2

struct CListenSessionInfo
{
	CString m_strPeerName;				//远方用户IP地址
	CString m_strUID;					//远方用户IP标志符

	DWORD m_nTransTotalBytes;			//接收总字节数
	DWORD m_nLastTransBytes;			//最近一分钟接收字节数
	DWORD m_nMaxTransRate;				//最大传输速率(字节/秒)，一分钟统计一次
	DWORD m_nLastTransRate;				//最近一分钟传输速率
	DWORD m_nMaxMinuteTimes;			//一分钟内最大接收次数
	DWORD m_nLastMinuteTimes;			//最近一分钟接收次数
	DWORD m_dwStart;					//接收开始时间
	DWORD m_dwLast;						//最近一分钟第一次接收时间

	CListenSessionInfo()
	{
		ResetData();
	}
	void ResetData()
	{
		m_nTransTotalBytes = 0;
		m_nLastTransBytes = 0;
		m_nMaxTransRate = 0;
		m_nLastTransRate;
		m_nMaxMinuteTimes = 0;
		m_nLastMinuteTimes = 0;
		m_dwStart = time(NULL);
		m_dwLast = 0;
	}
};

class CMutex;
class CListenSessionNotify : public CCommLinkNotify
{
public:
	CListenSessionNotify(CWnd *pParentWnd, CommuData* pmuData, 
		                 BOOL bListen = TRUE, int nOpenMode = CL_OPEN_MODE_RECORD);
	virtual ~CListenSessionNotify();
	virtual void OnAccept(CCommLink *pLink);
	virtual void OnConnect(CCommLink *pLink, BOOL bSucc);
	virtual void OnReceive(CCommLink *pLink, const char *pszData, int cbData, BOOL bOutOfBandData);
	virtual void OnSend(CCommLink *pLink, const CLinkSendDataInfo *pInfo);
	virtual void OnDisconnect(CCommLink *pLink);

	void Disconnect(BOOL bClose = FALSE);
	BOOL IsNeedListen();
	virtual BOOL CanClose();
	void Relisten();
	
	CString GetSessionName(int nMode = LS_ALL);
	void GetSessionInfo(CListenSessionInfo& lsInfo);
	void ResetSessionInfo();

	void GetCommuData(CommuData* pmuData);
	void SetCommuData(CommuData* pmuData);

	CCommLink* GetCommLink() { return m_pLink; }

	BOOL Send(void *pData, int cbData, long nFlag = 0);
public:
	void AddRef() {m_nRefrence++; }
	void DelRef() {m_nRefrence--; }
	BOOL Release();
	
	virtual void GetSessionInfoString(CString& strInfo);
	
	int	m_nDataReady;
protected:
	virtual BOOL IsValidUser(const char* pszData, int cbData);
	virtual CListenSessionNotify* ConstructSession();
	virtual void OnReceivedData(const char* pszData, int cbData);
	virtual void OnSessionNotify(UINT wParam, LONG lParam);
	enum CSessionStatus
	{
		SS_NotOpen = 1,
		SS_Open,
		SS_Transmit,
		SS_Closed
	};
protected:
	CWnd *m_pParentWnd;
	enum CSessionStatus m_nSessionStatus;
	CCommLink *m_pLink;
	BOOL m_bListen;

	CListenSessionInfo	m_SessionInfo;

	CMutex*		m_pReceiveMutex;

	CommuData m_muData;

	BOOL	m_bToClose;
	BOOL	m_bCloseLink;
	BOOL	m_bListening;

	int	m_nOpenMode;
	
	int	m_nRefrence;
};

#endif