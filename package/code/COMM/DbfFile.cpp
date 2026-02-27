// dbffile.cpp : 直接读取XBASE数据库
//

#include "stdafx.h"


#include "dbf.h"
#include "dbffile.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDbfFile::CDbfFile()
		: CFile()
{
	m_hMapHandle = NULL;	
	m_pMapBuffer = NULL;
	m_pMapBufferMaped = NULL;
	m_hMapEvent  = NULL;
	m_lRecordLen = 0;
	m_lRecordSum = 0;
	m_lPosition  = 0;
}

CDbfFile::CDbfFile(int hFile)
		: CFile(hFile)
{
	m_hMapHandle = NULL;	
	m_pMapBuffer = NULL;
	m_pMapBufferMaped = NULL;
	m_hMapEvent  = NULL;
	m_lRecordLen = 0;
	m_lRecordSum = 0;
	m_lPosition  = 0;
}

CDbfFile::CDbfFile(LPCTSTR lpszFileName, UINT nOpenFlags)
		: CFile(lpszFileName, nOpenFlags)
{
	m_hMapHandle = NULL;	
	m_pMapBuffer = NULL;
	m_pMapBufferMaped = NULL;
	m_hMapEvent  = NULL;
	m_lRecordLen = 0;
	m_lRecordSum = 0;
	m_lPosition  = 0;
}

CDbfFile::CDbfFile(LPCTSTR lpszFileName, long lRecordLen, long lRecordSum)
{
	OpenMapFile(lpszFileName, lRecordLen, lRecordSum);
}

BOOL CDbfFile::OpenMapFile(LPCTSTR lpszFileName, long lRecordLen, long lRecordSum)
{
	char szTemp[_MAX_PATH];
	_fullpath(szTemp, lpszFileName, _MAX_PATH);
	strupr(szTemp);
	m_strFileName = szTemp;
	
	if (GetVersion() < 0x80000000)// Windows NT
	{
		int nLen = strlen(szTemp);
		for(int i = 0; i < nLen; i++)
		{
			if(szTemp[i] == '\\')
			{
				szTemp[i] = 'A';
			}
		}
	}

	HANDLE hMapHandle = CreateFileMapping((HANDLE)0xFFFFFFFF,(LPSECURITY_ATTRIBUTES)NULL,
							PAGE_READWRITE,0, lRecordLen * lRecordSum + sizeof(FileFlag), szTemp);	
	if(hMapHandle == NULL)
	{
		DWORD dwError = GetLastError();
		return FALSE;
	}
	DWORD dwError = GetLastError();
	char* pBuffer = (char*)MapViewOfFile(hMapHandle, FILE_MAP_ALL_ACCESS, 0, 0, 0);
	if(pBuffer == NULL)
	{
		CloseHandle(hMapHandle);
		return FALSE;
	}
	m_lRecordLen = lRecordLen;
	m_lRecordSum = lRecordSum;

	m_hMapHandle = hMapHandle;
	m_pMapBufferMaped = pBuffer;
	if(dwError == 0)
	{
		memset(pBuffer, 0x20, lRecordLen * lRecordSum + sizeof(FileFlag));
		FileFlag* pFlag = (FileFlag*)pBuffer;
		
		pFlag->dbfHeadSize = sizeof(FileFlag);
		pFlag->flag        = 0x03;
		pFlag->RecordLen   = (short)lRecordLen;
		pFlag->RecordSum   = lRecordSum;

		m_pMapBuffer = pBuffer + pFlag->dbfHeadSize;		
	}
	else if(m_lRecordLen > 0)
	{
		FileFlag* pFlag = (FileFlag*)pBuffer;
		
		m_lRecordLen = pFlag->RecordLen;
		m_lRecordSum = pFlag->RecordSum;
		
		m_pMapBuffer = pBuffer + pFlag->dbfHeadSize;		
	}

	CString strEvent = "Event:";
	strEvent += szTemp;
	m_hMapEvent  = ::CreateEvent(NULL, TRUE, TRUE, strEvent);

	m_lPosition  = 0;
	m_bCloseOnDelete = TRUE;

	return TRUE;
}

