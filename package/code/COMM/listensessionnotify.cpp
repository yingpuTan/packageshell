
#include "stdafx.h"

#include <afxmt.h>

#include "ListenSessionNotify.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern void WriteErrorData(const char* pszMessage, void* pData, int nLen, BOOL bTime = TRUE);

CListenSessionNotify::CListenSessionNotify(CWnd *pParentWnd, CommuData* pmuData, 
						BOOL bListen, int nOpenMode/* = CL_OPEN_MODE_RECORD*/)
{
	m_pParentWnd = pParentWnd;
	m_bListen = bListen;
	m_nSessionStatus = SS_NotOpen;
	m_pLink = NULL;
	
	m_pReceiveMutex = new CMutex;
	
	m_bToClose = FALSE;
	m_bCloseLink = FALSE;
	m_bListening = FALSE;
	m_nDataReady = 0;
	if(pmuData != NULL)
	{
		memcpy(&m_muData, pmuData, sizeof(CommuData));
	}
	
	m_nOpenMode = nOpenMode;
	
	m_nRefrence = 1;
}

CListenSessionNotify::~CListenSessionNotify()
{
	if(m_pReceiveMutex != NULL)
	{
		delete m_pReceiveMutex;
		m_pReceiveMutex = NULL;
	}
}

void CListenSessionNotify::OnAccept(CCommLink *pLink)
{
	if (pLink != m_pLink)
	{
		return;
	}
	if (m_bListen)// && m_pParentWnd && ::IsWindow(m_pParentWnd->m_hWnd))
	{
		CListenSessionNotify *pSession = ConstructSession();
		
		char szError[256];
		szError[0] = '\0';
		if (pSession != NULL)
		{
			CCommLink *pNewLink = OpenCommLink(pSession, m_muData.m_szProtocol, m_nOpenMode);
			if (pNewLink)
			{
				pSession->m_pLink = pNewLink;
				if (!pNewLink->Accept(pLink))
				{
					CCommLinkStatusInfo csInfo;
					pLink->GetLinkStatus(&csInfo);
					sprintf(szError, "pNewLink->Accept(pLink) Fail = %d.", csInfo.m_nStatus);
					pSession->Disconnect(TRUE);
					delete pSession;
					pSession = NULL;
					
					//Disconnect();
					OnDisconnect(pLink);
					m_bCloseLink = TRUE;
				}
			}
			else
			{
				strcpy(szError, "pNewLink = OpenCommLink() = NULL \r\n");
				delete pSession;
				pSession = NULL;
			}
		}
		else
		{
			strcpy(szError, "pSession = NULL \r\n");
		}
		if(pSession != NULL)
		{
			OnSessionNotify(SESSION_ACCEPT, (LPARAM)pSession);
		}
		else
		{
			OnSessionNotify(SESSION_ERROR, (LPARAM)szError);
		}
	}
}

void CListenSessionNotify::OnConnect(CCommLink *pLink, BOOL bSucc)
{
	if (pLink != m_pLink)
	{
		return;
	}
	if (bSucc)
	{
		CSingleLock lock(m_pReceiveMutex);
		lock.Lock(2000);
		
		m_SessionInfo.ResetData();
		m_nSessionStatus = SS_Open;		
		CCommLinkStatusInfo info;
		memset(&info, 0, sizeof(info));
		pLink->GetLinkStatus(&info);
				
		lock.Unlock();		
		m_SessionInfo.m_strPeerName = info.m_szPeerAddr;
	}
	else
	{
		OnDisconnect(pLink);
	}
}

