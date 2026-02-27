#include "stdafx.h"
#include <memory.h>
#include <stdio.h>
#include <stdlib.h>
#include <share.h>
#include <string.h>
#include <io.h>
#include <windows.h>

#include "tools.h"
#include "math.h"
//functions for read DBF

DataBase::DataBase()
{
	m_dbfFP = NULL;
	m_pRecordBuffer = NULL;
	m_pFileHead = NULL;
	m_strValue = NULL;
	m_nCurpos = DBF_TOP;
	m_nMode = 0;
	m_nOffset = 0;
	m_pBuffer = NULL;

	m_pCompCount = NULL;
	m_pSendCount = NULL;
}

DataBase::~DataBase()
{
	Close();
}

long DataBase::Open(const char* dbfName,unsigned short nRecordLen,int nMode)
{
   FILE* fp;
   switch(nMode & 0xFF00)
   {
   case DBF_OPEN_EXCLOFF:
   		fp =  _fsopen(dbfName,"r+b",_SH_DENYRW);
		break;
   case DBF_OPEN_EXCLON:
   		fp =  _fsopen(dbfName,"r+b",_SH_DENYNO);
   default:
   		fp =  _fsopen(dbfName,"rb",_SH_DENYNO);
		break;
   }
   if(fp == NULL)
      return DBF_OPEN_ERROR;
   filelength(fileno(fp));
   FileFlag fFlag;
   fread(&fFlag,sizeof(FileFlag),1,fp);
   if(fFlag.flag != 0x03)
   {
   	  fclose(fp);
   	  return DBF_INVALID;
   }
   if(!(nMode & DBF_OPEN_READONLY) && (fFlag.RecordLen != nRecordLen))
   {
   	  fclose(fp);
   	  return DBF_INVALID;
   }
   
   Close();
   m_dbfFP = fp;
   m_nMode = nMode;
   
   long lSize = fFlag.RecordLen*fFlag.RecordSum;
   m_hInitData = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT,lSize);
   m_pBuffer = (char*)GlobalLock(m_hInitData);

   m_pFileHead = new char[fFlag.dbfHeadSize];
   fseek(m_dbfFP,0,SEEK_SET);
   fread(m_pFileHead,sizeof(char),fFlag.dbfHeadSize,m_dbfFP);
   if(fread(m_pBuffer,fFlag.RecordLen,fFlag.RecordSum,m_dbfFP) != fFlag.RecordSum)
   {
   	  Close();
	  return DBF_INVALID;
   }
   
   m_nCurpos = 1;
   m_pRecordBuffer = m_pBuffer;

   FileFlag* pFlag = (FileFlag*)m_pFileHead;
   unsigned short nDesSum = (pFlag->dbfHeadSize - 1 - sizeof(FileFlag))/sizeof(FieldDescr);
   FieldDescr* pDescr = (FieldDescr*)(m_pFileHead + sizeof(FileFlag));
   unsigned long lBegPos = 1;
   for(unsigned short i = 0; i < nDesSum; i++)
   {
      pDescr[i].BegPos = lBegPos;
	  lBegPos += pDescr[i].FieLen;
   }
   if(fFlag.RecordSum > 0)
   {
		m_pCompCount = new int[fFlag.RecordSum * (nDesSum + 1)];
		m_pSendCount = new int[fFlag.RecordSum * (nDesSum + 1)];
		memset(m_pCompCount, 0, sizeof(int) * fFlag.RecordSum * (nDesSum + 1));
		memset(m_pSendCount, 0, sizeof(int) * fFlag.RecordSum * (nDesSum + 1));
   }
   return fFlag.RecordSum;
}

void DataBase::Close()
{
	if(m_dbfFP != NULL)
		fclose(m_dbfFP);
	if(m_pBuffer != NULL)
	{
		GlobalUnlock(m_hInitData);
		GlobalFree(m_hInitData);
	}
	if(m_pFileHead != NULL)
		delete[] m_pFileHead;
	if(m_strValue != NULL)
		delete[] m_strValue;
	if(m_pCompCount != NULL)
		delete[] m_pCompCount;
	if(m_pSendCount != NULL)
		delete[] m_pSendCount;

	m_dbfFP = NULL;
	m_pRecordBuffer = NULL;
	m_pFileHead = NULL;
	m_nCurpos = DBF_TOP;
	m_nMode = 0;
	m_nOffset = 0;
	m_pBuffer = NULL;
	m_pCompCount = NULL;
	m_pSendCount = NULL;
}

