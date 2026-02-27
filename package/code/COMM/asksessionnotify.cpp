
#include "stdafx.h"

#include <afxmt.h>

#include "AskSessionNotify.h"
#include "..\comm\xdcomm.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CAskSessionNotify::CAskSessionNotify(CWnd *pParentWnd, CommuData* pmuData)
{
	m_pParentWnd = pParentWnd;
	m_pLink = NULL;
	m_pSendMutex = new CMutex;

	m_bToClose = FALSE;
	m_bCloseLink = FALSE;

	if(pmuData != NULL)
	{
		memcpy(&m_muData, pmuData, sizeof(CommuData));
	}

	m_nRefrence = 1;

	m_nDeilverEncryptVer = 0;
	memset(m_pszDeliverKey, 0, sizeof(m_pszDeliverKey));
}

CAskSessionNotify::~CAskSessionNotify()
{
	ASSERT(m_pSendMutex != NULL);
	if(m_pSendMutex != NULL)
	{
		delete m_pSendMutex;
		m_pSendMutex = NULL;
	}
}

BOOL CAskSessionNotify::Release()
{
	if(m_nRefrence <= 0  || m_muData.m_szAddress[sizeof(m_muData.m_szAddress) -1] != 0x20)
	{
		if(m_pLink == NULL)
		{
			delete this;
			return TRUE;
		}
	}
	return FALSE;
}

void CAskSessionNotify::OnAccept(CCommLink *pLink)
{
}

void CAskSessionNotify::OnConnect(CCommLink *pLink, BOOL bSucc)
{
	if(m_pLink != pLink)
	{
		return;
	}
	if (bSucc)
	{
		OnSessionNotify(SESSION_START, (LPARAM)this);
	}
	else
	{
		pLink->Disconnect();
	}
}

void CAskSessionNotify::OnReceive(CCommLink *pLink, const char *pszData, int cbData, BOOL bOutOfBandData)
{
	if (pszData == NULL || cbData <= 0 || m_bToClose)
	{
		return;
	}
	OnReceivedData(pszData, cbData);
}

void CAskSessionNotify::OnReceivedData(const char* pszData, int cbData)
{
	CReceivedDataInfo rdInfo;
	rdInfo.m_pSession = this;
	rdInfo.m_pData    = pszData;
	rdInfo.m_lLength  = cbData;
	
	OnSessionNotify(SESSION_RECEIVE, (LPARAM)&rdInfo);
}

void CAskSessionNotify::OnSend(CCommLink *pLink, const CLinkSendDataInfo *pInfo)
{
	//CSingleLock lock(m_pSendMutex);
	//lock.Lock();
	memcpy(&m_SendDataInfo, pInfo, sizeof(CLinkSendDataInfo));
	//lock.Unlock();
	
	OnSessionNotify(SESSION_SEND, (LPARAM)this);
}

void CAskSessionNotify::OnDisconnect(CCommLink *pLink)
{
	if(m_pLink != pLink)
	{
		return;
	}
	CSingleLock lock(m_pSendMutex);
	lock.Lock();
	if (m_pLink)
	{
		CloseCommLink(m_pLink);
		m_pLink = NULL;
	}
	lock.Unlock();
	
	m_nDeilverEncryptVer = 0;
	OnSessionNotify(SESSION_END, (LPARAM)this);
}

void CAskSessionNotify::Disconnect(BOOL bClose)
{
	m_bToClose = bClose;
	CSingleLock lock(m_pSendMutex);
	lock.Lock();
	if(m_pLink)
	{
		m_pLink->Disconnect();
	}
	lock.Unlock();
}

BOOL CAskSessionNotify::CanClose()
{
	if(!m_bToClose)
	{
		return FALSE;
	}
	
	CCommLinkStatusInfo info;
	info.m_nStatus = SS_IDLE;
	CSingleLock lock(m_pSendMutex);
	lock.Lock();
	if(m_pLink != NULL)
	{
		m_pLink->GetLinkStatus(&info);
	}
	lock.Unlock();
	return info.m_nStatus == SS_IDLE ? TRUE : FALSE;
}

BOOL CAskSessionNotify::IsNeedConnect()
{
	if(m_bToClose)
	{
		return FALSE;
	}
	CCommLinkStatusInfo info;
	info.m_nStatus = SS_IDLE;
	CSingleLock lock(m_pSendMutex);
	lock.Lock();
	if(m_pLink != NULL)
	{
		m_pLink->GetLinkStatus(&info);
	}
	lock.Unlock();
	return info.m_nStatus == SS_IDLE ? TRUE : FALSE;
}

int CAskSessionNotify::GetLinkStatus()
{
	CCommLinkStatusInfo info;
	info.m_nStatus = SS_IDLE;
	CSingleLock lock(m_pSendMutex);
	if(!lock.Lock(3000))
	{
		return -1;
	}
	if(m_pLink != NULL)
	{
		m_pLink->GetLinkStatus(&info);
	}
	lock.Unlock();
	return info.m_nStatus;
}

void CAskSessionNotify::GetCommuData(CommuData* pmuData)
{
	if(pmuData != NULL)
	{
		memcpy(pmuData, &m_muData, sizeof(CommuData));
	}
}

