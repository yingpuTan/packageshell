//AskSessionNotify.h  -- 
#ifndef INC_ASKSESSIONNOTIFY_H
#define INC_ASKSESSIONNOTIFY_H

#include "scommapi.h"

class CMutex;
class CAskSessionNotify : public CCommLinkNotify
{
public:
	CAskSessionNotify(CWnd *pParentWnd, CommuData* pmuData);
	~CAskSessionNotify();
	virtual void OnAccept(CCommLink *pLink);
	virtual void OnConnect(CCommLink *pLink, BOOL bSucc);
	virtual void OnReceive(CCommLink *pLink, const char *pszData, int cbData, BOOL bOutOfBandData);
	virtual void OnSend(CCommLink *pLink, const CLinkSendDataInfo *pInfo);
	virtual void OnDisconnect(CCommLink *pLink);
	
	void Disconnect(BOOL bClose = FALSE);
	int  GetLinkStatus();
	BOOL IsNeedConnect();
	BOOL CanClose();
	void Reconnect();
	virtual BOOL Send(void *pData, int cbData, long nFlag = 0);

	void GetSendDataInfo(CLinkSendDataInfo& lsInfo);
	
	CString GetPeerName();
	CString GetIPandPort();
	CString GetSessionName();
	CString GetCommID();
	
	void GetCommuData(CommuData* pmuData);
	void SetCommuData(CommuData* pmuData);
	
	virtual void GetSessionInfoString(CString& strInfo);
public:
#ifdef _DEBUG
	void AddRef();
	void DelRef();
#else
	void AddRef() {m_nRefrence++; }
	void DelRef() {m_nRefrence--; }
#endif
	BOOL Release();
protected:
	int	m_nRefrence;
protected:
	virtual void OnReceivedData(const char* pszData, int cbData);
	virtual void OnSessionNotify(UINT wParam, LONG lParam);
protected:
	virtual LRESULT PostSessionMessage(WPARAM wParam, LPARAM lParam);
	virtual LRESULT SendSessionMessage(WPARAM wParam, LPARAM lParam);
protected:
	CCommLink *m_pLink;
	CWnd *m_pParentWnd;

	CLinkSendDataInfo	m_SendDataInfo;
	CMutex*				m_pSendMutex;

	BOOL	m_bToClose;
	BOOL	m_bCloseLink;

	CommuData m_muData;
public:
	short    m_nDeilverEncryptVer;			//加密转发的版本
	unsigned char m_pszDeliverKey[16];		//加密转发密钥
};

#endif