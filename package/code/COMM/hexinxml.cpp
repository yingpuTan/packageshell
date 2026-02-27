 // HexinXML.cpp: implementation of the CHexinXML class.
//
//////////////////////////////////////////////////////////////////////
/********************************************************************
	created:	2002/03/14	
	filename: 	HexinXML.cpp
	file base:	HexinXML
	file ext:	cpp
	author:		王建
	
	purpose:	.h实现文件
*********************************************************************/

#include "stdafx.h"
#include "HexinXML.h"

#include <direct.h>

#ifdef __SUPPORT_REGEXP	//使用正则表达式
#include "CRegExp.h"
#endif
#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

/////////////////////////////////////////////////////////////////////////////
//CXMLData
CXMLData::CXMLData()
{
	m_strName.Empty();
	m_strValue.Empty();
}

CXMLData::CXMLData(const TCHAR* pszName, const TCHAR* pszValue)
{
	m_strName = pszName;
	m_strValue = pszValue;
}

CXMLData::~CXMLData()
{

}

CXMLData* CXMLData::Dup()
{
	return new CXMLData(m_strName, m_strValue);
}
//end CXMLData


///////////////////////////////////////////////////////////////////////////////
//CXMLAttribute
CXMLAttribute::CXMLAttribute()
	:CXMLData()
{

}

CXMLAttribute::CXMLAttribute(const TCHAR* pszName, const TCHAR* pszValue)
	:CXMLData(pszName, pszValue)
{

}
//end CXMLAttribute


///////////////////////////////////////////////////////////////////////////////
//CXMLElement
CXMLElement::CXMLElement()
{
	m_ayElement.RemoveAll();
	m_mapAttribute.RemoveAll();
	m_pParent = NULL;
}

CXMLElement::CXMLElement(const TCHAR* pszName, const TCHAR* pszText)
{
	m_ayElement.RemoveAll();
	m_mapAttribute.RemoveAll();

	m_selfData.SetName(pszName);
	m_selfData.SetValue(pszText);
	m_pParent = NULL;
}

CXMLElement::~CXMLElement()
{
	Empty();
}

void CXMLElement::Empty()
{
	POSITION pos = m_mapAttribute.GetStartPosition();

	CString strKey;
	CXMLAttribute* pData = NULL;		

	while(pos != NULL)
	{	
		pData = NULL;
		m_mapAttribute.GetNextAssoc(pos, strKey, (void *&)pData);
		if(pData != NULL)
		{
			delete pData;
		}
	}
	m_mapAttribute.RemoveAll();

	int nCount = m_ayElement.GetSize();
	CXMLElement* pElement = NULL;
	for(int i = 0;i < nCount; i++)
	{
		pElement = NULL;
		pElement = (CXMLElement *)m_ayElement.GetAt(i);
		if(pElement != NULL)
			delete pElement;
	}
	m_ayElement.RemoveAll();
}
CXMLElement* CXMLElement::AppendChildElement(const TCHAR* pszName, LPCTSTR pszText/* = NULL*/)
{
	if(pszName == NULL)
		return NULL;

	CXMLElement* pElement = new CXMLElement(pszName);
	if(pElement == NULL)
		return NULL;

	if(pElement && pszText)
		pElement->SetText(pszText);

	return AppendChildElement(pElement);
}

CXMLElement* CXMLElement::AppendChildElement(CXMLElement* pElement)
{
	if(pElement == NULL)
		return NULL;

	try
	{
		pElement->SetParent(this);
		m_ayElement.Add(pElement);
	}
	catch(CMemoryException e)
	{
		delete pElement;
		return NULL;
	}
	
	return pElement;
}

CXMLElement* CXMLElement::GetChildElement(int nItem)
{
	if(nItem < m_ayElement.GetSize())
		return (CXMLElement *)m_ayElement.GetAt(nItem);

	return NULL;
}

CXMLElement* CXMLElement::GetChildElement(const TCHAR* pszName, int nStart/* = 0 */, BOOL bChangePos /* = FALSE */)
{
	int nCount = m_ayElement.GetSize();
	for(int i = nStart;i < nCount; i++)
	{
		if(bChangePos)
			m_nCurChild = i;

		CXMLElement* pElement = GetChildElement(i);
		if(pElement != NULL && pElement->GetName() == pszName)
			return pElement;
	}
	return NULL;
}

CXMLElement* CXMLElement::operator[](int nItem)
{
	return GetChildElement(nItem);
}

CXMLElement* CXMLElement::operator[](const TCHAR* pszName)
{
	return GetChildElement(pszName);
}