long DataBase::Append(const char* pData)
{
   if(m_dbfFP == NULL)
   		return DBF_NOTOPEN;
   if(!(m_nMode & DBF_ACCESS_APPEND))
	   return DBF_ACCESS_ERROR;
   FileFlag* fFlag = (FileFlag*)m_pFileHead;
   long lOffset = fFlag->dbfHeadSize +
                  fFlag->RecordSum*(long)fFlag->RecordLen;
   int nLen = fFlag->RecordLen;
   if(LockRecord(fileno(m_dbfFP),0,sizeof(FileFlag)) != 0)
       return DBF_LOCK_ERROR;
   fseek(m_dbfFP,0L,SEEK_SET);
   fFlag->RecordSum++;
   fwrite(fFlag,sizeof(FileFlag),1,m_dbfFP);
   if(UnLockRecord(fileno(m_dbfFP),0) != 0)
       return DBF_UNLOCK_ERROR;
   fseek(m_dbfFP,lOffset,SEEK_SET);
   fwrite(pData,sizeof(char),nLen,m_dbfFP);
   char chEnd = 0x1A;
   fwrite(&chEnd,sizeof(char),1,m_dbfFP);

   long lSize = nLen*fFlag->RecordSum;
   HANDLE  hData = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT,lSize);
   char* pBuffer = (char*)GlobalLock(hData);
   memcpy(pBuffer,m_pBuffer,lSize - nLen);
   memcpy(pBuffer + lSize - nLen,pData,nLen);
   m_nCurpos = fFlag->RecordSum;
   
   GlobalUnlock(m_hInitData);
   GlobalFree(m_hInitData);
   m_hInitData = hData;
   m_pBuffer = pBuffer;
   m_pRecordBuffer = m_pBuffer + lSize - nLen;
   
   unsigned short nDesSum = (fFlag->dbfHeadSize - 1 - sizeof(FileFlag))/sizeof(FieldDescr);
   int* pCompCount = new int[fFlag->RecordSum * (nDesSum + 1)];
   int* pSendCount = new int[fFlag->RecordSum * (nDesSum + 1)];
   memset(pSendCount, 0, sizeof(int) * fFlag->RecordSum * (nDesSum + 1));
   if(m_pCompCount != NULL)
   {
	   memcpy(pCompCount, m_pCompCount, sizeof(int) * (fFlag->RecordSum - 1) * (nDesSum + 1));
	   delete[] m_pCompCount;
   }
   if(m_pSendCount != NULL)
   {
	   memcpy(pSendCount, m_pSendCount, sizeof(int) * (fFlag->RecordSum - 1) * (nDesSum + 1));
	   delete[] m_pSendCount;
   }
   m_pCompCount = pCompCount;
   m_pSendCount = pSendCount;

   return fFlag->RecordSum;
}

long DataBase::Update(const char* pData, long nRecord)
{
   if(m_dbfFP == NULL)
   		return DBF_NOTOPEN;
   if(!(m_nMode & DBF_ACCESS_UPDATE))
	   return DBF_ACCESS_ERROR;
   if(nRecord == -1)
   		nRecord = m_nCurpos;
   if(nRecord < 1)
	   return DBF_GERNEL_ERROR;
   nRecord--;
   FileFlag* fFlag = (FileFlag*)m_pFileHead;
   if(nRecord >= fFlag->RecordSum)
	   return DBF_GERNEL_ERROR;
   long  lOffset = fFlag->dbfHeadSize + 
   				   nRecord*(long)fFlag->RecordLen;
   if(LockRecord(fileno(m_dbfFP),lOffset,fFlag->RecordLen) != 0)
       return DBF_LOCK_ERROR;
   fseek(m_dbfFP,lOffset,SEEK_SET);
   fwrite(pData,sizeof(char),fFlag->RecordLen,m_dbfFP);
   if(UnLockRecord(fileno(m_dbfFP),lOffset) != 0)
       return DBF_UNLOCK_ERROR;
   m_pRecordBuffer = m_pBuffer + nRecord*(long)fFlag->RecordLen;
   memcpy(m_pRecordBuffer,pData,fFlag->RecordLen);
   m_nCurpos = nRecord;
   return 0;
}

