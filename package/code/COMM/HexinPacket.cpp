// HexinPacket.cpp: implementation of the CHexinPacket class.
//
//////////////////////////////////////////////////////////////////////
#include "stdafx.h"
#include "time.h"
#include "zippack.h"
#include "afxsock.h"
#include "zlib.h"

#ifdef _RSAKEY
#include "Rsaapi.h"
#include "Rsaapiex.h"
#endif

#include "hexinpacket.h"


//////////////////////////////////////////////////////////////////////////

#define 	ZIP_MIN_LEN 		(100)		//需要进行压缩的最小数据长度
#define     LOCK_TIME			2000
short CHexinPacket::m_nDecimal = 4;
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
extern unsigned long GetMessageAuth(void* pBuffer, long lLength);

//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 10:48]
extern BOOL m_bCryptedByGM ;          // 是否国密算法加密
//__Add_by_lirenbo_SEC_VER_<[53402]>END

CHexinPacket::CHexinPacket()
{
	m_wOption = 0;		
	m_dwErrorCode = 0;

	m_cSingType = SIGN_HEXIN;

	m_pszKey1 = NULL;
	m_pszKey2 = NULL;
	m_pszPrivKey   = NULL;
	m_pszPublicKey = NULL;

	m_dwSessionId = 0;
}

CHexinPacket::~CHexinPacket()
{
	Empty();
}


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
//extern unsigned long GetMessageAuth(void* pBuffer, long lLength);

DWORD CHexinPacket::ChangeID(LPCTSTR pszField)
{
	return GetMessageAuth((void *)pszField, strlen(pszField));
}

void CHexinPacket::Empty()
{
	DWORD dwKey;
	char  *pAlloc;

	CSingleLock lock(&m_mutex);
	if(!lock.Lock(LOCK_TIME))
		return;

	POSITION pos = m_map.GetStartPosition();
	while(pos)
	{
		m_map.GetNextAssoc(pos, dwKey, (void *&)pAlloc);
		if (pAlloc)
			delete [] pAlloc;
	}

	m_map.RemoveAll();

	memset(m_nOffset, 0, sizeof(m_nOffset));
	memset(m_nOpLength, 0, sizeof(m_nOpLength));
	lock.Unlock();
}

CString CHexinPacket::GetFieldValueString(DWORD dwID)
{	
	CSingleLock lock(&m_mutex);
	if(!lock.Lock(LOCK_TIME))
		return "";

	HString *pszValue = NULL;
	if (m_map.Lookup(dwID, (void *&)pszValue) == FALSE)
	{
		return "";
	}
	if (pszValue != NULL)
		return CString(pszValue->m_pData, pszValue->m_nLen);
	
	return "";
}

BOOL CHexinPacket::SetFieldValueFormat(DWORD dwID, const char* lpszFormat, ...)
{
	if(lpszFormat == NULL)
		return FALSE;
	
	CString strTemp;
	va_list argList;
	
	va_start(argList, lpszFormat);
	
	strTemp.FormatV(lpszFormat, argList);
	
	va_end(argList);
	
	SetFieldValue(dwID, strTemp);
	return TRUE;
}

const char *CHexinPacket::GetFieldValue(DWORD dwID)
{
	CSingleLock lock(&m_mutex);
	if(!lock.Lock(LOCK_TIME))
		return "";

	HString *pszValue = NULL;
	if (m_map.Lookup(dwID, (void *&)pszValue) == FALSE)
	{
		return "";
	}
	if (pszValue == NULL)
		return "";

	return (LPCSTR) pszValue->m_pData;
}

const char *CHexinPacket::GetFieldValue(const char *szField)
{	
	DWORD dwKey = CHexinPacket::ChangeID(szField);

	return GetFieldValue(dwKey);
}

double	CHexinPacket::GetFieldValueDouble(const char *szField)
{
	DWORD dwKey = CHexinPacket::ChangeID(szField);
	return GetFieldValueDouble(dwKey);
}

long CHexinPacket::GetFieldValueLong(const char *szField)
{
	DWORD dwKey = CHexinPacket::ChangeID(szField);
	return GetFieldValueLong(dwKey);
}

CString CHexinPacket::GetFieldValueString(const char *szField)
{
	DWORD dwKey = CHexinPacket::ChangeID(szField);
	return GetFieldValueString(dwKey);
}

long  CHexinPacket::GetFieldValueLong(DWORD dwID)
{
	char *pszValue = (char *)GetFieldValue(dwID);

	return atoi(pszValue);
}

