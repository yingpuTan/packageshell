// NewCardPort.cpp: implementation of the CCardPort class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "CardPort.h"
#include "ntddndis.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

LPADAPTER g_pAdapter = NULL;

LPADAPTER Open(int nIndex, int nBuffer)
{
	TCHAR szNames[1024];
	ULONG uLength = 1024 * sizeof(TCHAR);
	if(PacketGetAdapterNames(szNames, &uLength))
	{		
		TCHAR  szAdapter[1024];
		memcpy(szAdapter, szNames, 1024 * sizeof(TCHAR));
#ifndef UNICODE
		WideCharToMultiByte(CP_ACP, 0, (const unsigned short *)szNames, 1024 * sizeof(TCHAR), szAdapter, 
					1024 * sizeof(TCHAR), NULL, NULL);
#endif
		TCHAR* pszName[50];
		int nCards = 0;
		pszName[nCards++] = szAdapter;
		for(int i = 0;i < (int)uLength; i++)
		{
			if(szAdapter[i] == TEXT('\0'))
			{
				if(szAdapter[i+1] == TEXT('\0'))
					break;
				else
				{
					pszName[nCards++] = &szAdapter[i+1];
					i++;
					if(nCards >= 50)
						break;
				}
			}
		}
		for(i = 0; i < nCards; i++)
		{
			npf_if_addr buffer;
			LONG		nEntries =1;
			PacketGetNetInfoEx(pszName[i], &buffer, &nEntries);
			TRACE(pszName[i]);
			TRACE(TEXT("\n"));			
		}

		if(nCards < 1)
			return NULL;

		if(nIndex > nCards)
			nIndex = 1;

		LPADAPTER lpAdapter = PacketOpenAdapter(pszName[nIndex - 1]);

		if(lpAdapter != NULL)
		{	
			NetType     Type;
			PacketGetNetType(lpAdapter, &Type);			

			PacketSetReadTimeout(lpAdapter, -1);
			PacketSetMode(lpAdapter, PACKET_MODE_CAPT);
			PacketSetBuff(lpAdapter, nBuffer * 1024);// * 1024);
			PacketSetMinToCopy(lpAdapter, 60);			
			PacketSetHwFilter(lpAdapter, NDIS_PACKET_TYPE_DIRECTED);
		}
		return lpAdapter;
	}
	return NULL;
}

LPADAPTER Open(const TCHAR* pszName, int nBuffer)
{
	if(pszName == NULL || nBuffer <= 0)
		return NULL;

	LPADAPTER lpAdapter = PacketOpenAdapter((char *)pszName);

	if(lpAdapter != NULL)
	{	
		PacketSetReadTimeout(lpAdapter, -1);
		PacketSetMode(lpAdapter, PACKET_MODE_CAPT);
		PacketSetBuff(lpAdapter, nBuffer * 1024);// * 1024);
		PacketSetMinToCopy(lpAdapter, 60);
		PacketSetHwFilter(lpAdapter, NDIS_PACKET_TYPE_DIRECTED);
	}
	return lpAdapter;
}

