// HXDataExch.cpp: implementation of the CHXDataExch class.
// 数据处理实现文件
// 王建 2001年9月15日
//
//////////////////////////////////////////////////////////////////////
#include "stdafx.h"
#include "HXDataExch.h"
#include "datatype.h"
#include <string>

using namespace std;
#define		SEPARATE		_T("\r\n")
#define     DOT_NUMBER		4
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

IMPLEMENT_SERIAL(CHXDataExch, CObject,0)
//CDataType CHXDataExch::m_tempData;

BOOL EmptyMap(CMapWordToPtr* pMap, BOOL bData)
{
	ASSERT(pMap != NULL);
	if(pMap == NULL)
		return FALSE;

	POSITION pos = pMap->GetStartPosition();
	while(pos != NULL)
	{
		WORD wKey; 
		void *pData=NULL;
		pMap->GetNextAssoc(pos, wKey, pData);
		if (pData==NULL)
			continue;
		if(bData)
			delete (CDataType *)pData;
		else
			delete (DataInfo *)pData;
	}
	pMap->RemoveAll();
	return TRUE;
}

void ReplaceChar(CString& strSrc, BOOL bPacket = TRUE)
{
	if(bPacket)
	{
		strSrc.Replace(_T(';'), _T('\1'));
		strSrc.Replace(_T(':'), _T('\2'));
		strSrc.Replace(_T('='), _T('\3'));
		strSrc.Replace(_T('\r'), _T('\4'));
		strSrc.Replace(_T('\n'), _T('\5'));
	}
	else
	{
		strSrc.Replace(_T('\1'), _T(';'));
		strSrc.Replace(_T('\2'), _T(':'));
		strSrc.Replace(_T('\3'), _T('='));
		strSrc.Replace(_T('\4'), _T('\r'));
		strSrc.Replace(_T('\5'), _T('\n'));
	}
}

///////////////////////////////////////////////////////////////////////////////////////////////
//////CListData
CDataType CListData::m_tempData;
CListData::CListData()
{
	m_nItems = 0;
	m_nSumCols = 0;
}

CListData::~CListData()
{
	DeleteAll();
}

DataInfo* CListData::GetColumnStyle(int nCol)
{
	WORD wKey;
	DataInfo* pInfo = NULL;
	POSITION pos = m_mapListHead.GetStartPosition();
	while(pos != NULL)
	{
		m_mapListHead.GetNextAssoc(pos, wKey, (void *&)pInfo);
		if(pInfo->m_nPos == nCol)
		{
			break;
		}
		else
			pInfo = NULL;
	}
	return pInfo;
}

DataInfo* CListData::GetColumnStyle(WORD nColID)
{
	WORD wKey;
	DataInfo* pInfo = NULL;
	POSITION pos = m_mapListHead.GetStartPosition();
	while(pos != NULL)
	{
		m_mapListHead.GetNextAssoc(pos, wKey, (void *&)pInfo);
		if(pInfo->m_nID == nColID)
		{
			break;
		}
		else
			pInfo = NULL;
	}
	return pInfo;
}

int CListData::InsertColumn(int nColumn, WORD nColID, const TCHAR* pszCaption, short nFormat, short nLen)
{
	DataInfo* pInfo = NULL;
	if((pInfo = GetColumnStyle(nColID)) != NULL)
	{
		return pInfo->m_nPos;
	}
	
	pInfo = new DataInfo;
	ASSERT(pInfo != NULL);
	if(pInfo == NULL)
		return -1;

	pInfo->m_nID   = nColID;

	if(nColumn < 0 || nColumn >= m_nSumCols)
		pInfo->m_nPos  = m_nSumCols++;
	else
	{
		for(int i = m_nSumCols - 1; i >= 0; i--)
		{
			DataInfo* pOtherInfo = GetColumnStyle(i);
			if(pOtherInfo->m_nPos >= nColumn)
			{
				pOtherInfo->m_nPos++;
			}
		}
		pInfo->m_nPos = nColumn;
		m_nSumCols++;
	}
	
//	nLen = nLen > 7 ? 7:nLen;
	pInfo->m_nType = nFormat;
	if( (nFormat & SF_TYPE_MASK) == DTE_CHAR)
		pInfo->m_nLen = nLen > 8 ? nLen : 8;
	else 
		pInfo->m_nLen = nLen;

	if(pInfo->m_nType & HXD_FIELD_NAME)
		;//pInfo->m_strCaption = pszCaption;
	else
	{
		void* pValue;
//		if(CHXDataExch::m_mapNameOfIDs.Lookup(pInfo->m_nID, pValue))
//			pInfo->m_strCaption = (LPTSTR)pValue;
	}

	m_mapListHead.SetAt(pInfo->m_nID, pInfo);
	return pInfo->m_nPos;
}


