	   // hexin_xml_parse.cpp: implementation of the hexin_xml_parse class.
//
//////////////////////////////////////////////////////////////////////
#include "stdafx.h"
#include "hexin_xml_parse.h"
#include "Tools.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

hexin_xml_parse::hexin_xml_parse()
{
	_cur_element = NULL;
	_root_element = NULL;
	_encoding = UTF8;
}

hexin_xml_parse::~hexin_xml_parse()
{
	empty();
}

void
hexin_xml_parse::empty()
{
	if(_root_element != NULL)
		delete _root_element;

	_root_element = NULL;
	_cur_element  = NULL;
}

int 	
hexin_xml_parse::parse(char* data, int len){
	
	empty();

	xml_stream		xml;
	xml.set_notify(this);

	return xml.parse(data, len);
}

int
hexin_xml_parse::parsefile(const char* filename)
{
	CFile file;
	if(!file.Open(filename, CFile::modeRead))
	{
		return -1;
	}

	long lLen = file.GetLength();
	char* pData = new char[lLen];
	file.Read(pData, lLen);
	file.Close();

	int ret = parse((char *)pData, lLen);
	delete[] pData;

	return ret;
}

char*
hexin_xml_parse::ChangeCodePage(char* pData)
{
#ifdef _TAIFOOK
	return pData;
#endif

	if(_encoding != UTF8)
		return pData;

	int nLen = strlen(pData);

	_code_buffer.AllocBuffer(nLen * 2);
	MultiByteToWideChar(CP_UTF8, 0, pData, -1, (LPWSTR)_code_buffer.GetBuffer(), nLen);

	WideCharToMultiByte(CP_ACP, 0, (LPWSTR)_code_buffer.GetBuffer(), -1,
		pData, nLen, NULL, NULL);

	return pData;
}

XML_Error
hexin_xml_parse::startDocument(char* pname, char** attrs, int count)
{
	_encoding = UTF8;
	for(int i = 0; i < count; i++)
	{
		if(strnicmp(attrs[i * 2], "encoding", strlen("encoding")) == 0)
		{
			if(strnicmp(attrs[i * 2 + 1], "UTF-8", strlen("UTF-8")) != 0)
				_encoding = OTHER;
		}
	}
	return XML_ERROR_NONE;
}

XML_Error 
hexin_xml_parse::startElement(char* pname, char** attrs, int count)
{
	if(_root_element == NULL)
	{
		_root_element = new CXMLElement(pname);
		_cur_element  = _root_element;
	}
	else if(_cur_element != NULL)
	{
		_cur_element = _cur_element->AppendChildElement(ChangeCodePage(pname)); 	
	}
	else 
		return XML_ERROR_SYNTAX;

	if(_cur_element && count > 0)
	{
		for(int i = 0; i < count; i++)
		{
			_cur_element->SetAttribute(ChangeCodePage(attrs[i * 2]), 
				ChangeCodePage(attrs[i * 2 + 1]));
		}
	}

	return XML_ERROR_NONE;
}

XML_Error 
hexin_xml_parse::characterHandler(char* data)
{
	if(_cur_element)
		_cur_element->SetText(ChangeCodePage(data));
	else
		return XML_ERROR_SYNTAX;

	return XML_ERROR_NONE;
}

XML_Error 
hexin_xml_parse::endElement(char* pname)
{
	if(_cur_element)
	{
		if(_cur_element->GetName() == ChangeCodePage(pname))
			_cur_element = _cur_element->GetParent();
		else
			return XML_ERROR_SYNTAX;
	}
	else
		return XML_ERROR_SYNTAX;

	return XML_ERROR_NONE;
}

/////////////////////////////////////////////////////////////////////////////////
//最简单的文本数据
CMapParseText::CMapParseText(int nHashSize)
{
	InitHashTable(nHashSize);
}