LONG CDbfFile::Seek(LONG lOff, UINT nFrom)
{
	CSingleLock lock(&m_mutex);
	lock.Lock();
	if(m_pMapBuffer != NULL)
	{
		long lNewPosition;
		switch(nFrom)
		{
		case begin:
			lNewPosition = lOff;
			break;
		case current:
			lNewPosition = m_lPosition + lOff;
			break;
		case end:
			lNewPosition = m_lRecordLen * m_lRecordSum + lOff;
			break;
		}
		if(lNewPosition >= 0 && lNewPosition < m_lRecordLen * m_lRecordSum)
		{
			m_lPosition = lNewPosition;
		}
		return m_lPosition;
	}
	else if(m_hFile != (UINT)hFileNull)
	{
		try
		{
			return CFile::Seek(lOff, nFrom);
		}
		catch(CFileException e)
		{
			return 0;
		}
	}
	lock.Unlock();
	return 0;
}

UINT CDbfFile::Read(void* lpBuf, UINT nCount)
{
	if(m_hMapHandle != NULL && m_pMapBuffer != NULL)
	{
		int nRead = min(m_lRecordLen * m_lRecordSum - m_lPosition, (int)nCount);
		if(::WaitForSingleObject(m_hMapEvent, 10000)==WAIT_OBJECT_0)
		{
			::ResetEvent(m_hMapEvent);
			memcpy(lpBuf, m_pMapBuffer + m_lPosition, nRead);
			::SetEvent(m_hMapEvent);
		}
		return nRead;
	}
	else if(m_hFile != (UINT)hFileNull)
	{
		CSingleLock lock(&m_mutex);
		lock.Lock();
		try
		{
			return CFile::Read(lpBuf, nCount);
		}
		catch(CFileException e)
		{
			return 0;
		}
	}
	return 0;
}

void CDbfFile::Write(const void* lpBuf, UINT nCount)
{
	if(m_hMapHandle != NULL && m_pMapBuffer != NULL)
	{
		int nWrite = min(m_lRecordLen * m_lRecordSum - m_lPosition, (int)nCount);
		if(::WaitForSingleObject(m_hMapEvent, 10000)==WAIT_OBJECT_0)
		{
			::ResetEvent(m_hMapEvent);
			memcpy(m_pMapBuffer + m_lPosition, lpBuf, nWrite);
			::SetEvent(m_hMapEvent);
		}
	}
	else if(m_hFile != (UINT)hFileNull)
	{
		CSingleLock lock(&m_mutex);
		lock.Lock();
		try
		{
			CFile::Write(lpBuf, nCount);
		}
		catch(CFileException e)
		{
			return;
		}
	}
}

void CDbfFile::LockRange(DWORD dwPos, DWORD dwCount)
{
	if(m_hFile != (UINT)hFileNull)
	{
		try
		{
			CFile::LockRange(dwPos, dwCount);
		}
		catch(CFileException e)
		{
			return;
		}
	}
}

void CDbfFile::UnlockRange(DWORD dwPos, DWORD dwCount)
{
	if(m_hFile != (UINT)hFileNull)
	{
		try
		{
			CFile::UnlockRange(dwPos, dwCount);
		}
		catch(CFileException e)
		{
			return;
		}
	}
}

void CDbfFile::Close()
{
	if(m_hFile != (UINT)hFileNull)
	{
		try
		{
			CFile::Close();
		}
		catch(CFileException e)
		{
		}
	}
	if(m_pMapBufferMaped != NULL)
		UnmapViewOfFile(m_pMapBufferMaped);
	if(m_hMapHandle != NULL)
		CloseHandle(m_hMapHandle);
	if(m_hMapEvent != NULL)
		CloseHandle(m_hMapEvent);

	m_hMapHandle = NULL;	
	m_pMapBuffer = NULL;
	m_pMapBufferMaped = NULL;
	m_hMapEvent  = NULL;
	m_lRecordLen = 0;
	m_lRecordSum = 0;
	m_lPosition  = 0;
}

