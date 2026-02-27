
#include "stdafx.h"
#include "PortObj.h"

CPortObject::CPortObject()
{
	m_hComm = INVALID_HANDLE_VALUE;
	//
	memset(&m_ReadOverlapped, 0, sizeof(m_ReadOverlapped));
	memset(&m_WriteOverlapped, 0, sizeof(m_WriteOverlapped));
	m_bWriteBlocked = FALSE;
	//
	m_nUnReceiveIndex = 0;
}

CPortObject::~CPortObject()
{
	Close();
}

void CPortObject::Cleanup()
{
	if (m_hComm != INVALID_HANDLE_VALUE)
	{
		CloseHandle(m_hComm);
		m_hComm = INVALID_HANDLE_VALUE;
	}

	if (m_ReadOverlapped.hEvent)
	{
		CloseHandle(m_ReadOverlapped.hEvent);
		m_ReadOverlapped.hEvent = NULL;
	} 
	if (m_WriteOverlapped.hEvent)
	{
		CloseHandle(m_WriteOverlapped.hEvent);
		m_WriteOverlapped.hEvent = NULL;
	} 
}

BOOL CPortObject::CanSend()
{
	if (m_bWriteBlocked)
	{
		DWORD dwBytesWritten;
		if (GetOverlappedResult(m_hComm, &m_WriteOverlapped, &dwBytesWritten, FALSE))
		{
			m_bWriteBlocked = FALSE;
		}
		else if (GetLastError() == ERROR_IO_INCOMPLETE)
		{
			return FALSE;
		}
		m_bWriteBlocked = FALSE;
	}
	return TRUE;
}

BOOL CPortObject::UnReceive(LPCSTR lpszBuffer, int cbBuffer)
{
	if ((int)sizeof(m_szUnReceiveBuffer) - m_nUnReceiveIndex < cbBuffer)
	{
		return FALSE;
	}
	memcpy(&m_szUnReceiveBuffer[m_nUnReceiveIndex], lpszBuffer, cbBuffer);
	m_nUnReceiveIndex += cbBuffer;
	return TRUE;
}

BOOL CPortObject::WritePendingData()
{
	WriteComm(m_hComm, NULL, 0);
	return !m_bWriteBlocked;
}

int CPortObject::WriteComm(HANDLE hComm, LPCSTR lpszBuffer, int cbBuffer)
{
	DWORD dwBytesWritten = 0;

	if (m_bWriteBlocked)
	{
		CTime tmStart = CTime::GetCurrentTime();
		BOOL bTimeout = FALSE;
		while (1)
		{
			if (GetOverlappedResult(m_hComm, &m_WriteOverlapped, &dwBytesWritten, FALSE) || GetLastError() != ERROR_IO_INCOMPLETE)
			{
				break;
			}
			Sleep(10);
			CTimeSpan tmSpan = CTime::GetCurrentTime() - tmStart;
			if (tmSpan.GetTotalSeconds() > 15)
			{
				bTimeout = TRUE;
				break;
			}
		}
		if (bTimeout)
		{
			Reopen();
		}
	}

	m_bWriteBlocked = FALSE;
	if (cbBuffer <= 0)
	{
		return 0;
	}

	if (!WriteFile(m_hComm, lpszBuffer, cbBuffer, &dwBytesWritten, &m_WriteOverlapped))
	{
		if (GetLastError() == ERROR_IO_PENDING)
		{
			m_bWriteBlocked = TRUE;
		}
	}
	dwBytesWritten = cbBuffer;
	return dwBytesWritten;
}

int CPortObject::ReadComm(HANDLE hComm, LPSTR lpszBuffer, int cbBuffer)
{
	DWORD dwBytesRead;
	if (!ReadFile(m_hComm, lpszBuffer, cbBuffer, &dwBytesRead, &m_ReadOverlapped))
	{
		if (GetLastError() == ERROR_IO_PENDING)
		{
			GetOverlappedResult(m_hComm, &m_ReadOverlapped, &dwBytesRead, TRUE);
		}
	}
	return dwBytesRead;
}

