// mempage.cpp : implementation file
//

#include "stdafx.h"
#include "mempage.h"
#include "fileobj.h"

#include <afxmt.h>
#include <io.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/locking.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <share.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifdef  _USE_MEMPAGE

#define ID_EVENT 100

/////////////////////////////////////////////////////////////////////////////

#define PF_NEEDSWAP			0x0001		//可以交换
#define PF_CANFREE			0x0002		//交换完毕，可以释放页面

#define DEFAULT_SWAP_SPEED	6			//缺省的交换速度

/////////////////////////////////////////////////////////////////////////////
//页面数据

HANDLE g_hPageMap = NULL;

CPageBufferHeadInfo* g_pPageHeadInfo = NULL;

CPageInfo* g_pPageInfo = NULL;

CPageFileSharedData*  g_pPageFileShared = NULL;
/////////////////////////////////////////////////////////////////////////////
//

static CPageFile*     g_pPageFile = NULL;
static CPageFileWnd*  g_pPageFileWnd = NULL;
static CMutex*		  g_pGlobalMutex = NULL;

/////////////////////////////////////////////////////////////////////////////
//全局函数
BOOL InitPageInfo(CPageBufferHeadInfo* pHeadInfo);
void EndPageInfo();

BOOL InitPageInfo(CPageBufferHeadInfo* pHeadInfo)
{
	if(g_pGlobalMutex != NULL)
	{
		return TRUE;
	}
	int i = 0;
	char szMutex[128];
	strcpy(szMutex, pHeadInfo->m_szBufferID);
	strcat(szMutex, "Mutex");
	g_pGlobalMutex = new CMutex(FALSE, szMutex);
	CSingleLock lock(g_pGlobalMutex);
	lock.Lock();
	try
	{
		DWORD dwPageInfoSize, dwPageFileSize;
		g_hPageMap = OpenFileMapping(FILE_MAP_WRITE, FALSE, pHeadInfo->m_szBufferID);
		BOOL bExist = TRUE;
		if(g_hPageMap == NULL)
		{
			dwPageInfoSize = (DWORD)sizeof(CPageInfo) * pHeadInfo->m_nPageTotal;
			dwPageFileSize = (DWORD)sizeof(CPageFileSharedData) * pHeadInfo->m_nFileTotal;
			DWORD dwSize = sizeof(CPageBufferHeadInfo) + dwPageInfoSize + dwPageFileSize;
			g_hPageMap = CreateFileMapping((HANDLE)0xFFFFFFFF,(LPSECURITY_ATTRIBUTES)NULL,
							PAGE_READWRITE,0, dwSize, pHeadInfo->m_szBufferID);
			if(g_hPageMap == NULL)
			{
				throw;
			}
			bExist = FALSE;
		}
		g_pPageHeadInfo = (CPageBufferHeadInfo*)MapViewOfFile(g_hPageMap,FILE_MAP_ALL_ACCESS,0,0,0);
		if(g_pPageHeadInfo == NULL)
		{
			throw;
		}
		if(!bExist)
		{
			memcpy(g_pPageHeadInfo, pHeadInfo, sizeof(CPageBufferHeadInfo));
		}
		g_pPageInfo = (CPageInfo*)((char*)g_pPageHeadInfo + sizeof(CPageBufferHeadInfo));
		dwPageInfoSize = (DWORD)sizeof(CPageInfo) * g_pPageHeadInfo->m_nPageTotal;
		g_pPageFileShared = (CPageFileSharedData*)((char*)g_pPageInfo + dwPageInfoSize);
		if(!bExist)
		{
			for(i = 0; i < g_pPageHeadInfo->m_nPageTotal; i++)
			{
				g_pPageInfo[i].InitData();
				if(i != (g_pPageHeadInfo->m_nPageTotal - 1))
				{
					g_pPageInfo[i].m_nNextPhyPage = i + 1;
				}
			}
			for(i = 0; i < g_pPageHeadInfo->m_nFileTotal; i++)
			{
				g_pPageFileShared[i].InitData();
			}
		}
		g_pPageFile = new CPageFile[g_pPageHeadInfo->m_nFileTotal];
		if(g_pPageFile == NULL)
		{
			throw;
		}
		for(i = 0; i < g_pPageHeadInfo->m_nFileTotal; i++)
		{
			g_pPageFile[i].InitData(&g_pPageFileShared[i]);
		}

		g_pPageFileWnd = new CPageFileWnd(g_pPageHeadInfo->m_nScanTime);
		if (!g_pPageFileWnd)
		{
			throw;
		}
		if (!g_pPageFileWnd->Create())
		{
			throw;
		}
	}
	catch(...)
	{
		lock.Unlock();
		EndPageInfo();
		return FALSE;
	}
	lock.Unlock();
	return TRUE;
}

