                              
#include "stdafx.h"
#include <stdio.h>
#include <io.h>
#include <assert.h>
#include "pagefile.h"

struct 
int CPageInfo ::Hash(long nBuckets)
{
 return m_nPageNo%nBuckets;
}
    
BOOL CPageInfo::PageNoEqual(CPageInfo *pgi)
{
 if(pgi == NULL)
  return FALSE;
  
 if(m_nPageNo == pgi->m_nPageNo) 
  return TRUE;
 else
  return FALSE;   
}              


CPageHash::CPageHash()
{
 m_pgiFirst = NULL; 
}

CPageHash::~CPageHash()
{
 if(m_pgiFirst != NULL)
  {
   CPageInfo *pgi;
   CPageInfo *pgiNext;
   pgi = m_pgiFirst;
   
   while(pgi != NULL)
    {
     pgiNext = pgi->m_pNextLogPage;
     delete pgi;
     pgi = pgiNext;
     
    }
  }
}

BOOL CPageHash::AddPage(CPageInfo *pgiAdd)
{
  if(pgiAdd == NULL)
   return FALSE;
   
  if(m_pgiFirst == NULL)
    m_pgiFirst = pgiAdd;
  else
    {
     CPageInfo *pgiTemp;
     pgiTemp = m_pgiFirst; 
     
     while(pgiTemp != NULL)
      {
       if(pgiTemp->PageNoEqual(pgiAdd))//该页在链表中已经存在
         return  FALSE;                                              
       if(pgiTemp->m_pNextLogPage == NULL)
        {
         // link file page to  end of list
         pgiTemp->m_pNextLogPage = pgiAdd;
         pgiAdd0->m_pPrevLogPage = pgiTemp;
         break;         
        }   
       pgiTemp = pgiTemp->m_pNextLogPage; 
      }
    } 
  return TRUE;  
}
           
BOOL CPageHash::DelPage(CPageInfo *pgiDel)
{
  if(pgiDel == NULL)
    return FALSE;
  CPageInfo *pgiTemp;
  pgiTemp = m_pgiFirst;
  
  while(pgiTemp != NULL)
  {  
   // the page has found
   if(pgiTemp->PageNoEqual(pgiDel))
    {    
  	 // the list table is NULL
      if(pgiTemp->m_pPrevLogPage == NULL && pgiTemp->m_pNextLogPage == NULL)
         m_pgiFirst = NULL;
     
     //delete the page
      else
         {
          if(pgiTemp->m_pPrevLogPage == NULL)
             m_pgiFirst = pgiTemp->m_pNextLogPage;
          else 
             pgiTemp->m_pPrevLogPage->m_pNextLogPage = pgiTemp->m_pNextLogPage;
          
          if(pgiTemp->m_pNextLogPage != NULL)
             pgiTemp->m_pNextLogPage->m_pPrevLogPage = pgiTemp->m_pPrevLogPage;
         }
         // delete page
         delete pgiTemp;
         // it is sucessful
         return TRUE;
     }
     
    pgiTemp = pgiTemp->m_pNextLogPage;
    }
   return FALSE;          
}                        


BOOL CPageHash::IsPageExist(CPageInfo *pgiFind)
{
  if(pgiFind == NULL)
   return FALSE; 
  return IsPageExit(pgiFind->m_nPageNo); 
}	

BOOL CPageHash::IsPageExist(int nPageNo)
{
  CPageInfo *pgiTemp;
  pgiTemp = m_pgiFirst;
  while(pgiTemp != NULL)
   {
    //if it is existence return TRUE
    if(pgiTemp->m_nPageNo == nPageNo)
     return TRUE;
    pgiTemp = pgiTemp->m_pNextLogPage; 
   }
  return FALSE;
}	

CPageInfo *CPageHash::LookUp(long nPageNo)
{
 CPageInfo *pgiTemp;
 pgiTemp = m_pgiFirst;
 // serch in list
 while(pgiTemp != NULL)
  {
   //if nPageNo found ,return it
   if(pgiTemp->m_nPageNo == nPageNo)
     return pgiTemp;
   pgiTemp = pgiTemp->m_pNextLogPage;
  }
 return NULL;    
}                                   


