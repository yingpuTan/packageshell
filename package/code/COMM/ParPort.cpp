
#include "stdafx.h"
#include <winioctl.h>

#include "ecp.h"
#include "ParPort.h"

BOOL CParPort::Open(LPCSTR lpszPortName, int cbInQueue, int cbOutQueue, DWORD dwBaudRate)
{
	m_strPortName = lpszPortName;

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
	
	return TRUE;
}

BOOL CParPort::Close()
{
	CPortObject::Cleanup();
	return TRUE;
}

int CParPort::Receive(LPSTR lpszBuffer, int cbBuffer)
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
	if (cbBuffer > nCount)
	{
		nRead += abs(ReadComm(m_hComm, &lpszBuffer[nCount], cbBuffer - nCount));
	}
	
	return nRead;
}

int CParPort::GetCountOfBytesInInQueue(int nRef)
{
	if (m_hComm == INVALID_HANDLE_VALUE)
	{
		return 0;
	}
	
	unsigned long nCount = 0;
	unsigned long in = nRef;
	DWORD tmp = 0;
	if (!DeviceIoControl(m_hComm, IOCTL_ECP_GET_QUEUED_BYTES_COUNT, &in, sizeof(in), &nCount, sizeof(nCount), &tmp, NULL))
	{
		return 0;
	}
	
	return (int)nCount + m_nUnReceiveIndex;
}

BOOL CParPort::IsOutQueueEmpty()
{
	if (m_hComm == INVALID_HANDLE_VALUE)
	{
		return FALSE;
	}
	
	unsigned char bEmpty = 0;
	DWORD tmp = 0;
	if (!DeviceIoControl(m_hComm, IOCTL_ECP_IS_WRITE_OVER, NULL, 0, &bEmpty, sizeof(bEmpty), &tmp, NULL))
	{
		return FALSE;
	}
	
	return bEmpty;
}

void CParPort::SetIoDirection(int nDirection)
{
	if (m_hComm != INVALID_HANDLE_VALUE)
	{
		unsigned char ch = (unsigned char)nDirection;
		DWORD tmp = 0;
		if (!DeviceIoControl(m_hComm, IOCTL_ECP_SET_IO_DIRECTION, &ch, sizeof(ch), NULL, 0, &tmp, NULL))
		{
		}
	}
}
