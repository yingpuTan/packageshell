// pagefile.cpp : implementation file
//

#include "stdafx.h"
#include "pagefile.h"
#include "windowsx.h"
#include <io.h>

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

#define ID_EVENT 100

/////////////////////////////////////////////////////////////////////////////

#define PF_PAGE_SIZE 	512 // bytes
#define PF_PAGE_TOTAL	4096
#define PF_PAGE_LOW		3000
#define PF_HASH_BUCKET	97
#define PF_MAX_WRITE	2

#define PF_NEEDSWAP		1

#define DEFAULT_SWAP_SPEED 6

char _huge* pPageBuffer = NULL;
CPageInfo _huge* pPageInfo = NULL;

CPageInfo _huge* pValHead = NULL;
CPageInfo _huge* pUseHead = NULL;
CPageInfo _huge* pUseTail = NULL;

short nCurValPage = 0;
CPtrArray	pPageFiles;

static CPageFileWnd *g_pPageFileWnd = NULL;
static BOOL g_bInited = FALSE;
static int g_nSwapSpeed = 0;

BOOL InitPageInfo()
{
	if (g_pPageFileWnd)
	{
		if (IsWindow(g_pPageFileWnd->m_hWnd))
		{
			DestroyWindow(g_pPageFileWnd->m_hWnd);
		}
		delete g_pPageFileWnd;
		g_pPageFileWnd = NULL;
	}
	g_pPageFileWnd = new CPageFileWnd;
	if (!g_pPageFileWnd)
	{
		return FALSE;
	}
	if (!g_pPageFileWnd->Create())
	{
		delete g_pPageFileWnd;
		g_pPageFileWnd = NULL;
		return FALSE;
	}

	DWORD dwSize = (DWORD)sizeof(CPageInfo) * PF_PAGE_TOTAL;
	pPageInfo = (CPageInfo*)GlobalAllocPtr(GPTR, dwSize);
	if(pPageInfo == NULL)
	{
		return FALSE;
	}
	dwSize = (DWORD)PF_PAGE_SIZE * (DWORD)PF_PAGE_TOTAL;
	pPageBuffer = (char _huge*)GlobalAllocPtr(GPTR, dwSize);
	if(pPageBuffer == NULL)
	{
		GlobalFreePtr(pPageInfo);
		return FALSE;
	}	
	pValHead = pPageInfo;
	
	for(int i = 0; i < (PF_PAGE_TOTAL - 1); i++)
	{
		pPageInfo[i].m_pNextPhyPage = &pPageInfo[i+1];
		pPageInfo[i].m_pBuffer      = pPageBuffer + i * PF_PAGE_SIZE;
	}
	pPageInfo[i].m_pNextPhyPage = NULL;
	pPageInfo[i].m_pBuffer      = pPageBuffer + i * PF_PAGE_SIZE;
	nCurValPage = PF_PAGE_TOTAL;
	
	g_bInited = TRUE;

	return TRUE;
}

void EndPageInfo()
{
	g_bInited = FALSE;

	if (g_pPageFileWnd)
	{
		if (IsWindow(g_pPageFileWnd->m_hWnd))
		{
			DestroyWindow(g_pPageFileWnd->m_hWnd);
		}
		delete g_pPageFileWnd;
		g_pPageFileWnd = NULL;
	}

	if(pPageInfo)
	{
		GlobalFreePtr(pPageInfo);
		pPageInfo = NULL;
		pValHead  = NULL;
		nCurValPage = 0;
	}
	if(pPageBuffer)
	{
		GlobalFreePtr(pPageBuffer);
		pPageBuffer = NULL;
	}
	int nSize = pPageFiles.GetSize();
	CPageFile* pFile;
	for(int i = 0; i < nSize; i++)
	{
		pFile = (CPageFile*)pPageFiles[i];
		if(pFile->CanClose())
		{
			pPageFiles.RemoveAt(i);
			delete pFile;
		}	
	}
}

