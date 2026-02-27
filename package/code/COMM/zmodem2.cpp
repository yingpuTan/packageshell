
#include "stdafx.h"
#include <direct.h>
#include <io.h>
#include "zmodem.h"

ZModem::ZModem(void *pUserData) : CComProtocol(pUserData)
{

#ifdef _WIN32
	m_hTransmitThread = NULL;
	m_bServer = TRUE;
#else
	m_bServer = FALSE;
#endif
	m_pPromptProc = NULL;

	m_bCancelOperation = FALSE;
	m_bIsTransmiting = FALSE;
	//
	m_pfCurrentFile = NULL;    
	m_lStartPos = 0;
	//
	m_pstrSendFile = NULL;
	m_nFileIndex = -1;
	//
	m_nTransferStatus = 0;
	m_nErrorCode = 0;
	m_nErrorNumber = 0; 
	m_nMaxErrorNumber = DEFAULT_MAX_ERROR_NUMBER;
	m_nNoAckNumber = 0;
	m_nMaxNoAckNumber = DEFAULT_MAX_NO_ACK_NUMBER;
	//
	m_nMaxWaitPacketTime = DEFAULT_MAX_WAIT_PACKET_TIME;
	//	
	m_nPacketDataLen = MAX_PACKET_DATA_LEN;
	//
	m_nReceiveDataSize = 0;
	m_nSendPacketSize = 0;
	m_nWindowSize = DEFAULT_WINDOW_SIZE;
	m_nWindowNumber = 0;
	//
	m_nReturnCode = 0;
	
	m_pReceiveFiles = NULL;
	
	char szPath[128];
	GetModuleFileName(AfxGetApp()->m_hInstance, szPath, sizeof(szPath));
	for (int i = strlen(szPath) - 1; i >= 0 && szPath[i] != '\\'; i--);
	i++;
	szPath[i] = '\0';
	m_strReceiveFilePath = szPath;
	m_strReceiveFilePath += RECEIVE_FILE_SUBDIR;
	if (_access(m_strReceiveFilePath, 0) != 0)
	{
		_mkdir(m_strReceiveFilePath);
	}
	
	m_bHasRing = FALSE;
	m_dwMaxWaitRingTime = DEFAULT_MAX_WAIT_RING_TIME;
		
	m_bEverReceived = FALSE;
	m_bPeerHasDataToSend = FALSE;
}		

ZModem::~ZModem()
{
#ifdef _WIN32
	if (m_hTransmitThread != NULL)
	{
		TerminateThread(m_hTransmitThread, 0);
		CloseHandle(m_hTransmitThread);
	}
#endif	
	while (!m_lsSendData.IsEmpty())
	{
		CZModemDataBuffer *pBuf = (CZModemDataBuffer *)m_lsSendData.RemoveHead();
		delete pBuf;
	}
	while (!m_lsReceiveData.IsEmpty())
	{
		CZModemDataBuffer *pBuf = (CZModemDataBuffer *)m_lsReceiveData.RemoveHead();
		delete pBuf;
	}
}

struct TransmitInfo
{
	ZModem *pModemProt;
	BOOL bServer;
};

/////////////////////////////////////////////////////////////////////////////////
//

DWORD WINAPI TransmitProc(LPVOID lpParam)
{
	// the following code is temperory
	
	TransmitInfo *pInfo = (TransmitInfo *)lpParam;
	TransmitInfo Info;
	Info = *pInfo;
	delete pInfo;
	if (Info.bServer)
	{
		Info.pModemProt->ServerTransmitProc();
	}
	else
	{
		Info.pModemProt->ClientTransmitProc();
	}

	return 0;
}

///////////////////////////////////////////////////////////////////////////////
//

void ZModem::OnConnect()
{
	// do something first ?
	
	m_bCancelOperation = FALSE;
#ifdef _WIN32	
	if (m_hTransmitThread != NULL)
	{
		TerminateThread(m_hTransmitThread, 0);
		CloseHandle(m_hTransmitThread);
		m_hTransmitThread = NULL;
	}
	TransmitInfo *pInfo = new TransmitInfo;
	pInfo->pModemProt = this;
	pInfo->bServer = m_bServer;
	if ((m_hTransmitThread = CreateThread(NULL, 0, TransmitProc,
		(LPVOID)pInfo, 0, &m_dwTransmitThreadID)) == NULL)
	{
//		TRACE("Creating transmit  thread failed.\n");
	}	 
	else
	{
//		TRACE("transmit  thread created, handle = %lx.\n", m_hTransmitThread);
	}
#else
	TransmitInfo *pInfo = new TransmitInfo;
	pInfo->pModemProt = this;
	pInfo->bServer = m_bServer;
	TransmitProc((LPVOID)pInfo);
#endif
}

void ZModem::OnDisconnect()
{
	// do something such as terminate transmit thread ?
	
	m_bCancelOperation = TRUE;
/*
	if (m_pOnDisconnectProc)
	{
		(*m_pOnDisconnectProc)(m_pUserData, 0);
	}
*/
}