long CDbfFile::UpdateRecord(UINT nRecord,char* pData)
{
	if(nRecord < 1)
		nRecord = 1;
	nRecord--;
	if(m_pMapBuffer == NULL && m_hFile == (UINT) hFileNull)
	{
		return -1;
	}
	long lOffset = 0;
	if(m_pMapBuffer != NULL)
	{
		Seek(nRecord * m_lRecordLen, begin);
		Write(pData, m_lRecordLen);
	}
	else if(m_hFile != (UINT)hFileNull)
	{
		CSingleLock lock(&m_mutex);
		lock.Lock();
		try
		{
			FileFlag fFlag;
			memset(&fFlag, 0, sizeof(fFlag));
			SeekToBegin();
			DWORD dwRead;
			if (::ReadFile((HANDLE)m_hFile, &fFlag, sizeof(FileFlag), &dwRead, NULL))
			{
				lOffset = nRecord * fFlag.RecordLen + fFlag.dbfHeadSize;
				Seek(lOffset, begin);
				::WriteFile((HANDLE)m_hFile, pData, fFlag.RecordLen, &dwRead, NULL);
			}
		}
		catch(CFileException e)
		{
			//WriteErrorData("CDbfFile::UpdateRecord Failed", NULL, 0);
			TRACE("CDbfFile::UpdateRecord Failed %s");
			ASSERT(FALSE);
			return -1;
		}
	}
	return 0;
}

long CDbfFile::ReadRecord(char* pData, UINT nRecord)
{
	if(nRecord < 1)
		nRecord = 1;
	nRecord--;
	if(m_pMapBuffer == NULL && m_hFile == (UINT) hFileNull)
	{
		return -1;
	}
	long lOffset = 0;
	if(m_pMapBuffer != NULL)
	{
		Seek(nRecord * m_lRecordLen, begin);
		Read(pData, m_lRecordLen);
	}
	else
	{
		CSingleLock lock(&m_mutex);
		lock.Lock();
		try
		{
			FileFlag fFlag;
			memset(&fFlag, 0, sizeof(fFlag));
			SeekToBegin();
			DWORD dwRead;
			if (::ReadFile((HANDLE)m_hFile, &fFlag, sizeof(FileFlag), &dwRead, NULL))
			{
				lOffset = nRecord * fFlag.RecordLen + fFlag.dbfHeadSize;
				Seek(lOffset, begin);
				::ReadFile((HANDLE)m_hFile, pData, fFlag.RecordLen, &dwRead, NULL);
			}
		}
		catch(CFileException e)
		{
			return 0;
		}
	}
	return 0;
}

long CDbfFile::GetRecordLen()
{
	if(m_pMapBuffer != NULL)
	{
		return m_lRecordLen;
	}
	else if(m_hFile != (UINT) hFileNull)
	{
		CSingleLock lock(&m_mutex);
		lock.Lock();
		try
		{
			FileFlag fFlag;
			memset(&fFlag, 0, sizeof(fFlag));
			SeekToBegin();
			DWORD dwRead;
			if (::ReadFile((HANDLE)m_hFile, &fFlag, sizeof(FileFlag), &dwRead, NULL))
			{
				return fFlag.RecordLen;
			}
		}
		catch(CFileException e)
		{
			return 0;
		}
	}
	return 0;
}

long CDbfFile::GetRecordSum()
{
	if(m_pMapBuffer != NULL)
	{
		return m_lRecordSum;
	}
	else if(m_hFile != (UINT) hFileNull)
	{
		CSingleLock lock(&m_mutex);
		lock.Lock();
		try
		{
			FileFlag fFlag;
			memset(&fFlag, 0, sizeof(fFlag));
			SeekToBegin();
			DWORD dwRead;
			if (::ReadFile((HANDLE)m_hFile, &fFlag, sizeof(FileFlag), &dwRead, NULL))
			{
				return fFlag.RecordSum;
			}
		}
		catch(CFileException e)
		{
			return 0;
		}
	}
	return 0;
}

BOOL CDbfFile::IsOpen()
{
	if(m_pMapBuffer == NULL && m_hFile == (UINT) hFileNull)
	{
		return FALSE;
	}
	return TRUE;
}
