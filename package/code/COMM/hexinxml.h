// HexinXML.h: interface for the CHexinXML class.
//
//////////////////////////////////////////////////////////////////////
/********************************************************************
	created:	2002/03/14	
	filename: 	HexinXML.h	
	file base:	HexinXML
	file ext:	h
	author:		王建
	
	purpose:	用来生成xml文件
*********************************************************************/

#if !defined(_INCLUDE_HEXINXML_H)
#define _INCLUDE_HEXINXML_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "SmartBuffer.h"

class CXMLData
{
public:
	CXMLData();
	CXMLData(const TCHAR* pszName, const TCHAR* pszValue);	
	virtual ~CXMLData();

protected:
	CString		m_strName;
	CString		m_strValue;

public:
	void	SetName(const TCHAR* pszName) {m_strName = pszName; m_strName.Remove(_T(0x20));}
	void	SetValue(const TCHAR* pszValue)	
	{
		m_strValue = pszValue;
//		m_strValue.Replace(_T("&"), _T("&amp;"));
///		m_strValue.Replace(_T("<"), _T("&lt;"));
//		m_strValue.Replace(_T(">"), _T("&gt;"));
	}

	void	SetValue(double	fValue)		{m_strValue.Format(_T("%f"), fValue);}
	void	SetValue(int	nValue)		{m_strValue.Format(_T("%d"), nValue);}

	CString	GetName(){return m_strName;}
	CString GetValue()
	{
		CString strTmp = m_strValue;
		
		strTmp.Replace(_T("&amp;"), _T("&"));
		strTmp.Replace(_T("&lt;"), _T("<"));
		strTmp.Replace(_T("&gt;"), _T(">"));
		
		return strTmp;
	}

	CXMLData* Dup();

	long	GetLong() {return atol(m_strValue);}
	double  GetDouble() 
	{
		return atof(m_strValue);
	}
};

class CXMLAttribute: public CXMLData
{
public:
	CXMLAttribute();
	CXMLAttribute(const TCHAR* pszName, const TCHAR* pszValue);	
	virtual ~CXMLAttribute(){};
};


class CXMLElement
{
public:
	CXMLElement();
	CXMLElement(const TCHAR* pszName, const TCHAR* pszText = NULL);
	virtual ~CXMLElement();

protected:
	CXMLData	m_selfData;			//元素自身信息，包括元素名和文本
	CMapStringToPtr	m_mapAttribute;		//元素属性映射表，用元素名作为关键字
	CPtrArray	m_ayElement;		//元素数组	
	CXMLElement*	m_pParent;			//父元素

	int		m_nCurChild;		//当前子元素位置
public:
	void		SetParent(CXMLElement* pParent = NULL) {m_pParent = pParent;}
	CXMLElement*	GetParent() {return m_pParent;}

	void Empty();

	CXMLElement*	AppendChildElement(const TCHAR* pszName, LPCTSTR pszText = NULL);	//添加一个子元素，失败返回NULL
	CXMLElement*	AppendChildElement(CXMLElement* pElement);	//将一个元素作为子元素添加到当前元素后	

	BOOL		DeleteChildElement(CXMLElement* pElement);	//删除元素pElement
	BOOL		DeleteChildElement(const TCHAR* pszNmae);	//删除名为pszName的元素
	BOOL		DeleteChildElement(int nItem);				//删除第nItem个元素(基于0)	
	BOOL		DeleteAttribute(const TCHAR* pszName);		//删除名为pszName的属性值

	CXMLElement*	operator[](int nItem);
	CXMLElement*	operator[](const TCHAR* pszName);
	CXMLElement*	GetChildElement(const TCHAR* pszName, int nStart = 0, BOOL bChangePos = FALSE);
	CXMLElement*	GetChildElement(int nItem = 0);

	CString		GetChildText(LPCTSTR pszName);		//取第一个子元素pszName的值
	CString		GetChildText(LPCTSTR pszName, LPCTSTR lpszCondition);	//根据条件取值
								//设置第一个子元素pszName值，如果没有，新建
	BOOL		SetChildText(LPCTSTR pszName, LPCTSTR pszText);
	
	CXMLElement*	foreach(LPCTSTR pszName = NULL);	//取得下一个名为pszName的子元素, NULL匹配任意元素
	void		ResetChild();			//重置子元素的起始位置

	CXMLAttribute*	GetAttribute(const TCHAR* pszName);
	CXMLAttribute*	GetAttribute(int nItem = 0);

	CString		GetAttributeValue(const TCHAR* pszName);
	long		GetAttributeLong(const TCHAR* pszName);
	
	BOOL		SetAttribute(const TCHAR* pszName, const TCHAR* pszValue);
	BOOL		SetAttribute(const TCHAR* pszName, int nValue);
	BOOL		SetAttribute(const TCHAR* pszName, double fValue);
		
	BOOL		SetName(const TCHAR* pszName)   {m_selfData.SetName(pszName); return TRUE;}
	BOOL		SetText(const TCHAR* pszText)	{m_selfData.SetValue(pszText); return TRUE;}
	CString		GetName()  {return m_selfData.GetName();}	
	CString		GetText()  {return m_selfData.GetValue();}

	CXMLElement*	GetRoot();			//获得根元素
	CString		GetCurPath();			//获得当前元素的绝对路径
	CXMLElement*	SetCurPath(LPCTSTR lpszPath, BOOL bCreate = FALSE);	
					//获得路径lpszPath所在的元素，如果有多个，那么返回第一个
					//bCreate指明当路径不存在的时候是否新建

	CXMLElement*	FindElement(LPCTSTR lpszCon);		//搜索特定元素
	
	int		GetChildElementCount(){return m_ayElement.GetSize();}
	int		GetAttributeCount() { return m_mapAttribute.GetCount();}
	
	BOOL		WriteToFile(const TCHAR* pszFilename, LPCTSTR pszVer = _T("1.0"), LPCTSTR pszEncode = _T("GB2312"));
	BOOL		WriteToBuffer(CSmartBuffer& buffer, LPCTSTR pszVer = _T("1.0"), LPCTSTR pszEncode = _T("GB2312"));

	//___Begin_Modify_by_Tangjiahua_SEC_VER_#12123#_[2014/11/7 11:04]
	BOOL		WriteToBufferNoTitle(CSmartBuffer &buffer);
	//___End_Modify_by_Tangjiahua_SEC_VER
	CXMLElement*	Dup();
private:
	void WriteElement(CSmartBuffer& buffer, CXMLElement* pElement, int nLayer);
	void ParseXPath(LPCTSTR lpszFullPath, CString& strPath, CString& strAttr);
};

#endif // !defined(AFX_HEXINXML_H__C21FDDB0_1F3A_4945_A25D_3E633F31471D__INCLUDED_)