DWORD WINAPI ListenThread(LPVOID lpParam)
{
	ThreadInfo* pInfo = (ThreadInfo *)lpParam;
	if(pInfo == NULL || pInfo->m_pAdapter == NULL 
			|| pInfo->m_nSize <= 0 || pInfo->m_pCardPort == NULL 
			|| pInfo->m_pFlag == NULL)
		return 0L;

	LPPACKET lpPacket = PacketAllocatePacket();

	BOOL bGetData;
	char pData[MAX_ONERECV];

	long lLastPacket = 0;
	while(*pInfo->m_pFlag == 2)
	{
		bpf_stat stat;		
		bGetData = FALSE;
		if(PacketGetStats(pInfo->m_pAdapter, &stat))			
		{
			if(stat.bs_drop > 0)
			{
				TRACE(TEXT("Have Drop %04d Packets!\n"), stat.bs_drop);
			}
			
			if(stat.bs_recv > lLastPacket)//stat.bs_buffer > 0)
			{		
				lLastPacket = stat.bs_recv;
				
				bGetData = TRUE;
				PacketInitPacket(lpPacket, pData, MAX_ONERECV);

				int nDataLen = 0;
				if(PacketReceivePacket(pInfo->m_pAdapter, lpPacket, FALSE))
					nDataLen = lpPacket->ulBytesReceived;

				int nOffset = 20;

				int nLen = 6;				
				while(nLen < nDataLen)
				{
					BOOL bFinded = TRUE;
					int  nNext = 0;
					for(int i = 0; i< 6; i++)
					{
						if(*(pData + nLen + i) != (char)0xEE)
						{
							nNext = i;
							bFinded = FALSE;							
						}
					}

					if(!bFinded)
					{
						nLen += (nNext + 1);
						continue;
					}
									
					PacketHead* pHead = (PacketHead *)(pData + nLen - 6);

					if(pHead->m_wServered != 0xFFFF)
					{
						nLen += 6;
						continue;
					}


					nLen += pHead->m_cSize + pHead->m_dwPacketLength;

					for(i = 0;i < pInfo->m_nSize; i++)
					{
						if(pHead->m_dwPacketID == pInfo->m_pCardPort[i].m_dwConnectID)
						{							
							pInfo->m_pCardPort[i].ReceiveData((char *)pHead + pHead->m_cSize, pHead->m_dwPacketLength);
						}
					}
				}
			}
		}

		if(!bGetData)
		{
			for(int i = 0;i < pInfo->m_nSize; i++)
			{
				pInfo->m_pCardPort[i].OnIdle();
			}
			Sleep(10);
		}
	}
	
	PacketFreePacket(lpPacket);
	
	PacketCloseAdapter(pInfo->m_pAdapter);

	pInfo->m_pAdapter = NULL;
	return 0L;
}

BOOL GetMacAddress(LPCTSTR pszMac, unsigned char* pDestMac)
{
	CString strMac = pszMac;

	int nCount = 0;
	strMac += TEXT('.');
	int nPos = strMac.Find(TEXT('.'));
	while(nPos >= 0)
	{
		CString strOne = strMac.Left(nPos);
		strMac = strMac.Mid(nPos + 1);

		pDestMac[nCount++] = (unsigned char)_tcstol(strOne, NULL, 16);
		nPos = strMac.Find(TEXT('.'));
		if(nCount >= 6)
			break;
	}

	if(nCount == 6)
		return TRUE;

	return FALSE;
}

CCardPort::CCardPort()
{
	m_pAdapter = NULL;	
	
	m_lpSendPacket = NULL;
	m_lpRecvPacket = NULL;
		
	m_pDataMutex    = new CMutex;	
	m_nInMaxLen		= 0;
	m_nSendMaxLen   = 0;

	m_dwSendStatus  = 0;
	m_dwRecvStatus  = 0;
	
	m_dwConnectID   = 0;
	
	m_lSumSend		= 0;
	m_lSumRecv		= 0;

	m_pSendFileBuf  = NULL;
	m_pRecvFileBuf  = NULL;
	m_wSendStatus   = 0;

	m_dwSendTime	= 0;
	m_pCardHook		= NULL;
	CWinApp* pApp = AfxGetApp();
	PacketHead* pHead = (PacketHead *)m_pSendBuffer;
	if(pApp != NULL)
	{
		CString strDestMac = pApp->GetProfileString(TEXT("System"), TEXT("DestMacAddress"), TEXT(""));
		GetMacAddress(strDestMac, pHead->m_szDestMac);

		for(int i = 0;i < 6; i++)
			pHead->m_szSourceMac[i] = 0xEE;
	}
	pHead->m_cSize = sizeof(PacketHead);	
}

CCardPort::~CCardPort()
{		
	Close();

	if(m_pDataMutex != NULL)
		delete m_pDataMutex;


	if(m_pSendFileBuf != NULL)
		delete[] m_pSendFileBuf;

	if(m_pRecvFileBuf != NULL)
		delete[] m_pRecvFileBuf;
}