void CAskSessionNotify::SetCommuData(CommuData* pmuData)
{
	if(memcmp(pmuData, &m_muData, sizeof(CommuData)) == 0)
	{
		return;
	}
	if(_stricmp(m_muData.m_szProtocol, pmuData->m_szProtocol) == 0)
	{
		m_bCloseLink = FALSE;
	}
	else
	{
		m_bCloseLink = TRUE;
	}
	memcpy(&m_muData, pmuData, sizeof(CommuData));
	Disconnect();
}

void CAskSessionNotify::Reconnect()
{
	if(!IsNeedConnect())
	{
		return;
	}
	CSingleLock lock(m_pSendMutex);
	lock.Lock();
	if(m_pLink == NULL || m_bCloseLink)
	{
		if(m_pLink)
		{
			//CloseCommLink(m_pLink);
			m_pLink->Disconnect();
			return;
		}
		m_pLink = OpenCommLink(this, m_muData.m_szProtocol);
		m_bCloseLink = FALSE;
	}
	if(m_pLink != NULL && m_muData.m_szAddress[0] != '\0' && m_muData.m_nPort != 0)
	{
		m_pLink->Connect(m_muData.m_szAddress, m_muData.m_nPort);
	}
	m_nDeilverEncryptVer = 0;
	lock.Unlock();
}

BOOL CAskSessionNotify::Send(void *pData, int cbData, long nFlag/* = 0*/)
{	
	int nStatus = GetLinkStatus();
	BOOL bRet = FALSE;
	if (nStatus == SS_CONNECTED && !m_bToClose)
	{
		CSingleLock lock(m_pSendMutex);
		lock.Lock();
		
		//加密转发的数据
		CXiaDanRequest2* pRequest = (CXiaDanRequest2 *)pData;
		if(pRequest->m_nFlag == XDCOMM_FLAG2 && 
			m_nDeilverEncryptVer > 0 && (pRequest->m_nType & XT_PLAINTEXT))
		{
			int nOffset = (char *)pRequest->m_szMac - (char *)pRequest;
			pRequest->m_nFlag = XDCOMM_FLAG3;
			if(m_nDeilverEncryptVer == 10)	//简单异或加密
			{
				int nORIndex = 0;
				unsigned char* pEnData = (unsigned char *)pData;
				for(int i = nOffset; i < cbData; i++)
				{
					pEnData[i] ^= m_pszDeliverKey[nORIndex++];
					if(nORIndex >= 16)
						nORIndex = 0;
				}
			}
		}

		bRet = m_pLink->Send((const char *)pData, cbData, nFlag);
		lock.Unlock();
	}
	return bRet;
}

void CAskSessionNotify::GetSendDataInfo(CLinkSendDataInfo& lsInfo)
{
	//CSingleLock lock(m_pSendMutex);
	//lock.Lock();
	memcpy(&lsInfo, &m_SendDataInfo, sizeof(CLinkSendDataInfo));
	//lock.Unlock();
}

void CAskSessionNotify::OnSessionNotify(UINT wParam, LONG lParam)
{
	if(wParam == SESSION_START || wParam == SESSION_SEND)
	{
		PostSessionMessage(wParam, lParam);
	}
	else
	{
		SendSessionMessage(wParam, lParam);
	}
	if(wParam == SESSION_END)
	{
		DelRef();
	}
}

LRESULT CAskSessionNotify::PostSessionMessage(WPARAM wParam, LPARAM lParam)
{
	if(m_pParentWnd && IsWindow(m_pParentWnd->m_hWnd))
	{
		return m_pParentWnd->PostMessage(WM_ASKSESSIONNOTIFY, wParam, lParam);
	}
	return 0;
}

LRESULT CAskSessionNotify::SendSessionMessage(WPARAM wParam, LPARAM lParam)
{
	if(m_pParentWnd && IsWindow(m_pParentWnd->m_hWnd))
	{
		return ::SendMessageTimeout(m_pParentWnd->m_hWnd, WM_ASKSESSIONNOTIFY, wParam, lParam, 
						SMTO_NORMAL | SMTO_ABORTIFHUNG, 2000, NULL);
	}
	return 0;
}

CString CAskSessionNotify::GetPeerName()
{
	return m_muData.m_szAddress;
}

CString CAskSessionNotify::GetIPandPort()
{
	CString strText;
	strText.Format("%s:%d", m_muData.m_szAddress, m_muData.m_nPort);
	return strText;
}

CString CAskSessionNotify::GetSessionName()
{
	CString strText;
	strText.Format("%s(%s)", m_muData.m_szFullName, GetIPandPort());
	return strText;
}

CString CAskSessionNotify::GetCommID()
{
	return m_muData.m_szID;
}

#ifdef _DEBUG
void CAskSessionNotify::AddRef()
{
	m_nRefrence++;
}

void CAskSessionNotify::DelRef()
{
	m_nRefrence--;
}

#endif


void CAskSessionNotify::GetSessionInfoString(CString& strInfo)
{
	int nLinkStatus = SS_IDLE;
	if(m_pLink != NULL)
	{
		CCommLinkStatusInfo info;
		m_pLink->GetLinkStatus(&info);
		nLinkStatus = info.m_nStatus;
	}
	else
	{
		nLinkStatus = -1;
	}
	
	TCHAR szBuf[1024];
	_stprintf(szBuf, _T("\r\nThis:%x Ref:%d LS:%d TC:%d CL:%d IP:%s-%d "), 
				(DWORD)this, m_nRefrence, nLinkStatus, m_bToClose, m_bCloseLink,
				m_muData.m_szAddress, m_muData.m_nPort);

	strInfo += szBuf;
}