void EndPageInfo()
{
	if(g_pGlobalMutex == NULL)
	{
		return;
	}
	CSingleLock lock(g_pGlobalMutex);
	lock.Lock();
	if (g_pPageFileWnd)
	{
		if (IsWindow(g_pPageFileWnd->m_hWnd))
		{
			DestroyWindow(g_pPageFileWnd->m_hWnd);
		}
		delete g_pPageFileWnd;
		g_pPageFileWnd = NULL;
	}
	if(g_pPageHeadInfo != NULL)
	{
		if(g_pPageFile != NULL)
		{
			for(int i = 0; i < g_pPageHeadInfo->m_nFileTotal; i++)
			{
				g_pPageFile[i].Close(TRUE);
			}
			delete[] (char*)g_pPageFile;
			g_pPageFile = NULL;
		}
		UnmapViewOfFile(g_pPageHeadInfo);
		g_pPageHeadInfo = NULL;
		g_pPageInfo = NULL;
		g_pPageFileShared = NULL;
	}
	if(g_hPageMap != NULL)
	{
		CloseHandle(g_hPageMap);
		g_hPageMap = NULL;
	}
	lock.Unlock();
	delete g_pGlobalMutex;
	g_pGlobalMutex = NULL;
}

/////////////////////////////////////////////////////////////////////////////
//静态函数
static long AllocPage()
{
	if(g_pGlobalMutex == NULL)
	{
		return -1;
	}
	CSingleLock lock(g_pGlobalMutex);
	lock.Lock();
	long nVal = g_pPageHeadInfo->m_nValPageHead;
	if(nVal != -1)
	{
		g_pPageHeadInfo->m_nCurValPage--;
		g_pPageHeadInfo->m_nValPageHead = g_pPageInfo[nVal].m_nNextPhyPage;
		g_pPageInfo[nVal].m_nNextPhyPage = -1;
		if (g_pPageHeadInfo->m_nUsePageTail == -1)
		{
			g_pPageHeadInfo->m_nUsePageTail = nVal;
			g_pPageHeadInfo->m_nUsePageHead = nVal;
		}
		else
		{
			g_pPageInfo[g_pPageHeadInfo->m_nUsePageTail].m_nNextPhyPage = nVal;
			g_pPageHeadInfo->m_nUsePageTail = nVal;
		}
	}	
	lock.Unlock();	
	return nVal;
} 

static long FreePage(long nPage)
{
	if(g_pGlobalMutex == NULL)
	{
		return -1;
	}
	CSingleLock lock(g_pGlobalMutex);
	lock.Lock();
	long nTemp = g_pPageHeadInfo->m_nUsePageHead;
	long nPrev = -1;
	while(nTemp != -1)
	{
		if(nTemp == nPage)
		{
			break;
		}
		nPrev = nTemp;
		nTemp = g_pPageInfo[nTemp].m_nNextPhyPage;
	}	
	if(nTemp != -1)
	{
		if(nPrev != -1)
		{
			g_pPageInfo[nPrev].m_nNextPhyPage = g_pPageInfo[nTemp].m_nNextPhyPage;
		} 
		else
		{
			g_pPageHeadInfo->m_nUsePageHead = g_pPageInfo[nTemp].m_nNextPhyPage;
		}
		if (g_pPageHeadInfo->m_nUsePageTail == nTemp)
		{
			g_pPageHeadInfo->m_nUsePageTail = nPrev;
		}
		g_pPageInfo[nTemp].m_nNextLogPage = -1;
		g_pPageInfo[nTemp].m_nPrevLogPage = -1;
		g_pPageInfo[nTemp].m_nUseCount    = 0;
		g_pPageInfo[nTemp].m_nSwapFlag    = 0;
		g_pPageInfo[nTemp].m_lPageNo      = 0;
		g_pPageInfo[nTemp].m_dwStartTime  = 0;
		g_pPageInfo[nTemp].m_nFile        = -1;		
		g_pPageInfo[nTemp].m_nNextPhyPage = g_pPageHeadInfo->m_nValPageHead;
		g_pPageHeadInfo->m_nValPageHead   = nTemp;
		g_pPageHeadInfo->m_nCurValPage++;
	}
	lock.Unlock();
	return nTemp;
} 