void CXMLElement::ParseXPath(LPCTSTR lpszFullPath, CString& strPath, CString& strAttr)
{
	strPath = lpszFullPath;

	CString strFullPath = lpszFullPath;
	int nPos = strFullPath.Find("@");
	if(nPos >= 0)
	{
		strPath = strFullPath.Left(nPos);
		strAttr = strFullPath.Mid(nPos + 1);
	}
	return;
}

CString CXMLElement::GetChildText(LPCTSTR pszName)
{
	CString strPath, strAttr;
	ParseXPath(pszName, strPath, strAttr);
	
	CXMLElement* pChild = SetCurPath(strPath);
	if(pChild == NULL)
		return _T("");

	if(!strAttr.IsEmpty())
		return pChild->GetAttributeValue(strAttr);

	return pChild->GetText();
}

CString CXMLElement::GetChildText(LPCTSTR pszName, LPCTSTR lpszCondition)
{
	CXMLElement* pChild = FindElement(lpszCondition);
	if(pChild == NULL)
		return _T("");

	return pChild->GetChildText(pszName);
}

BOOL CXMLElement::SetChildText(LPCTSTR pszName, LPCTSTR pszText)
{
	CString strPath, strAttr;
	ParseXPath(pszName, strPath, strAttr);
	
	CXMLElement* pChild = SetCurPath(strPath, TRUE);
	if(pChild == NULL)
		return FALSE;

	if(!strAttr.IsEmpty())
		return pChild->SetAttribute(strAttr, pszText);

	return pChild->SetText(CString(pszText));
}

void CXMLElement::ResetChild()
{
	m_nCurChild = -1;
}

CXMLElement* CXMLElement::foreach(LPCTSTR lpszName/* = NULL */)
{
	if(lpszName == NULL)
		return GetChildElement(++m_nCurChild);
	else
		return GetChildElement(lpszName, m_nCurChild + 1, TRUE);

	return NULL;
}

BOOL CXMLElement::DeleteChildElement(CXMLElement* pElement)
{
	BOOL bDeleted = FALSE;
	int nCount = GetChildElementCount();
	for(int i = nCount; i >= 0 ; i--)
	{
		CXMLElement* pChild = GetChildElement(i);
		if(pElement == pChild)
		{
			delete pChild;
			m_ayElement.RemoveAt(i);
			bDeleted = TRUE;
		}
	}
	return bDeleted;
}

BOOL CXMLElement::DeleteChildElement(int nItem)
{
	if(nItem >= GetChildElementCount())
		return FALSE;

	CXMLElement* pElement = (CXMLElement *)m_ayElement.GetAt(nItem);
	if(pElement != NULL)
		delete pElement;

	m_ayElement.RemoveAt(nItem);
	return TRUE;
}

BOOL CXMLElement::DeleteChildElement(const TCHAR* pszName)
{
	BOOL bDeleted = FALSE;
	int nCount = GetChildElementCount();
	for(int i = nCount; i >= 0 ; i--)
	{
		CXMLElement* pElement = GetChildElement(i);
		if(pElement != NULL && pElement->GetName() == pszName)
		{
			delete pElement;
			m_ayElement.RemoveAt(i);
			bDeleted = TRUE;
		}
	}
	return bDeleted;
}

CXMLElement* CXMLElement::GetRoot()
{
	CXMLElement* pRoot = this;
	CXMLElement* pParent = GetParent();
	while(pParent)
	{
		if(pParent)
			pRoot = pParent;
		pParent = pParent->GetParent();	
	}
	return pRoot;
}

CString CXMLElement::GetCurPath()
{
	CString strPath = "/";
	CXMLElement* pCur = this;
	while(pCur) {
		strPath = pCur->GetName() + strPath;
		strPath = "/" + strPath;
		pCur = pCur->GetParent();
	}
	return strPath;
}

CXMLElement* CXMLElement::SetCurPath(LPCTSTR lpszPath, BOOL bCreate/* = FALSE*/)
{
	BOOL bBeginRoot = FALSE;
	CXMLElement* pCur = this;
	ASSERT(lpszPath);
	if(lpszPath[0] == '/')
	{
		pCur = GetRoot();
		lpszPath = &lpszPath[1];
		bBeginRoot = TRUE;
	}
	
	CXMLElement* pTemp = NULL;
	TCHAR* path = _tcstok((TCHAR *)lpszPath, "/");
	while(path && pCur) {
		pTemp = NULL;
		if(bBeginRoot)
		{
			if(pCur->GetName() != path)
				pCur = NULL;
			else
				pTemp = pCur;

			bBeginRoot = FALSE;
		}
		else
			pTemp = pCur->GetChildElement(path);

		if(pTemp == NULL && bCreate)
			pTemp = pCur->AppendChildElement(path, NULL);

		pCur = pTemp;
		if(pCur == NULL)
			break;
		
		path = _tcstok(NULL, "/");	
	}
	return pCur;
}

