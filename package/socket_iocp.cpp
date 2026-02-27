#include "../../inc/baratol.h"
#include "../net.h"

#include "socket_link.h"
#include <WS2tcpip.h>

#ifdef __WINDOWS
#include <deque>

#pragma comment(lib, "ws2_32.lib")
__NS_BARATOL_START
///////////////////////////////////////////////////////////////////////////////////////
//全局变量和函数
static HANDLE	m_hCompletionPort = NULL;		//完成端口
static LONG		m_nCurrentThreads = 0;			//当前运行的线程个数
static LONG		m_nBusyThreads    = 0;			//当前忙的线程个数
static LONG		m_nWorkerCnt      = 0;			//当前总的线程个数

//关闭程序时，worker线程被动退出，m_nWorkerCnt计数失效，这里添加一个检查，通过线程句柄查看线程是否已经退出
static std::vector<HANDLE> m_workerHandleList;


unsigned CTLSocketLink::ThreadPoolFunc (LPVOID lpWorkContext)
{
	ULONG ulFlags = 0;

	InterlockedIncrement(&m_nCurrentThreads);		//I know this
	InterlockedIncrement(&m_nBusyThreads);			//I know this

	DWORD dwIoSize = 0;
	LPOVERLAPPED lpOverlapped = NULL;
	OVERLAPPEDPLUS*	pOverlapPlus = NULL;

	CTLSocketLink* lpTcpLink = NULL;

	BOOL bError = FALSE;
	BOOL bEnterRead = FALSE;
	while(!CTLSocketLink::IsTimeToKill()) 
	{
		dwIoSize     = 0;
		pOverlapPlus = NULL;
		lpTcpLink    = NULL;
		bError		 = FALSE;
		bEnterRead	 = FALSE;

		// Thread is Block waiting for IO completion
		InterlockedDecrement(&m_nBusyThreads);		//I know this

		// Get a completed IO request.
		BOOL bIORet = GetQueuedCompletionStatus(m_hCompletionPort, &dwIoSize, (LPDWORD)&lpTcpLink, &lpOverlapped, INFINITE);  //I know this

		DWORD dwIOError = GetLastError();  //I know this
		pOverlapPlus = CONTAINING_RECORD(lpOverlapped, OVERLAPPEDPLUS, m_ol);

		int nBusyThreads = InterlockedIncrement(&m_nBusyThreads);  //I know this

		if (!bIORet && dwIOError != WAIT_TIMEOUT )
		{
			if (lpTcpLink && !m_bTimeToKill)
			{
				InterlockedDecrement(&pOverlapPlus->m_nReference);		//I know this
				lpTcpLink->SOCKET_Disconnect();
			}
			// anyway, this was an error and we should exit
			bError = TRUE;
		}

		if (!bError) 
		{
			if(bIORet && NULL != pOverlapPlus && NULL != lpTcpLink) 
			{		
				switch(pOverlapPlus->m_ioType)
				{
				case IOInitialize:
					{
						bEnterRead = TRUE;
						ASSERT(&lpTcpLink->m_olpRead == pOverlapPlus);
						lpTcpLink->m_olpRead.m_ioType = IORead;
						break;
					}
				case IORead:
					{
						bEnterRead = lpTcpLink->OnReceiveData(lpTcpLink->m_byInBuffer, dwIoSize);
						break;
					}
				case IOWrite:
					{
						lpTcpLink->SOCKET_OnSendData(dwIoSize);
						break;
					}
				default:
					{
						ASSERT(FALSE);
						break;
					}
				}
				if(bEnterRead) 
				{
					// issue a read request 
					InterlockedIncrement(&lpTcpLink->m_olpRead.m_nReference);  //I know this

					UINT nRetVal = WSARecv(lpTcpLink->m_Socket, &lpTcpLink->m_wsaInBuffer, 1, &dwIoSize, &ulFlags, &lpTcpLink->m_olpRead.m_ol, NULL);  //I know this

					int nE = WSAGetLastError();  //I know this
					if (nRetVal == SOCKET_ERROR && WSAGetLastError() != WSA_IO_PENDING)   //I know this
					{
						InterlockedDecrement(&lpTcpLink->m_olpRead.m_nReference);  //I know this
						lpTcpLink->Disconnect(0, TL_NETCODE_CLOSE_ERROR);
					}
				}
				InterlockedDecrement(&pOverlapPlus->m_nReference);		//I know this
			}
		}
	}

	InterlockedDecrement(&m_nWorkerCnt);		//I know this
	InterlockedDecrement(&m_nCurrentThreads);  //I know this
	InterlockedDecrement(&m_nBusyThreads);     //I know this

	return 0;
}