CDataType& CListData::GetSubItem(int nItem, int nCol)
{
	if(nCol >= m_nSumCols)
		return m_tempData;

	DataInfo* pInfo = GetColumnStyle(nCol);
	if(pInfo != NULL)
		return GetSubItem(nItem, pInfo->m_nID);	

	return m_tempData;
}

CDataType& CListData::GetSubItem(int nItem, WORD nColID)
{
	CMapWordToPtr* pItem = NULL;
	CDataType *pData = NULL;

	if(!m_mapListData.Lookup((WORD)nItem, (void *&)pItem))
		return m_tempData;
	
	DataInfo* pInfo = NULL;
	m_mapListHead.Lookup((WORD)nColID, (void *&)pInfo);

	if(!pItem->Lookup(nColID, (void *&)pData))
	{
		ASSERT(pInfo != NULL);
		if(pInfo == NULL)
			return m_tempData;
		pData = new CDataType;
		ASSERT(pData);
		if(pData == NULL)
			return m_tempData;

		pData->SetOutputFormat(pInfo->m_nType, SF_TYPE_MASK);
		pData->SetOutputFormat(pInfo->m_nLen, HXD_PRE_MASK);
		pItem->SetAt((WORD)nColID, pData);
	}	
	return *pData;
}

CDataType& CListData::operator ()(int nItem, WORD nColID)
{
	return GetSubItem(nItem, nColID);
}

CDataType& CListData::operator ()(int nItem, int nCol)
{
	return GetSubItem(nItem, nCol);
}
int CListData::AddItem()
{
	CMapWordToPtr* pItem = NULL;
	
	pItem = new CMapWordToPtr;
	ASSERT(pItem != NULL);
	if(pItem == NULL)
		return -1;

	m_mapListData.SetAt((WORD)m_nItems++, pItem);
	return m_nItems - 1;
}


void CListData::DeleteAll()
{
	for(int i = m_nItems-1; i >= 0; i--)
		DeleteItem(i);

	EmptyMap(&m_mapListHead, FALSE);
	m_mapListHead.RemoveAll();
	m_nSumCols = 0;
}

BOOL CListData::DeleteItem(int nItem)
{
	CMapWordToPtr* pItem = NULL;
	if(!m_mapListData.Lookup((WORD)nItem, (void *&)pItem))
		return FALSE;

	EmptyMap(pItem);
	pItem->RemoveAll();
	delete pItem;

	if(nItem != m_nItems-1) //删除的不是最后一行，将最后一行移到当前位置
	{
		if(m_mapListData.Lookup((WORD)m_nItems-1,(void *&)pItem))
		{
			m_mapListData.SetAt((WORD)nItem, pItem);
			m_mapListData.RemoveKey((WORD)m_nItems -1);		
		}
		else
			m_mapListData.RemoveKey((WORD)nItem);
	}
	else
	{
		m_mapListData.RemoveKey((WORD)nItem);
	}
	m_nItems--;
	return TRUE;
}

BOOL CListData::DeleteColumn(int nCol)
{
	DataInfo* pInfo = GetColumnStyle(nCol);
	if(pInfo != NULL)
		return DeleteColumn(pInfo->m_nID);
	
	return FALSE;
}

BOOL CListData::DeleteColumn(WORD nColID)
{
	DataInfo* pInfo = NULL;
	if(!m_mapListHead.Lookup(nColID, (void *&)pInfo))
		return FALSE;
	
	WORD wKey;
	DataInfo* p = NULL;
	POSITION pos = m_mapListHead.GetStartPosition();
	while(pos != NULL)
	{
		m_mapListHead.GetNextAssoc(pos, wKey, (void *&)p);
		if(p->m_nPos > pInfo->m_nPos)
		{
			p->m_nPos--;
			break;
		}
	}

	CMapWordToPtr* pItem = NULL;
	CDataType*     pData = NULL;
	for(WORD i = 0; i < m_nItems; i++)
	{
		if(m_mapListData.Lookup((WORD)i, (void *&)pItem))
		{
			pItem->Lookup(nColID, (void *&)pData);
			ASSERT(pData != NULL);
			if(pData != NULL)
			{
				delete pData;
				pItem->RemoveKey((WORD)i);
			}
		}
	}

	delete pInfo;
	m_mapListHead.RemoveKey(nColID);
	return TRUE;
}