char* DataBase::LocateFor(const char* strKey, const char* strValue,int nValLen)
{
   if(m_dbfFP == NULL)
   		return NULL;
   FileFlag* fFlag = (FileFlag*)m_pFileHead;
   unsigned short nDesSum = (fFlag->dbfHeadSize - 1 - sizeof(FileFlag))/sizeof(FieldDescr);
   FieldDescr* pDescr = (FieldDescr*)(m_pFileHead + sizeof(FileFlag));
   for(unsigned short i = 0; i < nDesSum; i++)
   {
     if(stricmp(pDescr[i].FieName,strKey) == 0)
 	     break;
   }
   if(i >= nDesSum)
 	   return NULL;
   int nOffset = (int)pDescr[i].BegPos;
   if(nValLen == -1)
     nValLen = strlen(strValue);
   if(nValLen > pDescr[i].FieLen)
      nValLen = pDescr[i].FieLen;
   if(m_strValue != NULL)
	   delete[] m_strValue;
   m_strValue = new char[nValLen+1];
   _strncpy(m_strValue,(char*)strValue,nValLen);
   m_nOffset = nOffset;
   
   int bFirst = 1;
   while(1)
   {
   	   if(memcmp(m_pRecordBuffer+nOffset,strValue,nValLen) == 0)
   		   return m_pRecordBuffer; 
       if(m_nCurpos >= fFlag->RecordSum)
	   {
 	   	   if(bFirst)
		   {
				GoTop();
				bFirst = 0;
		   }
		   else
		   {
		     GoTop();
			 delete[] m_strValue;
			 m_strValue = NULL;
	   		 return  NULL;
		   }
	   }
	   else
	   {
	      m_nCurpos++;
		  m_pRecordBuffer += fFlag->RecordLen;
	   }
   }
   delete[] m_strValue;
   m_strValue = NULL;
   return NULL;	               
}

char* DataBase::Continue()
{
   if(m_dbfFP == NULL)
   		return NULL;   
   FileFlag* fFlag = (FileFlag*)m_pFileHead;
   int bFirst = 1;
   while(1)
   {
       if(m_nCurpos >= fFlag->RecordSum)
	   {
	   	   if(bFirst)
		   {
				GoTop();
				bFirst = 0;
		   }
		   else
		   {
		     GoTop();
			 delete[] m_strValue;
			 m_strValue = NULL;
	   		 return  NULL;
		   }
	   }
	   else
	   {
	      m_nCurpos++;
		  m_pRecordBuffer += fFlag->RecordLen;
	   }
   	   if(memcmp(m_pRecordBuffer+m_nOffset,m_strValue,strlen(m_strValue)) == 0)
   		   return m_pRecordBuffer; 
   }

   delete[] m_strValue;
   m_strValue = NULL;
   return NULL;	               
}

char* DataBase::GoTop()
{
   if(m_dbfFP == NULL)
   		return NULL;
   if(m_nCurpos == 1)
   		return m_pRecordBuffer;
   FileFlag* fFlag = (FileFlag*)m_pFileHead;
   if(fFlag->RecordSum == 0)
   		return NULL;
   m_pRecordBuffer = m_pBuffer;
   m_nCurpos = 1;
   return m_pRecordBuffer;
}

char* DataBase::GoBottom()
{
   if(m_dbfFP == NULL)
   		return NULL;
   FileFlag* fFlag = (FileFlag*)m_pFileHead;
   if(fFlag->RecordSum == 0)
    	return NULL;
   if(fFlag->RecordSum == m_nCurpos)
    	return m_pRecordBuffer;
                   
   m_pRecordBuffer = m_pBuffer + (fFlag->RecordSum-1)*(long)fFlag->RecordLen;
   m_nCurpos = fFlag->RecordSum;
   return m_pRecordBuffer;
}

char* DataBase::GoTo(long nRecord)
{
   if(m_dbfFP == NULL)
   		return NULL;
   FileFlag* fFlag = (FileFlag*)m_pFileHead;
   if((nRecord > fFlag->RecordSum) || (nRecord < 1))
    	return NULL;
   if(nRecord == m_nCurpos)
    	return m_pRecordBuffer;
   
   m_pRecordBuffer = m_pBuffer + (nRecord-1)*(long)fFlag->RecordLen;
   m_nCurpos = nRecord;
   return m_pRecordBuffer;
}

