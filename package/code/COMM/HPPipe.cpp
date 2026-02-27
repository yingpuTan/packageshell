
#include "stdafx.h"
#include "pipewnd.h"
#include "hppipe.h"

///////////////////////////////////////////////////////////////////////////////////////////////////////
//

static HANDLE CreateMapFile(long nSize, const char *pszName)
{
	SECURITY_DESCRIPTOR sd;
	InitializeSecurityDescriptor(&sd, SECURITY_DESCRIPTOR_REVISION);
	SetSecurityDescriptorDacl(&sd, TRUE, NULL, FALSE);

	SECURITY_ATTRIBUTES sa;
	sa.nLength = sizeof(sa);
	sa.lpSecurityDescriptor = &sd;
	sa.bInheritHandle = TRUE;
	
	HANDLE hFile = CreateFileMapping((HANDLE)0xffffffff, &sa, PAGE_READWRITE, 0, nSize, pszName);
	
	return hFile;
}

#define DECLARE_MUTEX(mutex, bInitiallyOwn, lpszName) \
	SECURITY_DESCRIPTOR _sd; \
	InitializeSecurityDescriptor(&_sd, SECURITY_DESCRIPTOR_REVISION); \
	SetSecurityDescriptorDacl(&_sd, TRUE, NULL, FALSE); \
	SECURITY_ATTRIBUTES _sa; \
	_sa.nLength = sizeof(_sa); \
	_sa.lpSecurityDescriptor = &_sd; \
	_sa.bInheritHandle = TRUE; \
	CMutex mutex(bInitiallyOwn, lpszName, &_sa);