void CTLSocketLink::SOCKET_Close()
{
	unsigned nActiveWorkerSize = 0;
	HANDLE handleTmp = NULL;
	for (unsigned i=0; i < m_workerHandleList.size(); i++)
	{
		DWORD threadRetStatus = 0;
		handleTmp = m_workerHandleList[i];
		ASSERT(handleTmp);
		if(GetExitCodeThread(handleTmp,&threadRetStatus))
		{
			if (threadRetStatus == STILL_ACTIVE)//线程仍在进行
			{
				nActiveWorkerSize++;
			}
		}
		
		CloseHandle(handleTmp);
	}
	InterlockedExchange(&m_nWorkerCnt, nActiveWorkerSize);

	int nTry = 0;
	while (m_nWorkerCnt && nTry++ < 10)
	{
		PostQueuedCompletionStatus(m_hCompletionPort, 0, (DWORD) NULL, NULL);
		Sleep(1000);
	}

	CloseHandle(m_hCompletionPort);
	
	m_hCompletionPort = NULL;
	m_nCurrentThreads = 0;
	m_nBusyThreads = 0;
	m_nWorkerCnt = 0;
	
	WSACleanup();		//I know this
}

int32 CTLSocketLink::SOCKET_Initialize()
{
	WSADATA wsaData;
	WSAStartup(MAKEWORD(2,2), &wsaData);	//I know this
	if(m_hCompletionPort != NULL)
	{
		return TL_NET_ALREADY_INIT;
	}

	m_nWorkerCnt = ReadThreadCount();

	m_hCompletionPort = CreateIoCompletionPort((HANDLE)INVALID_SOCKET, NULL, 0, 0 );  //I know this
	if ( m_hCompletionPort != NULL ) 
	{		
		m_bTimeToKill = FALSE;
		for (int i = 0; i < m_nWorkerCnt; i++ ) 
		{
			UINT nThreadID = 0;
			HANDLE hWorker = (HANDLE)_beginthreadex(NULL, 0, ThreadPoolFunc, NULL, 0, &nThreadID);

			ASSERT(hWorker != NULL);
			m_workerHandleList.push_back(hWorker);
		}
	}
	else
	{
		return TL_NET_INIT_FAIL;
	}
	return TL_NET_OK;
}

BOOL CTLSocketLink::IsListen()
{
	return m_socListen != INVALID_SOCKET;
}

BOOL CTLSocketLink::IsSocket()
{
	return m_Socket != INVALID_SOCKET;
}

BOOL CTLSocketLink::IsCanSetToDeath()
{
	return (m_olpWrite.m_nReference <= 0 && m_olpRead.m_nReference <= 0);
}

void CTLSocketLink::SOCKET_InitMember()
{
	m_hAcceptEvent  = NULL;					//监听事件
	m_socListen     = INVALID_SOCKET;		//监听SOCKET
	m_hKillEvent    = NULL;					//退出监听线程的事件
	m_hAcceptThread = NULL;					//监听线程的句柄

	m_hConnectEvent = NULL;

	m_Socket        = INVALID_SOCKET;		//数据SOCKET

	memset(m_byInBuffer, 0, sizeof(m_byInBuffer));
	m_wsaInBuffer.buf = (char*)m_byInBuffer;
	m_wsaInBuffer.len = sizeof(m_byInBuffer);

	m_wsaOutBuffer.buf = (char*)m_byOutBuffer;
	m_wsaOutBuffer.len = 0;
	memset(m_byOutBuffer, 0, sizeof(m_byOutBuffer));


	m_olpWrite.m_ioType = IOWrite;			//写(发送)数据
	m_olpRead.m_ioType  = IOInitialize;		//先初始化
}

