#ifndef _INC_READPANHOU_H
#define _INC_READPANHOU_H

#include "stdafx.h"

#include "readph.h"

#include "tools.h"

#include "phcomm3.h"
#include "dataserver.h"

#include "errormsg.h"

#include <afxmt.h>
#include <sys\stat.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#undef GlobalAllocPtr
#undef GlobalFreePtr
#define GlobalAllocPtr DebugGlobalAllocPtr
#define GlobalFreePtr  DebugGlobalFreePtr

////////////////////////////////////////////////////////////////////////////
CReadPanhouData::CReadPanhouData(CHqDataServer* pHqServer/* = NULL*/)
{
	m_nVerNo    = NEWENVIROMENT;
	m_pHqServer = pHqServer;
}

CReadPanhouData::~CReadPanhouData()
{
}

//盘后数据处理
#ifdef _WIN32	
static CMutex	gMemoryMutex;
static DWORD	gMemoryLocked = 0;
static long		glID = 0;
static BOOL LockGlobalMemory(DWORD dwSize)
{
	MEMORYSTATUS memStatus;
	memStatus.dwLength = sizeof(MEMORYSTATUS);
	GlobalMemoryStatus(&memStatus);
	
	if((long)memStatus.dwAvailPageFile <= 0)
	{
		return TRUE;
	}

	CSingleLock lock(&gMemoryMutex);
	lock.Lock();
	if(gMemoryLocked < 0)
	{
		gMemoryLocked = 0;
	}
	long dwLeft = (long)(memStatus.dwAvailPageFile - gMemoryLocked - dwSize);
	if(dwLeft < 10 * 1024 * 1024L)
	{
		lock.Unlock();
		return FALSE;
	}
	gMemoryLocked += dwSize;
	lock.Unlock();
	return TRUE;
}

static void UnlockGlobalMemory(DWORD dwSize)
{
	CSingleLock lock(&gMemoryMutex);
	lock.Lock();
	gMemoryLocked -= dwSize;
	if((long)gMemoryLocked < 0)
	{
		gMemoryLocked = 0;
	}
	lock.Unlock();
}

#endif	