double CHexinPacket::GetFieldValueDouble(DWORD dwID)
{
	char *pszValue = (char *)GetFieldValue(dwID);

	return atof(pszValue);
}

long CHexinPacket::GetFieldLength(DWORD dwID)
{
	CSingleLock lock(&m_mutex);
	if(!lock.Lock(LOCK_TIME))
		return 0;

	HString *pszValue = NULL;
	if (m_map.Lookup(dwID, (void *&)pszValue) == FALSE)
	{
		return 0;
	}
	if (pszValue == NULL)
		return 0;
	
	return pszValue->m_nLen;
}

long CHexinPacket::GetFieldValue(DWORD dwID, char* pBuffer, long lMaxSize)
{
	ASSERT(pBuffer);
	ASSERT(lMaxSize);
	CSingleLock lock(&m_mutex);
	if(!lock.Lock(LOCK_TIME))
		return 0;

	if(pBuffer == NULL || lMaxSize <= 0)
		return 0;

	HString *pszValue = NULL;
	if (m_map.Lookup(dwID, (void *&)pszValue) == FALSE)
	{
		return 0;
	}
	if (pszValue == NULL)
		return 0;

	long  lCopyLen = (long) min((long) pszValue->m_nLen, lMaxSize);

	memcpy(pBuffer, (LPCSTR)pszValue->m_pData, lCopyLen);
	return lCopyLen;
}


long CHexinPacket::GetFieldValue(const char *szField, char* pBuffer, long lMaxSize)
{	
	DWORD dwKey = CHexinPacket::ChangeID(szField);
	
	return GetFieldValue(dwKey, pBuffer, lMaxSize);
}

HString* CHexinPacket::GetFieldValue(DWORD dwID, BOOL bForce/*= TRUE */)
{
	CSingleLock lock(&m_mutex);
	if(!lock.Lock(LOCK_TIME))
		return NULL;

	HString *pszValue = NULL;
	if (m_map.Lookup(dwID, (void *&)pszValue) == FALSE)
	{
		return NULL;
	}

	return pszValue;
}

BOOL CHexinPacket::SetFieldValue(const char *szField, const char *pszFieldValue, int nLen)
{
	DWORD dwKey = CHexinPacket::ChangeID(szField);

	return SetFieldValue(dwKey, pszFieldValue, nLen);
}

BOOL CHexinPacket::SetFieldValue(const char *szField, double fData)
{
	DWORD dwKey = CHexinPacket::ChangeID(szField);

	return SetFieldValue(dwKey, fData);
}


BOOL CHexinPacket::SetFieldValue(const char *szField, int lData)
{
	DWORD dwKey = CHexinPacket::ChangeID(szField);

	return SetFieldValue(dwKey, lData);
}

BOOL CHexinPacket::SetFieldValue(DWORD dwID, char  cData)
{
	char szBuf[16];
	_snprintf(szBuf, sizeof(szBuf), "%c", cData);
	return SetFieldValue(dwID, szBuf);
}

BOOL CHexinPacket::SetFieldValue(const char *szField, char  cData)
{	
	DWORD dwKey = CHexinPacket::ChangeID(szField);
	return SetFieldValue(dwKey, cData);
}
BOOL CHexinPacket::SetFieldValue(DWORD dwID, const char *pszFieldValue, int nLen)
{
	ASSERT(dwID);
	ASSERT(pszFieldValue);

	if(pszFieldValue == NULL || dwID == 0)
	{
		SetErrorCode(HTD_ERR_UNKNOW);
		return FALSE;
	}

	CSingleLock lock(&m_mutex);
	if(!lock.Lock(LOCK_TIME))
		return FALSE;

	if (nLen <= 0)
		nLen = strlen(pszFieldValue);

	/*
	if(nLen <= 0)
	{
		return FALSE;
	}
	*/
	
	HString *p = NULL;
	m_map.Lookup(dwID, (void*&)p);

	//长度小于等于0，清空数据,删除数据项目
	if(nLen <= 0)
	{		
		if(p)
		{
			//memset(p->m_pData, 0, p->m_nLen);
			//p->m_nLen = 0;		//长度要清0
			delete[] ((char *)p);
		}
		m_map.RemoveKey(dwID);
		return TRUE;
	}
	
	HString* phs = NULL;
	if(p == NULL || (p && p->m_nMaxLen < nLen))
	{
		if(p)
			delete []((char *)p);
		
		char *pAlloc = new char [nLen + sizeof(HString)];		
		phs = (HString *)pAlloc;
		if(phs)
			phs->m_nMaxLen = nLen;		

		m_map.SetAt(dwID, (char *)phs);
	}
	else
	{
		int nOldMaxLen = p->m_nMaxLen;
		memset(p, 0, p->m_nMaxLen + sizeof(HString));
		p->m_nMaxLen = nOldMaxLen;
		phs = p;		
	}
	if(phs == NULL)
		return FALSE;
		
	phs->m_nLen = nLen;
	memcpy(phs->m_pData, pszFieldValue, nLen);
	phs->m_pData[nLen] = '\0';
		
	lock.Unlock();
	return TRUE;
}