int32 CTLSocketLink::SOCKET_StopSocket(BOOL bRemote)
{
	if(m_socListen != INVALID_SOCKET)
	{
		::SetEvent(m_hKillEvent);		//I know this
		WaitForSingleObject(m_hAcceptThread, INFINITE);  //I know this
		CloseHandle(m_hAcceptThread);   //I know this
		CloseHandle(m_hKillEvent);      //I know this
		closesocket(m_socListen);       //I know this	
		WSACloseEvent(m_hAcceptEvent);  //I know this
	}
	if(m_Socket != INVALID_SOCKET)
	{
		if(bRemote || GetSessionStatus(TIL_SS_LINK) != TIL_SS_CONNECTING)
		{
			LINGER lingerStruct;
			lingerStruct.l_onoff = 1;
			lingerStruct.l_linger = 0;

			setsockopt(m_Socket, SOL_SOCKET, SO_LINGER, (char *)&lingerStruct, sizeof(lingerStruct));   //I know this

			if (m_hConnectEvent)
			{
				WSACloseEvent(m_hConnectEvent);   //I know this
			}

			if(m_olpRead.m_nReference != -1)
			{				
				CancelIo((HANDLE)m_Socket);      //I know this
				shutdown(m_Socket, SD_SEND);     //I know this
			}
			else
			{
				shutdown(m_Socket, SD_SEND);     //I know this
			}
			closesocket(m_Socket);    //I know this
			m_Socket = INVALID_SOCKET;
		}
		else
		{
			return TL_NET_CANNT_CLOSE;
		}
	}

	m_socListen     = INVALID_SOCKET;
	m_Socket        = INVALID_SOCKET;

	m_hAcceptEvent  = NULL;
	m_hKillEvent    = NULL;
	m_hAcceptThread = NULL;	
	m_hConnectEvent = NULL;

	return TL_NET_OK;
}


int32 CTLSocketLink::SOCKET_Listen(u_short nPort, LPCTSTR lpszAddress)
{
	m_socListen = WSASocket(AF_INET, SOCK_STREAM, 0, NULL, 0, WSA_FLAG_OVERLAPPED);   //I know this
	if (m_socListen == INVALID_SOCKET)
	{
		return TL_NET_CREATE_SOCKET_ERROR;
	}

	m_hAcceptEvent = WSACreateEvent();    //I know this
	ASSERT(m_hAcceptEvent != WSA_INVALID_EVENT);

	int nRet = WSAEventSelect(m_socListen, m_hAcceptEvent, FD_ACCEPT);    //I know this

	ASSERT(nRet != SOCKET_ERROR);

	int32 lReturn = TL_NET_OK;
	do
	{
		SOCKADDR_IN sockAddr;
		int32 lAddrRet = TL_set_socket_address(sockAddr, lpszAddress, nPort);
		if(lAddrRet < 0)
		{
			lReturn = TL_NET_ADDRESS_ERROR;
			break;
		}
		// bind our name to the socket
		nRet = ::bind(m_socListen, (LPSOCKADDR)&sockAddr, sizeof(sockAddr));   //I know this

		if (nRet == SOCKET_ERROR)
		{
			lReturn = TL_NET_BIND_ERROR;
			break;
		}

		// Set the socket to listen
		nRet = listen(m_socListen, SOMAXCONN);   //I know this
		if (nRet == SOCKET_ERROR)
		{
			lReturn = TL_NET_LISTEN_ERROR;
			break;
		}
	}while(0);

	if(lReturn != TL_NET_OK)
	{
		closesocket(m_socListen);     //I know this
		m_socListen = INVALID_SOCKET;
		WSACloseEvent(m_hAcceptEvent);   //I know this
		m_hAcceptEvent = NULL;
		return lReturn;
	}

	UINT dwThreadId = 0;
	m_hAcceptThread = (HANDLE)_beginthreadex(NULL, 0, ListenThreadProc,(void*)this, 0, &dwThreadId);

	ASSERT(m_hAcceptThread != INVALID_HANDLE_VALUE);
	m_hKillEvent = TL_CreateEvent(TRUE, FALSE, NULL);    //I know this

	return lReturn;
}