BOOL CCardPort::Open(LPCSTR lpszPortName, int cbInQueue, int cbOutQueue, DWORD dwBaudRate /* = 0 */)
{
	TCHAR szNames[1024];
	ULONG uLength = 1024 * sizeof(TCHAR);
	if(PacketGetAdapterNames(szNames, &uLength))
	{		
		TCHAR  szAdapter[1024];
		memcpy(szAdapter, szNames, 1024 * sizeof(TCHAR));
#ifndef UNICODE
		WideCharToMultiByte(CP_ACP, 0, (const unsigned short *)szNames, 1024 * sizeof(TCHAR), szAdapter, 
					1024 * sizeof(TCHAR), NULL, NULL);
#endif
		TCHAR* pszName[50];
		ULONG nCards = 0;
		pszName[nCards++] = szAdapter;
		for(ULONG i = 0;i < uLength; i++)
		{
			if(szAdapter[i] == TEXT('\0'))
			{
				if(szAdapter[i+1] == TEXT('\0'))
					break;
				else
				{
					pszName[nCards++] = &szAdapter[i+1];
					i++;
					if(nCards >= 50)
						break;
				}
			}
		}
		for(i = 0; i < nCards; i++)
		{
			TRACE(pszName[i]);
			TRACE(TEXT("\n"));			
		}

		m_pAdapter = PacketOpenAdapter(pszName[0]);
		if(m_pAdapter != NULL)
		{
			PacketSetReadTimeout(m_pAdapter, -1);
			PacketSetMode(m_pAdapter, PACKET_MODE_CAPT);
			PacketSetBuff(m_pAdapter, dwBaudRate * 1024);// * 1024);
			PacketSetMinToCopy(m_pAdapter, 60);
			PacketSetHwFilter(m_pAdapter, NDIS_PACKET_TYPE_DIRECTED);
			return TRUE;
		}
	}

	return FALSE;
}

BOOL CCardPort::Close()
{
	if(m_pAdapter != NULL)
	{
		if(m_lpSendPacket != NULL)
			PacketFreePacket(m_lpSendPacket);

		if(m_lpRecvPacket != NULL)
			PacketFreePacket(m_lpRecvPacket);

		m_lpRecvPacket = NULL;
		m_lpSendPacket = NULL;
//		PacketCloseAdapter(m_pAdapter);
//		m_pAdapter = NULL;
	}
	return TRUE;
}

BOOL CCardPort::Reopen()
{
	return FALSE;	
}

extern unsigned long GetMessageAuth(void* pBuffer, long lLength);

int CCardPort::Send(LPSTR lpszBuffer, int cbBuffer)
{		
	if(cbBuffer > 1514)
		cbBuffer = 1514;
	
	PacketHead *pHead = (PacketHead *)m_pSendBuffer;
	
	pHead->m_wServered = 0xFFFF;
	pHead->m_dwPacketID = m_dwConnectID;

	pHead->m_dwPacketLength = cbBuffer;	
	memcpy(m_pSendBuffer + sizeof(PacketHead), lpszBuffer, cbBuffer);

	m_nSendLength = pHead->m_cSize + pHead->m_dwPacketLength;
	
	m_lSumSend += cbBuffer;
	
	return Send();
}

int CCardPort::Send()
{
	if(m_nSendLength <= 0 || m_pAdapter == NULL)
		return 0;

	while(m_lpSendPacket == NULL)
		m_lpSendPacket = PacketAllocatePacket();

	PacketInitPacket(m_lpSendPacket, m_pSendBuffer, m_nSendLength);
	
	int nSended = 0;
	if(PacketSendPacket(m_pAdapter, m_lpSendPacket, TRUE))
		nSended = m_lpSendPacket->Length;	
	
	return nSended;	
}

int CCardPort::IsDuplex()
{
	return TRUE;
}

void CCardPort::ReceiveData(void *pszBuffer, int cbBuffer)
{
//	m_lSumRecv += cbBuffer;

	CommHead* pHead = (CommHead *)pszBuffer;
	if((pHead->m_nType & 0xFFFF0000 ) == TP_SENDFILE)
	{		
		switch(pHead->m_nType & 0xFFFF)
		{
			case FL_OK:
				SendFile(TRUE);
				break;
			
			case FL_FAILED:
				SendFile(FALSE);
				break;
				
			default:
				ReceiveFile(pszBuffer, cbBuffer);
				break;
		}
	}
}

BOOL CCardPort::Create()
{	
	return TRUE;
}

