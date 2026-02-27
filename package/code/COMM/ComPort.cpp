
#include "stdafx.h"
#include "comport.h"

CComPort::CComPort()
{
	m_dwBaudRate = 0;
	m_cbInQueue = 0;	
	m_cbOutQueue = 0;
	m_pszOutBuffer = NULL;
	//
	m_dwBaudRate = CBR_115200;
}

CComPort::~CComPort()
{
	Close();
}

BOOL CComPort::Open(LPCSTR lpszPortName, int cbInQueue, int cbOutQueue, DWORD dwBaudRate)
{
	m_strPortName = lpszPortName;
	
    m_cbInQueue = cbInQueue;
    m_cbOutQueue = cbOutQueue;

	if (dwBaudRate > 0)
	{
		m_dwBaudRate = dwBaudRate;
	}
	else
	{
		// default baud rate
		m_dwBaudRate = CBR_115200;
	}
	return Open();
}

BOOL CComPort::Open()
{
	if ((m_hComm = CreateFile(m_strPortName, GENERIC_READ | GENERIC_WRITE,
		0,                    // exclusive access
		NULL,                 // no security attrs
		OPEN_EXISTING,
		FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED, // overlapped I/O
		NULL )) == INVALID_HANDLE_VALUE)
	{
		//TRACE("Can not open port : %s.\n", lpszPortName);
		return FALSE;
	}
	// configure com port
	ConfigurePort();

	m_pszOutBuffer = new char[m_cbOutQueue];
	if (m_pszOutBuffer == NULL)
	{
		return FALSE;
	}

	//create event objects for I/O
	memset(&m_ReadOverlapped, 0, sizeof(m_ReadOverlapped));
	m_ReadOverlapped.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
	memset(&m_WriteOverlapped, 0, sizeof(m_WriteOverlapped));
	m_WriteOverlapped.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
	if (m_ReadOverlapped.hEvent == NULL || m_WriteOverlapped.hEvent == NULL)
	{
		//TRACE("new overlapped event failed, port : %s.\n", lpszPortName);
		Cleanup();
		return FALSE;
	}

	m_nUnReceiveIndex = 0;
	//
	m_bWriteBlocked = FALSE;

	SetCommMask(m_hComm, EV_RXCHAR | EV_TXEMPTY); 

	return TRUE;
}

BOOL CComPort::Reopen()
{
	Close();
	return Open();
}

BOOL CComPort::ConfigurePort()
{
	if (!SetupComm(m_hComm, m_cbInQueue, m_cbOutQueue))
	{
		////TRACE("Calling SetupComm failed, port : %s.\n", (const char *)m_strPortName);
		Cleanup();
		return FALSE;
	}
	DCB dcb;
	dcb.DCBlength = sizeof(DCB);
	if (!GetCommState(m_hComm, &dcb))
	{
		////TRACE("Calling GetCommState failed, port : %s.\n", (const char *)m_strPortName);
		Cleanup();
		return FALSE;
	}
	// general settings
	dcb.BaudRate = m_dwBaudRate;
	dcb.ByteSize = 8;
	dcb.StopBits = ONESTOPBIT;
	dcb.fBinary = TRUE;
	dcb.fParity = FALSE;
	dcb.Parity = NOPARITY; 
	// hardware handshaking
	dcb.fDtrControl = DTR_CONTROL_ENABLE;
	dcb.fRtsControl =  RTS_CONTROL_HANDSHAKE;
	dcb.fOutxCtsFlow = TRUE;	
	dcb.fOutxDsrFlow = FALSE;
	dcb.fDsrSensitivity = FALSE;
	// XON / XOFF enable
	dcb.fOutX = TRUE;
	dcb.fInX = TRUE;
	dcb.XonLim = XON_LIMIT;
	dcb.XoffLim = XOFF_LIMIT;
	dcb.XonChar = XON_CHAR;
	dcb.XoffChar = XOFF_CHAR;
	//
	dcb.fNull = FALSE;
	//dcb.fChEvt = FALSE;
	// Reading abort ?
	dcb.fAbortOnError = FALSE;
	
	if (!SetCommState(m_hComm, &dcb))
	{
		//TRACE("Calling SetCommState failed, port : %s.\n", (const char *)m_strPortName);
		Cleanup();
		return FALSE;
	}
	// clear input/output queue
	PurgeComm(m_hComm, PURGE_TXABORT | PURGE_RXABORT | PURGE_RXCLEAR | PURGE_TXCLEAR);
	DWORD dwError;
	ClearCommError(m_hComm, &dwError, NULL);
	// set timeouts for I/O
	COMMTIMEOUTS Timeout;
	Timeout.ReadIntervalTimeout = MAXDWORD;
	Timeout.ReadTotalTimeoutMultiplier = 0;
	Timeout.ReadTotalTimeoutConstant = 0;
	Timeout.WriteTotalTimeoutMultiplier = 0;
	Timeout.WriteTotalTimeoutConstant = 0;
	if (!SetCommTimeouts(m_hComm, &Timeout))
	{
		//TRACE("Calling SetCommTimeouts failed, port : %s.\n", (const char *)m_strPortName);
		Cleanup();
		return FALSE;
	}
	return TRUE;
}

void CComPort::Cleanup()
{
	// close com port
	if (m_hComm != INVALID_HANDLE_VALUE)
	{
		PurgeComm(m_hComm, PURGE_TXABORT | PURGE_RXABORT | PURGE_RXCLEAR | PURGE_TXCLEAR);
		DWORD dwError;
		ClearCommError(m_hComm, &dwError, NULL);
	}

	if (m_pszOutBuffer)
	{
		delete [] m_pszOutBuffer;
		m_pszOutBuffer = NULL;
	}
	
	CPortObject::Cleanup();
}