BOOL CXMLElement::SetAttribute(const TCHAR* pszName, const TCHAR* pszValue)
{
	CString strName = pszName;
	strName.Remove(_T(0x20));
	if(strName.IsEmpty())
		return FALSE;

	CXMLAttribute* pAttribute = NULL;
	if(m_mapAttribute.Lookup(strName, (void *&)pAttribute))
	{
		pAttribute->SetValue(pszValue);
	}
	else
	{
		pAttribute = new CXMLAttribute(pszName, pszValue);
		if(pAttribute == NULL)
			return FALSE;

		try
		{
			m_mapAttribute.SetAt(strName, pAttribute);
		}
		catch(CMemoryException  e)
		{
			delete pAttribute;
			return FALSE;
		}		
	}

	return TRUE;
}

BOOL CXMLElement::SetAttribute(const TCHAR* pszName, double fValue)
{
	CString strValue;
	strValue.Format(_T("%f"), fValue);
	return SetAttribute(pszName, strValue);
}

BOOL CXMLElement::SetAttribute(const TCHAR* pszName, int nValue)
{
	CString strValue;
	strValue.Format(_T("%d"), nValue);
	return SetAttribute(pszName, strValue);
}

CXMLAttribute* CXMLElement::GetAttribute(const TCHAR* pszName)
{
	CString strValue;
	CXMLAttribute* pAttribute = NULL;
	if(m_mapAttribute.Lookup(pszName, (void *&)pAttribute))
	{
		return pAttribute;
	}
	return NULL;
}

CXMLAttribute* CXMLElement::GetAttribute(int nItem)
{
	if(nItem >= m_mapAttribute.GetCount())
		return NULL;

	CString strKey;
	CXMLAttribute* pAttribute = NULL;
	int nStart = 0;	
	POSITION pos = m_mapAttribute.GetStartPosition();
	while(pos != NULL)
	{
		m_mapAttribute.GetNextAssoc(pos, strKey, (void *&)pAttribute);
		if(nStart == nItem)
		{
			return pAttribute;
		}
		nStart++;
	}

	return NULL;
}

CString CXMLElement::GetAttributeValue(const TCHAR* pszName)
{
	CString strValue;
	CXMLAttribute* pAttribute = GetAttribute(pszName);
	if(pAttribute != NULL)
		strValue = pAttribute->GetValue();

	return strValue;
}

long CXMLElement::GetAttributeLong(const TCHAR* pszName)
{	
	CXMLAttribute* pAttribute = GetAttribute(pszName);
	if(pAttribute != NULL)
		return pAttribute->GetLong();

	return 0;
}

BOOL CXMLElement::DeleteAttribute(const TCHAR* pszName)
{
	CXMLAttribute* pAttribute = NULL;
	if(m_mapAttribute.Lookup(pszName, (void *&)pAttribute))
	{
		delete pAttribute;
		m_mapAttribute.RemoveKey(pszName);
		return TRUE;
	}
	return FALSE;
}

CXMLElement* CXMLElement::FindElement(LPCTSTR lpszCon)
{
#ifdef __SUPPORT_REGEXP	//使用正则表达式
	CRegExp exObj("(.+)\\[(.+)\\]");
	if(!exObj.Exec(lpszCon))
		return NULL;

	CString strPath = exObj.GetMatch(1);
	CString strCon  = exObj.GetMatch(2);
	
	CXMLElement* pDest = SetCurPath(strPath);
	if(pDest == NULL)
		return NULL;


	CString strValue;
	CMapStringToString mapCon;
	CRegExp exCon("([^ =\r\n]+)=([^ =\r\n]+)");
	BOOL bMatch = exCon.Exec(strCon);
	while(bMatch)
	{
		strValue = exCon.GetMatch(2);
		strValue.TrimRight(_T("'"));
		strValue.TrimLeft(_T("'"));

		mapCon.SetAt(exCon.GetMatch(1), strValue);
		bMatch = exCon.Exec();
	}
	if(mapCon.IsEmpty())
		return NULL;

	CString strName = pDest->GetName();
	CXMLElement* pParent = pDest->GetParent();

	CString strKey;
	pParent->ResetChild();
	while(pDest = pParent->foreach(strName))
	{
		BOOL bMatch = TRUE;
		POSITION pos = mapCon.GetStartPosition();
		while(pos)
		{
			mapCon.GetNextAssoc(pos, strKey, strValue);

			if(pDest->GetChildText(strKey) != strValue)
			{
				bMatch = FALSE;
				break;
			}
		}

		if(bMatch)
			return pDest;
	}
#else
	return NULL;
#endif	
	return NULL;
}