CString CMapParseText::GetValue(LPCTSTR lpszKey) const
{
	CString strValue;
	if(lpszKey != NULL && lpszKey[0] != _T('\0'))
	{
		CString strKey = lpszKey;
		strKey.MakeLower();
		Lookup(strKey, strValue);
	}
	return strValue;
}

BOOL CMapParseText::RemoveKey(LPCTSTR lpszKey)
{
	if(lpszKey != NULL && lpszKey[0] != _T('\0'))
	{
		CString strKey = lpszKey;
		strKey.MakeLower();
		return CMapStringToString::RemoveKey(strKey);
	}
	return FALSE;
}

void CMapParseText::SetValue(LPCTSTR lpszKey, LPCTSTR lpszValue)
{
	if(lpszKey != NULL && lpszKey[0] != _T('\0') && lpszValue != NULL)
	{
		CString strKey = lpszKey;
		strKey.TrimLeft();
		strKey.TrimRight();
		if(!strKey.IsEmpty())
		{
			strKey.MakeLower();
			LPCTSTR lpsz = AllTrim(lpszValue);
			if(lpsz[0] != _T('\0'))
			{
				SetValueAt(strKey, lpsz);
			}
		}
	}
}

void CMapParseText::SetValue(LPCTSTR lpszKey, long lValue)
{
	TCHAR cTemp[32];
	_stprintf(cTemp, _T("%d"), lValue);
	SetValue(lpszKey, cTemp);
}

#ifdef _UNICODE
void CMapParseText::ParseText(LPCSTR pszBuffer, int nLen)
{
	if(pszBuffer != NULL)
	{
		CString strBuffer(pszBuffer, nLen);
		ParseText(strBuffer);
	}
}
#endif	//_UNICODE

void CMapParseText::ParseText(LPCTSTR pszBuffer, int nLen)
{
	int nCatchPos = 0;
	TCHAR* pBuffer = NULL;
#ifndef _DEBUG
	try
	{
#endif
	if(nLen == -1)
	{
		nLen = _tcslen(pszBuffer);
	}
	if(nLen <= 0)
	{
		return;
	}
	nCatchPos = 1;
	pBuffer = new TCHAR[nLen + 2];
	_tcsncpy(pBuffer, pszBuffer, nLen);
	pBuffer[nLen]     = _T('\r');
	pBuffer[nLen + 1] = _T('\0');

	nCatchPos = 2;
	TCHAR* pKey = (TCHAR*)pBuffer;
	TCHAR* pPos = (TCHAR*)pBuffer;
	TCHAR* pVal = NULL;
		
	while (*pPos)
	{
		if (*pPos == _T('=') && pVal == NULL)
		{
			*pPos = _T('\0');
			
			pPos++;
			pVal = pPos;
		}		
		else if (*pPos == _T('\r') || *pPos == _T('\n'))// || *pPos == _T('&'))
		{
			*pPos = _T('\0');
			nCatchPos = 4;
			if(pVal != NULL)
			{
				SetRawValue(pKey, pVal);
			}

			pPos++;
			nCatchPos = 5;
			while(_ttisspace(*(pPos++)));
			pPos--;

			pKey = pPos;
			pVal = NULL;
		}
		else
		{
			pPos ++;
		}
	}
	nCatchPos = 3;
	delete[] pBuffer;
#ifndef _DEBUG
	}
	catch(...)
	{
	}
#endif
}

void CMapParseText::SetRawValue(LPTSTR szKey, LPTSTR szValue)
{
	szKey   = _ttcslwr(szKey);
	szValue = (LPTSTR)AllTrim(szValue);
	if(szKey[0] != _T('\0') && szValue[0] != _T('\0'))
	{
		SetValueAt(szKey, szValue);
	}
}

void CMapParseText::SetValueAt(LPCTSTR lpszKey, LPCTSTR lpszValue)
{
	SetAt(lpszKey, lpszValue);
}

#define PARAM_BEGIN		_T('<')
#define PARAM_END		_T('>')