void CListenSessionNotify::OnReceive(CCommLink *pLink, const char *pszData, int cbData, BOOL bOutOfBandData)
{
	int g_catchpos = 0;
try
{
	if (pLink != m_pLink)
	{
		return;
	}
	CSingleLock lock(m_pReceiveMutex);
	if (m_nSessionStatus == SS_Open)
	{
		//CCommLinkStatusInfo info;
		//memset(&info, 0, sizeof(info));
		//pLink->GetLinkStatus(&info);
		
		lock.Lock();
		g_catchpos = 1;
		//m_SessionInfo.m_strPeerName = info.m_szPeerAddr;
		if(IsValidUser(pszData, cbData))
		{
			m_nSessionStatus = SS_Transmit;
			lock.Unlock();
			OnSessionNotify(SESSION_START, (LPARAM)this);
		}
		else
		{
			m_nSessionStatus = SS_Closed;
			lock.Unlock();
			
			pLink->Disconnect();
		}
		g_catchpos = 2;
	}
	else if (m_nSessionStatus == SS_Transmit)
	{
		g_catchpos = 3;
		if(lock.Lock(2000))
		{		
			m_SessionInfo.m_nTransTotalBytes += cbData;
			DWORD dwNow = time(NULL);
			DWORD dwDiff = (dwNow - m_SessionInfo.m_dwStart) / 60;
			if(dwDiff == m_SessionInfo.m_dwLast)
			{
				m_SessionInfo.m_nLastTransBytes += cbData;
				m_SessionInfo.m_nLastMinuteTimes++;
			}
			else if(dwDiff > m_SessionInfo.m_dwLast)
			{
				m_SessionInfo.m_nLastTransBytes = cbData;
				m_SessionInfo.m_nLastMinuteTimes = 1;
				m_SessionInfo.m_dwLast = dwDiff;
			}
			else
			{
				ASSERT(FALSE);
			}
			
			dwDiff = dwNow - m_SessionInfo.m_dwLast * 60 - m_SessionInfo.m_dwStart;
			if(dwDiff > 0)
			{
				m_SessionInfo.m_nLastTransRate = (DWORD)((double)m_SessionInfo.m_nLastTransBytes / dwDiff);
			}
			else
			{
				m_SessionInfo.m_nLastTransRate = cbData;
			}
			if (m_SessionInfo.m_nMaxMinuteTimes < m_SessionInfo.m_nLastMinuteTimes)
			{
				m_SessionInfo.m_nMaxMinuteTimes = m_SessionInfo.m_nLastMinuteTimes;
			}
			if (m_SessionInfo.m_nMaxTransRate < m_SessionInfo.m_nLastTransRate)
			{
				m_SessionInfo.m_nMaxTransRate = m_SessionInfo.m_nLastTransRate;
			}
			lock.Unlock();
		}
		g_catchpos = 4;
		OnReceivedData(pszData, cbData);
		g_catchpos = 5;
	}
}

catch(...)
{
	char szBuf[256];
	sprintf(szBuf, "CListenSessionNotify::OnReceive Error = %d", g_catchpos);
//	WriteErrorData(szBuf, NULL, 0);
}

}

void CListenSessionNotify::OnSessionNotify(UINT wParam, LONG lParam)
{
	if(m_pParentWnd && IsWindow(m_pParentWnd->m_hWnd))
	{
		m_pParentWnd->SendMessage(WM_LISTENSESSIONNOTIFY, wParam, lParam);
		if(wParam == SESSION_END)
		{
			DelRef();
		}
	}
}

void CListenSessionNotify::OnSend(CCommLink *pLink, const CLinkSendDataInfo *pInfo)
{
}

void CListenSessionNotify::OnDisconnect(CCommLink *pLink)
{
	CSingleLock lock(m_pReceiveMutex);
	lock.Lock(2000);
	m_nSessionStatus = SS_Closed;
	lock.Unlock();
	
	if(m_bListen)
	{
		m_bListening = FALSE;
	}
	else
	{
		m_bToClose = TRUE;
	}
	if (m_pLink)
	{
		CloseCommLink(m_pLink);
		m_pLink = NULL;
	}

	OnSessionNotify(SESSION_END, (LPARAM)this);
	/*
	if(CanClose())
	{
		OnSessionNotify(SESSION_END, (LPARAM)this);
	}
	else
	{
		DelRef();
		TRACE("Can't Close \r\n");
	}
	*/
}

void CListenSessionNotify::Disconnect(BOOL bClose)
{
	m_bToClose = bClose;
	if(m_pLink)
	{
		m_pLink->Disconnect();
	}
}

BOOL CListenSessionNotify::IsNeedListen()
{
	if(!m_bListen || m_bToClose)
	{
		return FALSE;
	}
	return !m_bListening;
}

BOOL CListenSessionNotify::CanClose()
{
	if((m_nDataReady > 0) || (m_bListen && !m_bToClose))
	{
		return FALSE;
	}
	if(m_nSessionStatus == SS_Closed)
	{
		return TRUE;
	}
	//if(m_nSessionStatus != SS_NotOpen)
	if(m_nSessionStatus > SS_Open)	
	{
		return FALSE;
	}
	if((time(NULL) - m_SessionInfo.m_dwStart) > 20)
	{
		return TRUE;
	}
	return FALSE;
}