static void CheckUsedPage()
{
	if(g_pGlobalMutex == NULL)
	{
		return;
	}
	CSingleLock lock(g_pGlobalMutex);
	lock.Lock();
	long nTemp = g_pPageHeadInfo->m_nUsePageHead;
	int nSwap = 0;
	DWORD dwNow = time(NULL);
	while(nTemp != -1)
	{
		if((g_pPageInfo[nTemp].m_nUseCount < 1) && 
		   ((short)(dwNow - g_pPageInfo[nTemp].m_dwStartTime) > g_pPageHeadInfo->m_nHoldTime))
		{
			g_pPageInfo[nTemp].m_nSwapFlag = PF_NEEDSWAP;
			nSwap++;
		}
		else
		{
			if(g_pPageInfo[nTemp].m_nUseCount >= 1)
			{
				g_pPageInfo[nTemp].m_dwStartTime = dwNow;
			}
			g_pPageInfo[nTemp].m_nUseCount = 0;
		}
		if (nSwap > g_pPageHeadInfo->m_nPageTotal / 2)
		{
			break;			
		} 
		nTemp = g_pPageInfo[nTemp].m_nNextPhyPage;
	}
	if (nSwap > 0)
	{
		g_pPageHeadInfo->m_nSwapSpeed = DEFAULT_SWAP_SPEED;
		/*
		for(int i = 0; i < g_pPageHeadInfo->m_nFileTotal; i++)
		{
			if(g_pPageFile[i].IsOpen())
			{
				g_pPageFile[i].WritePageToFile();
			}
		}
		*/
	}
	lock.Unlock();
}

CPageFile* gpfOpenPageFile(const char* pszName, UINT nMode)
{
	if(g_pGlobalMutex == NULL)
	{
		return NULL;
	}
	CSingleLock lock(g_pGlobalMutex);
	lock.Lock();
	if((pszName == NULL) || (pszName[0] == '\0'))
	{
		return NULL;
	}
	char strFileName[_MAX_PATH];
	_fullpath(strFileName, pszName, _MAX_PATH);
	_strupr(strFileName);
	CString strOpenedFileName;
	int nFind = -1;
	for(int i = 0; i < g_pPageHeadInfo->m_nFileTotal; i++)
	{
		if(g_pPageFile[i].IsOpened())
		{
			strOpenedFileName = g_pPageFile[i].GetFilePath();
			if(strOpenedFileName == strFileName)
			{
				nFind = i;
				break;
			}
		}
		else
		{
			nFind = i;
		}
	}
	if(nFind != -1)
	{
		if(g_pPageFile[nFind].Open(strFileName, nMode))
		{
			lock.Unlock();
			return &g_pPageFile[nFind];
		}
	}
	lock.Unlock();
	return NULL;
}

static short FindPageFile(CPageFile* pFile)
{
	if(g_pGlobalMutex == NULL)
	{
		return -1;
	}
	CSingleLock lock(g_pGlobalMutex);
	lock.Lock();
	short nFind = -1;
	for(short i = 0; i < g_pPageHeadInfo->m_nFileTotal; i++)
	{
		if(&g_pPageFile[i] == pFile)
		{
			nFind = i;
			break;
		}
	}
	lock.Unlock();
	return nFind;
}

/////////////////////////////////////////////////////////////////////////////
//CPageInfo
CPageFile::CPageFile()
{
	InitData(NULL);
}

