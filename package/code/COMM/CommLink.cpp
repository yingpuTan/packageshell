
#include "stdafx.h"
#include "commlink.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//////////////////////////////////////////////////////////////////////////
// CDataBuffer

CDataBuffer::CDataBuffer()
{
	m_pszBuffer = NULL;
	m_cbAlloc = 0;
	m_cbBuffer = 0;
	m_nIndex = 0;
	m_nFlag = 0;
	m_dwTime = GetTickCount();
}

CDataBuffer::~CDataBuffer()
{
	Free();
}

void CDataBuffer::Free()
{
	if (m_pszBuffer)
	{
		delete [] m_pszBuffer;
	}
	m_pszBuffer = NULL;
	m_cbAlloc = 0;
	m_cbBuffer = 0;
	m_nIndex = 0;
	m_nFlag = 0;
}

char *CDataBuffer::GetBuffer(DWORD nSizeNeeded)
{
	if (m_cbAlloc >= nSizeNeeded)
	{
		return m_pszBuffer;
	}
	char *p = new char[nSizeNeeded];
	if (!p)
	{
		return NULL;
	}
	if (m_pszBuffer)
	{
		memcpy(p, m_pszBuffer, m_cbBuffer);
		delete [] m_pszBuffer;
	}
	m_pszBuffer = p;
	m_cbAlloc = nSizeNeeded;
	return m_pszBuffer;
}

BOOL CDataBuffer::ReleaseBuffer(DWORD nRealSize)
{
	if (nRealSize <= m_cbAlloc)
	{
		m_cbBuffer = nRealSize;
		return TRUE;
	}
	return FALSE;
}

BOOL CDataBuffer::Append(const char *pszData, DWORD cbData)
{
	DWORD nSize = ((m_cbBuffer + cbData - 1) / 1024 + 1) * 1024;
	if (GetBuffer(nSize) == NULL)
	{
		return FALSE;
	} 
	memcpy(&m_pszBuffer[m_cbBuffer], pszData, cbData);
	ReleaseBuffer(m_cbBuffer + cbData);
	return TRUE;
}

void CDataBuffer::Pack()
{
	if (m_nIndex > 0 && m_cbBuffer - m_nIndex > 0)
	{
		memcpy(m_pszBuffer, &m_pszBuffer[m_nIndex], m_cbBuffer - m_nIndex);
	}
	m_cbBuffer -= m_nIndex;
	m_nIndex = 0; 
}

//////////////////////////////////////////////////////////////////////////
//

CCommLink::~CCommLink()
{
}

//////////////////////////////////////////////////////////////////////////
//

#define PACKET_FLAG '\xfd'
#define PACKET_FLAG_NUM 4 

CCommLinkImpl::CCommLinkImpl(CCommLinkNotify *pNotify, int nOpenMode)
{
	m_pNotify = pNotify;
	m_nOpenMode = nOpenMode;
	
	m_nErrorCode = 0;
}

CCommLinkImpl::~CCommLinkImpl()
{
}

static int GetPacketLength(const char *pszData, int cbData)
{
	int nPacket = 0;
	int nCount = 0;
	const char *psz = (char *)pszData;
	for (int i = 0; i < cbData; i++, psz++)
	{
		if (*psz == PACKET_FLAG)
		{
			nPacket++;
			if (nPacket == PACKET_FLAG_NUM - 1)
			{
				nCount++;
				nPacket = 0;
			}
		}
		else
		{
			nPacket = 0;
		}
	}
	return cbData + nCount + PACKET_FLAG_NUM + 9;      
}

BOOL CCommLinkImpl::MakePacket(const char *pszData, int cbData, CDataBuffer *pPacket, int nMode)
{
	if (nMode == 0)
	{
		nMode = m_nOpenMode;
	}
	
	if (nMode & CL_SEND_WRAP_RECORD)
	{
		nMode &= ~CL_SEND_WRAP_RECORD;
		nMode |= CL_OPEN_MODE_RECORD;
	}

	if (!(nMode & CL_OPEN_MODE_STREAM) && !(nMode & CL_OPEN_MODE_RECORD))
	{
		nMode |= m_nOpenMode;
	}  
	if ((nMode & CL_OPEN_MODE_STREAM))
	{
		char *p = pPacket->GetBuffer(cbData);
		if (!p)
		{
			return FALSE;
		}
		memcpy(p, pszData, cbData);
		pPacket->ReleaseBuffer(cbData);
	}
	else
	{
		int nLen = GetPacketLength(pszData, cbData);
		char *p = pPacket->GetBuffer(nLen);
		if (!p)
		{
			return FALSE;
		}

		char *psz2 = p;
		for (int i = 0; i < PACKET_FLAG_NUM; i++, psz2++)
		{
			*psz2 = (char)PACKET_FLAG;
		}
		char szLen[10];
		sprintf(szLen, "%08lx", cbData);
		strcpy(psz2, szLen);
		psz2 += strlen(szLen);
		*psz2 = '\0';
		psz2++;

		if (nLen == cbData + PACKET_FLAG_NUM + 9)
		{
			memcpy(psz2, pszData, cbData);
		}
		else
		{		
			int nPacket = 0;
			const char *psz = pszData;
			for (i = 0; i < cbData; i++, psz++, psz2++)
			{
				if (*psz == PACKET_FLAG)
				{
					nPacket++;
					if (nPacket == PACKET_FLAG_NUM - 1)
					{
						nPacket = 0;
						*psz2 = *psz;
						psz2++;
						*psz2 = '\0';
						continue;
					}
				}
				else
				{
					nPacket = 0;
				}
				*psz2 = *psz;
			}
		}
	
		pPacket->ReleaseBuffer(nLen);
	}

	return TRUE;
}