void CListenSessionNotify::GetCommuData(CommuData* pmuData)
{
	if(pmuData != NULL)
	{
		memcpy(pmuData, &m_muData, sizeof(CommuData));
	}
}

void CListenSessionNotify::SetCommuData(CommuData* pmuData)
{
	if(!m_bListen || memcmp(pmuData, &m_muData, sizeof(CommuData)) == 0)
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

void CListenSessionNotify::Relisten()
{
	if(!IsNeedListen())
	{
		return;
	}
	if(m_pLink == NULL || m_bCloseLink)
	{
		if(m_pLink)
		{
			CloseCommLink(m_pLink);
		}
		m_pLink = OpenCommLink(this, m_muData.m_szProtocol, m_nOpenMode);
		m_bCloseLink = FALSE;
	}
	if(m_pLink != NULL && m_muData.m_nPort != 0)
	{
		m_bListening = m_pLink->Listen(m_muData.m_nPort, m_muData.m_szAddress);
	}
}

BOOL CListenSessionNotify::Send(void *pData, int cbData, long nFlag/* = 0*/)
{
	if (m_pLink)
	{
		return m_pLink->Send((const char *)pData, cbData, nFlag);
	}
	return FALSE;
}

BOOL CListenSessionNotify::IsValidUser(const char* pszData, int cbData)
{
	const char *psz = "\nKernel ";
	if (cbData >= (int)strlen(psz) && !strncmp(pszData, psz, strlen(psz)))
	{
		int nLen = strlen(pszData);
		if(nLen < cbData)
		{
			m_SessionInfo.m_strUID = (pszData + nLen + 1);
		}
		return TRUE;
	}
	return FALSE;
}

CListenSessionNotify* CListenSessionNotify::ConstructSession()
{
	return new CListenSessionNotify(m_pParentWnd, NULL, FALSE, m_nOpenMode);
}

void CListenSessionNotify::OnReceivedData(const char* pszData, int cbData)
{
	if(m_pParentWnd && IsWindow(m_pParentWnd->m_hWnd) && pszData != NULL && cbData > 0)
	{
		CReceivedDataInfo rdInfo;
		rdInfo.m_pSession = this;
		rdInfo.m_pData    = pszData;
		rdInfo.m_lLength  = cbData;
		
		m_pParentWnd->SendMessage(WM_LISTENSESSIONNOTIFY, SESSION_RECEIVE, (LPARAM)&rdInfo);
	}
}

CString CListenSessionNotify::GetSessionName(int nMode/* = LS_ALL*/)
{
	CString strName;
	switch(nMode)
	{
		case LS_UID:
		{
			strName = m_SessionInfo.m_strUID;
			break;
		}
		case LS_PEERNAME:
		{
			strName = m_SessionInfo.m_strPeerName;
			break;
		}
		default:
		case LS_ALL:
		{
			strName = m_SessionInfo.m_strUID + "(" + m_SessionInfo.m_strPeerName + ")";
			break;
		}
	}
	return strName;
}

void CListenSessionNotify::GetSessionInfo(CListenSessionInfo& lsInfo)
{
	lsInfo.m_strPeerName = m_SessionInfo.m_strPeerName;
	lsInfo.m_strUID = m_SessionInfo.m_strUID;
	memcpy(&lsInfo.m_nTransTotalBytes, &m_SessionInfo.m_nTransTotalBytes, 
		    sizeof(CListenSessionInfo) - sizeof(CString) * 2);
}

void CListenSessionNotify::ResetSessionInfo()
{
	CSingleLock lock(m_pReceiveMutex);
	lock.Lock();
	m_SessionInfo.ResetData();
	lock.Unlock();
}

BOOL CListenSessionNotify::Release()
{
	if(m_nRefrence <= 0)
	{
		if(m_nSessionStatus == SS_Closed)
		{
			delete this;
			return TRUE;
		}
	}
	return FALSE;
}

void CListenSessionNotify::GetSessionInfoString(CString& strInfo)
{
	TCHAR szBuf[1024];
	_stprintf(szBuf, _T("\r\nThis:%x Ref:%d DR:%d SI:%d LINK:%x TC:%d CL:%d LS:%d LSI:%d IP:%s "), 
				(DWORD)this, m_nRefrence, m_nDataReady, m_nSessionStatus, (DWORD)m_pLink,
				m_bToClose, m_bCloseLink, m_bListen, m_bListening, m_SessionInfo.m_strPeerName);

	strInfo += szBuf;
}