BOOL CComPort::Close()
{
	Cleanup();
	return TRUE;
}

int CComPort::Send(LPSTR lpszBuffer, int cbBuffer)
{
	COMSTAT status; 
	DWORD dwError;
	if (!ClearCommError(m_hComm, &dwError, &status))
	{
		return -1;
	}
	
	int nWrite = 0;	
	int nStart = 0;
	int nIndex = 0;

	for (int i = 0; i < cbBuffer; i++)
	{
		if (lpszBuffer[i] == ESCAPE_CHAR || lpszBuffer[i] == XON_CHAR || lpszBuffer[i] == XOFF_CHAR)
		{
			if (lpszBuffer[i] == ESCAPE_CHAR)
			{
				lpszBuffer[i] = 'e';
			}
			else if (lpszBuffer[i] == XON_CHAR)
			{
				lpszBuffer[i] = 'o';
			}
			else
			{
				lpszBuffer[i] = 'f';
			}
			//nWrite += abs(WriteComm(m_hComm, &lpszBuffer[nStart], i - nStart));
			memcpy(&m_pszOutBuffer[nIndex], &lpszBuffer[nStart], i - nStart);
			nIndex += i - nStart;
			nStart += i - nStart;
			//ClearCommError(m_hComm, &dwError, NULL);
			//char ch = ESCAPE_CHAR;
			//WriteComm(m_hComm, &ch, 1);
			m_pszOutBuffer[nIndex] = ESCAPE_CHAR;
			nIndex++;
			//ClearCommError(m_hComm, &dwError, NULL);
			i--;
		}
	}

	if (nStart < cbBuffer)
	{ 	
		memcpy(&m_pszOutBuffer[nIndex], &lpszBuffer[nStart], cbBuffer - nStart);
		nIndex += cbBuffer - nStart;
		//nWrite += abs(WriteComm(m_hComm, &lpszBuffer[nStart], cbBuffer - nStart));
	}
	
	return abs(WriteComm(m_hComm, m_pszOutBuffer, nIndex));
}

int CComPort::Receive(LPSTR lpszBuffer, int cbBuffer)
{
    int nCount = m_nUnReceiveIndex;
    if (cbBuffer < nCount)
    {
    	nCount = cbBuffer;
    }
    if (nCount > 0)
    {
    	memcpy(lpszBuffer, m_szUnReceiveBuffer, nCount);
    	if (nCount < m_nUnReceiveIndex)
    	{
    		memcpy(m_szUnReceiveBuffer, &m_szUnReceiveBuffer[nCount], m_nUnReceiveIndex - nCount);
    	}
   		m_nUnReceiveIndex = m_nUnReceiveIndex - nCount;
    }
	int nRead = nCount;
	int nUnreceive = nCount;
	DWORD dwError;
	COMSTAT status; 
	if (cbBuffer > nCount)
	{
		ClearCommError(m_hComm, &dwError, &status);
		if (status.cbInQue > 0)
		{
			nRead += abs(ReadComm(m_hComm, &lpszBuffer[nCount], cbBuffer - nCount));
		}
	}
	
	for (int i = nUnreceive; i < nRead; i++)
	{
		if (lpszBuffer[i] == ESCAPE_CHAR)
		{
			if (nRead - (i + 1) > 0)
			{
				memcpy(&lpszBuffer[i], &lpszBuffer[i + 1], nRead - (i + 1));
				nRead--;
			}
			else
			{
				CTime tmStart = CTime::GetCurrentTime();
				while (abs(ReadComm(m_hComm, &lpszBuffer[i], 1)) != 1)
				{
					ClearCommError(m_hComm, &dwError, NULL);
					CTimeSpan tmSpan = CTime::GetCurrentTime() - tmStart;
					if (tmSpan.GetTotalSeconds() > 2)
					{
						break;
					}
				}
			}
			if (lpszBuffer[i] == 'e')
			{
				lpszBuffer[i] = ESCAPE_CHAR;
			}
			else if (lpszBuffer[i] == 'o')
			{
				lpszBuffer[i] = XON_CHAR;
			}
			else
			{
				lpszBuffer[i] = XOFF_CHAR;
			}
		}
	}

	return nRead;
}

void CComPort::FlushCommBuffer(BOOL bClearInput, BOOL bClearOutput)
{
	DWORD dwFlags = 0;
	if (bClearInput)
	{
		m_nUnReceiveIndex = 0;
		dwFlags |= PURGE_RXCLEAR | PURGE_RXABORT;
	}
	if (bClearOutput)
	{
		dwFlags |= PURGE_TXCLEAR | PURGE_TXABORT;
	}
	PurgeComm(m_hComm, dwFlags);
	DWORD dwError;
	ClearCommError(m_hComm, &dwError, NULL);
	EscapeCommFunction(m_hComm, SETXON);
	ClearCommError(m_hComm, &dwError, NULL);
}

int CComPort::GetCountOfBytesInInQueue(int nRef)
{
	COMSTAT status; 
	DWORD dwError;
	if (!ClearCommError(m_hComm, &dwError, &status))
	{
		return -1;
	}
	
	return (int)status.cbInQue + m_nUnReceiveIndex;
}

BOOL CComPort::IsOutQueueEmpty()
{
	COMSTAT status; 
	DWORD dwError;
	if (!ClearCommError(m_hComm, &dwError, &status))
	{
		return -1;
	}
	
	return status.cbOutQue == 0;
}