CString CListData::GetPacketData()
{
	CString strPacket;
	
	CString strField;
	long	lID;

	CString strTemp;
	strField.Empty();

	for(int i = 0; i < GetColumnCount(); i++)
	{
		DataInfo* pInfo = GetColumnStyle(i);
		lID = MAKELONG(pInfo->m_nID, pInfo->m_nType);

//		ReplaceChar(pInfo->m_strCaption);
		strTemp.Format(_T("%08x:%x:%s:%x"), lID, pInfo->m_nPos, pInfo->m_strCaption, pInfo->m_nLen);
//		ReplaceChar(pInfo->m_strCaption, FALSE);

		strField += strTemp + _T(";");
	}

	strField.TrimRight(_T(';'));
	strTemp.Format(_T("%08x="), MAKELONG(DTE_LIST_HEAD, HXD_SYS_ID));
	strPacket += strTemp + strField + SEPARATE;
	strField.Empty();

	for(i = 0;i < m_nItems; i++)
	{
		strField.Empty();
		for(int j = 0; j < m_nSumCols; j++)
		{			
			strTemp = (CString)GetSubItem(i, j);		
			ReplaceChar(strTemp);
			strField += strTemp + _T(';');
		}

		strField.TrimRight(_T(';'));
		strTemp.Format(_T("%08x="), MAKELONG(DTE_LIST_ITEM, HXD_SYS_ID));
		strPacket += strTemp + strField + SEPARATE;
	}

	int nLen = strPacket.GetLength();
	return strPacket;
}

BOOL CListData::HandleData(const TCHAR *pData, int nSrcLen)
{
	CString strSrc(pData, nSrcLen);
	
	CString strTemp;
	strTemp.Format(_T("%08x="), MAKELONG(DTE_LIST_HEAD, HXD_SYS_ID));

	int nPos = strSrc.Find(strTemp);
	if(nPos == -1)
		return FALSE;

	int nEndPos = strSrc.Find(SEPARATE, nPos);
	if(nEndPos == -1)
		return FALSE;

	CString strListHead(pData + nPos + strTemp.GetLength(), nEndPos - nPos - strTemp.GetLength());
	
	strTemp = _T(';');
	CString strValue;
	while(1)
	{
		strValue = SeparateString(strListHead, strListHead, strTemp);
		if(strValue.IsEmpty())
			break;
	
		CString strID,strPos,strCaption, strLen;
		strID		= SeparateString(strValue, strValue, _T(":"));
		strPos		= SeparateString(strValue, strValue, _T(":"));
		strCaption	= SeparateString(strValue, strValue, _T(":"));
		strLen		= SeparateString(strValue, strValue, _T(":"));
		
		long lID	= _tcstoul(strID, NULL, 16);
		long lPos	= _tcstoul(strPos, NULL, 16);
		long lLen	= _tcstoul(strLen, NULL, 16);
		
		InsertColumn(-1, (WORD)lID, strCaption, lID >> 16, 0);
		DataInfo* pInfo = GetColumnStyle((WORD)lID);
		pInfo->m_nPos = lPos;
		pInfo->m_nLen = (WORD)lLen;
	}

	strTemp.Format(_T("%08x="), MAKELONG(DTE_LIST_ITEM, HXD_SYS_ID));
	nPos = strSrc.Find(strTemp);
	if(nPos == -1)
		return TRUE;

	CString strListData(pData + nPos, nSrcLen - nPos);	
	while(1)
	{
		strTemp = SEPARATE;
		CString strField = SeparateString(strListData, strListData, strTemp);

		if(strField.IsEmpty())
			break;

		strTemp = _T("=");
		strValue = SeparateString(strField, strField, strTemp);
		long lID = _tcstoul(strValue, NULL, 16);
		if((WORD)lID != DTE_LIST_ITEM)
			continue;

		strTemp = _T(";");
		int nItem = AddItem();
		int nColumn = 0;
		while(1)
		{
			strValue = SeparateString(strField, strField, strTemp);			

			ReplaceChar(strValue, FALSE);
			GetSubItem(nItem, nColumn++) = strValue;
			
			if(strField.IsEmpty())
				break;
		}
	}

	return TRUE;
}