BOOL CHexinPacket::SetFieldValue(DWORD dwID, int lData)
{	
	char szBuf[32];
	sprintf(szBuf, "%ld", lData);

	return SetFieldValue(dwID, szBuf);
}

BOOL CHexinPacket::SetFieldValue(DWORD dwID, double fData)
{
	char  szBuf[32];
	char  szFormat[16];

	sprintf(szFormat, "%%0.%df", m_nDecimal);
	sprintf(szBuf, szFormat, fData);

	return SetFieldValue(dwID, szBuf);
}

short CHexinPacket::GetOptionPos(OPTION nOpt)
{
	return m_nOffset[nOpt];
}

long CHexinPacket::GetBufferSize()
{
	long lTotalLen = 0;

	//缓冲的长度由三部分组成
	//1－固定的结构头
	//2－变长的数据头
	//3－数据部分

	long  nLen1 = sizeof(HexinTransData);
	long  nLen3 = 0;

	CSingleLock lock(&m_mutex);
	if(!lock.Lock())
	{
		ASSERT(0);
		return FALSE;
	}

	HString *phs;
	DWORD	dwKey;
	POSITION pos = m_map.GetStartPosition();
	while (pos)
	{
		m_map.GetNextAssoc(pos, dwKey, (void *&)phs);
		nLen3 += (8 + phs->m_nLen);
	}
	lock.Unlock();

#if 1
	if(nLen3 > ZIP_MIN_LEN)
		m_wOption |= OP_FLAG_ZIP;		//如果数据长度大于100， 那么需要压缩
#endif
	long nLen2 = 0;

	memset(m_nOpLength, 0, sizeof(m_nOpLength));
	memset(m_nOffset,	0, sizeof(m_nOffset));
	short	nDataLen = 0;	

	for(int i = 0;i < 16; i++)
	{		
		if(m_wOption & ( 1 << i))		//如果某个标志位上为1，那么至少为其保留2个字节的数据长度
		{
			nDataLen = 0;
			m_nOffset[i] = (short) (nLen2 + nLen1);
			
			if(i == PS_SIGN)
			{
				nDataLen = 1 + 128;
			}

			nLen2 += sizeof(WORD);
			nLen2 += nDataLen;

			m_nOpLength[i] = nDataLen;
		}
	}

	m_nHeadLen = (unsigned short )(nLen1 + nLen2);

	if (nLen3 % 8 != 0)
	{
		nLen3 = nLen3 / 8 * 8 + 8;
	}
	
	lTotalLen = nLen1 + nLen2 + nLen3;		

	//tcp发送的最小包为128字节
	if((m_wOption & OP_FLAG_ENCRYPT) && lTotalLen < 128 )
		lTotalLen = 128;
	else
	{
		lTotalLen += 100;
	}

	return lTotalLen;
}