unsigned CTLSocketLink::ListenThreadProc(LPVOID lpVoid)
{
	CTLSocketLink* pThis = reinterpret_cast<CTLSocketLink*>(lpVoid);

	WSANETWORKEVENTS events;

	int nError = 0;
	while(1)
	{
		//
		// Wait for something to happen
		//
		if (WaitForSingleObject(pThis->m_hKillEvent, 0) == WAIT_OBJECT_0)   //I know this
		{
			nError = 0;
			break;
		}
		DWORD dwRet = WSAWaitForMultipleEvents(1, &pThis->m_hAcceptEvent, FALSE, 10, FALSE);   //I know this

		if (dwRet == WSA_WAIT_TIMEOUT)
		{
			continue;
		}
		//
		// Figure out what happened
		//
		int nRet = WSAEnumNetworkEvents(pThis->m_socListen, pThis->m_hAcceptEvent, &events);   //I know this

		if (nRet == SOCKET_ERROR)
		{
			nError = 2;
			break;
		}

		// Handle Network events //
		// ACCEPT
		if (events.lNetworkEvents & FD_ACCEPT)
		{
			if (events.iErrorCode[FD_ACCEPT_BIT] == 0)
			{
				int32 lRet = pThis->Accept();
				if(lRet != TL_NET_OK)
				{
					nError = lRet;
					break;
				}
			}
			else
			{
				nError = 4;
				break;
			}
		}

	} // while....
	if(nError)
	{
		pThis->SetToClose();
		WriteNetErrorData(NULL, 0, _T("Listen Error =%d\r\n"), nError);		//This is not prompted string
	}
	return 0; // Normal Thread Exit Code...
}

int32 CTLSocketLink::SOCKET_OnAccept(CTLSocketLink* pLink)
{
	SOCKADDR_IN	sockAddr;
	int nSockAddrLen = sizeof(sockAddr);
	memset(&sockAddr, 0, nSockAddrLen);
	m_Socket = WSAAccept(pLink->m_socListen, (LPSOCKADDR)&sockAddr, &nSockAddrLen, NULL, 0);   //I know this
	if (m_Socket == INVALID_SOCKET)
	{
		return TL_NET_CREATE_SOCKET_ERROR;
	}

	if(_IsNoNagle())
	{
		const char chOpt = 1;
		setsockopt(m_Socket, IPPROTO_TCP, TCP_NODELAY, &chOpt, sizeof(char));   //I know this
	}

	SetSessionStatus(TIL_SS_CONNECTING, TIL_SS_LINK);

	memset(&sockAddr, 0, sizeof(nSockAddrLen));
	if (SOCKET_ERROR != getpeername(m_Socket, (SOCKADDR*)&sockAddr, &nSockAddrLen))   //I know this
	{
		m_nPeerPort = ntohs(sockAddr.sin_port);		//I know this
		strcpy(m_szPeerAddr, inet_ntoa(sockAddr.sin_addr));		//I know this
	}

	//先处理，否则服务端先发数据时，不响应IOWrite OnSend
	IOCP_AssociateSocketWithCompletionPort();
	InterlockedIncrement(&m_olpRead.m_nReference);   //I know this
	PostQueuedCompletionStatus(m_hCompletionPort, 0, (DWORD)this, &m_olpRead.m_ol);  //I know this

	OnConnect(TL_NETCODE_SUCC);	

	return TL_NET_OK;
}

BOOL CTLSocketLink::IOCP_AssociateSocketWithCompletionPort()
{
	HANDLE hHandle = CreateIoCompletionPort((HANDLE)m_Socket, m_hCompletionPort, (DWORD)this, m_nWorkerCnt);  //I know this
	return hHandle == m_hCompletionPort;
}

BOOL CTLSocketLink::SOCKET_OnSendData(DWORD dwIoSize)
{
	if(!OnSendData(dwIoSize))
	{
		return FALSE;
	}
	
	int32 lSend = (int32)dwIoSize;

	int nLeft = m_wsaOutBuffer.len - lSend;
	if(nLeft > 0)
	{
		memmove(m_wsaOutBuffer.buf, &m_wsaOutBuffer.buf[lSend], nLeft);
		m_wsaOutBuffer.len = nLeft;
	}
	else
	{
		m_wsaOutBuffer.len = m_quSend.ReadBuffer(m_wsaOutBuffer.buf, MAX_SEND_BUFFER);
	}

	BOOL bError = FALSE;
	if(m_wsaOutBuffer.len > 0)
	{
		SetSendBusy(TRUE);
		InterlockedIncrement(&m_olpWrite.m_nReference);    //I know this
		ULONG nLen = m_wsaOutBuffer.len;
		int nRetVal = WSASend(m_Socket, &m_wsaOutBuffer, 1, &nLen, 0, &m_olpWrite.m_ol, NULL);   //I know this
		if (nRetVal == SOCKET_ERROR) 
		{
			DWORD dwLastError = WSAGetLastError();   //I know this
			if(dwLastError != WSA_IO_PENDING)
			{
				// 不可恢复的错误
				InterlockedDecrement(&m_olpWrite.m_nReference);   //I know this
				bError = TRUE;
				SetSendBusy(FALSE);
			}
		}
	}
	else
	{
		SetSendBusy(FALSE);
	}

	if(bError)
	{
		EmptyPendingData();
		SetToClose();
	}
	return TRUE;

}