void CPageFile::InitData(CPageFileSharedData* pSharedData)
{
	m_hFileHandle = -1;
	m_nReference  = 0;
	m_pSharedData = pSharedData;
}

BOOL CPageFile::IsOpened()
{
	if(g_pGlobalMutex == NULL)
	{
		return FALSE;
	}
	if(m_pSharedData != NULL)
	{
		CSingleLock lock(g_pGlobalMutex);
		lock.Lock();
		BOOL bOpen = m_pSharedData->m_nReference > 0 ? TRUE : FALSE;
		lock.Unlock();
		return bOpen;
	}
	return FALSE;
}

long CPageFile::Read(char* pszBuffer, long cbBuffer, long lOffset)
{	
	if((cbBuffer <= 0) || !IsOpened())
	{
		return 0;
	}
	CSingleLock lock(g_pGlobalMutex);
	lock.Lock();
	if((lOffset + cbBuffer) > m_pSharedData->m_lFileLength)
	{
		cbBuffer = m_pSharedData->m_lFileLength - lOffset;
	}
	if(cbBuffer <= 0)
	{
		lock.Unlock();
		return 0;
	}
	long lPageNoFirst = lOffset/PF_PAGE_SIZE;  
	long lPageNoEnd = (lOffset + cbBuffer - 1)/PF_PAGE_SIZE;
	long lPageNoCur;
  
	long lTotalPages = lPageNoEnd - lPageNoFirst +1;
  
	long lLenHaveRead = 0;  
	long lLenCurRead = 0;
	long lSrcOffset = 0;
  
	long ngi;  
	long lStartPos;
	long lEndPos;
  
	for(int i = 0; i < lTotalPages; i++)    
	{
		lPageNoCur = lPageNoFirst + i; 
		if((lPageNoCur +1) * PF_PAGE_SIZE >=  lOffset + cbBuffer)
		{
			lEndPos = lOffset + cbBuffer;
		}	
		else
		{
			lEndPos = (lPageNoCur +1) * PF_PAGE_SIZE ;
		}	
		lStartPos = lOffset + lLenHaveRead;
		lLenCurRead =  lEndPos- lStartPos;
     
		ngi = Lookup(lPageNoCur, TRUE);
		if(ngi != -1) 
		{           
			lSrcOffset = lStartPos - lPageNoCur * PF_PAGE_SIZE;   
			memcpy(pszBuffer + lLenHaveRead, g_pPageInfo[ngi].m_pBuffer + lSrcOffset, lLenCurRead);
        	g_pPageInfo[ngi].m_nUseCount++;
			g_pPageInfo[ngi].m_nSwapFlag = 0;
		}
		else
		{
        	lLenCurRead = ReadFromFile(pszBuffer + lLenHaveRead, lLenCurRead, lStartPos);
        }
		if(lLenCurRead <= 0)
		{
			break;
		}
		lLenHaveRead +=lLenCurRead;
	}
	lock.Unlock();
	return lLenHaveRead;
}     
         
//直接写内存
long CPageFile::Write(char* pszBuffer, long cbBuffer, long lOffset)
{
	if((cbBuffer <= 0) || !IsOpened())
	{
		return 0;
	}
	CSingleLock lock(g_pGlobalMutex);
	lock.Lock();
	long lPageNoFirst = lOffset/PF_PAGE_SIZE;  
	long lPageNoEnd   = (lOffset + cbBuffer - 1) / PF_PAGE_SIZE;
	long lPageNoCur;
  
	long lTotalPages = lPageNoEnd - lPageNoFirst +1;
  
	long lLenHaveWrite = 0;
	long lLenCurWrite = 0;
	long lDestOffset = 0;
	
	long ngi;
  
	long lStartPos;
	long lEndPos;
	for(long i = 0; i < lTotalPages; i++)    
	{
		lPageNoCur = lPageNoFirst + i; 
		if((lPageNoCur +1) * PF_PAGE_SIZE >=  lOffset + cbBuffer)
		{
      		lEndPos = lOffset + cbBuffer;
      	}	
     	else
     	{
      		lEndPos = (lPageNoCur +1) * PF_PAGE_SIZE;
      	}	
     
     	lStartPos = lOffset + lLenHaveWrite;
       
		lLenCurWrite = lEndPos - lStartPos;
     
		ngi = Lookup(lPageNoCur, TRUE);
     	if(ngi != -1)
     	{
      		lDestOffset = lStartPos - lPageNoCur * PF_PAGE_SIZE;   
       		memcpy(g_pPageInfo[ngi].m_pBuffer + lDestOffset, pszBuffer + lLenHaveWrite, lLenCurWrite);  
        	g_pPageInfo[ngi].m_nUseCount++;
			g_pPageInfo[ngi].m_nSwapFlag = 0;
		}
		else
		{
        	lLenCurWrite = WriteToFile(pszBuffer + lLenHaveWrite, lLenCurWrite, lStartPos, TRUE);
		}
		if(lLenCurWrite <= 0)
		{
			break;
		}
     	lLenHaveWrite += lLenCurWrite;
	}
	if(m_pSharedData->m_lFileLength < (lOffset + lLenHaveWrite))
	{
		m_pSharedData->m_lFileLength = lOffset + lLenHaveWrite;
	}
	lock.Unlock();
	return lLenHaveWrite;
}