CString CListData::SeparateString(CString strSrc, CString& strRight, const TCHAR* pSep)
{
	CString strSep = pSep;
	int nPos = strSrc.Find(strSep);

	CString strLeft;
	if(nPos != -1)
	{		
		strLeft = strSrc.Left(nPos);
		strRight = strSrc.Right(strSrc.GetLength() - nPos - strSep.GetLength());
	}
	else
	{
		strLeft = strSrc;
		strRight.Empty();
	}

	return strLeft;
}


const CListData& CListData::operator =(CListData& data)
{
	DeleteAll();
	int nItem = data.GetItemCount();
	int nColumn = data.GetColumnCount();

	for(int i = 0; i < nColumn; i++)
	{
		DataInfo* pInfo = data.GetColumnStyle(i);
		InsertColumn(pInfo->m_nPos, pInfo->m_nID, pInfo->m_strCaption, pInfo->m_nType, pInfo->m_nLen);
	}

	for(i = 0; i < nItem; i++)
	{
		int nIndex = AddItem();
		for(int j = 0; j < nColumn; j++)
		{
			GetSubItem(nIndex, j) = data.GetSubItem(i, j);
		}
	}

	return *this;
}

BOOL CListData::FindItem(int nCol, long lItemData, int* pItem, int& nMaxCount)
{
	DataInfo* pInfo = GetColumnStyle(nCol);	
	if(pInfo == NULL)
		return FALSE;
	
	CDataType data;
	data.SetOutputFormat(pInfo->m_nType, SF_TYPE_MASK);
	data.SetOutputFormat(pInfo->m_nLen, HXD_PRE_MASK);
	data = lItemData;

	return FindItem(nCol, (CString)data, pItem, nMaxCount);
}

BOOL CListData::FindItem(int nCol, double fItemData, int* pItem, int& nMaxCount)
{
	DataInfo* pInfo = GetColumnStyle(nCol);	
	if(pInfo == NULL)
		return FALSE;
	
	CDataType data;
	data.SetOutputFormat(pInfo->m_nType, SF_TYPE_MASK);
	data.SetOutputFormat(pInfo->m_nLen, HXD_PRE_MASK);
	data = fItemData;

	return FindItem(nCol, (CString)data, pItem, nMaxCount);
}

BOOL CListData::FindItem(int nCol, CString strItemData, int* pItem, int& nMaxCount)
{
	int nItem = GetItemCount();

	int nFindCount = 0;
	for(int i = 0; i < nItem; i++)
	{
		if((CString)GetSubItem(i, nCol) == strItemData)
		{			
			if(pItem != NULL && nFindCount < nMaxCount)
			{
				pItem[nFindCount++] = i;
			}
		}
	}
	nMaxCount = nFindCount;

	if(nFindCount > 0)
		return TRUE;

	return FALSE;
}

BOOL CListData::FindItem(WORD nColID, long lItemData, int* pItem, int& nMaxCount)
{
	DataInfo* pInfo = GetColumnStyle(nColID);	
	if(pInfo == NULL)
		return FALSE;
	
	CDataType data;
	data.SetOutputFormat(pInfo->m_nType, SF_TYPE_MASK);
	data.SetOutputFormat(pInfo->m_nLen, HXD_PRE_MASK);
	data = lItemData;

	return FindItem(nColID, (CString)data, pItem, nMaxCount);
}

BOOL CListData::FindItem(WORD nColID, double fItemData, int* pItem, int& nMaxCount)
{
	DataInfo* pInfo = GetColumnStyle(nColID);	
	if(pInfo == NULL)
		return FALSE;
	
	CDataType data;
	data.SetOutputFormat(pInfo->m_nType, SF_TYPE_MASK);
	data.SetOutputFormat(pInfo->m_nLen, HXD_PRE_MASK);
	data = fItemData;

	return FindItem(nColID, (CString)data, pItem, nMaxCount);
}

BOOL CListData::FindItem(WORD nColID, CString strItemData, int* pItem, int& nMaxCount)
{
	int nItem = GetItemCount();

	int nFindCount = 0;
	for(int i = 0; i < nItem; i++)
	{
		if((CString)GetSubItem(i, nColID) == strItemData)
		{			
			if(pItem != NULL && nFindCount < nMaxCount)
			{
				pItem[nFindCount++] = i;
			}
			else
				nFindCount++;
		}
	}
	nMaxCount = nFindCount;

	if(nFindCount > 0)
		return TRUE;

	return FALSE;
}
//End CListData
///////////////////////////////////////////////////////