void CCardPort::SendFile(BOOL bSuccess /* = TRUE */)
{
	static int nSendedPacket = 0;
	static long lStart, lLength, lSign;

	if(m_pSendFileBuf == NULL || m_nSendFileLen <= 0)
		return;

	char* pData = (char *)m_pSendBuffer + sizeof(PacketHead);	

	CommHead*	 pHead		= (CommHead *)pData;
	FileContent* pContent   = (FileContent *)pData;
	FileHead*    pFile      = (FileHead *)pData;
	
	BOOL bWaitAns = TRUE;
	int nConten = 0;	
	switch(m_wSendStatus)
	{
		case FL_BEGIN:	
			if(bSuccess)
			{
				m_wSendStatus	  = FL_CONTENT;	
				nSendedPacket	  = 0;
			}
			else
			{
				m_wSendStatus     = FL_READY;
				SendFile();
				return;
			}
		case FL_CONTENT:

			if(!bSuccess)
			{
				nSendedPacket -= ONESENDPACK;
				if(nSendedPacket < 0)
					nSendedPacket = 0;

				m_nHaveSendLen = nSendedPacket * 1024;
			}

			if(m_nHaveSendLen >= m_nSendFileLen)
			{
				m_wSendStatus = FL_END;
				bWaitAns = TRUE;
				break;
			}

			if(nSendedPacket % ONESENDPACK == 0)
			{								
				lLength = 0;
				while(lLength <= 0)
				{
					lStart = m_nHaveSendLen;
//					lStart = (nSendedPacket / ONESENDPACK) * ONESENDPACK * 1024;
					if(m_nSendFileLen - lStart >= ONESENDPACK * 1024)
						lLength = ONESENDPACK * 1024;
					else if(m_nSendFileLen > lStart)
						lLength = m_nSendFileLen - lStart;
					else
					{
						nSendedPacket = (m_nHaveSendLen / 1024) * ONESENDPACK / ONESENDPACK;					
						break;
					}
					
//					m_nHaveSendLen = lStart;
					lSign     = GetMessageAuth(m_pSendFileBuf + lStart,	lLength);
				}
			}
			
			nSendedPacket++;
		
			if(nSendedPacket % ONESENDPACK != 0)
			{
				bWaitAns = FALSE;
			}

			if(m_nSendFileLen - m_nHaveSendLen > 1024)
			{
				nConten = 1024;
			}
			else 
				nConten = m_nSendFileLen - m_nHaveSendLen;

			if(nConten > 0)
			{
				pContent->m_lStartPos  = lStart;
				pContent->m_dwSign	   = (DWORD)lSign;
				pContent->m_lSumLength = lLength;
				
				pContent->m_lLength = nConten;
				pContent->m_lOffset = m_nHaveSendLen;
				m_nHaveSendLen += nConten;				
				if(m_nHaveSendLen >= m_nSendFileLen)
				{
					bWaitAns = TRUE;
				}
			}			
			break;

		case FL_END:
			if(!bSuccess)
			{
				m_wSendStatus = FL_READY;
				SendFile();
				return;
			}

			m_dwSendTime  = 0;
			m_wSendStatus = 0;			
#ifdef	_DEBUG
			{					
				CTime time = CTime::GetCurrentTime();
				CString strTime = time.Format(TEXT("%H:%M:%S")) + TEXT("\t");
				CString strLog;
	
				CString strBegin;
				strBegin.Format(TEXT("Begin. UID = 0x%04x, Tick = %08d, SessionID = %05d.\r\n"), m_dwConnectID, m_lSumRecv, m_lSessionID);
	
				m_lSumRecv = GetTickCount() - m_lSumRecv;			
				strLog.Format(TEXT("End.   UID = 0x%04x, Length = %05d, Time = %04d.\r\n"), m_dwConnectID, m_nSendFileLen, m_lSumRecv);
				strLog = strTime + strBegin + strTime + strLog;

				CFile file;
				if(file.Open(TEXT("send.log"), CFile::modeWrite))
				{
					file.Seek(0, CFile::end);
					file.Write(strLog.GetBuffer(0), strLog.GetLength());
					file.Close();
				}				
			}
#endif
			return;			

		case FL_READY:			
 			pFile->m_lSumLength			= m_nSendFileLen;
			pFile->m_lSessionID			= m_lSessionID;			
			m_wSendStatus				= FL_BEGIN;
			m_lSumRecv					= GetTickCount();
			break;
	}

	pHead->m_nType = TP_SENDFILE | m_wSendStatus;

	if(nConten > 0)
	{		
		pHead->m_lPacketSize  = sizeof(FileContent) + nConten;						
		memcpy(pContent->m_pData, m_pSendFileBuf + pContent->m_lOffset, nConten);
	}
	else
	{
		pHead->m_lPacketSize = sizeof(FileHead) + nConten;					
	}

	m_dwSendTime = GetTickCount();
	
	Send((char *)pData, pHead->m_lPacketSize);

	if(m_wSendStatus == FL_CONTENT && !bWaitAns)
	{		
		SendFile();		
	}
}