long CPageFile::GetFileLength()
{
	if(!IsOpened())
	{
		return 0;
	}
	CSingleLock lock(g_pGlobalMutex);
	lock.Lock();
	long lLength = m_pSharedData->m_lFileLength;
	lock.Unlock();
	return lLength;
}

BOOL CPageFile::GetStatus(struct _stat* pStatus)
{
	if(!IsOpened() || m_hFileHandle == -1)
	{
		return FALSE;
	}
	_fstat(m_hFileHandle, pStatus);
	return TRUE;
}

BOOL CPageFile::SetFileLength(long lLength)
{
	if(!IsOpened() || lLength < 0 || m_hFileHandle == -1)
	{
		return FALSE;
	}
	CSingleLock lock(g_pGlobalMutex);
	lock.Lock();
	BOOL bSuccess = !_chsize(m_hFileHandle, lLength);
	if(bSuccess)
	{
		m_pSharedData->m_lFileLength = _filelength(m_hFileHandle);
	}
	lock.Unlock();
	return bSuccess;
}

CString CPageFile::GetFilePath()
{
	CString strFileName;
	if(!IsOpened())
	{
		return strFileName;
	}
	CSingleLock lock(g_pGlobalMutex);
	lock.Lock();
	strFileName = m_pSharedData->m_szFileName;
	lock.Unlock();
	return strFileName;
}

int CPageFile::Close(BOOL bAll)
{
	if(!IsOpened())
	{
		return 0;
	}
	CSingleLock lock(g_pGlobalMutex);
	lock.Lock();
	int nClose = 1;
	if(bAll)
	{
		nClose = m_nReference;
	}
	m_nReference -= nClose;
	m_pSharedData->m_nReference -= nClose;
	if(m_pSharedData->m_nReference <= 0)
	{
		WritePageToFile(TRUE);
		m_pSharedData->InitData();
		m_nReference = 0;
	}
	if(m_nReference <= 0)
	{
		m_nReference = 0;
		if(m_hFileHandle != -1)
		{
			_close(m_hFileHandle);
			m_hFileHandle = -1;
		}
	}
	lock.Unlock();
	return m_nReference;
}

BOOL CPageFile::Open(const char * pszName, UINT nMode)
{
	if(!IsOpened())
	{
		m_pSharedData->InitData();
		strcpy(m_pSharedData->m_szFileName, pszName);
	}
	if(m_hFileHandle == -1)
	{
		int nOpenFlag = _O_RDWR | _O_CREAT | _O_BINARY;
		if((nMode & PF_OPEN_ONLY) || (nMode & PF_READ_ONLY))
		{
			nOpenFlag &= ~_O_CREAT;
		}
		m_hFileHandle = _sopen(m_pSharedData->m_szFileName, nOpenFlag, _SH_DENYNO, _S_IREAD | _S_IWRITE);
		if(m_hFileHandle == -1)
		{
			return FALSE;
		}
		if(m_pSharedData->m_nReference == 0)
		{
			m_pSharedData->m_lFileLength = _filelength(m_hFileHandle);
		}
	}
	m_nReference++;
	m_pSharedData->m_nReference++;
	if(nMode & PF_OPEN_TRUN)
	{
		SetFileLength(0);
	}
	return TRUE;
}
 
