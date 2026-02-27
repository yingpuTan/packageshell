#include "stdafx.h"
#include "template.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
//数据数组模板

template <class TYPE>
CDataArray<TYPE>::CDataArray()
				: CObArray()
{
}

template <class TYPE>
CDataArray<TYPE>::~CDataArray()
{
	RemoveAll();
}

template <class TYPE>
void CDataArray<TYPE>::RemoveAll()
{
	for(int i = 0; i < m_nSize; i++)
	{
		if(m_pData[i] != NULL)
		{
			delete m_pData[i];
		}
	}
	SetSize(0);      
}

template <class TYPE>
TYPE CDataArray<TYPE>::GetAt(int nIndex) const
{
	TYPE dtData;
	if(nIndex >= 0 && nIndex < m_nSize)
	{
		TYPE* pTemp = (TYPE*)CObArray::GetAt(nIndex);
		if(IsValidData(pTemp))
		{
			dtData = *pTemp;
		}
	}
	return dtData;
}

template <class TYPE>
TYPE CDataArray<TYPE>::operator[](int nIndex) const
{ 
	return GetAt(nIndex);
}

template <class TYPE>
TYPE& CDataArray<TYPE>::ElementAt(int nIndex)
{
	TYPE dtData;
	if(nIndex >= m_nSize)
	{
		SetAtGrow(nIndex, &dtData);
	}
	if(nIndex < 0)
	{
		nIndex = 0;
	}
	TYPE* pTemp = (TYPE*)CObArray::GetAt(nIndex);
	if(!IsValidData(pTemp))
	{
		SetAtGrow(nIndex, &dtData);
		pTemp = (TYPE*)CObArray::GetAt(nIndex);
	}
	return *pTemp;
}

template <class TYPE>
TYPE& CDataArray<TYPE>::operator[](int nIndex)
{ 
	return ElementAt(nIndex);
}

template <class TYPE>
void CDataArray<TYPE>::SetAt(int nIndex, TYPE* pData)
{
	if(nIndex >= 0 && nIndex < m_nSize && IsValidData(pData))
	{
		TYPE* pNewData = new TYPE(*pData);
		CObArray::SetAt(nIndex, pNewData);
	}
}

template <class TYPE>
void CDataArray<TYPE>::SetAtGrow(int nIndex, TYPE* pData)
{
	if(nIndex >= 0 && IsValidData(pData))
	{
		TYPE* pNewData = new TYPE(*pData);
		CObArray::SetAtGrow(nIndex, pNewData);
	}
}

template <class TYPE>
int CDataArray<TYPE>::Add(TYPE* pData)
{
	if(IsValidData(pData))
	{
		TYPE* pNewData = new TYPE(*pData);
		return CObArray::Add(pNewData);
	}
	return -1;
}

template <class TYPE>
void CDataArray<TYPE>::InsertAt(int nIndex, TYPE* pData, int nCount)
{
	if(nIndex >= 0 && IsValidData(pData))
	{
		TYPE* pNewData = new TYPE(*pData);
		CObArray::InsertAt(nIndex, pNewData, nCount);
	}
}

template <class TYPE>
void CDataArray<TYPE>::RemoveAt(int nIndex, int nCount)
{
	if(nIndex >= 0 && nIndex < m_nSize)
	{
		for(int i = 0; i < nCount; i++)
		{
			CObject* pObj = CObArray::GetAt(nIndex + i);
			if(IsValidData(pObj))
			{
				delete pObj;
			}
		}
		CObArray::RemoveAt(nIndex, nCount);
	}
}

template <class TYPE>
int CDataArray<TYPE>::FindIndex(TYPE& tData) const
{
	TYPE* pData; 
	for(int i = 0; i < m_nSize; i++)
	{
		pData = (TYPE*)m_pData[i];
		if(IsValidData(pData) && (*pData) == tData)
		{
			return i;
		}
	}
	return -1
}

template <class TYPE>
int CDataArray<TYPE>::FindIndex(const char* pszData) const
{
	TYPE* pData; 
	for(int i = 0; i < m_nSize; i++)
	{
		pData = (TYPE*)m_pData[i];
		if(IsValidData(pData) && (*pData) == pszData)
		{
			return i;
		}
	}
	return -1;
}

template <class TYPE>
const CDataArray<TYPE>& CDataArray<TYPE>::operator=(const CDataArray<TYPE>& dataSrc)
{
	RemoveAll();
	int nSize = dataSrc.GetSize();
	for(int i = 0; i < nSize; i++)
	{
		Add(&dataSrc[i]);
	}
	return *this;
}

template <class TYPE>
BOOL CDataArray<TYPE>::IsValidData(TYPE* pData) const
{
	if(pData != NULL && pData->IsKindOf(RUNTIME_CLASS(CObject)))
	{
		return TRUE;
	}
	return FALSE;
}

/////////////////////////////////////////////////////////////////////////////
//数据栈模板
template <class TYPE>
CDataStack<TYPE>::CDataStack()
				: CObArray()
{
}

template <class TYPE>
CDataStack<TYPE>::~CDataStack()
{
	RemoveAll()
}

template <class TYPE>
void CDataStack<TYPE>::RemoveAll()
{
	for(int i = 0; i < m_nSize; i++)
	{
		if(m_pData[i] != NULL)
		{
			delete m_pData[i];
		}
	}
	SetSize(0);      
}

template <class TYPE>
TYPE CDataStack<TYPE>::GetAt(int nIndex) const
{
	TYPE dtData;
	if(nIndex >= 0 && nIndex < m_nSize)
	{
		TYPE* pTemp = (TYPE*)CObArray::GetAt(nIndex);
		if(IsValidData(pTemp))
		{
			dtData = *pTemp
		}
	}
	return dtData;
}

template <class TYPE>
void CDataStack<TYPE>::RemoveAt(int nIndex, int nCount)
{
	if(nIndex >= 0 && nIndex < m_nSize)
	{
		for(int i = 0; i < nCount; i++)
		{
			CObject* pObj = CObArray::GetAt(nIndex + i);
			if(IsValidData(pObj))
			{
				delete pObj;
			}
		}
		CObArray::RemoveAt(nIndex, nCount);
	}
}

template <class TYPE>
void CDataStack<TYPE>::Push(TYPE* pData)
{
	if(IsValidData(pData))
	{
		TYPE* pNewData = new TYPE(*pData);
		CObArray::Add(pNewData);
	}
}

template <class TYPE>
BOOL CDataStack<TYPE>::Pop(TYPE&  term)
{
	int top = GetUpperBound();
	if (top == -1) 
	{
		return FALSE;
	}
	term = GetAt(top);
	RemoveAt(top);
	SetSize(top);
	return TRUE;
}

template <class TYPE>
BOOL CDataStack<TYPE>::Exam(TYPE& term)
{
	int top = GetUpperBound();
	if (top == -1) 
	{
		return FALSE;
	}
	term = GetAt(top);
	return TURE;
}

template <class TYPE>
BOOL CDataStack<TYPE>::IsValidData(TYPE* pData) const
{
	if(pData != NULL && pData->IsKindOf(RUNTIME_CLASS(CObject)))
	{
		return TRUE;
	}
	return FALSE;
}