CPageInfo* AllocPage()
{
	CPageInfo* pTemp = pValHead;
	if(pTemp != NULL)
	{
		nCurValPage--;
		pValHead = pValHead->m_pNextPhyPage;
		pTemp->m_pNextPhyPage = NULL;
		if (pUseTail == NULL)
		{
			pUseTail = pTemp;
			pUseHead = pTemp;
		}
		else
		{
			pUseTail->m_pNextPhyPage = pTemp;
			pUseTail = pTemp;
		}
	}	
	
	return pTemp;
} 

CPageInfo* FreePage(CPageInfo* pPage)
{
	CPageInfo* pTemp = pUseHead;
	CPageInfo* pPrev = NULL;
	while(pTemp != NULL)
	{
		if(pTemp == pPage)
		{
			break;
		}
		pPrev = pTemp;
		pTemp = pTemp->m_pNextPhyPage;
	}	
	if(pTemp != NULL)
	{
		if(pPrev != NULL)
		{
			pPrev->m_pNextPhyPage = pTemp->m_pNextPhyPage;
		} 
		else
		{
			pUseHead = pTemp->m_pNextPhyPage;
		}
		if (pUseTail == pTemp)
		{
			pUseTail = pPrev;
		}
		pTemp->m_pNextLogPage = NULL;
		pTemp->m_pPrevLogPage = NULL;
		pTemp->m_nUseCount    = 0;
		pTemp->m_nSwapFlag    = 0;
		pTemp->m_lPageNo      = 0;
		pTemp->m_dwStartTime = 0;
		pTemp->m_pFile = NULL;		
		pTemp->m_pNextPhyPage = pValHead;
		pValHead = pTemp;
		nCurValPage++;
	}
	return pTemp;
} 

void CheckUsedPage()
{
	CPageInfo* pTemp = pUseHead;
	int nSwap = 0;
	DWORD dwNow = GetTickCount();
	while(pTemp != NULL)
	{
		if(pTemp->m_nUseCount < 1 && dwNow - pTemp->m_dwStartTime > 120000)
		{
			pTemp->m_nSwapFlag = PF_NEEDSWAP;
			nSwap++;
		}
		else
		{
			pTemp->m_nUseCount = 0;
		}
		if (nSwap > PF_PAGE_TOTAL / 2)
		{
			break;			
		} 
		pTemp = pTemp->m_pNextPhyPage;
	}
	if (nSwap > 0)
	{
		g_nSwapSpeed = DEFAULT_SWAP_SPEED;
		int nSize = pPageFiles.GetSize();
		CPageFile* pFile;
		for(int i = 0; i < nSize; i++)
		{
			pFile = (CPageFile*)pPageFiles[i];
			pFile->WritePageToFile();
		}
	}
}

//CPageInfo
CPageFile::CPageFile(int nBuckets)
{
	m_nBuckets = nBuckets;
	if(m_nBuckets <= 0)
	{
		m_nBuckets = PF_HASH_BUCKET;
	}
	int nSize = sizeof(CPageInfo _huge*) * m_nBuckets;
	m_ppHashHead = (CPageInfo _huge**) new char[nSize];
	memset(m_ppHashHead, 0, nSize);
	m_hFileHandle = -1;
	m_lFileLength = 0;
}

CPageFile::~CPageFile()
{
	if(m_hFileHandle != -1)
	{
		WritePageToFile(TRUE);
		_close(m_hFileHandle);
		m_hFileHandle = -1;
		m_strFileName = "";
	}	
	delete[] (char*)m_ppHashHead;
}

BOOL CPageFile::CanClose()
{
	return m_pFileRefr.GetSize() == 0 ? TRUE : FALSE;
}

int CPageFile::Close(CFileReference* pfRefr)
{
	int nSize = m_pFileRefr.GetSize();
	for(int i = 0; i < nSize; i++)
	{
		if(m_pFileRefr[i] == pfRefr)
		{
			m_pFileRefr.RemoveAt(i);
			delete[] pfRefr;
			return nSize - 1;
		}
	}
	return nSize;
}