long CPageFile::Lookup(long lPageNo, BOOL bAutoAdd)
{
	int nHash = (int)(lPageNo % PF_HASH_BUCKET);
	long nPage = m_pSharedData->m_pHashHead[nHash];
	while(nPage != -1)
	{
		if(g_pPageInfo[nPage].m_lPageNo == lPageNo)
		{
			return nPage;
		} 
		nPage = g_pPageInfo[nPage].m_nNextLogPage;
	}
	if(!bAutoAdd)
	{
		return -1;
	}

	long nNewPage = AllocPage();
	if(nNewPage == -1)
	{
		return -1;
	}
	g_pPageInfo[nNewPage].m_lPageNo = lPageNo;
	g_pPageInfo[nNewPage].m_dwStartTime = time(NULL);
	g_pPageInfo[nNewPage].m_nFile = FindPageFile(this);
	ReadFromFile(g_pPageInfo[nNewPage].m_pBuffer, PF_PAGE_SIZE, lPageNo * PF_PAGE_SIZE);
	g_pPageInfo[nNewPage].m_nNextLogPage = m_pSharedData->m_pHashHead[nHash];
	
	if(m_pSharedData->m_pHashHead[nHash] != -1)
	{
		g_pPageInfo[m_pSharedData->m_pHashHead[nHash]].m_nPrevLogPage = nNewPage;
	}
	m_pSharedData->m_pHashHead[nHash] = nNewPage;
	return nNewPage;
}

void CPageFile::FreePage(long nPage)
{
	int i = (int)(g_pPageInfo[nPage].m_lPageNo % PF_HASH_BUCKET);
	if(g_pPageInfo[nPage].m_nPrevLogPage == NULL && g_pPageInfo[nPage].m_nNextLogPage == NULL)
    {
    	m_pSharedData->m_pHashHead[i] = -1;
    }	
    else
    {
		if(g_pPageInfo[nPage].m_nPrevLogPage == -1)
        {
        	m_pSharedData->m_pHashHead[i] = g_pPageInfo[nPage].m_nNextLogPage;
        }	
        else
        { 
        	g_pPageInfo[g_pPageInfo[nPage].m_nPrevLogPage].m_nNextLogPage = g_pPageInfo[nPage].m_nNextLogPage;
        }	
        if(g_pPageInfo[nPage].m_nNextLogPage != -1)
        {
        	g_pPageInfo[g_pPageInfo[nPage].m_nNextLogPage].m_nPrevLogPage = g_pPageInfo[nPage].m_nPrevLogPage;
        }	
	}
	::FreePage(nPage);
}

void CPageFile::WritePageToFile(BOOL bAll)
{
	int nWrites = 0;
	long nPage = -1;
	for(int i = 0; i < PF_HASH_BUCKET; i++)
	{
		nPage = m_pSharedData->m_pHashHead[i];
		while(nPage != -1)
		{
			long nNext = g_pPageInfo[nPage].m_nNextLogPage;
			if(bAll || (g_pPageInfo[nPage].m_nSwapFlag == PF_NEEDSWAP))
			{
				int nWriten = WriteToFile(g_pPageInfo[nPage].m_pBuffer, PF_PAGE_SIZE, g_pPageInfo[nPage].m_lPageNo * PF_PAGE_SIZE, FALSE);
				if(nWriten != PF_PAGE_SIZE)
				{
					//TRACE("Error = Write to file Error: %d \n", nWriten);
				}
				if(bAll)
				{
					FreePage(nPage);
				}
				else
				{
					g_pPageInfo[nPage].m_nSwapFlag = PF_CANFREE;
				}
			}
			nPage = nNext;
			nWrites++;
		}
		if( !bAll && (nWrites > g_pPageHeadInfo->m_nMaxWrite))
		{
			return;
		}
	}
}