BOOL CHexinPacket::PacketData(char *pBuffer, long &nMaxLen, BOOL bZip/* = TRUE*/, BOOL bZlibZip/* = FALSE*/)
{
	if(pBuffer == NULL || nMaxLen <= sizeof(HexinTransData))
	{
		SetErrorCode(HTD_ERR_UNKNOW);
		return FALSE;
	}

	CSingleLock lock(&m_mutex);
	if(!lock.Lock(LOCK_TIME))
		return FALSE;

	memset(pBuffer, 0, nMaxLen);

	HexinTransData* pData = (HexinTransData *)pBuffer;	

	memcpy(&pData->m_nFlag, TMCOMM_FLAG, 2);
	pData->m_nOption = htons(m_wOption);
	pData->m_nHeadLen = htons(m_nHeadLen);	
	pData->m_dwId  =  htonl(m_dwSessionId);

	//对数据头赋值

	short nOffset;
	for(int n = 0; n < 16; n = n + 1)
	{
		nOffset = GetOptionPos((OPTION)n);
		if(nOffset > 0) 
		{
			*(WORD *)(pBuffer + nOffset) = htons(GetOptionLen((OPTION)n));
			
			if(n == PS_SIGN)
				*(BYTE *)(pBuffer + nOffset + sizeof(WORD) + sizeof(BYTE)) = m_cSingType;
		}
	}

	long lOffset = 0;
	long nValueLen;
	try
	{		
		char * p = pBuffer + m_nHeadLen;
		DWORD	dwKey;
		HString *phs;
		POSITION pos = m_map.GetStartPosition();
		while (pos)
		{
			m_map.GetNextAssoc(pos, dwKey, (void *&) phs);
			nValueLen = phs->m_nLen;

			*((DWORD*)p) = (DWORD) htonl(dwKey);
			p += sizeof(DWORD);

			*((DWORD*)p) = (DWORD) htonl(nValueLen);
			p += sizeof(DWORD);

			memcpy(p, phs->m_pData, nValueLen);
			p += nValueLen;

			lOffset += 2 * sizeof(DWORD) + nValueLen;
		}
	}
	catch(...)
	{	
		SetErrorCode(HTD_ERR_UNKNOW);
		return FALSE;
	}
	
	pData->m_nDataLen = htonl(lOffset);

	long lZipLen = lOffset;
	if(bZlibZip)
	{
		long uDestLen = compressBound(lOffset);
		char* pZipData = new char[uDestLen];
		if(pZipData == NULL)
		{
			return FALSE;
		}

		if(compress((Bytef *)pZipData, (uLongf *)&uDestLen,  (const Bytef *)pBuffer + m_nHeadLen, lOffset) == Z_OK)
		{
			m_wOption |= OP_FLAG_ZLIB;
			memcpy(pBuffer + m_nHeadLen, pZipData, uDestLen);
			lZipLen = uDestLen;
		}
		else
		{
			m_wOption &= OP_FLAG_ZLIB;
		}

		delete[] pZipData;
		m_wOption &= ~OP_FLAG_ZIP;		

	}
	else if(bZip && (m_wOption & OP_FLAG_ZIP)) //如果需要压缩的话，那么压吧
	{
		try
		{
			lZipLen = SZipup(pBuffer + m_nHeadLen, lOffset, pBuffer + m_nHeadLen, nMaxLen - m_nHeadLen); 									
		}
		catch(...)
		{
			m_wOption &= ~OP_FLAG_ZIP;
		}		
		m_wOption &= ~OP_FLAG_ZLIB;		
	}
	else
	{
		m_wOption &= ~OP_FLAG_ZIP;
		m_wOption &= ~OP_FLAG_ZLIB;		
	}

	pData->m_nOption = htons(m_wOption);

	if (lZipLen % 8 != 0)
	{
		lZipLen = lZipLen / 8 * 8 + 8;		
	}

//	if((m_wOption & OP_FLAG_ENCRYPT) && (lZipLen + m_nHeadLen) < 128)
//		lZipLen = (128 - m_nHeadLen) / 8 * 8 + 8;
	
	///打包过程 首先压缩

#ifdef _RSAKEY
	///最后做数字签名和DES加密，其他的操作都在压缩后、加密前做
	if((m_wOption & OP_FLAG_SIGN) && m_cSingType == SIGN_HEXIN)//做数字签名
	{
		if(m_pszPrivKey == NULL)
		{
			ASSERT(FALSE);
			SetErrorCode(HTD_ERR_SIGN);
			return FALSE;
		}
		
		unsigned char szMac[128];
		memset(szMac, 0, sizeof(szMac));
		unsigned int nTmp;

		//Rx_SignPacket((unsigned char *)pBuffer, lZipLen + m_nHeadLen, szMac, &nTmp, m_pszPrivKey);	
		//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 10:49]
		if (m_bCryptedByGM)
		{
			Rx_SignPacketEx((unsigned char *)pBuffer, lZipLen + m_nHeadLen, szMac, &nTmp, m_pszPrivKey);
		} 
		else
		{
			Rx_SignPacket((unsigned char *)pBuffer, lZipLen + m_nHeadLen, szMac, &nTmp, m_pszPrivKey);
		}
		//__Add_by_lirenbo_SEC_VER_<[53402]>END

		memcpy(pBuffer + GetOptionPos(PS_SIGN) + sizeof(WORD) + sizeof(BYTE), szMac, nTmp);
	}

	if((m_wOption & OP_FLAG_ENCRYPT) && m_pszKey1 != NULL && m_pszKey2 != NULL)
	{
		//SDes_CBC(pBuffer + m_nHeadLen, pBuffer + m_nHeadLen, &lZipLen, 
		//	(char *)(m_pszKey1), (char *)(m_pszKey2), 0);
		//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 10:50]
		if (m_bCryptedByGM)
		{
			SDes_CBCEx(pBuffer + m_nHeadLen, pBuffer + m_nHeadLen, &lZipLen, 
				(char *)(m_pszKey1), (char *)(m_pszKey2), 0);
		} 
		else
		{
			SDes_CBC(pBuffer + m_nHeadLen, pBuffer + m_nHeadLen, &lZipLen, 
				(char *)(m_pszKey1), (char *)(m_pszKey2), 0);
		}
		//__Add_by_lirenbo_SEC_VER_<[53402]>END
	}
#endif
	nMaxLen = lZipLen + m_nHeadLen; 

	lock.Unlock();
	return TRUE;
}