/////////////////////////////////////////////////////////
//CHXDataExch
//CMapWordToPtr CHXDataExch::m_mapNameOfIDs;

CHXDataExch::CHXDataExch()
{
	m_nCount = 0xFFFE;
	m_nListCount = 0;
}

CHXDataExch::CHXDataExch(CHXDataExch& data)
{
	m_nCount = 0xFFFF;
	m_nListCount = 0;
	*this = data;
}

CHXDataExch::~CHXDataExch()
{
	DeleteAll();
}

void CHXDataExch::DeleteAll()
{
	int nCount;
	
	nCount = m_mapSimpleData.GetCount();
	POSITION pos = m_mapSimpleData.GetStartPosition();
	while(pos != NULL)
	{
		WORD wKey;
		void *pData;
		m_mapSimpleData.GetNextAssoc(pos, wKey, (void *&)pData);
		m_mapSimpleData.RemoveKey(wKey);

		DataInfo* pInfo = GetType(wKey);
		if(pInfo != NULL)
		{
			if(pInfo->m_nType & DTE_LIST)
				delete (CListData *)pData;
			else
				delete (CDataType *)pData;
		}
		pos = m_mapSimpleData.GetStartPosition();
	}

	EmptyMap(&m_mapDataInfo, FALSE);
	m_nListCount = 0;
//	m_strPacketData.Empty();
}

BOOL CHXDataExch::DeleteOne(WORD wID)
{
	DataInfo* pInfo = NULL;
	pInfo = GetType(wID);
	if(pInfo == NULL)
		return FALSE;

	void* pData = NULL;
	if(!m_mapSimpleData.Lookup(wID, pData))
	{
		m_mapDataInfo.RemoveKey(wID);
		delete pInfo;
		return FALSE;
	}
	
	if(pInfo->m_nType & DTE_LIST)
		delete (CListData *)pData;
	else
		delete (CDataType *)pData;

	m_mapDataInfo.RemoveKey(wID);
	m_mapSimpleData.RemoveKey(wID);
	delete pInfo;

	return TRUE;
}
/*
void CHXDataExch::InitNameOfID(NameOfID* pNames,int nCount)
{
	ASSERT(pNames != NULL);
	if(pNames == NULL)
		return;

	for(int i = 0; i < nCount; i++)
	{
		m_mapNameOfIDs.SetAt(pNames[i].m_nID, _tcsdup(pNames[i].m_strName));
	}
	
	return;
}
void CHXDataExch::FreeNameOfID()
{	
	POSITION pos;
	if(m_mapNameOfIDs.GetCount() > 0)
	{
		pos = m_mapNameOfIDs.GetStartPosition();
		while(pos != NULL)
		{
			WORD wKey;
			void *pData = NULL;
			m_mapNameOfIDs.GetNextAssoc(pos, wKey, (void *&)pData);
			m_mapNameOfIDs.RemoveKey(wKey);
			if(pData != NULL)
			{
				delete (NameOfID *)pData;
			}
		}
	}
}

BOOL CHXDataExch::GetIDName(WORD wID, CString& strName)
{
	void *pValue;
	if(m_mapNameOfIDs.Lookup(wID, pValue))
	{
		strName = (LPTSTR)pValue;
		return TRUE;
	}	
	return FALSE;	
}
*/
CDataType& CHXDataExch::operator [](UINT nID)
{
	CDataType *pData = NULL;
	DataInfo   *pInfo = NULL;

	WORD wID   = nID;
	WORD wType = nID >> 16;

	if(m_mapDataInfo.Lookup(wID, (void *&)pInfo))
	{
//		if(pInfo->m_nType & DTE_LIST)
//			return m_tempData;

		pInfo->m_nType = wType;
	}
	else
	{
		pInfo = new DataInfo;
		pInfo->m_nID = wID;
		pInfo->m_nType = wType;
		
		//增加列名
		void* pValue;
//		if(CHXDataExch::m_mapNameOfIDs.Lookup(pInfo->m_nID, pValue))
//			pInfo->m_strCaption = (LPTSTR)pValue;

		m_mapDataInfo.SetAt(wID, pInfo);
	}

	//the ID is not a list's ID
	if(m_mapSimpleData.Lookup(wID, (void *&)pData))
	{
		return *pData;
	}
	else
	{
		pData = new CDataType;
		ASSERT(pData != NULL);				
		if(pData != NULL)
		{
			m_mapSimpleData.SetAt(wID, pData);			
		}

		pData->SetOutputFormat(DOT_NUMBER, SF_DTO_MASK);
	}
	
	return *pData;
}