void CCardPort::ReceiveFile(void* pszBuffer, int cbBuffer)
{
	CommHead* pHead = (CommHead *)pszBuffer;
	switch(pHead->m_nType & 0xFFFF)
	{
	case FL_BEGIN:
			{			
				FileHead* pFile = (FileHead*)pHead;
				m_nRecvFileLen = pFile->m_lSumLength;
				m_lSessionID   = pFile->m_lSessionID;
				
				if(m_nRecvFileLen > (int)m_nInMaxLen)
				{
					m_nInMaxLen = m_nRecvFileLen;

					if(m_pRecvFileBuf != NULL)
					{
						delete[] m_pRecvFileBuf;
						m_pRecvFileBuf = NULL;						
					}
					m_pRecvFileBuf = new char[m_nRecvFileLen];
					while(m_pRecvFileBuf == NULL)
					{
						ASSERT(0);
						TRACE("Out of Memory!\n");
						m_pRecvFileBuf = new char[m_nRecvFileLen];
					}
				}
				
				SendAnsID(FL_OK);
				break;
			}
		case FL_CONTENT:
			{
				FileContent* pContent = (FileContent *)pHead;

				if((UINT)(pContent->m_lStartPos + pContent->m_lSumLength) > (UINT)m_nRecvFileLen
					|| (UINT)(pContent->m_lOffset + pContent->m_lLength) > (UINT)m_nRecvFileLen)
					break;

				memcpy(m_pRecvFileBuf + pContent->m_lOffset,
					pContent->m_pData, pContent->m_lLength);

				if(pContent->m_lStartPos + pContent->m_lSumLength ==
					pContent->m_lOffset + pContent->m_lLength)
				{
					if(pContent->m_dwSign == 
						GetMessageAuth(m_pRecvFileBuf + pContent->m_lStartPos, pContent->m_lSumLength))
						SendAnsID(FL_OK);
					else
						SendAnsID(FL_FAILED);

				}
			}
			break;

		case FL_END:
			if(m_pCardHook != NULL)
			{
				CTransmitStatus status;
				status.m_bSend = FALSE; 
				status.m_dwFileID = m_lSessionID;
				status.m_pszData =  m_pRecvFileBuf;
				status.m_lCurFilePos = m_nRecvFileLen;
				status.m_lDataTransmited = m_nRecvFileLen;
				status.m_lDataTotal = m_nRecvFileLen;
				(*m_pCardHook)(NULL, &status);
			}
			else
			{
				static int nFileNum = 0;
				CString strFilename;
				strFilename.Format(TEXT("Recv%03d.dat"), nFileNum++);
				CFile file;
				if(file.Open(strFilename, CFile::modeCreate | CFile::modeWrite))
				{
					file.Write(m_pRecvFileBuf, m_nRecvFileLen);
					file.Close();
				}
			}
			SendAnsID(FL_OK);
			break;
	}
}

void CCardPort::SendAnsID(WORD wID)
{
	CommHead  head;
	
	head.m_nType = TP_SENDFILE | wID;
	head.m_lPacketSize = sizeof(CommHead);
	
	Send((LPSTR)&head, sizeof(CommHead));
}

void CCardPort::SendFile(char *pszBuffer, int cbBuffer, long lSessionID)
{
	if(pszBuffer == NULL || cbBuffer <= 0)
		return;

	m_nHaveSendLen = 0;
	m_wSendStatus  = FL_READY;

	m_nSendFileLen = cbBuffer;
	if(cbBuffer > (int)m_nSendMaxLen)
	{
		if(m_pSendFileBuf != NULL)
			delete []m_pSendFileBuf;

		m_pSendFileBuf = new char[m_nSendFileLen];
		m_nSendMaxLen  = cbBuffer;
	}		
	
	m_lSessionID   = lSessionID;
	
	memcpy(m_pSendFileBuf, pszBuffer, cbBuffer);
	SendFile();
}

void CCardPort::SetCardPromptHook(CARDHOOK pFunc)
{
	m_pCardHook = pFunc;
}

void CCardPort::OnIdle()
{
	if(m_dwSendTime > 0)
	{
		if(GetTickCount() - m_dwSendTime > 5000)
		{
			m_wSendStatus = FL_READY;
			SendFile(FALSE);
		}
	}
}
