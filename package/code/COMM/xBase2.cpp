#include "stdafx.h"
#include <memory.h>
#include <stdio.h>
#include <stdlib.h>
#include <share.h>
#include <string.h>
#include <io.h>
#include <windows.h>

#include "tools.h"
#include "xbase2.h"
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
}

DataBase::~DataBase()
{
	Close();
}

long DataBase::Open(const char* dbfName,int nMode)
{
   FILE* fp;
   switch(nMode & 0xFF00)
   {
   case DBF_OPEN_EXCLOFF:
   		fp =  _fsopen(dbfName,"r+b",_SH_DENYRW);
		break;
   case DBF_OPEN_EXCLON:
   		fp =  _fsopen(dbfName,"r+b",_SH_DENYNO);
		break;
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
   Close();
   m_dbfFP = fp;
   m_nMode = nMode;
   
   m_pFileHead = new char[fFlag.dbfHeadSize];
   fseek(m_dbfFP,0,SEEK_SET);
   fread(m_pFileHead,sizeof(char),fFlag.dbfHeadSize,m_dbfFP);
   long lSize = fFlag.RecordLen*fFlag.RecordSum;
   if(lSize > 0)
   {
		m_hInitData = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT,lSize);
		m_pBuffer = (char*)GlobalLock(m_hInitData);

		fread(m_pBuffer,fFlag.RecordLen,fFlag.RecordSum,m_dbfFP);
		m_nCurpos = 1;
		m_pRecordBuffer = m_pBuffer;
   }
   else
   {
		m_hInitData = NULL;
		m_pBuffer = NULL;
		m_nCurpos = DBF_TOP;
		m_pRecordBuffer = NULL;
   }
   
   FileFlag* pFlag = (FileFlag*)m_pFileHead;
   unsigned short nDesSum = (pFlag->dbfHeadSize - 1 - sizeof(FileFlag))/sizeof(FieldDescr);
   FieldDescr* pDescr = (FieldDescr*)(m_pFileHead + sizeof(FileFlag));
   unsigned long lBegPos = 1;
   for(unsigned short i = 0; i < nDesSum; i++)
   {
      pDescr[i].BegPos = lBegPos;
	  lBegPos += pDescr[i].FieLen;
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
	m_dbfFP = NULL;
	m_pRecordBuffer = NULL;
	m_pFileHead = NULL;
	m_nCurpos = DBF_TOP;
	m_nMode = 0;
	m_nOffset = 0;
	m_pBuffer = NULL;
}

long DataBase::Append(int nCount, const char* pData)
{
   if(!(m_nMode & DBF_ACCESS_APPEND))
	   return DBF_ACCESS_ERROR;
   FileFlag* fFlag = (FileFlag*)m_pFileHead;
   int nLen = fFlag->RecordLen;
   fseek(m_dbfFP,0L,SEEK_SET);
   if(nCount < 1)
   {
	   nCount = 1;
   }
   long lOldSum = fFlag->RecordSum;
   fFlag->RecordSum += nCount;
   if(LockRecord(fileno(m_dbfFP),0,sizeof(FileFlag)) != 0)
       return DBF_LOCK_ERROR;
   fwrite(fFlag,sizeof(FileFlag),1,m_dbfFP);
   if(UnLockRecord(fileno(m_dbfFP),0) != 0)
       return DBF_UNLOCK_ERROR;
   BulidDbfBuffer(pData, nLen);
   long lOffset = GetRecordOffset(lOldSum + 1);
   if(lOffset < 0)
   {
	   return lOffset;
   }
   fseek(m_dbfFP,lOffset,SEEK_SET);
   for(int i = 0; i < nCount; i++)
   {
		fwrite(m_strValue, sizeof(char), nLen, m_dbfFP);
   }
//   char chEnd = 0x1A;
//   fwrite(&chEnd,sizeof(char),1,m_dbfFP);

   long lSize = nLen*fFlag->RecordSum;
   HANDLE  hData = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT,lSize);
   char* pBuffer = (char*)GlobalLock(hData);
   if(m_pBuffer != NULL)
   {
		memcpy(pBuffer,m_pBuffer,lSize - nLen * nCount);
   }
   for(i = nCount; i > 0; i--)
   {
		memcpy(pBuffer + lSize - nLen * i, m_strValue,nLen);
   }
   m_nCurpos = lOldSum + 1;
   
   if(m_hInitData != NULL)
   {
		GlobalUnlock(m_hInitData);
		GlobalFree(m_hInitData);
   }
   m_hInitData = hData;
   m_pBuffer = pBuffer;
   m_pRecordBuffer = m_pBuffer + lSize - nLen * nCount;
   
   return fFlag->RecordSum;
}