BOOL CHXDataExch::IsEmpty(WORD nID)
{
	if(nID == 0xFFFF)
		return !(m_mapDataInfo.GetCount() > 0);

	CDataType *pData;

	WORD wID = nID;
	if(m_mapSimpleData.Lookup(wID, (void *&)pData))
	{
		return pData->IsEmpty();
	}
	
	return TRUE;
}

int CHXDataExch::AddList(WORD nID)
{
	DataInfo* pInfo = NULL;	
	WORD wID;

	if(nID != -1)	
		wID = nID;
	else
	{
		while(1)
		{
			CListData& list = GetList((WORD)m_nCount--);
			if(&list == NULL)
			{
				wID = m_nCount + 1;
				break;
			}
		}
	}

	pInfo = GetType(wID);
	if(pInfo != NULL)
	{
		CListData& list = GetList(wID);
		list.DeleteAll();
		return pInfo->m_nPos;
	}
	
	pInfo = new DataInfo;
	
	ASSERT(pInfo != NULL);
	if(pInfo == NULL)
		return -1;

	pInfo->m_nType |= DTE_LIST;
	pInfo->m_nPos	= m_nListCount++;
	m_mapDataInfo.SetAt(pInfo->m_nID, pInfo);

	CListData* pData = NULL;
	pData = new CListData;
	ASSERT(pData != NULL);
	if(pData == NULL)
	{
		return -1;
	}
	m_mapSimpleData.SetAt(pInfo->m_nID, pData);

	return pInfo->m_nPos;
}


DataInfo* CHXDataExch::GetType(WORD wID)
{
	WORD  wKey = -1;
	DataInfo* pInfo = NULL;
	POSITION pos = m_mapDataInfo.GetStartPosition();	
	while(pos !=  NULL)
	{
		m_mapDataInfo.GetNextAssoc(pos, wKey, (void *&)pInfo);
		if(pInfo->m_nID == wID)
		{
			return pInfo;
			break;
		}
		else
			pInfo = NULL;
	}
	return pInfo;
}

CListData& CHXDataExch::GetList(WORD nListID)
{
	CListData* pList = NULL;
	try
	{
		POSITION pos = m_mapDataInfo.GetStartPosition();
		while(pos != NULL)
		{
			WORD wKey;
			DataInfo *pInfo;
			m_mapDataInfo.GetNextAssoc(pos, wKey, (void *&)pInfo);
			
			if(pInfo->m_nID == nListID)
			{				
				if(!m_mapSimpleData.Lookup(pInfo->m_nID, (void *&)pList))
					throw FALSE;
				return *pList;
			}
		}
	}
	catch(BOOL bFind)
	{
		if(!bFind)					
		{
			TRACE(_T("Can't look for the list that you need! The list-ID = %d\r\n"), nListID);
		}

	}
	return *pList;
}

CListData& CHXDataExch::GetList(int nList)
{	
	CListData* pList = NULL;
	try
	{
		POSITION pos = m_mapDataInfo.GetStartPosition();
		while(pos != NULL)
		{
			WORD wKey;
			DataInfo *pInfo;
			m_mapDataInfo.GetNextAssoc(pos, wKey, (void *&)pInfo);
			
			if(pInfo->m_nPos == nList)
			{				
				if(!m_mapSimpleData.Lookup(pInfo->m_nID, (void *&)pList))
					throw FALSE;
				return *pList;
			}
		}
		if(pList == NULL)
			throw FALSE;
	}
	catch(BOOL bFind)
	{
		if(!bFind)					
		{
			TRACE(_T("Can't look for the list that you need! The list postion is %d. The max position is %d.\r\n"), nList, m_nListCount);
		}
	}
	return *pList;
}


