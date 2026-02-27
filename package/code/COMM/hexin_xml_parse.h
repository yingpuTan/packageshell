	// hexin_xml_parse.h: interface for the hexin_xml_parse class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(__HEXIN_XML_PARSE_H__)
#define __HEXIN_XML_PARSE_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

 /********************************************************************
	filename:	hexin_xml_parse.h
	file base:	hexin_xml_parse
	file ext:	h
	author: 	王建
	
	purpose:	使用xmlstream解析器将xml文件解析为CXMLElement元素的类

	mofiy： 	
				2004-3-14
				1.增加了UTF-8编码方式的xml的文件支持
				2.bug 解析xml文件时不能取得根元素的属性
 *********************************************************************/

#include "xmlstream.h"
#include "hexinxml.h"

class hexin_xml_parse : public xml_parse  
{
public:
	enum DOC_ENCODING		//文档编码方式
	{
		UTF8 = 1,		//UTF-8,如果没有指明编码方式，默认为UTF-8
		GB2312,
		OTHER,
	};

public:
	hexin_xml_parse();
	virtual ~hexin_xml_parse();

	int 	parse(char* data, int len);
	int 	parsefile(const char* filename);
	void	empty();
	CXMLElement* get_root_element() {return _root_element;}
	
	virtual XML_Error startDocument(char* pname, char** attrs, int count);
	virtual XML_Error startElement(char* pname, char** attrs, int count);
	virtual XML_Error characterHandler(char* data);
	virtual XML_Error endElement(char* pname);

protected:	
	char*	ChangeCodePage(char* pData);

protected:
	CXMLElement*	_cur_element;	//当前元素
	CXMLElement*	_root_element;	//根元素

	DOC_ENCODING	_encoding; 
	CSmartBuffer	_code_buffer;	//代码转化时的缓冲区
};

// add by xiejunyong for passport
#define FUP_ERROR			0			//等于0,表示错误
#define FUP_HANDLE			0x0001		//正常处理
#define FUP_PASSWORD 		0x0002		//含有密码

//通行证的键值
#define PP_SignHost						_T("SignHost")		//签发的主站ID，可以是IP、域名或主站的注册码
#define PP_SignDate						_T("SignDate")		//签发日期，格式：YYYYMMDD
#define PP_SignValid					_T("SignValid")		//到期日期，格式：YYYYMMDD

int _ttisspace(int c);
TCHAR* _ttcslwr(TCHAR* str);

/*
const TCHAR* RTrim(const TCHAR* strSrc);
const TCHAR* RTrim(const TCHAR* strSrc)
{
	if(sLen < 0)
	{
		sLen = _tcslen(strSrc);
	}
	if (sLen !=0)
	{
		TCHAR* pstr = (TCHAR*)strSrc + sLen - 1;
		while(_ttisspace(*pstr))  *pstr-- = _T('\0');
	}
	return strSrc;    
}

const TCHAR* LTrim(const TCHAR* strSrc)
{
	if( *strSrc == _T('\0'))
	{
		return strSrc;
	}
	TCHAR* pHead= (TCHAR*)strSrc;
	TCHAR* pstr= (TCHAR*)strSrc;
	while(_ttisspace(*(pstr++)));
	pstr--;
	if(strSrc != pstr)
	{
		int i = 0;
		for(i = 0 ; *pstr != _T('\0'); i++,pstr++)
		{
			pHead[i] = *pstr;
		}
		pHead[i] = *pstr; 
	}
	return strSrc;
}

const TCHAR* AllTrim(const TCHAR* strSrc)
{
	return RTrim(LTrim(strSrc));
}
*/

/////////////////////////////////////////////////////////////////////////////////
//最简单的文本数据
class CMapParseText : public CMapStringToString
{
public:
	CMapParseText(int nHashSize = 7);
	
	CString GetValue(LPCTSTR lpszKey) const;
	void SetValue(LPCTSTR lpszKey, LPCTSTR lpszValue);
	void SetValue(LPCTSTR lpszKey, long lValue);
	
	BOOL RemoveKey(LPCTSTR lpszKey);
	
public:
#ifdef _UNICODE
	void ParseText(LPCSTR pszBuffer, int nLen = -1);
#endif
	void ParseText(LPCTSTR pszBuffer, int nLen = -1);
protected:
	void SetRawValue(LPTSTR szKey, LPTSTR szValue);
	virtual void SetValueAt(LPCTSTR lpszKey, LPCTSTR lpszValue);
};

///////////////////////////////////////////////////////////////////////////////////
//通行证文本数据
class CMapPassport : public CMapParseText
{
public:
	CMapPassport(int nHashSize = 7);
public:
	void ParseText(LPCTSTR pszBuffer, int nLen = -1);
	BOOL IsToday();
	
	void AppendPassport(CMapPassport* pPass, BOOL bFailIfExists  = FALSE);
	void AppendPassport(LPCTSTR pszBuffer, int nLen = -1);

	void GetPassportString(CString& strPassport);
};

#endif // !defined(__HEXIN_XML_PARSE_H__)
