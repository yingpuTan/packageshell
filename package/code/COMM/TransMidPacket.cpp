// TransMidPacket.cpp: implementation of the CTransMidPacket class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "TransMidPacket.h"
#include "zippack.h"
#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
extern unsigned long GetMessageAuth(void* pBuffer, long lLength);
CTransMidPacket::CTransMidPacket()
{
	m_pAddData = NULL;
	m_map.InitHashTable(37);
	Empty();
}

CTransMidPacket::~CTransMidPacket()
{
	Empty();	
}

void CTransMidPacket::Empty()
{
	if(m_pAddData != NULL)
		delete[] m_pAddData;

	m_pAddData = NULL;
	m_nAddDataLen = 0;
	m_map.RemoveAll();
}

CString CTransMidPacket::GetFieldValue(const TCHAR *pszFieldName)
{
	CString strValue;
	if(pszFieldName == NULL)
		return strValue;

	DWORD dwKey = GetMessageAuth((void *)pszFieldName, strlen(pszFieldName));
	m_map.Lookup(dwKey, strValue);
	return strValue;
}

long CTransMidPacket::GetFieldLength(const TCHAR* pszFieldName)
{
	if(pszFieldName == NULL)
		return -1;

	CString strValue;
	DWORD dwKey = GetMessageAuth((void *)pszFieldName, strlen(pszFieldName));
	if(!m_map.Lookup(dwKey, strValue))
		return -1;
	
	return strValue.GetLength();
}

long CTransMidPacket::GetFieldValue(const TCHAR* pszFieldName, char* pBuffer, long lMaxSize)
{
	ASSERT(pBuffer);
	ASSERT(lMaxSize);

	if(pBuffer == NULL || lMaxSize <= 0)
		return 0;

	CString strValue = GetFieldValue(pszFieldName);
	long  lCopyLen = min(strValue.GetLength(), lMaxSize);

	memcpy(pBuffer, strValue.GetBuffer(0), lCopyLen);
	strValue.ReleaseBuffer(-1);

	return lCopyLen;
}

BOOL CTransMidPacket::SetFieldValue(const TCHAR *pszFieldName, const TCHAR *pszFieldValue, int nLen)
{
	if(pszFieldName == NULL)
		return FALSE;

	CString strValue = pszFieldValue;
	if(nLen > 0)
		strValue = CString::CString(pszFieldValue, nLen);

	DWORD dwKey = GetMessageAuth((void *)pszFieldName, strlen(pszFieldName));
	m_map.SetAt(dwKey, strValue);
	return TRUE;
}



BOOL CTransMidPacket::SetFieldValue(const TCHAR *pszFieldName, TCHAR cValue)
{
	CString strValue(cValue);
		
	return SetFieldValue(pszFieldName, strValue);
}


long CTransMidPacket::GetBufferSize()
{
	long lTotalLen = 0;

	DWORD dwKey;
	CString strValue;

	POSITION pos = m_map.GetStartPosition();
	while(pos != NULL)
	{
		m_map.GetNextAssoc(pos, dwKey, strValue);
		if(!strValue.IsEmpty())
		{
			lTotalLen += (6 + strValue.GetLength());
		}
	}

	lTotalLen += m_nAddDataLen;

	if(lTotalLen > 0)	//有数据时,才需要数据头
		lTotalLen += sizeof(TransData) -1;

	return lTotalLen;
}