CString CHXDataExch::GetPacketData()
{
	CString strListData;
	CString strSimpleData;

	WORD wKey;
	DataInfo* pInfo = NULL;
	POSITION pos;
	pos = m_mapDataInfo.GetStartPosition();
	while(pos != NULL)
	{
		m_mapDataInfo.GetNextAssoc(pos, wKey, (void *&)pInfo);
		
		if((pInfo->m_nType & SF_TYPE_MASK) == DTE_LIST)  //is list
		{
			CListData* pList = NULL;
			m_mapSimpleData.Lookup(pInfo->m_nID, (void *&)pList);
			ASSERT(pList != NULL);
			if(pList == NULL)
				continue;
			
			CString strListInfo;
			strListInfo.Format(_T("%08x:%x:%x:%x"), MAKELONG(pInfo->m_nID, pInfo->m_nType),
				pInfo->m_nPos, pList->GetItemCount(), pList->GetColumnCount());

			CString strTemp;
			strTemp.Format(_T("%08x="), MAKELONG(DTE_LIST_INFO, HXD_SYS_ID));

			strListData += strTemp + strListInfo + SEPARATE + pList->GetPacketData();
		}
		else	//is not list data
		{
			CDataType* pData = NULL;
			m_mapSimpleData.Lookup(pInfo->m_nID, (void *&)pData);
			ASSERT(pData != NULL);
			if(pData == NULL)
				continue;
			
			CString strTemp;
			strTemp.Format(_T("%08x="), MAKELONG(pInfo->m_nID, pInfo->m_nType));

			CString strValue = (CString)*pData;
			ReplaceChar(strValue);
			strSimpleData += strTemp + strValue + SEPARATE;
		}
	}
/*
	m_strPacketData.Empty();
	m_strPacketData = strSimpleData + strListData;

	TCHAR   *pData = m_strPacketData.GetBuffer(0);
	int j = 0;
	for(int i = 0; i < m_strPacketData.GetLength(); i ++)
	{
		if(*(pData + i) != '\0')
			*(pData + j++) = *(pData + i);
	}
	if( j < i)
		m_strPacketData.SetAt(j, '\0');
	m_strPacketData.ReleaseBuffer(j);

	return m_strPacketData;
*/
	CString strPacketData;
	strPacketData = strSimpleData + strListData;

	TCHAR   *pData = strPacketData.GetBuffer(0);
	int j = 0;
	for(int i = 0; i < strPacketData.GetLength(); i ++)
	{
		if(*(pData + i) != '\0')
			*(pData + j++) = *(pData + i);
	}
	if( j < i)
		strPacketData.SetAt(j, '\0');
	strPacketData.ReleaseBuffer(j);

	return strPacketData;
}

BOOL CHXDataExch::SeparateOneField(const TCHAR* pData, int nLen)
{
	/*
	CString strSrc(pData, nLen);
	int nPos = strSrc.Find(_T('='));
	if(nPos == -1)
		return FALSE;

	CString strType = strSrc.Left(nPos);
	CString strValue = strSrc.Right(strSrc.GetLength() - nPos - sizeof(TCHAR));

	ReplaceChar(strValue, FALSE);
	long lID = _tcstoul(strType, NULL, 16);

	if(!((lID >> 16) & HXD_SYS_ID))
		(*this)[lID] = strValue;
	
	return TRUE;
	*/
	string strSrc(pData, nLen);
	int nPos = strSrc.find('=');
	if(nPos == -1)
		return FALSE;

	
	string strType(strSrc.c_str(), nPos);
	strSrc.erase(0, nPos + 1);
	string strValue = strSrc;

//	ReplaceChar(strValue, FALSE);
	long lID = _tcstoul(strType.c_str(), NULL, 16);

	if(!((lID >> 16) & HXD_SYS_ID))
		(*this)[lID] = strValue.c_str();
	
	return TRUE;
	
}

#ifdef _UNICODE
BOOL CHXDataExch::HandleData(const char *pData, int nSrcLen)
{
	CString strSrc(pData, nSrcLen);
	
	return HandleData(strSrc, strSrc.GetLength());
}
#endif