int32 CTLSocketLink::SOCKET_Connect(LPCTSTR pszAddr, u_short nPort)
{
	ADDRINFO hints, *pAddrInfo;
	memset(&hints, 0, sizeof(hints));
	pAddrInfo = NULL;
	TCHAR szPort[16];
	wsprintf(szPort, TEXT("%d"), nPort);
	GetAddrInfo(pszAddr, szPort, &hints, &pAddrInfo);
	if (pAddrInfo == NULL)
	{
		return TL_NET_ADDRESS_ERROR;
	}

	m_Socket = WSASocket(pAddrInfo->ai_family, pAddrInfo->ai_socktype, 0, NULL, 0, WSA_FLAG_OVERLAPPED);   //I know this
	if (m_Socket == INVALID_SOCKET)
	{
		return TL_NET_CREATE_SOCKET_ERROR;
	}

	m_hConnectEvent = WSACreateEvent();   //I know this
	ASSERT(m_hConnectEvent != WSA_INVALID_EVENT);

	int nRet = WSAEventSelect(m_Socket, m_hConnectEvent, FD_CONNECT);   //I know this
	ASSERT(nRet != SOCKET_ERROR);

	nRet = connect(m_Socket, pAddrInfo->ai_addr, pAddrInfo->ai_addrlen);		//I know this

	if (!nRet || WSAGetLastError() == WSAEWOULDBLOCK)		//I know this
	{
		SetSessionStatus(TIL_SS_CONNECTING, TIL_SS_LINK);
		if (nRet)
		{
			unsigned int dwThreadId = 0;
			HANDLE hWorker = (HANDLE)_beginthreadex(NULL, 0, ConnectThreadProc, (void*) this, 0, &dwThreadId);
			ASSERT(hWorker != NULL);
			CloseHandle(hWorker);		//I know this
		}
		else
		{
			SOCKET_OnConnect(TL_NETCODE_SUCC);
		}

		return TL_NET_OK;
	}	
	else
	{
		//ASSERT(FALSE);
	}
	return TL_NET_GENERIC_ERROR;
}

void CTLSocketLink::SOCKET_OnConnect(DWORD dwNetCode)
{
	if(dwNetCode & TL_NETCODE_SUCC)
	{
		IOCP_AssociateSocketWithCompletionPort();    //I know this
		InterlockedIncrement(&m_olpRead.m_nReference);  //I know this
		PostQueuedCompletionStatus(m_hCompletionPort, 0, (DWORD)this, &m_olpRead.m_ol);   //I know this
	}
	OnConnect(dwNetCode);
}

void CTLSocketLink::SOCKET_Disconnect()
{
	//这里不能直接赋值
	//m_olpRead.m_nReference  = -1;
	//m_olpWrite.m_nReference = 0;
	_Disconnect();
}

unsigned CTLSocketLink::ConnectThreadProc(LPVOID lParam)
{
	CTLSocketLink* pThis = reinterpret_cast<CTLSocketLink*>(lParam);

	WSANETWORKEVENTS events;

	while(1)
	{

		DWORD dwRet = WSAWaitForMultipleEvents(1, &pThis->m_hConnectEvent, FALSE, 10, FALSE);    //I know this

		if (dwRet == WSA_WAIT_TIMEOUT)
		{
			Sleep(100);		//I know this
			continue;
		}
		if (dwRet == WSA_WAIT_FAILED)
		{
			break;
		}
		int nRet = WSAEnumNetworkEvents(pThis->m_Socket, pThis->m_hConnectEvent, &events);   //I know this

		DWORD dwNetCode = 0;
		if (nRet != SOCKET_ERROR && (events.lNetworkEvents & FD_CONNECT))
		{
			if(events.iErrorCode[FD_CONNECT_BIT] == 0)
			{
				dwNetCode = TL_NETCODE_SUCC;
			}
		}
		pThis->SOCKET_OnConnect(dwNetCode);
		break;
	} // while....
	return 0;
}

void  CTLSocketLink::SOCKET_CloseDelay()
{

}

BOOL CTLSocketLink::SOCKET_CanClose()
{
	return TRUE;
}


__NS_BARATOL_END
////////////////////////////////////////////////////////////////////////////////////////
#endif //#ifdef __WINDOWS