char* DataBase::Skip(long nStep)
{
   if(m_dbfFP == NULL)
   		return NULL;
   FileFlag* fFlag = (FileFlag*)m_pFileHead;
   if(fFlag->RecordSum == 0)
    	return NULL;
   long lCurpos;
   if(m_nCurpos == DBF_TOP)
   		lCurpos = 0;
   	else if(m_nCurpos == DBF_EOF)
   		lCurpos = fFlag->RecordSum++;
   	else
   		lCurpos = m_nCurpos;
   long nRecord = lCurpos + nStep;				
   if((nRecord > fFlag->RecordSum) || (nRecord < 1))
    	return NULL;
   
   m_pRecordBuffer += nStep*fFlag->RecordLen;
   m_nCurpos = nRecord;
   return m_pRecordBuffer;
}

BOOL DataBase::Refresh()
{
   if(m_dbfFP == NULL)
   		return FALSE;
   FileFlag* fFlag = (FileFlag*)m_pFileHead;
   fseek(m_dbfFP,fFlag->dbfHeadSize,SEEK_SET);
   if(fread(m_pBuffer,fFlag->RecordLen,fFlag->RecordSum,m_dbfFP) != fFlag->RecordSum)
   {
 		return FALSE;
   }
   return TRUE;

}
char* DataBase::GetFieldBuffer(int nFieCode,int& nFieLen)
{
   if(m_dbfFP == NULL)
   		return NULL;
   if((m_nCurpos == DBF_TOP) || (m_nCurpos == DBF_EOF))
		return NULL;
   FileFlag* fFlag = (FileFlag*)m_pFileHead;
   unsigned short nDesSum = (fFlag->dbfHeadSize - 1 - sizeof(FileFlag))/sizeof(FieldDescr);
   FieldDescr* pDescr = (FieldDescr*)(m_pFileHead + sizeof(FileFlag));
   if((nFieCode > nDesSum) || (nFieCode < 1))
	   return NULL;
   nFieCode--;
   nFieLen = pDescr[nFieCode].FieLen;
   return m_pRecordBuffer + pDescr[nFieCode].BegPos;   
}

char* DataBase::GetFieldBuffer(const char* strFieName,int& nFieLen)
{
   if(m_dbfFP == NULL)
   		return NULL;
   if((m_nCurpos == DBF_TOP) || (m_nCurpos == DBF_EOF))
		return NULL;
   FileFlag* fFlag = (FileFlag*)m_pFileHead;
   unsigned short nDesSum = (fFlag->dbfHeadSize - 1 - sizeof(FileFlag))/sizeof(FieldDescr);
   FieldDescr* pDescr = (FieldDescr*)(m_pFileHead + sizeof(FileFlag));
   for(unsigned short i = 0; i < nDesSum; i++)
   {
     if(stricmp(pDescr[i].FieName,strFieName) == 0)
     {
		nFieLen = pDescr[i].FieLen;
		return m_pRecordBuffer + pDescr[i].BegPos;
	 }
   }
   return NULL;	               
}

char* DataBase::CompFieldBuffer(int nFieCode,const char* pRecord,int& nFieLen, int nCount)
{
   if(m_dbfFP == NULL)
   		return NULL;
   if((m_nCurpos == DBF_TOP) || (m_nCurpos == DBF_EOF))
		return NULL;
   FileFlag* fFlag = (FileFlag*)m_pFileHead;
   unsigned short nDesSum = (fFlag->dbfHeadSize - 1 - sizeof(FileFlag))/sizeof(FieldDescr);
   FieldDescr* pDescr = (FieldDescr*)(m_pFileHead + sizeof(FileFlag));
   if((nFieCode > nDesSum) || (nFieCode < 1))
	   return NULL;
   int nOffset = (m_nCurpos-1) * (nDesSum + 1) + nFieCode;
   nFieCode--;
   nFieLen = pDescr[nFieCode].FieLen;
   if(memcmp(m_pRecordBuffer + pDescr[nFieCode].BegPos,
			      pRecord + pDescr[nFieCode].BegPos,nFieLen) != 0)
   {
	   if(m_pCompCount != NULL && m_pSendCount != NULL)
		{
			m_pCompCount[nOffset] = 0;
			m_pSendCount[nOffset] = 0;
		}
		return m_pRecordBuffer + pDescr[nFieCode].BegPos;
   }
   else
   {
	   if(m_pCompCount != NULL && m_pSendCount != NULL && nCount > 0)
		{
		   m_pCompCount[nOffset]++;
		   if(m_pCompCount[nOffset] == (int)pow(2, m_pSendCount[nOffset]) * nCount)
			{
				m_pSendCount[nOffset]++;
				return m_pRecordBuffer + pDescr[nFieCode].BegPos;
			}
		}
		return NULL;
   }
}