///////////////////////////////////////////////////////////////////////////////////
//通行证文本数据
CMapPassport::CMapPassport(int nHashSize) : CMapParseText(nHashSize)
{
}

void CMapPassport::ParseText(LPCTSTR pszBuffer, int nLen)
{
	CMapParseText::ParseText(pszBuffer, nLen);
}

BOOL CMapPassport::IsToday()
{
	CString strBegin = GetValue(PP_SignDate);
	if(!strBegin.IsEmpty())
	{
		CTime curTime = CTime::GetCurrentTime();
		CString strCurTime = curTime.FormatGmt(_T("%Y%m%d"));
		if(strBegin.Find(strCurTime) == 0)
		{
			return TRUE;
		}
	}
	return FALSE;
}


void CMapPassport::AppendPassport(LPCTSTR pszBuffer, int nLen)
{
	CMapPassport mapPass;
	mapPass.ParseText(pszBuffer, nLen);
	AppendPassport(&mapPass);
}
void CMapPassport::AppendPassport(CMapPassport* pPass, BOOL bFailIfExists)
{
	if(pPass != NULL)
	{
		POSITION pos = pPass->GetStartPosition();
		CString rKey, rValue;
		while(pos)
		{
			pPass->GetNextAssoc(pos, rKey, rValue);
			if(rKey.CompareNoCase(PP_SignDate) == 0)
			{
				CString strThis = GetValue(PP_SignDate);
				if(strThis.IsEmpty() || rValue < strThis)
				{
					SetAt(rKey, rValue);
				}
			}
			else if(rKey.CompareNoCase(PP_SignValid) == 0)
			{
				CString strThis = GetValue(PP_SignValid);
				if(strThis.IsEmpty() || rValue > strThis)
				{
					SetAt(rKey, rValue);
				}
			}
			else if(bFailIfExists)
			{
				CString strOldValue;
				if(!Lookup(rKey, strOldValue) || strOldValue.IsEmpty())
				{
					SetAt(rKey, rValue);
				}
			}
			else
			{
				SetAt(rKey, rValue);
			}
		}
	}
}

int StuffString(CString& strFile, const char* psz)
{
	strFile += psz;
	return strlen(psz);
}

int StuffHeader(CString& strFile, LPCTSTR pszName, LPCTSTR pszValue)
{
	if(pszValue != NULL && pszValue[0] != _T('\0'))
	{
		CString strText;
		//用户管理时，取资源失败 by smm 2002-10-11
		//		strText.Format(MSG_HEAD_FORMAT_SZ, pszName, pszValue);
		strText.Format(_T("%s=%s\r\n"), pszName, pszValue);
		return StuffString(strFile, strText);
	}
	return 0;
}

void CMapPassport::GetPassportString(CString& strPassport)
{
	POSITION pos = GetStartPosition();
	CString rKey, rValue;
	while(pos)
	{
		GetNextAssoc(pos, rKey, rValue);
		StuffHeader(strPassport, rKey, rValue);
	}
}

int _ttisspace(int c)
{
    if(c == -1)
    {
        return 1;
    }
#ifndef UNICODE
    if(c & 0x80)
    {
        return 0;
    }
#endif
    return _istspace(c);
}
int _ttoglower(int c)
{
#ifndef UNICODE
	if(c & 0x80)
	{
		return c;
	}
#endif
	
	if (c >= 'A' && c <= 'Z')
		return _tolower(c);
	else
		return c;
}

int _ttolower(int c)
{
#ifndef UNICODE
	if(c & 0x80)
	{
		return c;
	}
#endif
	
	if (c >= 'A' && c <= 'Z')
		return _tolower(c);
	else
		return c;
}

TCHAR* _ttcslwr(TCHAR* str)
{
	while(_ttisspace(*(str++)));
	str--;
	RTrim(str);
	TCHAR* p = str;
	while(*p)
	{
		*p = _ttolower(*p);
		p++;
	}
	return str;
}