BOOL CTransMidPacket::PacketData(char *pBuffer, long &nMaxLen)
{
	if(pBuffer == NULL || nMaxLen <= sizeof(TransData))
		return FALSE;

	memset(pBuffer, 0, nMaxLen);

	TransData* pData = (TransData *)pBuffer;
	pData->m_nHeadLen = sizeof(TransData) - 1;
	memcpy(pData->m_szFlag, _T("TMPD"), 4);

	long lOffset = 0;

	short nValueLen;
	DWORD dwKey;
	CString strValue;
	try
	{		
		POSITION pos = m_map.GetStartPosition();
		while(pos != NULL)
		{
			m_map.GetNextAssoc(pos, dwKey, strValue);
			if(!strValue.IsEmpty())
			{
				nValueLen = strValue.GetLength();
				memcpy(pData->m_szData + lOffset, &dwKey, sizeof(DWORD));
				lOffset += sizeof(DWORD);

				memcpy(pData->m_szData + lOffset, &nValueLen, sizeof(short));
				lOffset += sizeof(short);

				memcpy(pData->m_szData + lOffset, strValue.GetBuffer(0), strValue.GetLength());
				lOffset += nValueLen;
			}
		}

		pData->m_nDataLen = lOffset;
		if(m_pAddData != NULL)
		{
			memcpy(pData->m_szData+ lOffset, m_pAddData, m_nAddDataLen);
			lOffset += m_nAddDataLen;
		}
		pData->m_nAddLen = lOffset - pData->m_nDataLen;
	}
	catch(...)
	{
		return FALSE;
	}

	nMaxLen = lOffset + pData->m_nHeadLen;

	if(pData->m_nDataLen + pData->m_nAddLen > 100)
	{
		char* pOut = NULL;
		size_t ziplen = Zipup(pData->m_szData, pData->m_nDataLen + pData->m_nAddLen,&pOut);
		if(ziplen > 0) 
		{
			memcpy(pData->m_szData, pOut, ziplen);
			nMaxLen = pData->m_nHeadLen + ziplen;
			pData->m_nOption |= OP_ZIPPACKET;
			FreeMiddle(&pOut);		
		} 
	}

	return TRUE;
}

BOOL CTransMidPacket::UnpacketData(char *pBuffer, long lSize)
{
	if(lSize <= sizeof(TransData) || pBuffer == NULL)
		return FALSE;
	
	Empty();
	TransData* pData = (TransData *)pBuffer;

	if(memcmp(pData->m_szFlag, "TMPD", 4) != 0)
		return FALSE;
	

	char*  pContent = pBuffer + pData->m_nHeadLen;
	char*  pUnzip = NULL;
	if(pData->m_nOption & OP_ZIPPACKET)
	{
		size_t nLen = Unzip(pContent, lSize - pData->m_nHeadLen, &pUnzip);
		if((long)nLen != pData->m_nDataLen + pData->m_nAddLen)
		{
			FreeMiddle(&pUnzip);
			return FALSE;
		}
		pContent = pUnzip;
	}
	
	DWORD dwKey;
	CString strValue;
	short	nValueLen;
	long lOffset = 0;
	try
	{
		while(lOffset < pData->m_nDataLen)
		{
			dwKey = *(DWORD *)(pContent + lOffset);
			lOffset += sizeof(DWORD);

			nValueLen = *(short *)(pContent + lOffset);
			lOffset += sizeof(short);

			strValue = CString::CString(pContent+lOffset, nValueLen);
			lOffset+= nValueLen;

			m_map.SetAt(dwKey, strValue);
		}

		m_nAddDataLen = pData->m_nAddLen;
		if(pData->m_nAddLen > 0)
		{
			m_pAddData = new char[pData->m_nAddLen];
			memcpy(m_pAddData, pContent + pData->m_nDataLen, pData->m_nAddLen);
		}
	}
	catch(...)
	{
		Empty();
		FreeMiddle(&pUnzip);
		return FALSE;
	}

	FreeMiddle(&pUnzip);
	return TRUE;
}

BOOL CTransMidPacket::SetAddData(char *pData, long lSize)
{
	if(m_pAddData != NULL)
		delete m_pAddData;
	m_pAddData = NULL;
	m_nAddDataLen = 0;

	if(pData == NULL || lSize <= 0)
		return FALSE;

	m_pAddData = new char[lSize];
	if(m_pAddData == NULL)
		return FALSE;

	m_nAddDataLen = lSize;
	memcpy(m_pAddData, pData, lSize);
	return TRUE;
}

char* CTransMidPacket::GetAddData(long &nLen)
{
	nLen = m_nAddDataLen;
	return m_pAddData;
}

BOOL CTransMidPacket::Dup(CTransMidPacket* pData, BOOL bDeleteOld /*=TRUE*/)
{
	if(pData == NULL)
		return FALSE;
	
	if(bDeleteOld)
		Empty();

	DWORD dwKey;
	CString strValue;
	POSITION pos = pData->m_map.GetStartPosition();
	while(pos)
	{
		pData->m_map.GetNextAssoc(pos, dwKey, strValue);
		m_map.SetAt(dwKey, strValue);
	}

	SetAddData(pData->m_pAddData, pData->m_nAddDataLen);

	return TRUE;

}