BOOL CXMLElement::WriteToBuffer(CSmartBuffer& buffer, 
								LPCTSTR pszVer/* = _T("1.0")*/, 
								LPCTSTR pszEncode/* = _T("GB2312")*/)
{
	CString strTitle;
	strTitle.Format(_T("<?xml version=\"%s\" encoding=\"%s\"?>"), pszVer, pszEncode);	
	buffer.Append(strTitle.GetBuffer(0), strTitle.GetLength());
	strTitle.ReleaseBuffer();

	WriteElement(buffer, this, 0);

	return TRUE;
}

BOOL CXMLElement::WriteToFile(const TCHAR* pszFilename,
							  LPCTSTR pszVer/* = _T("1.0")*/, 
							  LPCTSTR pszEncode/* = _T("GB2312")*/)
{
	CSmartBuffer buffer;
	WriteToBuffer(buffer, pszVer, pszEncode);

	CFile file;
	if(!file.Open(pszFilename, CFile::modeCreate | CFile::modeWrite))
		return FALSE;

	file.Write(buffer.GetBuffer(), buffer.GetBufferLen());

	file.Close();
	return TRUE;
}


void CXMLElement::WriteElement(CSmartBuffer& buffer, CXMLElement* pElement,int nLayer)
{
	if(pElement == NULL)
		return;

	CString strSpace;
	for(int i = 0;i < nLayer;i ++)
		strSpace += _T('\t');

	CString strNewLine = _T("\r\n");
	CString strContent = strNewLine + strSpace;	

	int n11 = strContent.GetAt(0);
	strContent += _T("<");
	strContent += pElement->GetName();
	
	int nAttributeCount = pElement->GetAttributeCount();
	for(i = 0;i < nAttributeCount; i++)
	{
		CString strAttribute;
		CXMLAttribute* pAttribute = pElement->GetAttribute(i);
		ASSERT(pAttribute != NULL);
		if(pAttribute != NULL)
		{
			strAttribute = _T(" ") + pAttribute->GetName() + _T("=\"") + pAttribute->GetValue() + _T("\"");
		}
		strAttribute.Replace(_T("&"), _T("&amp;"));
		strAttribute.Replace(_T("<"), _T("&lt;"));
		strAttribute.Replace(_T(">"), _T("&gt;"));

		strContent += strAttribute;
	}	
	
	CString strText = pElement->GetText();	
	int nChild = pElement->GetChildElementCount();

	BOOL bEmptyElement = FALSE;

	if(nChild <= 0 && strText.IsEmpty())
	{
		strContent += _T("/>");
		bEmptyElement = TRUE;
	}
	else
	{
		strContent += _T(">");
	}

	
	buffer.Append(strContent.GetBuffer(0), strContent.GetLength());
	strContent.ReleaseBuffer();
	strContent.Empty();

	if(bEmptyElement)
		return;

	if(nChild > 0)
	{
		nLayer ++;
		for(i = 0;i < nChild; i++)
		{
			CXMLElement* pChild = pElement->GetChildElement(i);
			WriteElement(buffer, pChild, nLayer);
		}
	}
	

	if(nChild > 0 && strText.IsEmpty())
		strText += strNewLine + strSpace;
	
	strText.Replace(_T("&"), _T("&amp;"));
	strText.Replace(_T("<"), _T("&lt;"));
	strText.Replace(_T(">"), _T("&gt;"));
	
	strContent += strText + _T("</") + pElement->GetName() + _T(">");
	buffer.Append(strContent.GetBuffer(0), strContent.GetLength());
	strContent.ReleaseBuffer();
}
//end CXMLElement

CXMLElement* CXMLElement::Dup()
{
	CXMLElement* pElement = new CXMLElement(m_selfData.GetName(), m_selfData.GetValue());
	if(pElement)
	{
		POSITION pos = m_mapAttribute.GetStartPosition();
		CString strKey;
		CXMLAttribute* pData = NULL;
		while(pos != NULL)
		{	
			pData = NULL;
			m_mapAttribute.GetNextAssoc(pos, strKey, (void *&)pData);
			if(pData != NULL)
			{
				pElement->SetAttribute(pData->GetName(), pData->GetValue());
			}
		}

		int nCount = m_ayElement.GetSize();
		CXMLElement* pTemp = NULL;
		for(int i = 0;i < nCount; i++)
		{
			pTemp = NULL;
			pTemp = (CXMLElement*)m_ayElement.GetAt(i);
			if(pTemp != NULL)
			{
				pElement->AppendChildElement(pTemp->Dup());
			}
		}
	}
	return pElement;
}

//___Begin_Modify_by_Tangjiahua_SEC_VER_#12123#_[2014/11/7 11:04]
BOOL CXMLElement::WriteToBufferNoTitle(CSmartBuffer &buffer)
{
	WriteElement(buffer, this, 0);
	
	return TRUE;
}
//___End_Modify_by_Tangjiahua_SEC_VER