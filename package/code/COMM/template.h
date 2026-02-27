#ifndef _INC_TEMPLATE_H
#define _INC_TEMPLATE_H
/////////////////////////////////////////////////////////////////////////////
//数据数组模板
//数据指针有数组自己分配空间
template <class TYPE>
class CDataArray : public CObArray
{
	//DECLARE_SERIAL(CDataArray)
public:
	CDataArray();
	~CDataArray();
	TYPE  operator[](int nIndex) const;
	TYPE& operator[](int nIndex);
    void RemoveAll();
	TYPE  GetAt(int nIndex) const;
	TYPE& ElementAt(int nIndex);
	
	void SetAt(int nIndex, TYPE* pData);
	void SetAtGrow(int nIndex, TYPE* pData);
	int  Add(TYPE* pData);
	void InsertAt(int nIndex, TYPE* pData, int nCount = 1);
	void RemoveAt(int nIndex, int nCount = 1);

	int FindIndex(TYPE& tData) const;
	int FindIndex(const char* pszData) const;

	const CDataArray& operator=(const CDataArray& dataSrc);
protected:
	BOOL IsValidData(TYPE* pData) const;
};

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
			TYPE* pObj = (TYPE*)CObArray::GetAt(nIndex + i);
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
class CDataStack : public CDataArray<TYPE>
{
public:
	void Push(TYPE* term);
	BOOL Pop(TYPE&  term);
	BOOL Exam(TYPE& term);
};


template <class TYPE>
void CDataStack<TYPE>::Push(TYPE* pData)
{
	Add(pData);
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
	return TRUE;
}

#endif