BOOL CHexinPacket::UnpacketData(char *pBuffer, long lSize)
{
	if(lSize <= sizeof(HexinTransData) || pBuffer == NULL)
	{
		SetErrorCode(HTD_ERR_UNKNOW);
		return FALSE;
	}

	Empty();

	CSingleLock lock(&m_mutex);
	if(!lock.Lock(LOCK_TIME))
		return FALSE;

	HexinTransData* pData = (HexinTransData *)pBuffer;

	if(memcmp(TMCOMM_FLAG, &pData->m_nFlag, 2))
	{
		SetErrorCode(HTD_ERR_PACKET);
		return FALSE;
	}
	
	m_dwSessionId = ntohl(pData->m_dwId);
	m_nHeadLen = ntohs(pData->m_nHeadLen);
	m_wOption	= ntohs(pData->m_nOption);
	unsigned long lDataLen = ntohl(pData->m_nDataLen);

	char*  pContent = pBuffer + m_nHeadLen;
	
	memset(m_nOffset, 0, sizeof(m_nOffset));
	memset(m_nOpLength, 0, sizeof(m_nOpLength));

	char* pHeadData = pBuffer + sizeof(HexinTransData);
	for(int i = 0;i < 16; i++)
	{
		if(m_wOption & ( 1 << i))
		{
			m_nOffset[i] = (short)(pHeadData - pBuffer);
			m_nOpLength[i]	= ntohs(*(WORD *)pHeadData);			

			pHeadData += sizeof(WORD);
			pHeadData += m_nOpLength[i];
		}
	}

#ifdef _RSAKEY
	//解数据包的处理顺序和打包数据时的顺序是相反的
	if(m_wOption & OP_FLAG_ENCRYPT)
	{
		long lZipedLen = lSize - m_nHeadLen;

		//加密的部分长度肯定是8的倍数，但是传输过程中，数据包可能被加长，截调多余的部分
		if(lZipedLen % 8 != 0)
			lZipedLen = (lZipedLen / 8 * 8);
		
		//SDes_CBC(pBuffer + m_nHeadLen, pBuffer + m_nHeadLen, &lZipedLen, 
		//	(char *)(m_pszKey1), (char *)(m_pszKey2), 1);
		//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 10:50]
		if (m_bCryptedByGM)
		{
			SDes_CBCEx(pBuffer + m_nHeadLen, pBuffer + m_nHeadLen, &lZipedLen, 
				(char *)(m_pszKey1), (char *)(m_pszKey2), 1);
		} 
		else
		{
			SDes_CBC(pBuffer + m_nHeadLen, pBuffer + m_nHeadLen, &lZipedLen, 
				(char *)(m_pszKey1), (char *)(m_pszKey2), 1);
		}
		//__Add_by_lirenbo_SEC_VER_<[53402]>END
	}

	if(m_wOption & OP_FLAG_SIGN)
	{
		m_cSingType = *(BYTE *)(pBuffer + GetOptionPos(PS_SIGN) + sizeof(WORD));

		if(m_cSingType == SIGN_HEXIN)
		{
			long lZipedLen = lSize - m_nHeadLen;
			unsigned char szMac[128];
			memset(szMac, 0, 128);
			memcpy(szMac, pBuffer + GetOptionPos(PS_SIGN) + sizeof(WORD) + sizeof(BYTE), GetOptionLen(PS_SIGN) - sizeof(BYTE));


			memset(pBuffer + GetOptionPos(PS_SIGN) + sizeof(WORD) + sizeof(BYTE) , 0, GetOptionLen(PS_SIGN) - sizeof(BYTE));
			
			//BOOL bValid = Rx_VerifyPacketSignature((unsigned char *)pBuffer, lZipedLen + m_nHeadLen, szMac, m_pszPublicKey);
			//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 10:52]
			BOOL bValid = FALSE;
			if (m_bCryptedByGM)
			{
				bValid = Rx_VerifyPacketSignatureEx((unsigned char *)pBuffer, lZipedLen + m_nHeadLen, szMac, m_pszPublicKey);
			} 
			else
			{
				bValid = Rx_VerifyPacketSignature((unsigned char *)pBuffer, lZipedLen + m_nHeadLen, szMac, m_pszPublicKey);
			}
			//__Add_by_lirenbo_SEC_VER_<[53402]>END
			if(!bValid)
			{
				lock.Unlock();
				Empty();
				SetErrorCode(HTD_ERR_VER_SIGN);
				return FALSE;
			}
		}
	}
#endif

	char*  pUnzip = NULL;
	if(m_wOption & OP_FLAG_ZLIB)
	{
		pUnzip = new char[lDataLen];
		if(pUnzip == NULL)
			return FALSE;
		int nAllLen = lDataLen;
		int nRet = uncompress((Bytef*)pUnzip, (uLongf *)&nAllLen, (const Bytef*)pContent, lSize - m_nHeadLen);
		if(nRet != Z_OK || nAllLen > lDataLen)
		{
			delete[] pUnzip;
			return FALSE;
		}
		pContent = pUnzip;
	}
	else if(m_wOption & OP_FLAG_ZIP)
	{
		unsigned long lLen = Unzip(pContent, lSize - m_nHeadLen, &pUnzip);
		if(lLen != lDataLen)
		{
			FreeMiddle(&pUnzip);
			SetErrorCode(HTD_ERR_UNZIP);
			return FALSE;
		}

		pContent = pUnzip;
	}	


	DWORD	dwKey;
	CString strValue;
	unsigned long	nValueLen;

	unsigned long	lOffset  = 0;	
	try
	{
		while(lOffset < lDataLen)
		{
			dwKey = ntohl(*(DWORD *)(pContent + lOffset));
			lOffset += sizeof(DWORD);

			nValueLen = ntohl(*(DWORD *)(pContent + lOffset));
			lOffset += sizeof(DWORD);

			SetFieldValue(dwKey, pContent+lOffset, nValueLen);
			lOffset+= nValueLen;
		}
	}
	catch(...)
	{
		lock.Unlock();
		Empty();
		SetErrorCode(HTD_ERR_UNKNOW);
		return FALSE;
	}

	if(m_wOption & OP_FLAG_ZLIB)
	{
		if(pUnzip)
			delete[] pUnzip;
	}
	else if(m_wOption & OP_FLAG_ZIP)
	{
		FreeMiddle(&pUnzip);
	}
	return TRUE;
}