CPageHashTable::CPageHashTable(long nBuckets)
{
 ASSERT(nBuckets != 0);
 m_nBuckets = nBuckets; 
 m_pPageHashTable = new CPageHash* [m_nBuckets];
 
 if(m_pPageHashTable == NULL)
  {
  AfxMessageBox("分配内存错误",MB_ICONSTOP);
  return;
  }
 int i;
 for(i=0; i<m_nBuckets; i++)
  {
   m_pPageHashTable[i] = new CPageHash;
   if(m_m_pPageHashTable[i] == NULL)
    {
     AfxMessageBox("分配内存错误",MB_ICONSTOP);
     return;
    }    
  }
   
} 


CPageHashTable::~CPageHashTable() 
{
 //delete page hash
 int i;
 for(i = 0; i< m_nBuckets; i ++)
  {
   if(m_nPageHashTable[i] != NULL)
     delete m_nPageHashTable[i] ; 
  }   
 // delete page hash table
   delete[] m_nPageHashTable;     
}

BOOL CPageHashTable::AddPage(CPageInfo *pgiAdd)
{
 if(pgiAdd == NULL)
    return FALSE;
 //散列号
 int nBuckets = pgiAdd->Hash(m_nBuckets); 
 return m_pPageHashTable[nBuckets]->AddPage(pgiAdd);   
}                                              

BOOL CPageHashTable::DelPage(CPageInfo *pgiDel)
{
 if(pgiDel == NULL)
   return FALSE;
 int nBuckets = pgiDel->Hash(m_nBuckets);
 return m_pPageHashTable[nBuckets]->DelPage(pgiAdd);   
} 

BOOL CPageHashTable::IsPageExist(CPageInfo *pgiFind)
{
 if(pgiDel == NULL)
   return FALSE;
 int nBuckets = pgiFind->Hash(m_nBuckets);
 return m_pPageHashTable[nBuckets]->IsPageExist(pgiFind); 
}  

BOOL CPageHashTable::IsPageExist(long nPageNo)
{
 CPageInfo *pgiTemp = new CPageInfo;
 pgiTemp->m_nPageNo = nPageNo;
 
 int nBuckets = pgiTemp->Hash(m_nBuckets);
 
 delete pgiTemp;
 return m_nPageHashTable[nBuckets]->IsPageExist(nPageNo);  
}

CPageInfo * CPageHashBase::LookUp(long nPageNo)
{
 CPageInfo *pgiTemp = new CPageInfo;
 pgiTemp->m_nPageNo = nPageNo;
 
 int nBuckets = pgiTemp->Hash(m_nBuckets);
 delete pgiTemp;
 return m_nPageHashTable[nBuckets]->LookUp(nPageNo); 
}                                                   

CPageFile::CPageFile()
{
  
  m_pTable = NULL;
}

~CPageFile::CPageFile()
{
 if(m_pTable != NULL)
    delete m_pTable;
}
BOOL CPageFile::Open(const char * pszName, int nMode )
{
 m_strFileName = pszName;
 m_hFileHandle = _lopen(m_strFileName, nMode); 
 
 if(m_hFileHandle == HFILE_ERROR) 
    return FALSE;
 m_lFileLength = _filelength(m_hFileHandle); 
   
 }
 