void CReadPanhouData::OnReceivedPanHouAsk(void* pAsk, CWnd* pMessageWnd, BOOL bAnytime)
{
	CPHRequest* pRequest = (CPHRequest*)pAsk;
	if(pRequest == NULL || !(pRequest->m_phHead.m_nType & PH_ASK))
	{
		return;
	}
	if(pRequest->m_phHead.m_nFlag == PHCOMM_FLAG)
	{
		m_nVerNo = NEWENVIROMENT2;
	}
	else
	{
		m_nVerNo = NEWENVIROMENT;
	}
	
	if(m_pHqServer == NULL || m_pHqServer->GetServerPosition() == HS_LOCAL)
	{
		return;
	}
	if(!m_pHqServer->IsInitDataOK())
	{
		CString strError = m_pHqServer->GetLastErrorMessage();
		SendPrompData(strError);
		return;
	}

	if(!bAnytime && !m_pHqServer->CanDoPanHouAsk())
	{
		CString strError = m_pHqServer->GetLastErrorMessage();
		CString strText;
		strText.LoadString(MSG_ERROR_PH_WAIT);
		strError += strText;
		SendPrompData(strError);
		return;
	}
	
	if(!LockGlobalMemory((DWORD)20 * 1024 * 1024))
	{
		CString strText;
		strText.LoadString(MSG_ERROR_PH_NOMEM);
		SendPrompData(strText);
		return;
	}

	CPanHouHead phHead;
	memcpy(&phHead, &pRequest->m_phHead, sizeof(CPanHouHead));
	phHead.m_nType = PH_START | PH_REPLY;
	Send(&phHead, sizeof(CPanHouHead));

	CPHXiazaiInfo* pHead;
	CPtrArray phArray;
	if((pRequest->m_phHead.m_nType & 0x0FFF) == PH_RETRANS)
	{
		CPHReTrans* pReTrans = (CPHReTrans*)pRequest;
		char* pData = (char*)pReTrans->m_phRequest;
		CPHSingleReTrans* pSingleData = NULL;
		for(int i = 0; i < pReTrans->m_nSize; i++)
		{
			pSingleData = (CPHSingleReTrans*)pData;
			pHead = new CPHXiazaiInfo;
			pHead->m_nStatus     = 0;
			pHead->m_lTransed    = pSingleData->m_lTransed;
			pHead->m_nHeadLen    = pSingleData->m_nHeadLen;
			pHead->m_pHead       = (CPanHouHead*)pSingleData->m_szBuffer;
			pHead->m_strFileName = &pSingleData->m_szBuffer[pSingleData->m_nHeadLen];
			phArray.Add(pHead);
			pData += pSingleData->m_nSize;
		}
	}
	else
	{
		m_pHqServer->DoReceivedPanHouAsk(pRequest, phArray, pMessageWnd);
	}
	long lTotalSize = 0;
	long lTotalReTrans = 0;
	struct _stat stBuff;
	int nSize = phArray.GetSize();
	for(int i = 0; i < nSize; i++)
	{
		pHead = (CPHXiazaiInfo*)phArray[i];
		if(pHead != NULL)
		{
			if(pHead->m_nStatus & PHX_ERROR_MSG)
			{
				SendPrompData(pHead->m_strFileName);
			}
			else
			{
				pHead->m_pHead->m_nFlag = pRequest->m_phHead.m_nFlag;
				if(pHead->m_pHead->m_lId == 0)
				{
					pHead->m_pHead->m_lId = ++glID;
				}
				if(_stat(pHead->m_strFileName, &stBuff) == 0)
				{
					lTotalSize += (stBuff.st_size + pHead->m_nHeadLen - pHead->m_lTransed);
					lTotalReTrans += sizeof(CPHSingleReTrans) + pHead->m_nHeadLen + 
									 pHead->m_strFileName.GetLength();
				}
			}
		}
	}
	if(!LockGlobalMemory(lTotalSize))
	{
		CString strText;
		strText.LoadString(MSG_ERROR_PH_NOMEM2);
		SendPrompData(strText);
		UnlockGlobalMemory((DWORD)20 * 1024 * 1024);
		for(i = 0; i < nSize; i++)
		{
			pHead = (CPHXiazaiInfo*)phArray[i];
			if(pHead != NULL)
			{
				delete pHead;
			}
		}
		return;
	}
	if(pRequest->m_phHead.m_nFlag == PHCOMM_FLAG)
	{
		lTotalReTrans += sizeof(CPHLengthData) - sizeof(CPHSingleReTrans);
		CPHLengthData* plgData = (CPHLengthData*)GlobalAllocPtr(GHND, lTotalReTrans);
		memcpy(&plgData->m_phHead, &pRequest->m_phHead, sizeof(CPanHouHead));
		plgData->m_lTotalSize = lTotalSize;
		plgData->m_lTotalTime = 0;
		plgData->m_phHead.m_nType = PH_NEWLENGTH | PH_REPLY;
		
		char* pData = (char*)plgData->m_rtInfo;
		CPHSingleReTrans* pSingleData = NULL;
		for(i = 0; i < nSize; i++)
		{
			pHead = (CPHXiazaiInfo*)phArray[i];
			if(pHead != NULL && !(pHead->m_nStatus & PHX_ERROR_MSG))
			{
				if(_stat(pHead->m_strFileName, &stBuff) == 0)
				{
					pSingleData = (CPHSingleReTrans*)pData;
					pSingleData->m_nSize    = sizeof(CPHSingleReTrans) + pHead->m_nHeadLen + 
												   pHead->m_strFileName.GetLength();
					pSingleData->m_lLength  = stBuff.st_size;
					pSingleData->m_lTransed = pHead->m_lTransed;
					pSingleData->m_nHeadLen = pHead->m_nHeadLen;
					memcpy(pSingleData->m_szBuffer, pHead->m_pHead, pHead->m_nHeadLen);
					strcpy(&pSingleData->m_szBuffer[pHead->m_nHeadLen], pHead->m_strFileName);
					
					pData += pSingleData->m_nSize;
					plgData->m_nSize++;
				}
			}
		}
		
		Send(plgData, lTotalReTrans);
		GlobalFreePtr(plgData);
	}
	else
	{
		CPHLengthData lgData;
		memset(&lgData, 0, sizeof(CPHLengthData));
		memcpy(&lgData.m_phHead, &pRequest->m_phHead, sizeof(CPanHouHead));
		lgData.m_lTotalSize = lTotalSize;
		lgData.m_lTotalTime = 0;
		lgData.m_nSize      = 0;
		lgData.m_phHead.m_nType = PH_LENGTH | PH_REPLY;
		Send(&lgData, sizeof(CPHLengthData));
	}
	
	char* pBuffer;
	CSupperFileObj sFile;

	for(i = 0; i < nSize; i++)
	{
		pHead = (CPHXiazaiInfo*)phArray[i];
		if(pHead != NULL && !(pHead->m_nStatus & PHX_ERROR_MSG) 
			             && !pHead->m_strFileName.IsEmpty())
		{
			if(sFile.Open(pHead->m_strFileName, PF_OPEN_ONLY | PF_DISK_FILE | PF_READ_ONLY))
			{
				long lSize = sFile.GetLength();
				if(lSize > 0)
				{
					lSize -= pHead->m_lTransed;
					pBuffer = (char*)GlobalAllocPtr(GHND, lSize + pHead->m_nHeadLen);
					memcpy(pBuffer, pHead->m_pHead, pHead->m_nHeadLen);
					sFile.Seek(pHead->m_lTransed, FILE_BEGIN);
					sFile.Read(pBuffer + pHead->m_nHeadLen, lSize);
					sFile.Close();
					if(pHead->m_nStatus & PHX_DELETE_FILE)
					{
						remove(pHead->m_strFileName);
					}
					#ifdef SUPPORT_OLD
						ConvertPhMinuteDayData((CPHReplyDayData*)pBuffer);
					#endif
					Send(pBuffer, lSize + pHead->m_nHeadLen);
					GlobalFreePtr(pBuffer);
				}
				else
				{
					sFile.Close();
				}
			}
		}
	}

	phHead.m_nType = PH_END | PH_REPLY;
	Send(&phHead, sizeof(CPanHouHead));

	for(i = 0; i < nSize; i++)
	{
		pHead = (CPHXiazaiInfo*)phArray[i];
		if(pHead != NULL)
		{
			delete pHead;
		}
	}
	UnlockGlobalMemory((DWORD)20 * 1024 * 1024);
	UnlockGlobalMemory(lTotalSize);
}

#ifdef SUPPORT_OLD
void CReadPanhouData::ConvertPhMinuteDayData(CPHReplyDayData* pBuffer)
{
	if(pBuffer == NULL || pBuffer->m_phHead.m_nFlag != PHCOMM_FLAGOLD)
	{
		return;
	}
	if((pBuffer->m_phHead.m_nType & 0x0FFF) != (PH_DAYDATA | PH_MINUTE5))
	{
		return;
	}
	
	char* pData = (char*)pBuffer->m_phDayData;
	CPHSingleDayData* pSingleDay;
	long lStep;
	for(int i = 0; i < pBuffer->m_nCode; i++)
	{
		pSingleDay = (CPHSingleDayData*)pData;
		for(int j = 0; j < pSingleDay->m_nSize; j++)
		{
			pSingleDay->m_sdData[j].m_lDate = pSingleDay->m_sdData[j].m_lDate % (long)1E8;
		}
		lStep = (long)(pSingleDay->m_nSize -1) * sizeof(StockDay) + sizeof(CPHSingleDayData);
		pData += lStep;
	}
}
#endif