void ZModem::OnReceive()
{
/*
	if (m_pOnReceiveProc != NULL)
	{
		(*m_pOnReceiveProc)(m_pUserData, 0);
	}
*/
}

void ZModem::OnException()
{
/*
	if (m_pOnExceptionProc != NULL)
	{
		(*m_pOnExceptionProc)(m_pUserData, 0);
	}
*/
}

void ZModem::OnSend()
{
}

void ZModem::ServerTransmitProc()
{
/*
	if (m_bServer && m_pTransmitProc != NULL)
	{
		(*m_pTransmitProc)(m_pUserData, 0);
	}
	else
	{
//		m_pModem->DisconnectLine();
	}
*/
}

void ZModem::ClientTransmitProc()
{
/*
	if (!m_bServer && m_pTransmitProc != NULL)
	{
		(*m_pTransmitProc)(m_pUserData, 0);
	}
	else
	{
//		m_pModem->DisconnectLine();
	}
*/
}

BOOL ZModem::CreateRing()
{
	m_bHasRing = TRUE;
	m_pPort->SetIoDirection(0);
	m_bEverReceived = TRUE;
	m_dwLastReceiveTime = GetTickCount();
	{
		static DWORD nCount = 0;
		TRACE("create ring, %ld\n", nCount++);
	}
	return TRUE;
}

BOOL ZModem::HasRing()
{
	if (!m_bHasRing)
	{
		if (GetReceiveData2(FALSE) == RD_ReceiveDataOK)
		{
			if (CheckPacket() != 0)
			{
				CZModemDataBuffer *pBuf = new CZModemDataBuffer;
				pBuf->m_pszBuffer = new char [m_nReceiveDataSize];
				pBuf->m_cbBuffer = m_nReceiveDataSize;
				memcpy(pBuf->m_pszBuffer, m_szReceiveBuf, pBuf->m_cbBuffer);
				m_lsReceiveData.AddTail(pBuf);
			}
		}
	}
	if (!m_bHasRing && m_bEverReceived)
	{
		DWORD dwNow = GetTickCount();
		DWORD dwDiff;
		if (dwNow < m_dwLastReceiveTime)
		{
			dwDiff = (DWORD)0xffffffff - m_dwLastReceiveTime + dwNow;
		}
		else
		{
			dwDiff = dwNow - m_dwLastReceiveTime;
		}
		if (dwDiff > m_dwMaxWaitRingTime)
		{
			CreateRing();
		}
	}

	return m_bHasRing;
}

BOOL ZModem::PassRing(BOOL bHasDataToSend)
{
//	TRACE("pass ring\n");
	if (!m_bHasRing)
	{
		TRACE("no ring while calling PassRing.\n");
		return FALSE;
	}
	
	int nOldStatus = m_nTransferStatus;
	m_nTransferStatus = CS_SendRing;
	BuildPacket(TRUE, bHasDataToSend);
	SendPacket();
	m_bHasRing = !SwitchToReceive();

	m_nTransferStatus = nOldStatus;
	return !m_bHasRing;
}

BOOL ZModem::SwitchToReceive()
{
	BOOL bTimeout = FALSE;
	int nWait = 4;
	char *p = new char[1];
	if (*p % 2 == 0)
	{
		nWait++;
	}
	else
	{
		nWait--;
	}
	delete [] p;

	CTime tmStart = CTime::GetCurrentTime();
	while (1)
	{
		if (m_pPort->WritePendingData())
		{
			break;
		}
		if (IsUserBreak())
		{
			return FALSE;
		}
		CTimeSpan tmSpan = CTime::GetCurrentTime() - tmStart;
		if (tmSpan.GetTotalSeconds() > nWait)
		{
			TRACE("pass ring time out\n");
			bTimeout = TRUE;
			break;
		}
		Sleep(10);
	}

	if (!bTimeout)
	{
		tmStart = CTime::GetCurrentTime();
		while (!m_pPort->IsOutQueueEmpty())
		{
			if (IsUserBreak())
			{
				return FALSE;
			}
			CTimeSpan tmSpan = CTime::GetCurrentTime() - tmStart;
			if (tmSpan.GetTotalSeconds() > nWait)
			{
				TRACE("pass ring time out\n");
				bTimeout = TRUE;
				break;
			}
			Sleep(10);
		}
	}

	m_pPort->SetIoDirection(1);

	m_bEverReceived = TRUE;
	m_dwLastReceiveTime = GetTickCount();

	return TRUE;
}

BOOL ZModem::ReceivedPacket()
{
	if (m_bHasRing && !m_pPort->IsDuplex())
	{
		return FALSE;
	}

	if (!m_lsReceiveData.IsEmpty())
	{
		return TRUE;
	}
	return m_pPort->GetCountOfBytesInInQueue(11) > 10;
}