CFileReference* CPageFile::Open(const char * pszName, int nMode , int shFlag)
{
	if((pszName == NULL) || (pszName[0] == '\0'))
	{
		return NULL;
	}
	_strupr((char*)pszName);
	if((m_strFileName != pszName) && (m_hFileHandle != -1))
	{
		return NULL;
	}
	if(m_hFileHandle != -1)
	{
		if(nMode & _O_TRUNC)
		{
			WritePageToFile(TRUE);
			_close(m_hFileHandle);
		}
		else
		{
 			CFileReference* pfRefr = new CFileReference;
 			pfRefr->m_pFile = this;
 			pfRefr->m_lFilePos = 0;
 			m_pFileRefr.Add(pfRefr); 	
 			return pfRefr;
		}	
	}
	nMode &= ~_O_RDONLY;
	nMode &= ~_O_WRONLY;
	nMode |=  _O_RDWR;
	m_strFileName = pszName;
	m_hFileHandle = _sopen(m_strFileName, nMode, shFlag); 
	if(m_hFileHandle <= 0)
	{
		return NULL;
	}	
 	m_lFileLength = _filelength(m_hFileHandle); 
 	CFileReference* pfRefr = new CFileReference;
 	pfRefr->m_pFile = this;
 	pfRefr->m_lFilePos = 0;
 	m_pFileRefr.Add(pfRefr);
 	
 	return pfRefr;
}
 
CPageInfo* CPageFile::Lookup(long lPageNo, BOOL bAutoAdd)
{
	int nHash = (int)(lPageNo % m_nBuckets);
	CPageInfo* pPage = m_ppHashHead[nHash];
	while(pPage != NULL)
	{
		if(pPage->m_lPageNo == lPageNo)
		{
			return pPage;
		} 
		pPage = pPage->m_pNextLogPage;
	}
	if(!bAutoAdd)
	{
		return NULL;
	}

	CPageInfo* pNewPage = AllocPage();
	if(pNewPage == NULL)
	{
		return NULL;
	}
	pNewPage->m_lPageNo = lPageNo;
	pNewPage->m_dwStartTime = GetTickCount();
	pNewPage->m_pFile = this;
	ReadFromFile(pNewPage->m_pBuffer, PF_PAGE_SIZE, lPageNo * PF_PAGE_SIZE);
	pNewPage->m_pNextLogPage = m_ppHashHead[nHash];
	
	if(m_ppHashHead[nHash] != NULL)
	{
		m_ppHashHead[nHash]->m_pPrevLogPage = pNewPage;
	}
	m_ppHashHead[nHash] = pNewPage;
	return pNewPage;
}

void CPageFile::FreePage(CPageInfo *pPage)
{
	int i = (int)(pPage->m_lPageNo % m_nBuckets);
	if(pPage->m_pPrevLogPage == NULL && pPage->m_pNextLogPage == NULL)
    {
    	m_ppHashHead[i] = NULL;
    }	
    else
    {
		if(pPage->m_pPrevLogPage == NULL)
        {
        	m_ppHashHead[i] = pPage->m_pNextLogPage;
        }	
        else
        { 
        	pPage->m_pPrevLogPage->m_pNextLogPage = pPage->m_pNextLogPage;
        }	
        if(pPage->m_pNextLogPage != NULL)
        {
        	pPage->m_pNextLogPage->m_pPrevLogPage = pPage->m_pPrevLogPage;
        }	
	}
	::FreePage(pPage);
}

void CPageFile::WritePageToFile(BOOL bAll)
{
	int nWrites = 0;
	CPageInfo* pPage = NULL;
	for(int i = 0; i < m_nBuckets; i++)
	{
		pPage = m_ppHashHead[i];
		while(pPage != NULL)
		{
			CPageInfo *pNext = pPage->m_pNextLogPage;
			if(bAll || (pPage->m_nSwapFlag == PF_NEEDSWAP))
			{
				WriteToFile(pPage->m_pBuffer, PF_PAGE_SIZE, pPage->m_lPageNo * PF_PAGE_SIZE);
				FreePage(pPage);
			}
			pPage = pNext;
			nWrites++;
		}
		if( !bAll && (nWrites > PF_MAX_WRITE))
		{
			return;
		}
	}
}