BOOL CHXDataExch::HandleData(const TCHAR *pData, int nSrcLen)
{
/*
	CString strSrc(pData, nSrcLen);
	
	int nTotalLen = strSrc.GetLength();
	CString strTemp;
	strTemp.Format(_T("%08x="), MAKELONG(DTE_LIST_INFO, HXD_SYS_ID));
	
	int nFirstList;
	int pos = strSrc.Find(strTemp);
	nFirstList = pos;
	while(pos != -1)
	{
		int pos2 = strSrc.Find(strTemp, pos + 1);
		
		int nListLen = 0;
		if(pos2 == -1)
			nListLen = nTotalLen - pos;
		else
			nListLen = pos2 - pos;

		int nList = AddList();
		CListData& list = GetList(nList);
		list.HandleData(strSrc.GetBuffer(0) + pos, nListLen);

		pos = pos2;
	}
	
	strTemp = _T("\r\n");
	int nStart = 0;
	pos = strSrc.Find(strTemp);
	while(pos != -1)
	{
		if(nFirstList == -1 || pos < nFirstList)
		{
			SeparateOneField(strSrc.GetBuffer(0) + nStart, pos - nStart);
			nStart = pos + 2 * sizeof(TCHAR);
			pos = strSrc.Find(strTemp, nStart + 1);
		}			
		else
			break;
	}
	return TRUE;
*/
	DeleteAll();
	string strSrc(pData, nSrcLen);
	
	int nTotalLen = strSrc.length();
	char strTemp[16];
//	strTemp.Format(_T("%08x="), MAKELONG(DTE_LIST_INFO, HXD_SYS_ID));
//	strTemp << MAKELONG(DTE_LIST_INFO, HXD_SYS_ID) << '=';
	sprintf(strTemp, "%08x=", MAKELONG(DTE_LIST_INFO, HXD_SYS_ID));
	
	int nFirstList;
	int pos = strSrc.find(strTemp);
	nFirstList = pos;
	while(pos != -1)
	{
		int pos2 = strSrc.find(strTemp, pos + 1);

		
		int nListLen = 0;
		if(pos2 == -1)
			nListLen = nTotalLen - pos;
		else
			nListLen = pos2 - pos;

		int nList = AddList();
		CListData& list = GetList(nList);
		list.HandleData(strSrc.c_str() + pos, nListLen);

		pos = pos2;
	}
	
	strcpy(strTemp ,"\r\n");
	int nStart = 0;
	pos = strSrc.find(strTemp);
	while(pos != -1)
	{
		if(nFirstList == -1 || pos < nFirstList)
		{
			SeparateOneField(strSrc.c_str() + nStart, pos - nStart);
			nStart = pos + 2 * sizeof(TCHAR);
			pos = strSrc.find(strTemp, nStart + 1);
		}			
		else
			break;
	}
	return TRUE;
}

CHXDataExch& CHXDataExch::operator=(CHXDataExch& data)
{
	DeleteAll();
	POSITION pos = data.GetHeadPosition();
	DataInfo* pInfo = NULL;
	while(pos != NULL)
	{
		pInfo = data.GetNextDatainfo(pos);
		if(pInfo == NULL)
			continue;

		if(pInfo->m_nType & DTE_LIST)	//Is list
		{
			AddList(pInfo->m_nID);
			CListData& list = GetList(pInfo->m_nID);
			CListData& list2 = data.GetList(pInfo->m_nID);
			list = list2;
		}
		else	//Is not list
		{
			long lID = MAKELONG(pInfo->m_nID, pInfo->m_nType);
			(*this)[lID] = data[pInfo->m_nID];
		}
	}
	return *this;
}

CHXDataExch& CHXDataExch::operator+=(CHXDataExch& data)
{
	POSITION pos = data.GetHeadPosition();
	DataInfo* pInfo = NULL;
	while(pos != NULL)
	{
		pInfo = data.GetNextDatainfo(pos);
		if(pInfo == NULL)
			continue;

		if(pInfo->m_nType & DTE_LIST)	//Is list
		{
			CListData& list = GetList(pInfo->m_nID);
			int nList;
			if(&list != NULL)
				nList = AddList();
			else
				nList = AddList(pInfo->m_nID);

			CListData& list1 = GetList(nList);
			CListData& list2 = data.GetList(pInfo->m_nID);
			list1 = list2;
		}
		else	//Is not list
		{
			long lID = MAKELONG(pInfo->m_nID, pInfo->m_nType);
			(*this)[lID] = data[pInfo->m_nID];
		}
	}
	return *this;
}

POSITION CHXDataExch::GetHeadPosition()
{
	return m_mapDataInfo.GetStartPosition();
}

DataInfo* CHXDataExch::GetNextDatainfo(POSITION& pos)
{
	if(pos == NULL)
		return NULL;

	WORD wKey;
	DataInfo* pInfo = NULL;
	m_mapDataInfo.GetNextAssoc(pos, wKey, (void*&)pInfo);
	return pInfo;
}

void CHXDataExch::GetData(long& lValue, WORD wID)
{
	if(wID != -1 && !IsEmpty(wID))
		lValue = (long)(*this)[wID];

	return;
}

void CHXDataExch::GetData(CString& strValue, WORD wID)
{
	if(wID != -1 && !IsEmpty(wID))
		strValue = (CString)(*this)[wID];

	return;
}

void CHXDataExch::GetData(double& fValue, WORD wID)
{
	if(wID != -1 && !IsEmpty(wID))
		fValue = (double)(*this)[wID];

	return;
}