CMutex * CreateMyMutex(BOOL bInitiallyOwn, const char *lpszName)
{
	SECURITY_DESCRIPTOR _sd; 
	InitializeSecurityDescriptor(&_sd, SECURITY_DESCRIPTOR_REVISION); 
	SetSecurityDescriptorDacl(&_sd, TRUE, NULL, FALSE); 
	SECURITY_ATTRIBUTES _sa; 
	_sa.nLength = sizeof(_sa); 
	_sa.lpSecurityDescriptor = &_sd; 
	_sa.bInheritHandle = TRUE; 
	return new CMutex(bInitiallyOwn, lpszName, &_sa);
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////
//

CDataPipeInst::CDataPipeInst()
{
	m_bServer = FALSE;
	m_pReadMutex = NULL;
	m_pWriteMutex = NULL;
	m_hReadFile = NULL;
	m_hWriteFile = NULL;
	m_pszReadAddr = NULL;
	m_pszWriteAddr = NULL;
	m_bReadPending = FALSE;
	m_pwndNotify = NULL;
	m_pszReadBuffer = NULL;
	//
	m_nPipeID = -1;
	//
	m_nQueueSize = 0;
	//
	m_nPriority = 1;
}

CDataPipeInst::~CDataPipeInst()
{
	Close();
}

void CDataPipeInst::Close()
{
	if (m_pwndNotify)
	{
		if (IsWindow(m_pwndNotify->m_hWnd))
		{
			m_pwndNotify->DestroyWindow();
		}
		delete m_pwndNotify;
		m_pwndNotify = NULL;
	}
	if (m_pszReadAddr)
	{
		UnmapViewOfFile(m_pszReadAddr);
		m_pszReadAddr = NULL;
	}
	if (m_hReadFile)
	{
		CloseHandle(m_hReadFile);
		m_hReadFile = NULL;
	}
	if (m_pReadMutex)
	{
		delete m_pReadMutex;
		m_pReadMutex = NULL;
	}
	if (m_pszWriteAddr)
	{
		UnmapViewOfFile(m_pszWriteAddr);
		m_pszWriteAddr = NULL;
	}
	if (m_hWriteFile)
	{
		CloseHandle(m_hWriteFile);
		m_hWriteFile = NULL;
	}
	if (m_pWriteMutex)
	{
		delete m_pWriteMutex;
		m_pWriteMutex = NULL;
	}
	while (!m_lsPendingData.IsEmpty())
	{
		CPipeDataBuffer *pBuffer = (CPipeDataBuffer *)m_lsPendingData.RemoveHead();
		delete pBuffer;
	}
	if (m_pszReadBuffer)
	{
		delete [] m_pszReadBuffer;
		m_pszReadBuffer = NULL;
	}
	if (m_nPipeID >= 0)
	{
		HANDLE hFileMap = NULL;
		hFileMap = OpenFileMapping(FILE_MAP_ALL_ACCESS, FALSE, m_strPipeName);
		if (hFileMap)
		{
			char *psz = (char *)MapViewOfFile(hFileMap, FILE_MAP_ALL_ACCESS, 0, 0, 0);
			if (psz)
			{
				char szName[128];
				sprintf(szName, "%s.Mutex", (const char *)m_strPipeName);
				DECLARE_MUTEX(mutex, FALSE, szName);
				CSingleLock lock(&mutex);
				lock.Lock();
				CDataPipeInfo *pInfo = (CDataPipeInfo *)psz;
				pInfo->m_nStatus[m_nPipeID] = 0;
				lock.Unlock();
				UnmapViewOfFile(psz);
			}
			CloseHandle(hFileMap);
		}
		m_nPipeID = -1;
	}
}

BOOL CDataPipeInst::Open(const char *pszName)
{
	if(m_nPipeID >= 0)
	{
		return TRUE;
	}
	if(pszName != NULL && pszName[0] != '\0')
	{
		m_strPipeName = pszName;
	}
	if(m_strPipeName.IsEmpty())
	{
		return FALSE;
	}
	HANDLE hFileMap = NULL;
	hFileMap = OpenFileMapping(FILE_MAP_ALL_ACCESS, FALSE, m_strPipeName);
	if (!hFileMap)
	{
		return FALSE;
	}

	char *psz = (char *)MapViewOfFile(hFileMap, FILE_MAP_ALL_ACCESS, 0, 0, 0);
	if (!psz)
	{
		return FALSE;
	}

	char szName[128];
	sprintf(szName, "%s.Mutex", m_strPipeName);
	DECLARE_MUTEX(mutex, FALSE, szName);
	CSingleLock lock(&mutex);
	lock.Lock();

	BOOL bFound = FALSE;
	CDataPipeInfo *pInfo = (CDataPipeInfo *)psz;
	for (int i = 0; i < pInfo->m_nInstance; i++)
	{
		TRACE("check pipe %d.\n", i);
		if (pInfo->m_nStatus[i] == 0)
		{
			bFound = TRUE;
			break;
		}
		else
		{
			sprintf(szName, "%s.%d.Read", m_strPipeName, i);
			HANDLE hFile = OpenFileMapping(FILE_MAP_ALL_ACCESS, 
				FALSE, szName);		
			if (hFile)
			{
				char *pszAddr = (char *)MapViewOfFile(hFile, 
					FILE_MAP_ALL_ACCESS, 0, 0, 0);	
				if (pszAddr)
				{
					CPipeInstInfo *pInstInfo = (CPipeInstInfo *)pszAddr;
					sprintf(szName, "%s.%d.Read.Mutex", m_strPipeName, i);
					DECLARE_MUTEX(mutex2, FALSE, szName);
					CSingleLock lk(&mutex2);
					lk.Lock();
					if (!IsWindow(pInstInfo->m_hwndNotify))
					{
						pInstInfo->m_hwndNotify = NULL;
						bFound = TRUE;
					}
					lk.Unlock();
					UnmapViewOfFile(pszAddr);
				}
				CloseHandle(hFile);
			}		
			if (bFound)
			{
				break;
			}
		}

	}
	if (bFound)
	{
		//
		m_pwndNotify = new CPipeNotifyWnd(this);
		if (!m_pwndNotify || !m_pwndNotify->Create() || !IsWindow(m_pwndNotify->m_hWnd))
		{
			lock.Unlock();
			Close();
			return FALSE;
		}
		//
		sprintf(szName, "%s.%d.Read.Mutex", m_strPipeName, i);
		m_pReadMutex = CreateMyMutex(FALSE, szName);
		sprintf(szName, "%s.%d.Read", m_strPipeName, i);
		m_hReadFile = OpenFileMapping(FILE_MAP_ALL_ACCESS, 
			FALSE, szName);		
		if (m_hReadFile == NULL)
		{
			lock.Unlock();
			Close();
			return FALSE;
		}		
		m_pszReadAddr = (char *)MapViewOfFile(m_hReadFile, 
			FILE_MAP_ALL_ACCESS, 0, 0, 0);	
		if (!m_pszReadAddr)
		{
			lock.Unlock();
			Close();
			return FALSE;
		}
		CSingleLock lock2(m_pReadMutex);
		lock2.Lock();
		CPipeInstInfo *pInstInfo = (CPipeInstInfo *)m_pszReadAddr;
		pInstInfo->m_hwndNotify = m_pwndNotify->m_hWnd;
		lock2.Unlock();
		//
		sprintf(szName, "%s.%d.Write.Mutex", m_strPipeName, i);
		m_pWriteMutex = CreateMyMutex(FALSE, szName);
		sprintf(szName, "%s.%d.Write", m_strPipeName, i);
		m_hWriteFile = OpenFileMapping(FILE_MAP_ALL_ACCESS, 
			FALSE, szName);		
		if (m_hWriteFile == NULL)
		{
			lock.Unlock();
			Close();
			return FALSE;
		}		
		m_pszWriteAddr = (char *)MapViewOfFile(m_hWriteFile, 
			FILE_MAP_ALL_ACCESS, 0, 0, 0);	
		if (!m_pszWriteAddr)
		{
			lock.Unlock();
			Close();
			return FALSE;
		}
		CSingleLock lock3(m_pWriteMutex);
		lock3.Lock();
		pInstInfo = (CPipeInstInfo *)m_pszWriteAddr;
		pInstInfo->m_hwndNotify = m_pwndNotify->m_hWnd;
		lock3.Unlock();
		//
		m_nPipeID = i;
		pInfo->m_nStatus[i] = 1;
		lock.Unlock();
		return TRUE;
	}
	lock.Unlock();
	UnmapViewOfFile(psz);
	CloseHandle(hFileMap);

	return FALSE;
}

int CDataPipeInst::Read(char *pszBuffer, long cbBuffer, long *pcbRead)
{
//	if(m_nPipeID < 0)
//	{
//		*pcbRead = 0;
//		return PR_NO_DATA;
//	}
	char *pszBaseAddr;
	CMutex *pMutex;
	if (m_bServer)
	{
		pszBaseAddr = m_pszReadAddr;
		pMutex = m_pReadMutex;
	}
	else
	{
		pszBaseAddr = m_pszWriteAddr;
		pMutex = m_pWriteMutex;
	}
	if (!pszBaseAddr)
	{
		*pcbRead = 0;
		return PR_NO_DATA;
	}

	CPipeInstInfo *pInfo = (CPipeInstInfo *)pszBaseAddr;
	pszBaseAddr += sizeof(CPipeInstInfo);
	int nIndex = pInfo->m_lStartAddr;

	CSingleLock lock(pMutex);
	lock.Lock();

	long nTotal;
	if (!m_bReadPending)
	{
		if (pInfo->m_lDataSize < 4 + sizeof(long) || (nTotal = GetNextRecordInfo2(pInfo)) == 0)
		{
			*pcbRead = 0;
			lock.Unlock();
			return PR_NO_DATA;
		}
		nIndex = (nIndex + 4 + sizeof(long)) % pInfo->m_lTotalSize;
		pInfo->m_lStartAddr = (pInfo->m_lStartAddr + 4 + sizeof(long)) % pInfo->m_lTotalSize;
		pInfo->m_lDataSize -= 4 + sizeof(long);
	}
	else
	{
		nTotal = m_lReadRemained;
	}
	
	int nRead = nTotal;
	if (nRead > cbBuffer)
	{
		nRead = cbBuffer;
	}
	if (nRead > pInfo->m_lDataSize)
	{
		nRead = pInfo->m_lDataSize;
	}

	if (nRead > 0)
	{
		if (nIndex + nRead > pInfo->m_lTotalSize)
		{
			int nFirstCopy = pInfo->m_lTotalSize - nIndex;
			memcpy(pszBuffer, &pszBaseAddr[nIndex], nFirstCopy);
			memcpy(pszBuffer + nFirstCopy, pszBaseAddr, nRead - nFirstCopy);
		}
		else
		{
			memcpy(pszBuffer, &pszBaseAddr[nIndex], nRead);
		}
	}

	pInfo->m_lStartAddr = (pInfo->m_lStartAddr + nRead) % pInfo->m_lTotalSize;
	pInfo->m_lDataSize -= nRead;

	if (nRead > 0 && pInfo->m_lDataSize == 0)
	{
		if (m_bServer && IsWindow(pInfo->m_hwndNotify))
		{
			::PostMessage(pInfo->m_hwndNotify, WM_PIPE_NOTIFY, SB_EMPTY, 0);
		}
	}

	lock.Unlock();
	*pcbRead = nRead;
	if (nRead < nTotal)
	{
		m_bReadPending = TRUE;
		m_lReadRemained = nTotal - nRead;
		return PR_PART_RECORD;
	}
	else
	{
		m_bReadPending = FALSE;
		m_lReadRemained = 0;
		return PR_FULL_RECORD;
	}

	return PR_NO_DATA;
}

BOOL CDataPipeInst::Write(char *pszData, long cbData)
{
//	if(m_nPipeID < 0)
//	{
//		return FALSE;
//	}
	CPipeDataBuffer *pBuffer = new CPipeDataBuffer;
	if (!pBuffer)
	{
		return FALSE;
	}
	pBuffer->m_pszBuffer = new char[cbData];
	if (!pBuffer->m_pszBuffer)
	{
		delete pBuffer;
		return FALSE;
	}
	pBuffer->m_cbBuffer = cbData;
	memcpy(pBuffer->m_pszBuffer, pszData, cbData);

	CSingleLock lock(&m_mutex);
	lock.Lock();
	if (m_nQueueSize > 0 && m_lsPendingData.GetCount() > m_nQueueSize)
	{
		TRACE("ComDlv: throw a packet\n");
		CPipeDataBuffer *pTmp = (CPipeDataBuffer *)m_lsPendingData.RemoveHead();
		delete pTmp;
	}
	m_lsPendingData.AddTail(pBuffer);
	lock.Unlock();

	WritePendingData();

	return TRUE;
}

int CDataPipeInst::WritePendingData()
{
	int nRet = 0;
//	if(m_nPipeID < 0)
//	{
//		return 0;
//	}
	CSingleLock MyLock(&m_mutex);
	MyLock.Lock();
	if (m_lsPendingData.IsEmpty())
	{
		MyLock.Unlock();
		return nRet;
	}

	char *pszBaseAddr = NULL;
	CMutex *pMutex;
	if (m_bServer)
	{
		pszBaseAddr = m_pszWriteAddr;
		pMutex = m_pWriteMutex;
	}
	else
	{
		pszBaseAddr = m_pszReadAddr;
		pMutex = m_pReadMutex;
	}
	if (!pszBaseAddr)
	{
		MyLock.Unlock();
		return nRet;
	}

	CPipeInstInfo *pInfo = (CPipeInstInfo *)pszBaseAddr;
	pszBaseAddr += sizeof(CPipeInstInfo);

	CSingleLock lock(pMutex);
	lock.Lock();
	
	int nIndex = (pInfo->m_lStartAddr + pInfo->m_lDataSize) % pInfo->m_lTotalSize;

	while (!m_lsPendingData.IsEmpty() && pInfo->m_lTotalSize - pInfo->m_lDataSize > 4 + sizeof(long))
	{
		CPipeDataBuffer *pBuffer = (CPipeDataBuffer *)m_lsPendingData.GetHead();

		if (pBuffer->m_nIndex == 0)
		{
			for (int i = 0; i < 4; i++)
			{
				pszBaseAddr[nIndex] = 0x55;
				nIndex = (nIndex + 1) % pInfo->m_lTotalSize;
			}
			char *psz = (char *)&pBuffer->m_cbBuffer;
			for (i = 0; i < sizeof(pBuffer->m_cbBuffer); i++)
			{
				pszBaseAddr[nIndex] = psz[i];
				nIndex = (nIndex + 1) % pInfo->m_lTotalSize;
			}
			pInfo->m_lDataSize += 4 + sizeof(long);
			nRet += 4 + sizeof(long);
		}

		long nWrite = pBuffer->m_cbBuffer - pBuffer->m_nIndex;
		if (nWrite > pInfo->m_lTotalSize - pInfo->m_lDataSize)
		{
			nWrite = pInfo->m_lTotalSize - pInfo->m_lDataSize;
		}

		nRet += nWrite;
		pInfo->m_lDataSize += nWrite;

		if (nIndex + nWrite > pInfo->m_lTotalSize)
		{
			int nFirstCopy = pInfo->m_lTotalSize - nIndex;
			memcpy(&pszBaseAddr[nIndex], &pBuffer->m_pszBuffer[pBuffer->m_nIndex], nFirstCopy);
			pBuffer->m_nIndex += nFirstCopy;
			nWrite -= nFirstCopy;
			nIndex = 0;
			memcpy(pszBaseAddr, &pBuffer->m_pszBuffer[pBuffer->m_nIndex], nWrite);
		}
		else
		{
			memcpy(&pszBaseAddr[nIndex], &pBuffer->m_pszBuffer[pBuffer->m_nIndex], nWrite);
		}
		pBuffer->m_nIndex += nWrite;
		nIndex = (nIndex + nWrite) % pInfo->m_lTotalSize;

		if (pBuffer->m_nIndex >= pBuffer->m_cbBuffer)
		{
			m_lsPendingData.RemoveHead();
			delete pBuffer;
		}
	}

	lock.Unlock(); 	
	MyLock.Unlock();
	if (m_bServer && nRet > 0 && IsWindow(pInfo->m_hwndNotify))
	{
		::PostMessage(pInfo->m_hwndNotify, WM_PIPE_NOTIFY, RB_READY, 0);
	}
	
	return nRet;
}

long CDataPipeInst::GetNextRecordInfo2(CPipeInstInfo *pInfo)
{
	char *pszBaseAddr = (char *)pInfo + sizeof(CPipeInstInfo);
	int nIndex = pInfo->m_lStartAddr;

	BOOL bOk = TRUE;
	for (int i = 0; i < 4; i++)
	{
		if (pszBaseAddr[nIndex] != 0x55)
		{
			bOk = FALSE;
			break;
		}		
		nIndex = (nIndex + 1) % pInfo->m_lTotalSize;
	}

	if (!bOk)
	{
		pInfo->m_lStartAddr = 0;
		pInfo->m_lDataSize = 0;
		if (m_bServer && IsWindow(pInfo->m_hwndNotify))
		{
			::PostMessage(pInfo->m_hwndNotify, WM_PIPE_NOTIFY, SB_EMPTY, 0);
		}
		return 0;
	}

	long lDataRemained = 0;
	char *psz = (char *)&lDataRemained;
	for (i = 0; i < sizeof(lDataRemained); i++)
	{
		psz[i] = pszBaseAddr[nIndex];
		nIndex = (nIndex + 1) % pInfo->m_lTotalSize;
	}

	return lDataRemained;
}

BOOL CDataPipeInst::GetNextRecordInfo(BOOL &bNew, long &lDataRemained)
{
	if (m_bReadPending)
	{
		bNew = FALSE;
		lDataRemained = m_lReadRemained;
		return TRUE;
	}

	char *pszBaseAddr;
	CMutex *pMutex;
	if (m_bServer)
	{
		pszBaseAddr = m_pszReadAddr;
		pMutex = m_pReadMutex;
	}
	else
	{
		pszBaseAddr = m_pszWriteAddr;
		pMutex = m_pWriteMutex;
	}
	if (!pszBaseAddr)
	{
		bNew = FALSE;
		return FALSE;
	}
	
	CPipeInstInfo *pInfo = (CPipeInstInfo *)pszBaseAddr;

	CSingleLock lock(pMutex);
	lock.Lock();
	if (pInfo->m_lDataSize < 4 + sizeof(long))
	{
		lock.Unlock();
		return FALSE;
	}

	BOOL bRet = FALSE;
	if ((lDataRemained = GetNextRecordInfo2(pInfo)) > 0)
	{
		bNew = TRUE;
		bRet = TRUE;
	}
	else
	{
		bNew = FALSE;
	}

	lock.Unlock();
		
	return bRet;
}

void CDataPipeInst::OnReceive()
{
}

void CDataPipeInst::OnSend()
{
	WritePendingData();
}

void CDataPipeInst::SetPacketQueueSize(int nSize)
{
	m_nQueueSize = nSize;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////
//

struct CPipeHandle
{
	HANDLE m_hPipe;
	CPipeHandle()
	{
		m_hPipe = NULL;
	}
	~CPipeHandle()
	{
		if (m_hPipe)
		{
			CloseHandle(m_hPipe);
		}
	}
};

static CPipeHandle g_pipe;

BOOL CreateDataPipe(const char *pszName, CDataPipeInst *pInstance, int nInstance, long cbInBuf, long cbOutBuf)
{
	char szName[128];
	sprintf(szName, "%s.Mutex", pszName);
	DECLARE_MUTEX(mutex, FALSE, szName);
	CSingleLock lock(&mutex);
	lock.Lock();
	int nSize = sizeof(CDataPipeInfo) + nInstance - 1;	
	HANDLE hFileMap = CreateMapFile(nSize, pszName);
	if (hFileMap == NULL)
	{ 
		lock.Unlock();
		return FALSE;
	}
	BOOL bExisted = FALSE;
	if (GetLastError() == ERROR_ALREADY_EXISTS)
	{
		bExisted = TRUE;
	}

	g_pipe.m_hPipe = hFileMap;
		
	if (!bExisted)
	{
		char *pszView = (char *)MapViewOfFile(hFileMap, FILE_MAP_ALL_ACCESS, 0, 0, 0);		
		if (!pszView)
		{
			lock.Unlock();
			return FALSE;
		}
		CDataPipeInfo *pInfo = (CDataPipeInfo *)new char[nSize];
		memset(pInfo, 0, nSize);
		pInfo->m_nInstance = nInstance;	
		for (int i = 0; i < nInstance; i++)
		{
			pInfo->m_nStatus[i] = 0;
		}
		memcpy(pszView, pInfo, nSize);
		delete [] pInfo;
		UnmapViewOfFile(pszView);
	}
	
	for (int i = 0; i < nInstance; i++)
	{
		pInstance[i].m_bServer = TRUE;
		//
		sprintf(szName, "%s.%d.Read.Mutex", pszName, i);
		pInstance[i].m_pReadMutex = CreateMyMutex(FALSE, szName);
		sprintf(szName, "%s.%d.Read", pszName, i);
		pInstance[i].m_hReadFile = CreateMapFile(cbInBuf + sizeof(CPipeInstInfo), szName);		
		if (pInstance[i].m_hReadFile == NULL)
		{
			lock.Unlock();
			return FALSE;
		}		
		bExisted = (GetLastError() == ERROR_ALREADY_EXISTS);
		pInstance[i].m_pszReadAddr = (char *)MapViewOfFile(pInstance[i].m_hReadFile, 
			FILE_MAP_ALL_ACCESS, 0, 0, 0);	
		if (!pInstance[i].m_pszReadAddr)
		{
			lock.Unlock();
			return FALSE;
		}
		if (!bExisted)
		{
			CPipeInstInfo info;
			info.m_lTotalSize = cbInBuf;
			info.m_lStartAddr = 0;
			info.m_lDataSize = 0;
			info.m_hwndNotify = NULL;
			memcpy(pInstance[i].m_pszReadAddr, &info, sizeof(info));
		}
		//
		sprintf(szName, "%s.%d.Write.Mutex", pszName, i);
		pInstance[i].m_pWriteMutex = CreateMyMutex(FALSE, szName);
		sprintf(szName, "%s.%d.Write", pszName, i);
		pInstance[i].m_hWriteFile = CreateMapFile(cbOutBuf + sizeof(CPipeInstInfo), szName);
		if (pInstance[i].m_hWriteFile == NULL)
		{
			lock.Unlock();
			return FALSE;
		}		
		bExisted = (GetLastError() == ERROR_ALREADY_EXISTS);
		pInstance[i].m_pszWriteAddr = (char *)MapViewOfFile(pInstance[i].m_hWriteFile, 
			FILE_MAP_ALL_ACCESS, 0, 0, 0);	
		if (!pInstance[i].m_pszWriteAddr)
		{
			lock.Unlock();
			return FALSE;
		}
		if (!bExisted)
		{
			CPipeInstInfo info;
			info.m_lTotalSize = cbOutBuf;
			info.m_lStartAddr = 0;
			info.m_lDataSize = 0;
			info.m_hwndNotify = NULL;
			memcpy(pInstance[i].m_pszWriteAddr, &info, sizeof(info));
		}
	}

	lock.Unlock();

	return TRUE;
}

int GetUsedChannel(const char* pszName)
{
	HANDLE hFileMap = NULL;
	hFileMap = OpenFileMapping(FILE_MAP_READ, FALSE, pszName);
	int nUsed = 0;
	if (hFileMap)
	{
		char *psz = (char *)MapViewOfFile(hFileMap, FILE_MAP_READ, 0, 0, 0);
		if (psz)
		{
			char szName[128];
			sprintf(szName, "%s.Mutex", pszName);
			DECLARE_MUTEX(mutex, FALSE, szName);
			CSingleLock lock(&mutex);
			if(lock.Lock(1000))
			{
				CDataPipeInfo *pInfo = (CDataPipeInfo *)psz;
				for(int i = 0; i < pInfo->m_nInstance; i++)
				{
					if(pInfo->m_nStatus[i])
					{
						nUsed++;
					}
				}
				lock.Unlock();
			}
			UnmapViewOfFile(psz);
		}
		CloseHandle(hFileMap);
	}
	return nUsed;
}