int CPageFile::WriteToFile(void * pBuffer, unsigned int nCount, long lOffset)
{
	long lRet = _lseek(m_hFileHandle, lOffset, SEEK_SET);
	if(lRet == -1)
	{
		return 0;
	}
	return _write(m_hFileHandle, pBuffer, nCount);
}

int CPageFile::ReadFromFile(void * pBuffer, unsigned int nCount, long lOffset)
{
	long lRet = _lseek(m_hFileHandle, lOffset, SEEK_SET);
	if(lRet == -1)
	{
		return 0;
	}
	return _read(m_hFileHandle, pBuffer, nCount);
}

long CPageFile::Read(char _huge *pszBuffer, long cbBuffer, long lOffset)
{
	if (cbBuffer <= 0)
	{
		return 0;
	}
	long lPageNoFirst = lOffset/PF_PAGE_SIZE;  
	long lPageNoEnd = (lOffset + cbBuffer - 1)/PF_PAGE_SIZE;
	long lPageNoCur;
  
	long lTotalPages = lPageNoEnd - lPageNoFirst +1;
  
	long lLenHaveRead = 0;  
	long lLenCurRead = 0;
	long lSrcOffset = 0;
  
	CPageInfo *pgi;  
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
     
		pgi = Lookup(lPageNoCur, FALSE);
		if(pgi != NULL) 
		{           
			lSrcOffset = lStartPos - lPageNoCur * PF_PAGE_SIZE;   
			hmemcpy(pszBuffer + lLenHaveRead, pgi->m_pBuffer + lSrcOffset, lLenCurRead);
		}
		else
		{
        	lLenCurRead = ReadFromFile(pszBuffer + lLenHaveRead, (int)lLenCurRead, lStartPos);
        } 
		lLenHaveRead +=lLenCurRead;
	}
	return lLenHaveRead;
}     
         
//Ö±½ÓÐ´ÄÚ´æ
long CPageFile::Write(char _huge *pszBuffer, long cbBuffer, long lOffset)
{
	if(m_lFileLength < (lOffset + cbBuffer))
	{
		int nWrite = WriteToFile(pszBuffer, (int)cbBuffer, lOffset);
		m_lFileLength = lOffset + nWrite;
		return nWrite;
	}

	long lPageNoFirst = lOffset/PF_PAGE_SIZE;  
	long lPageNoEnd   = (lOffset + cbBuffer - 1) / PF_PAGE_SIZE;
	long lPageNoCur;
  
	long lTotalPages = lPageNoEnd - lPageNoFirst +1;
  
	long lLenHaveWrite = 0;
	long lLenCurWrite = 0;
	long lDestOffset = 0;
	CPageInfo *pgi;
  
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
     
		pgi = Lookup(lPageNoCur, TRUE);
     	if(pgi != NULL)
     	{
      		lDestOffset = lStartPos - lPageNoCur * PF_PAGE_SIZE;   
       		hmemcpy(pgi->m_pBuffer + lDestOffset, pszBuffer + lLenHaveWrite, lLenCurWrite);  
        	pgi->m_nUseCount++;
			pgi->m_nSwapFlag = 0;
		}
		else
		{
        	lLenCurWrite = WriteToFile(pszBuffer + lLenHaveWrite, (int)lLenCurWrite, lStartPos);
		}
     	lLenHaveWrite += lLenCurWrite;
	}
	if(m_lFileLength < (lOffset + lLenHaveWrite))
	{
		m_lFileLength = lOffset + lLenHaveWrite;
	}
	return lLenHaveWrite;
}

long CPageFile::GetFileLength()
{
	return m_lFileLength;
}

CPageFileWnd::CPageFileWnd()
{
	m_nMinutes = 0;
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
	if (g_bInited)
	{
		EndPageInfo();
	}
}

/*
void CPageFileWnd::PostNcDestroy()
{
	EndPageInfo();
	delete this;
}
*/