char* DataBase::CompFieldBuffer(const char* strFieName,const char* pRecord,int& nFieLen, int nCount)
{
   if(m_dbfFP == NULL)
   		return NULL;
   if((m_nCurpos == DBF_TOP) || (m_nCurpos == DBF_EOF))
		return NULL;
   FileFlag* fFlag = (FileFlag*)m_pFileHead;
   unsigned short nDesSum = (fFlag->dbfHeadSize - 1 - sizeof(FileFlag))/sizeof(FieldDescr);
   FieldDescr* pDescr = (FieldDescr*)(m_pFileHead + sizeof(FileFlag));
   for(unsigned short i = 0; i < nDesSum; i++)
   {
     if(stricmp(pDescr[i].FieName,strFieName) == 0)
     {
		int nOffset = (m_nCurpos-1) * (nDesSum + 1) + i + 1;
		nFieLen = pDescr[i].FieLen;
		if(memcmp(m_pRecordBuffer + pDescr[i].BegPos,
			      pRecord + pDescr[i].BegPos,nFieLen) != 0)
		{
		   if(m_pCompCount != NULL && m_pSendCount != NULL)
			{
				m_pCompCount[nOffset] = 0;
				m_pSendCount[nOffset] = 0;
			}
			return m_pRecordBuffer + pDescr[i].BegPos;
		}
		else
		{
		   if(m_pCompCount != NULL && m_pSendCount != NULL && nCount > 0)
			{
			   m_pCompCount[nOffset]++;
			  // if(m_pCompCount[nOffset] == (int)pow(2, m_pSendCount[nOffset]) * nCount)
			   if(m_pCompCount[nOffset] == (int)pow(2, m_pSendCount[nOffset]) * nCount)
				{
					m_pSendCount[nOffset]++;
					return m_pRecordBuffer + pDescr[i].BegPos;
				}
			}
			return NULL;
		}
	 }
   }
   return NULL;	               
}

int DataBase::CompRecord(const char* pRecord, int nCount)
{
   if(m_dbfFP == NULL)
   		return NULL;
   if((m_nCurpos == DBF_TOP) || (m_nCurpos == DBF_EOF))
		return NULL;
   FileFlag* fFlag = (FileFlag*)m_pFileHead;
   unsigned short nDesSum = (fFlag->dbfHeadSize - 1 - sizeof(FileFlag))/sizeof(FieldDescr);
   int nOffset = (m_nCurpos-1) * (nDesSum + 1);
   int nRet = memcmp(m_pRecordBuffer,pRecord,fFlag->RecordLen);
   if(nRet != 0)
   {
		if(m_pCompCount != NULL && m_pSendCount != NULL)
		{
			m_pCompCount[nOffset] = 0;
			m_pSendCount[nOffset] = 0;
		}
		return nRet;
   }
   else if(m_pCompCount != NULL && m_pSendCount != NULL && nCount > 0)
   {
		m_pCompCount[nOffset]++;
		//if(m_pCompCount[nOffset] == (int)pow(2, m_pSendCount[nOffset]) * nCount)
		if(!(m_pCompCount[nOffset] % nCount))
		{
			m_pSendCount[nOffset]++;
			return 1;
		}
   }
   return 0;
}