BOOL CCommLinkImpl::UnPacket(const char *pszData, int cbData, int & nProcessed, CRecvDataBuffer *pBuf, int nMode)
{
	if (nMode == 0)
	{
		nMode = m_nOpenMode;
	}
	if (pBuf == NULL)
	{
		pBuf = &m_ReceivedData;
	}
	
	if (nMode & CL_OPEN_MODE_STREAM)
	{
		pBuf->Free();
		pBuf->m_bGetLength = FALSE;
		pBuf->m_nLenIndex = 0;
		pBuf->m_szLength[0] = '\0';
		pBuf->m_nPacketFlagReceived = 0;
				
		nProcessed = 0;

		char *p = pBuf->GetBuffer(cbData);
		if (!p)
		{
			return FALSE;			
		}
		memcpy(p, pszData, cbData);
		pBuf->ReleaseBuffer(cbData);
		pBuf->m_nIndex = cbData;
		pBuf->m_bGetLength = TRUE;
		
		nProcessed = cbData;
						
		return TRUE;
	}

	BOOL bAdd = TRUE;
	for (int i = 0; i < cbData; i++)
	{
		bAdd = TRUE;
		if (pszData[i] == PACKET_FLAG)    
		{
			pBuf->m_nPacketFlagReceived++;
			if (pBuf->m_nPacketFlagReceived == PACKET_FLAG_NUM)
			{
				// new packet
				bAdd = FALSE;
				pBuf->Free();
				pBuf->m_bGetLength = FALSE;
				pBuf->m_nLenIndex = 0;
				pBuf->m_szLength[0] = '\0';
				pBuf->m_nPacketFlagReceived = 0;
			}
		}
		else
		{
			if (pBuf->m_nPacketFlagReceived == PACKET_FLAG_NUM - 1)
			{
				bAdd = FALSE;
			}
			pBuf->m_nPacketFlagReceived = 0;
		}
		if (bAdd)
		{
			if (pBuf->m_bGetLength)
			{
				if (pBuf->m_pszBuffer != NULL && pBuf->m_nIndex < pBuf->m_cbBuffer)
				{
					pBuf->m_pszBuffer[pBuf->m_nIndex] = pszData[i];
					pBuf->m_nIndex++;
					if (pBuf->m_nIndex >= pBuf->m_cbBuffer)
					{
						// receive a packet ok !
						nProcessed = i + 1;

                        // 2001/12/5 王辰  发现在客户端反复请求时会出现客户端等待，服务器端没有处理
						//                 并且随机发生。分析是在加密以后包中间出现fd标志，造成读包
						//                 长度是0，服务器端等待客户数据包的情况，客户端在等待服务器
						//                 响应，不再发数据包，服务器端收不到请求，不再处理该客户请求。
						//                 修改：如果收到完整的数据包，把包头标志0xfd的计数器清0
						//                 
						pBuf->m_nPacketFlagReceived = 0;

						return TRUE;
					}
				}
			}
			else
			{
				pBuf->m_szLength[pBuf->m_nLenIndex] = pszData[i];
				pBuf->m_nLenIndex++;
				if (pBuf->m_nLenIndex >= 9)
				{
					long nSize = 0;
					sscanf(pBuf->m_szLength, "%lx", &nSize);
					if (nSize > 0)
					{
						pBuf->GetBuffer(nSize);
						pBuf->ReleaseBuffer(nSize);
						pBuf->m_nIndex = 0;
					}
					pBuf->m_bGetLength = TRUE;
					pBuf->m_nLenIndex = 0;
				}
			}
		}
	}
	nProcessed = cbData;
	return FALSE;
}

int CCommLinkImpl::SwitchMode(int nMode)
{
	int nOldMode = m_nOpenMode;
	if (nMode != 0)
	{
		m_nOpenMode = nMode;
	}

	return nOldMode;
}
	