long DataBase::Update(const char* pData)
{
   if(!(m_nMode & DBF_ACCESS_UPDATE))
	   return DBF_ACCESS_ERROR;
   FileFlag* fFlag = (FileFlag*)m_pFileHead;
   if(m_nCurpos < 1 || m_nCurpos > fFlag->RecordSum)
   {
	   return DBF_GERNEL_ERROR;
   }
   BulidDbfBuffer(pData, fFlag->RecordLen);
   m_pRecordBuffer = m_pBuffer + (m_nCurpos - 1)*(long)fFlag->RecordLen;
   memcpy(m_pRecordBuffer, m_strValue, fFlag->RecordLen);
   return 0;
}

long DataBase::Update(const char* pData, const char* strFieName)
{
   if(!(m_nMode & DBF_ACCESS_UPDATE))
	   return DBF_ACCESS_ERROR;
   FileFlag* fFlag = (FileFlag*)m_pFileHead;
   if(m_nCurpos < 1 || m_nCurpos > fFlag->RecordSum)
   {
	   return DBF_GERNEL_ERROR;
   }
   FieldDescr* pDescr = GetFieldDescr(strFieName);
   if(pDescr == NULL)
   {
	   return DBF_GERNEL_ERROR;
   }
   BulidDbfBuffer(pData, pDescr->FieLen);
   m_pRecordBuffer = m_pBuffer + (m_nCurpos - 1)*(long)fFlag->RecordLen;
   memcpy(m_pRecordBuffer+pDescr->BegPos, m_strValue, pDescr->FieLen);
   return 0;
}

long DataBase::Update(double dData, const char* strFieName)
{
	char szData[32];
	FieldDescr* pDescr = GetFieldDescr(strFieName);
	if(pDescr == NULL)
	{
		return DBF_GERNEL_ERROR;
	}
	if(pDescr->DotLen > 0)
	{
		char szFormat[32];
		sprintf(szFormat, "%%.%dlf", pDescr->DotLen);
		sprintf(szData, szFormat, dData);
	}
	else
	{
		sprintf(szData, "%.0lf", dData);
	}
	return Update(szData, strFieName);
}

long DataBase::Update(long lData, const char* strFieName)
{
	return Update((double)lData, strFieName);
}

long DataBase::Submit()
{
   FileFlag* fFlag = (FileFlag*)m_pFileHead;
   long lOffset = GetRecordOffset(m_nCurpos);
   if(lOffset < 0 || fFlag->RecordSum == 0)
   {
	   return lOffset;
   }
   fseek(m_dbfFP,lOffset,SEEK_SET);
   if(LockRecord(fileno(m_dbfFP),lOffset,fFlag->RecordLen) != 0)
       return DBF_LOCK_ERROR;
   fwrite(m_pRecordBuffer,sizeof(char),fFlag->RecordLen,m_dbfFP);
   if(UnLockRecord(fileno(m_dbfFP),lOffset) != 0)
       return DBF_UNLOCK_ERROR;
   return 0;
}

long DataBase::DeleteAll()
{
	if(!(m_nMode & DBF_ACCESS_DELETE))
	{
		return DBF_ACCESS_ERROR;
	}
	FileFlag* fFlag = (FileFlag*)m_pFileHead;
	if(fFlag->RecordSum == 0)
	{
		return 0;
	}
	fseek(m_dbfFP,0L,SEEK_SET);
	fFlag->RecordSum = 0;
	if(LockRecord(fileno(m_dbfFP),0, fFlag->dbfHeadSize) != 0)
       return DBF_LOCK_ERROR;
	fwrite(m_pFileHead, fFlag->dbfHeadSize, 1, m_dbfFP);
	fwrite(NULL, 0, 0, m_dbfFP);
	if(UnLockRecord(fileno(m_dbfFP),0) != 0)
       return DBF_UNLOCK_ERROR;

	if(m_hInitData != NULL)
	{
		GlobalUnlock(m_hInitData);
		GlobalFree(m_hInitData);
		m_hInitData = NULL;
		m_pBuffer = NULL;
		m_nCurpos = DBF_TOP;
		m_pRecordBuffer = NULL;
	}
	return 0;
}