void CPageFileWnd::OnTimer(UINT nIDEvent)
{
	if(m_nMinutes >= 60)
	{
		CheckUsedPage();
		m_nMinutes = 0;
	} 
	else
	{
		m_nMinutes++;
		if (g_nSwapSpeed > 0)
		{
			CPageInfo *pPage = pUseHead;
			int nSwap = 0;
			while (pPage != NULL && nSwap < g_nSwapSpeed)
			{
				CPageInfo *pNext = pPage->m_pNextPhyPage;
				if (pPage->m_nSwapFlag == PF_NEEDSWAP)
				{
					pPage->m_pFile->WriteToFile(pPage->m_pBuffer, PF_PAGE_SIZE, pPage->m_lPageNo * PF_PAGE_SIZE);
					pPage->m_pFile->FreePage(pPage);
					nSwap++;
				}
				pPage = pNext;
			}
			if (pPage == NULL)
			{
				g_nSwapSpeed = 0;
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

//public Function

static CPageFile* FindPageFile(const char* pszName)
{
	int nSize = pPageFiles.GetSize();
	CPageFile* pFile;
	_strupr((char*)pszName);
	for(int i = 0; i < nSize; i++)
	{
		pFile = (CPageFile*)pPageFiles[i];
		if(pFile->GetFileName() == pszName)	
		{
			return pFile;
		}
	}
	return NULL;
} 

static BOOL DeletePageFile(CPageFile* pf)
{
	int nSize = pPageFiles.GetSize();
	for(int i = 0; i < nSize; i++)
	{
		if(pPageFiles[i] == pf)	
		{
			pPageFiles.RemoveAt(i);
			delete pf; 
			return TRUE;
		}
	}
	return FALSE;
} 


PAGEFILE* pgfOpen(const char* pszName, int nMode, int shFlag)
{
	if (!g_bInited)
	{
		if ((nMode & _O_TRUNC) || (nMode & _O_WRONLY) || (nMode & _O_RDWR))
		{
			InitPageInfo();
		}
	}
	CPageFile* pFile = FindPageFile(pszName);
	if(pFile == NULL)
	{
		pFile = new CPageFile;
		pPageFiles.Add(pFile);
	}
	return pFile->Open(pszName, nMode, shFlag);
}

BOOL pgfClose(PAGEFILE* pfRefr)
{
	CPageFile *pFile = pfRefr->m_pFile;
	int nCount = pFile->Close(pfRefr);
	if(nCount <= 0)
	{
		DeletePageFile(pFile);
		if (pPageFiles.GetSize() == 0 && g_bInited)
		{
			EndPageInfo();
		}
	}
	return TRUE;
}

long pgfRead(void _huge* pBuffer, long cbBuffer, PAGEFILE* pfRefr)
{
	long lRet = pfRefr->m_pFile->Read((char _huge*)pBuffer, cbBuffer, pfRefr->m_lFilePos);
	pfRefr->m_lFilePos += lRet;
	return lRet;
}

long pgfWrite(void _huge* pBuffer, long cbBuffer, PAGEFILE* pfRefr)
{
	long lRet = pfRefr->m_pFile->Write((char _huge*)pBuffer, cbBuffer, pfRefr->m_lFilePos);
	pfRefr->m_lFilePos += lRet;
	return lRet;
}

long pgfSeek(PAGEFILE* pfRefr, long lOffset, int nOrgin)
{
	long lPos = 0;
	switch(nOrgin)
	{
		case SEEK_CUR:
			lPos = pfRefr->m_lFilePos;
			break;
		case SEEK_END:
			lPos = pfRefr->m_pFile->GetFileLength();
			break;
		default:
		case SEEK_SET:
			lPos = 0;
			break;
			
	}
	pfRefr->m_lFilePos = lPos + lOffset;
	return pfRefr->m_lFilePos;
}

long pgfTell(PAGEFILE* pfRefr)
{
	return pfRefr->m_lFilePos;
}

long pgfLength(PAGEFILE* pfRefr)
{
	return pfRefr->m_pFile->GetFileLength();
}
