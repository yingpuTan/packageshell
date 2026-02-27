
#include "stdafx.h"
#include "jcomm.h"
#include "zippack.h"
#include "DataFile.h"

#include <math.h>

CString GetCommPacketText(void* pData, int nSize)
{	
	if(pData == NULL || nSize <= 0)
		return _T("");

	CommPacket* pPacket = (CommPacket *)pData;
	CString strText(pPacket->m_szData, pPacket->m_nTextLen);
	return strText;
}

char*  GetCommPacketBinary(int& nBinaryLen, void* pData, int nSize)
{
	if(pData == NULL || nSize <= 0)
		return NULL;

	CommPacket* pPacket = (CommPacket *)pData;
	nBinaryLen = pPacket->m_nDataLen - pPacket->m_nTextLen;
	return pPacket->m_szData + pPacket->m_nTextLen;	
}

size_t UnpacketData(void* pData, int nSize, char** pOut)
{
	if(pData == NULL || nSize <= 0)
		return NULL;

	CommPacket* pPacket = (CommPacket *)pData;
	if(pPacket->m_dwZip == 0)
		return 0l;
	
	short nZipVer = (short)((pPacket->m_dwZip & 0xF0000000) >> 28);
	unsigned long lZipLen = pPacket->m_dwZip & 0xFFFFFFF;
	
	char* pUnzip = NULL;
	int  nOriLen = Unzip(pPacket->m_szData, lZipLen, &pUnzip);
	if(nOriLen != pPacket->m_nDataLen)
	{
		FreeMiddle(&pUnzip);
		*pOut = NULL;
		return 0;
	}

	size_t   nNewLen = sizeof(CommPacket) + nOriLen - 1;
	*pOut = new char[nNewLen];
	CommPacket* pNewPacket = (CommPacket *)*pOut;
	memcpy(pNewPacket, pData, sizeof(CommPacket) - 1);
	memcpy(pNewPacket->m_szData, pUnzip, nOriLen);
	pNewPacket->m_dwZip = 0;
	FreeMiddle(&pUnzip);
	return nNewLen;
}

void FreePacket(char** pPacket) {
	if(*pPacket != NULL)
		delete[] *pPacket;	
	*pPacket = NULL;
}

CString GetCommand(const TCHAR *szLine, char *szMatch, char chEnd)
{
	if (szLine == NULL || szMatch == NULL)
		return "";

	int l = strlen(szMatch);
	char *p = strstr(szLine, szMatch);
	if (p == NULL)
		return "";
	char *end = strchr(p, chEnd);
	if (end == NULL)
		return CString(p+l);
	else
		return CString(p+l, end-p-l);
}

CString SetCommand(CString& strFull, CString strMatch, CString strCommand, char chEnd)
{
	CString strOldCommand = GetCommand(strFull, strMatch.GetBuffer(0), chEnd);
	if(!strOldCommand.IsEmpty())
	{
		strFull.Replace(strOldCommand, strCommand);
	}
	else
	{
		strFull += chEnd;
		strFull += strMatch;
		strFull += strCommand;
		strFull += chEnd;
	}

	return strFull;
}

CString EncryptPassword(const TCHAR* pszSource)
{
	CString strResult;
	CString strSpace(_T(0x20), 10);
	CString strSource = pszSource;
	strSource.TrimRight();

	strSource = strSpace + strSource;
	strSource = strSource.Mid(strSource.GetLength() - 10);

	CString strKey = _T("HX20030115");
	long check_sum = 0;
	for(int i = 1; i <= 10; i++) {
		check_sum += ((BYTE)strSource.GetAt(i-1)) * i + 
			((BYTE)strKey.GetAt(i-1)) * i *9;
	}

	check_sum %= 1024;
	for(i = 1; i<=10; i++) {
		BYTE d = ((BYTE)strSource.GetAt(i-1)) ^ ((BYTE)strKey.GetAt(i-1));
		
		d ^= (check_sum % 128);
		
		if( (check_sum & (long)pow(2, i-1)) > 0)
			d |= 128;
		
		BYTE high = d / (10 + i);
		BYTE low  = d % (10 + i);
		
		TCHAR c1, c2;
		if(high > 9)
			c1 = (TCHAR)('a' + high - 10);
		else 
			c1 = (TCHAR)('0' + high);

		if(low > 9)
			c2 = (TCHAR)('a' + low - 10);
		else 
			c2 = (TCHAR)('0' + low);		

		strResult += c1;
		strResult += c2;		
	}
	return strResult;
}

CString DecryptPassword(const TCHAR* pszSource)
{
	CString strResult;
	CString strSource = pszSource;		

	CString  strMid;
	CString strKey = _T("HX20030115");

	long check_sum = 0;
	for(int i = 1; i<= 10;i ++) {
		BYTE c1 = strSource.GetAt(i*2 - 2);
		BYTE c2 = strSource.GetAt(i*2 - 1);

		BYTE high, low;
		if(c1 >= 'a') 
			high = c1 - 'a' + 10;
		else 
			high = c1 - '0';

		if(c2 >= 'a')
			low = c2 - 'a' + 10;
		else
			low = c2 - '0';
		
		BYTE d = high * (10 + i) + low;
		if(d > 128) {
			check_sum += (long)pow(2, i - 1);
			d -= 128;
		}

		strMid += (char)d;
	}

	for(i = 1; i <= 10; i++) {
		BYTE d = (BYTE)strMid.GetAt(i-1);

		d = d ^ (check_sum % 128) ^ (BYTE)strKey.GetAt(i-1);

		strResult += (char)d;
	}

	strResult.TrimLeft();
	return strResult;
}

int GetIntFromTable(CTableFile *p, LPCSTR szkey)
{
	CString strTmp;

	p->GetDataItem(szkey, strTmp);
    return atoi(strTmp);
}

 CString GetStringFromTable(CTableFile *p, LPCSTR szkey)
{
	CString strTmp;

	p->GetDataItem(szkey, strTmp);
    return strTmp;
}