#ifdef _WIN32
long DataBase::CopyToMemory(char* pMemory,long nFirst,long nCount)
{
   if(m_dbfFP == NULL)
   		return DBF_NOTOPEN;
   FileFlag* fFlag = (FileFlag*)m_pFileHead;
   if(fFlag->RecordSum == 0)
   { 	
    	*pMemory = '\0';
    	return DBF_GERNEL_ERROR;
   }	
   if(nFirst == -1)
   		nFirst = m_nCurpos;
   if(nCount == -1)
	   nCount = fFlag->RecordSum;
   if((nFirst > fFlag->RecordSum) || (nFirst < 1) || (nCount < 1))
   { 	
    	*pMemory = '\0';
    	return DBF_GERNEL_ERROR;
   }	
   long lOffset = fFlag->dbfHeadSize +
                  (nFirst-1)*(long)fFlag->RecordLen;
   fseek(m_dbfFP,lOffset,SEEK_SET);
   m_nCurpos = nFirst;
   int nRet = fread(pMemory,fFlag->RecordLen,nCount,m_dbfFP);
   m_nCurpos += nRet;
   if(m_nCurpos >= fFlag->RecordSum)
   {
		m_nCurpos = fFlag->RecordSum;
   }
   return nRet;  
}
#else
long DataBase::CopyToMemory(char _huge* pMemory,long nFirst,long nCount)
{
   if(m_dbfFP == NULL)
   		return DBF_NOTOPEN;
   FileFlag* fFlag = (FileFlag*)m_pFileHead;
   if(fFlag->RecordSum == 0)
   { 	
    	*pMemory = '\0';
    	return DBF_GERNEL_ERROR;
   }	
   if(nFirst == -1)
   		nFirst = m_nCurpos;
   if(nCount == -1)
	   nCount = fFlag->RecordSum;
   if((nFirst > fFlag->RecordSum) || (nFirst < 1) || (nCount < 1))
   { 	
    	*pMemory = '\0';
    	return DBF_GERNEL_ERROR;
   }	
   long lOffset = fFlag->dbfHeadSize +
                  (nFirst-1)*(long)fFlag->RecordLen;
   fseek(m_dbfFP,lOffset,SEEK_SET);
   m_nCurpos = nFirst;
   char* pTemp = new char[fFlag->RecordLen];
   char _huge* pPos = pMemory;
   *pMemory = '\0';
   for(long i = 0; i < nCount; i++)
   {
   	  if(fread(pTemp,fFlag->RecordLen,1,m_dbfFP) != 1)
   	  {
   	  	 break;
   	  }
      hmemcpy(pPos,pTemp,fFlag->RecordLen);
      pPos += fFlag->RecordLen;
      m_nCurpos++;
   }
   if(m_nCurpos >= fFlag->RecordSum)
   {
		m_nCurpos = fFlag->RecordSum;
   }
   delete[] pTemp;
   return i;  
}
#endif		

long DataBase::GetRecordNum()
{
   if(m_dbfFP == NULL)
   		return DBF_NOTOPEN;
   return ((FileFlag*)m_pFileHead)->RecordSum;
}

int DataBase::GetRecordLength()
{
   if(m_dbfFP == NULL)
   		return DBF_NOTOPEN;
   return ((FileFlag*)m_pFileHead)->RecordLen;
}

long DataBase::GetTotalLength()
{
   if(m_dbfFP == NULL)
   		return DBF_NOTOPEN;
   FileFlag* fFlag = (FileFlag*)m_pFileHead;
   return fFlag->RecordSum*fFlag->RecordLen;
}
	
time_t DataBase::GetLastUpdateDate()
{
	time_t tim = time(NULL);
	struct tm* ptm = localtime(&tim);
	FileFlag* fFlag = (FileFlag*)m_pFileHead;
	ptm->tm_mday = fFlag->date[2];
	ptm->tm_mon  = fFlag->date[1] - 1;
	return mktime(ptm);
}

unsigned char DataBase::LockRecord(int nHandle,long lOffset,unsigned short nLen)
{
  #ifndef _WIN32
  	unsigned short loOffset = (unsigned short)(lOffset & 0x0000FFFF);
  	unsigned short hiOffset = (unsigned short)((lOffset & 0xFFFF0000) >> 16);
  	unsigned char bAL;
  	_asm mov ah,0xbc
  	_asm mov al,0x01
  	_asm mov bx,nHandle
  	_asm mov cx,hiOffset
  	_asm mov dx,loOffset
  	_asm mov bp,18
  	_asm mov si,0x00
  	_asm mov di,nLen
  	_asm int 0x21
  	_asm mov bAL,al
  	return bAL;
  #endif
  return 0;
}

unsigned char DataBase::UnLockRecord(int nHandle,long lOffset)
{
  #ifndef _WIN32
  	unsigned short loOffset = (unsigned short)(lOffset & 0x0000FFFF);
  	unsigned short hiOffset = (unsigned short)((lOffset & 0xFFFF0000) >> 16);
  	unsigned char bAL;
  	_asm mov ah,0xbe
  	_asm mov bx,nHandle
  	_asm mov cx,hiOffset
  	_asm mov dx,loOffset
  	_asm int 0x21
  	_asm mov bAL,al
  	return bAL;
  #endif
  return 0;
}