BOOL CHexinPacket::dup(CHexinPacket* pData, BOOL bDeleteOld /* = TRUE */)
{
	if(pData == NULL)
		return FALSE;
	
	if(bDeleteOld)
		Empty();

	CSingleLock lock(&m_mutex);
	if(!lock.Lock(LOCK_TIME))
		return FALSE;

	DWORD dwKey;
	HString *phs;	
	POSITION pos = pData->m_map.GetStartPosition();
	while(pos)
	{
		pData->m_map.GetNextAssoc(pos, dwKey, (void *&)phs);
		SetFieldValue(dwKey, phs->m_pData, phs->m_nLen);
	}

	return TRUE;
}

BOOL CHexinPacket::IsExist(const TCHAR* pszField)
{
	DWORD dwKey = CHexinPacket::ChangeID(pszField);
	return IsExist(dwKey);
}

BOOL CHexinPacket::IsExist(DWORD dwID)
{
	CSingleLock lock(&m_mutex);
	if(!lock.Lock(LOCK_TIME))
		return FALSE;

	if(m_map.IsEmpty())
		return FALSE;
	void* pData = NULL;

	return m_map.Lookup(dwID, pData);
}

int CHexinPacket::CopyData(CHexinPacket& packet, DWORD dwSourceID, DWORD dwDestID/* = 0 */)
{
	if(dwSourceID == 0)
		return FALSE;

	CSingleLock lock(&m_mutex);
	if(!lock.Lock(LOCK_TIME))
		return FALSE;

	if(dwDestID == 0)
		dwDestID = dwSourceID;

	if(packet.IsExist(dwSourceID))
	{
		SetFieldValue(dwDestID, packet.GetFieldValue(dwSourceID), 
				packet.GetFieldLength(dwSourceID));
		return TRUE;
	}

	return FALSE;
}