int CPageFile::WriteToFile(void * pBuffer, long lCount, long lOffset, BOOL bCanOutside)
{
	if(m_hFileHandle == -1 || lCount <= 0 || pBuffer == NULL)
	{
		return 0;
	}
	if(!bCanOutside && (lCount + lOffset) > m_pSharedData->m_lFileLength)
	{
		lCount = m_pSharedData->m_lFileLength - lOffset;
	}
	if(lCount <= 0)
	{
		return 0;
	}
	long lRet = _lseek(m_hFileHandle, lOffset, SEEK_SET);
	if(lRet == -1)
	{
		return 0;
	}
	return _write(m_hFileHandle, pBuffer, lCount);
}

int CPageFile::ReadFromFile(void * pBuffer, long lCount, long lOffset)
{
	if(lCount <= 0 || pBuffer == NULL)
	{
		return 0;
	}
	memset(pBuffer, 0, lCount);
	if(m_hFileHandle == -1)
	{
		return -1;
	}
	long lRet = _lseek(m_hFileHandle, lOffset, SEEK_SET);
	if(lRet == -1)
	{
		return 0;
	}
	return _read(m_hFileHandle, pBuffer, lCount);
}


/////////////////////////////////////////////////////////////////////////////
//CPageInfo
CPageFileWnd::CPageFileWnd(int nScanTime)
{
	m_nMinutes = 0;
	m_nScanTime = nScanTime;
	if(m_nScanTime <= 0)
	{
		m_nScanTime = 60;
	}
}

CPageFileWnd::~CPageFileWnd()
{
}

BOOL CPageFileWnd::Create()
{
	CRect rect(0, 0, 0, 0);
	const char *pszClass = AfxRegisterWndClass(0);
	BOOL bCreate = CWnd::CreateEx(0, pszClass, "", WS_POPUP, rect, NULL, 0);
	if(bCreate)
	{
//		InitPageInfo();
		SetTimer(ID_EVENT, 1000, NULL);
	}
	return bCreate;
}

void CPageFileWnd::OnDestroy()
{
	KillTimer(ID_EVENT);
	//EndPageInfo();
}

void CPageFileWnd::OnTimer(UINT nIDEvent)
{
	if(m_nMinutes >= m_nScanTime)
	{
		CheckUsedPage();
		m_nMinutes = 0;
	} 
	else if(g_pGlobalMutex != NULL)
	{
		CSingleLock lock(g_pGlobalMutex);
		lock.Lock();
		m_nMinutes++;
		BOOL bFree = FALSE;
		if(g_pPageHeadInfo->m_nCurValPage <= g_pPageHeadInfo->m_nPageLow)
		{
			bFree = TRUE;
		}

		if (g_pPageHeadInfo->m_nSwapSpeed > 0 || bFree)
		{
			long nPage = g_pPageHeadInfo->m_nUsePageHead;
			int nSwap = 0;
			while (nPage != -1 && nSwap <= g_pPageHeadInfo->m_nSwapSpeed)
			{
				long nNext = g_pPageInfo[nPage].m_nNextPhyPage;
				short nFile = g_pPageInfo[nPage].m_nFile;
				if(nFile >= 0)
				{
					if (g_pPageInfo[nPage].m_nSwapFlag == PF_NEEDSWAP)
					{
						g_pPageFile[nFile].WriteToFile(g_pPageInfo[nPage].m_pBuffer, 
							      PF_PAGE_SIZE, g_pPageInfo[nPage].m_lPageNo * PF_PAGE_SIZE, FALSE);
						if(bFree)
						{
							g_pPageFile[nFile].FreePage(nPage);
						}
						else
						{
							g_pPageInfo[nPage].m_nSwapFlag = PF_CANFREE;
						}
						nSwap++;
					}
					else if (g_pPageInfo[nPage].m_nSwapFlag == PF_CANFREE)
					{
						g_pPageFile[nFile].FreePage(nPage);
					}
				}
				nPage = nNext;
			}
			if (nPage == -1)
			{
				g_pPageHeadInfo->m_nSwapSpeed = 0;
			}
		}
	}
}

BEGIN_MESSAGE_MAP(CPageFileWnd, CWnd)
	//{{AFX_MSG_MAP(CMessageWnd)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	ON_WM_TIMER()
	ON_WM_DESTROY()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

#endif