DWORD Read(char HUGE *pszBuffer, DWORD cbBuffer, long lOffset);
 {
  long lPageNoFirst = lOffest/PAGE_SIZE;  
  long lPageNoEnd = (lOffest + (long)cbBuffer)/PAGE_SIZE;
  long lPageNoCur;
  
  long lTotalPages = lPageNoEnd - lPageNoFirst +1;
  
  char HUGE *pszSrc; 
  
  long lLenHaveRead = 0;  
  long lLenCurRead = 0;
  //相对于每页首地址的偏移
  long lSrcOffest = 0;
  
  CPageInfo *pgi;  
  long lStartPos;
  long lEndPos;
  
  for(int i=0; i<lTotalPages; i++)    
    {
     lPageNoCur = lPageNoFirst + i; 
     
     if((lPageNoCur +1) * PAGE_SIZE >=  lOffest + cbBuffer)
      lEndPos = lOffest + cbBuffer;
     else
      lEndPos = (lPageNoCur +1) * PAGE_SIZE ;
     
     lStartPos = lOffest + lLenHaveRead;
       
     lLenCurRead =  lEndPos- lStartPos;
     
     //at the Mem
     pgi = LookUp(lPageNoCur, FALSE);
     if(pgi != NULL) 
     {           
       lSrcOffest = lStartRead - (lPageNoCur -1) * PAGE_SIZE;   
       pszSrc = (char HUGE *)GlobalLock(pgi->m_hMem) + lSrcOffest;
       hmemcpy(pszBuffer + lLenHaveRead, pgi->m_pBuffer + lSrcOffset, lLenCurRead);
     }
      // at the disk;
     else
     {
        _lseek(m_hFileHandle,lOffest,SEEK_SET);
        lLenCurRead = _lread(m_hFileHandle, pszBuffer + lLenHaveRead,lLenCurRead);
     } 
     lLenHaveRead +=lLenCurRead;
  }
  
  return lLenHaveRead;
}     
         
//直接写内存
DWORD Write(char HUGE *pszBuffer, DWORD cbBuffer, long lOffset);
{
  long lPageNoFirst = lOffest/PAGE_SIZE;  
  long lPageNoEnd = (lOffest + (long)cbBuffer)/PAGE_SIZE;
  long lPageNoCur;
  
  long lTotalPages = lPageNoEnd - lPageNoFirst +1;
  
  char HUGE *pszDest; 
  long lLenHaveWrite = 0;  
  long lLenCurWrite = 0;
  long lDestOffest = 0;
  CPageInfo *pgi;
  
  long lStartPos;
  long lEndPos;
  
  for(int i=0; i<lTotalPages; i++)    
  {
     lPageNoCur = lPageNoFirst + i; 
     
     if((lPageNoCur +1) * PAGE_SIZE >=  lOffest + cbBuffer)
      lEndPos = lOffest + cbBuffer;
     else
      lEndPos = (lPageNoCur +1) * PAGE_SIZE ;
     
     lStartPos = lOffest + lLenHaveWrite;
       
     lLenCurWrite =  lEndPos- lStartPos;
     
     pgi = LookUp(lPageNoCur, TRUE);
     if(pgi != NULL)
     {
      	lDestOffest = lStartPos - (lPageNoCur -1) * PAGE_SIZE;   
       	hmemcpy(pgi->m_pBuffer + lDestOffset, pszBuffer + lLenHaveWrite, lLenCurWrite);  
        pgi->m_nUseCount++;
     }
     lLenHaveWrite += lLenCurWrite;
  }
  
  return lLenHaveWrite;
}

void CPageFile::Close()
{
  _lclose(m_hFileHandle);
}                        

PAGEFILE * pgfOpen(const char* filename, const char* mode)
{
 
}

PAGEFILE * fTodayOpen(const char* strFile,const char* mode, int fsflag)
{
	return pgfOpen(strFile,mode, fsflag);
}

void pgfClose(PAGEFILE * pPageFile)
{
	fclose(pPageFile);
} 

size_t pgfWrite(const void *buffer, size_t size, long count, PAGEFILE * fpPageFile )
{                            
	assert((count>>16) == 0);
	return fwrite(buffer, size, (size_t)count, fpPageFile);
}

 
size_t pgfRead( void *buffer, size_t size, long count, PAGEFILE * fpPageFile)
{                            
	assert((count>>16) == 0);
	return fread(buffer, size, (size_t)count, fpPageFile);
}

int pgfSeek(PAGEFILE * fpPageFile,  long offset, int origin )
{
	return fseek(fpPageFile, offset, origin);
}         
   
long  pgfTell(PAGEFILE * fpPageFile)
{
	return ftell(fpPageFile);
}