int  CHexinPacket::CopyData(CHexinPacket& packet, DWORD* pdwID, int nCount)
{
	if(pdwID == NULL || nCount < 1)
		return 0;

	CSingleLock lock(&m_mutex);
	if(!lock.Lock(LOCK_TIME))
		return FALSE;

	HString *phs = NULL;

	int nCopyed = 0;
	for(int i = 0; i < nCount; i++)
	{
		if(packet.IsExist(pdwID[i]))
		{
			if(SetFieldValue(pdwID[i], packet.GetFieldValue(pdwID[i]), 
				packet.GetFieldLength(pdwID[i])))
				nCopyed ++;
		}
	}

	return nCopyed;
}

BOOL CHexinPacket::CopyData(CHexinPacket& packet, LPCTSTR szSource, LPCTSTR szDest/* = NULL*/)
{
	if(szDest == NULL)
		szDest = szSource;
	
	return CopyData(packet, ChangeID(szSource), ChangeID(szDest));
}

BOOL CHexinPacket::CopyData(CHexinPacket& packet, DWORD dwSourceID, LPCTSTR szDest)
{
	return CopyData(packet, dwSourceID, ChangeID(szDest));
}

BOOL CHexinPacket::CopyData(CHexinPacket& packet, LPCTSTR szSource, DWORD dwDestID)
{
	return CopyData(packet, ChangeID(szSource), dwDestID);
}

void CHexinPacket::Dump()
{

#ifdef _DEBUG	
	DWORD dwKey;
	HString *phs;

	POSITION pos = m_map.GetStartPosition();
	while(pos)
	{
		m_map.GetNextAssoc(pos, dwKey, (void *&)phs);	
		TRACE("key = %d(0X%04x) Len = %d value = %s\n", dwKey, dwKey, phs->m_nLen,
			phs->m_nLen > 128 ? "long data" : phs->m_pData);
	}
#endif	

	return;
}

//////////////////////////////////////////////////////////////////////////

#define		OP_ZIPPACKET		0x0001	//压缩数据
#define		OP_MAA_CHECK		0x0002	//数据带校验码，maa校验
typedef struct _TransData
{
	char	m_szFlag[4];	//数据包标志 "TMPD" = "TransMidPacketData"
	WORD	m_nOption;		//一些选项
	short	m_nHeadLen;		//结构头长度
	long	m_nDataLen;		//返回数据长度，这部分是原来写入INFOEXCH.DBF中的部分
							//这部分数据的格式是 4字节数据ID + 2字节数据长度 + 数据
							//数据部分都是字符串，长度不包括结束符，数据中也没有结束符							
	long	m_nAddLen;		//附加数据长度，这是原来多行查询的数据
	char	m_szData[1];	//数据，
	_TransData()
	{
		memset(this, 0, sizeof(_TransData));
		m_nHeadLen = sizeof(_TransData) - 1;
		memcpy(m_szFlag, _T("TMPD"), 4);
	}
}TransData;

static DWORD   g_TransMid_AddData = CHexinPacket::ChangeID("T_ADD_DATA");