char* DataBase::LocateFor(const char* strKey, const char* strValue,int nValLen)
{
   FileFlag* fFlag = (FileFlag*)m_pFileHead;
   FieldDescr* pDescr = GetFieldDescr(strKey);
   if(pDescr == NULL)
   {
	   return NULL;
   }
   m_nOffset = (int)pDescr->BegPos;
   BulidDbfBuffer(strValue, pDescr->FieLen, nValLen);
   int bFirst = 1;
   while(1)
   {
   	   if(memcmp(m_pRecordBuffer + m_nOffset,strValue, pDescr->FieLen) == 0)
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
				if(!GoTop())
				{
					delete[] m_strValue;
					m_strValue = NULL;
	   				return  NULL;
				}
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
   if((m_nCurpos == DBF_TOP) || (m_nCurpos == DBF_EOF))
		return NULL;
   FieldDescr* pDescr = GetFieldDescr(strFieName);
   if(pDescr == NULL)
   {
	   return NULL;
   }
   nFieLen = pDescr->FieLen;
   return m_pRecordBuffer + pDescr->BegPos;
}

char* DataBase::CompFieldBuffer(int nFieCode,const char* pRecord,int& nFieLen)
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
   if(memcmp(m_pRecordBuffer + pDescr[nFieCode].BegPos,
			      pRecord + pDescr[nFieCode].BegPos,nFieLen) != 0)
		return m_pRecordBuffer + pDescr[nFieCode].BegPos;
	else
		return NULL;
}

char* DataBase::CompFieldBuffer(const char* strFieName,const char* pRecord,int& nFieLen)
{
   if((m_nCurpos == DBF_TOP) || (m_nCurpos == DBF_EOF))
		return NULL;
   FieldDescr* pDescr = GetFieldDescr(strFieName);
   if(pDescr == NULL)
   {
	   return NULL;
   }
   nFieLen = pDescr->FieLen;
   if(memcmp(m_pRecordBuffer + pDescr->BegPos, pRecord + pDescr->BegPos,nFieLen) != 0)
   {
		return m_pRecordBuffer + pDescr->BegPos;
   }
   return NULL;	               
}

int DataBase::CompRecord(const char* pRecord)
{
   if(m_dbfFP == NULL)
   		return NULL;
   if((m_nCurpos == DBF_TOP) || (m_nCurpos == DBF_EOF))
		return NULL;
   FileFlag* fFlag = (FileFlag*)m_pFileHead;
   return memcmp(m_pRecordBuffer,pRecord,fFlag->RecordLen);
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

void DataBase::BulidDbfBuffer(const char* pData, int nBufferLen, int nDataLen)
{
	if(m_strValue != NULL)
	{
		delete[] m_strValue;
	}
	m_strValue = new char[nBufferLen + 1];
	memset(m_strValue, 0x20, nBufferLen);
	m_strValue[nBufferLen] = '\0';
	if(pData != NULL && pData[0] != '\0')
	{
		if(nDataLen < 0)
		{
			nDataLen = strlen(pData);
		}
		if(nDataLen > nBufferLen)
		{
			nDataLen = nBufferLen;
		}
		memcpy(m_strValue, pData, nDataLen);
	}
}

long DataBase::GetRecordOffset(long nRecord)
{
   if(m_dbfFP == NULL)
   		return DBF_NOTOPEN;
   if(nRecord < 1)
   		nRecord = m_nCurpos;
   if(nRecord < 1)
	   return DBF_GERNEL_ERROR;
   FileFlag* fFlag = (FileFlag*)m_pFileHead;
   if(nRecord > fFlag->RecordSum)
   {
	   nRecord = fFlag->RecordSum;
   }
   return (long)fFlag->dbfHeadSize + (nRecord - 1)*(long)fFlag->RecordLen;
}

FieldDescr* DataBase::GetFieldDescr(const char* strFieName)
{
	if(m_dbfFP == NULL)
	{
   		return NULL;
	}
	FileFlag* fFlag = (FileFlag*)m_pFileHead;
	if(fFlag->RecordSum == 0)
	{
		return NULL;
	}
	unsigned short nDesSum = (fFlag->dbfHeadSize - 1 - sizeof(FileFlag))/sizeof(FieldDescr);
	FieldDescr* pDescr = (FieldDescr*)(m_pFileHead + sizeof(FileFlag));
	for(unsigned short i = 0; i < nDesSum; i++)
	{
		if(stricmp(pDescr[i].FieName,strFieName) == 0)
		{
			return &pDescr[i];
		}
	}
	return NULL;
}