BOOL CHexinPacket::UnpacketTransMidData(char* pBuffer, long lSize)
{
	if(lSize <= sizeof(TransData) || pBuffer == NULL)
		return FALSE;

	TransData* pData = (TransData *)pBuffer;

	if(memcmp(pData->m_szFlag, "TMPD", 4) != 0)
		return FALSE;
	
	char*  pContent = pBuffer + pData->m_nHeadLen;
	char*  pUnzip = NULL;
	if(pData->m_nOption & OP_ZIPPACKET)
	{
		size_t nLen = 0;
		try	{
			nLen = Unzip(pContent, lSize - pData->m_nHeadLen, &pUnzip);
		}
		catch(...)	{
			return FALSE;
		}

		//if((long)nLen != pData->m_nDataLen + pData->m_nAddLen)
		//解压缩的时候可能产生误差
		if(nLen <= 0 || abs(pData->m_nAddLen + pData->m_nDataLen - nLen) > 5)
		{
			FreeMiddle(&pUnzip);
			return FALSE;
		}
		pData->m_nAddLen = nLen - pData->m_nDataLen;
		pContent = pUnzip;
	}

	//用maa校验
	if(pData->m_nOption & OP_MAA_CHECK)
	{
		DWORD dwKey = *(DWORD *)(pBuffer + pData->m_nHeadLen - sizeof(long));
		DWORD dwMaa = GetMessageAuth(pContent, pData->m_nDataLen + pData->m_nAddLen);
		if(dwMaa != dwKey)
		{
			ASSERT(FALSE);
			FreeMiddle(&pUnzip);
			return FALSE;
		}
	}

	//删除原来的数据
	Empty();

	CSingleLock lock(&m_mutex);
	if(!lock.Lock(LOCK_TIME))
		return FALSE;
	
	DWORD dwKey;
	short nValueLen;
	long  lOffset = 0;
	try
	{
		while(lOffset < pData->m_nDataLen)
		{
			dwKey = *(DWORD *)(pContent + lOffset);
			lOffset += sizeof(DWORD);

			nValueLen = *(short *)(pContent + lOffset);
			lOffset += sizeof(short);

			SetFieldValue(dwKey, pContent + lOffset, nValueLen);
			
			lOffset+= nValueLen;
		}
		
		if(pData->m_nAddLen > 0)
			SetFieldValue(g_TransMid_AddData, pContent + pData->m_nDataLen, pData->m_nAddLen);
	}
	catch(...)
	{
		lock.Unlock();
		Empty();
		FreeMiddle(&pUnzip);
		return FALSE;
	}

	FreeMiddle(&pUnzip);
	return TRUE;
}

BOOL CHexinPacket::PacketTransMidData(char* pBuffer, long& nMaxLen, BOOL bZip/* = TRUE*/)
{
	if(pBuffer == NULL || nMaxLen <= sizeof(TransData))
		return FALSE;

	CSingleLock lock(&m_mutex);
	if(!lock.Lock(LOCK_TIME))
		return FALSE;

	memset(pBuffer, 0, nMaxLen);

	TransData* pData = (TransData *)pBuffer;
	pData->m_nHeadLen = sizeof(TransData) - 1;
	memcpy(pData->m_szFlag, _T("TMPD"), 4);

	long lOffset = 0;//sizeof(long);

	short nValueLen;
	DWORD dwKey;
	CString strValue;
	try
	{
		HString *phs;
		POSITION pos = m_map.GetStartPosition();
		while(pos != NULL)
		{
			phs = NULL;
			m_map.GetNextAssoc(pos, dwKey, (void *&)phs);
			if(phs != NULL && dwKey != g_TransMid_AddData)
			{
				//20071225 wj 防止数据字段过程导致的长度溢出错误
				nValueLen = (short)min(phs->m_nLen, 0x7FFF);

				memcpy(pData->m_szData + lOffset, &dwKey, sizeof(DWORD));
				lOffset += sizeof(DWORD);

				memcpy(pData->m_szData + lOffset, &nValueLen, sizeof(short));
				lOffset += sizeof(short);

				memcpy(pData->m_szData + lOffset, phs->m_pData, nValueLen);
				lOffset += nValueLen;
			}
		}

		pData->m_nDataLen = lOffset;
		pData->m_nAddLen = GetFieldValue(g_TransMid_AddData,  pData->m_szData + lOffset, nMaxLen - lOffset - pData->m_nHeadLen);				
		lOffset += pData->m_nAddLen;
	}
	catch(...)
	{
		return FALSE;
	}

	nMaxLen = lOffset + pData->m_nHeadLen;

	//老的事务处理机解包可能有问题，不要增加多余字段
	//pData->m_nDataLen -= sizeof(long);
	//DWORD dwMaa = GetMessageAuth(pData->m_szData + sizeof(long),  lOffset - sizeof(long));
	//memcpy(pData->m_szData, &dwMaa, sizeof(long));
	//pData->m_nOption |= OP_MAA_CHECK;

	//char* pIn = pData->m_szData + sizeof(long);
	//pData->m_nHeadLen += sizeof(long);
	char* pIn = pData->m_szData;

	if(bZip && pData->m_nDataLen + pData->m_nAddLen > 100)
	{
		char* pOut = NULL;
		size_t ziplen = Zipup(pIn, pData->m_nDataLen + pData->m_nAddLen,&pOut);
		if(ziplen > 0) 
		{
			memcpy(pIn, pOut, ziplen);
			nMaxLen = pData->m_nHeadLen + ziplen;
			pData->m_nOption |= OP_ZIPPACKET;
			FreeMiddle(&pOut);		
		} 
	}

	lock.Unlock();
	return TRUE;
}
//////////////////////////////////////////////////////////////////////////
