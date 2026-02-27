//fileobj.cpp  -- data struct for data file
#include "stdafx.h"

#include <windowsx.h>

#include "ptrqueue.h"


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPtrQueue
struct PtrDataBuffer
{
	long	m_lSize;
	char	m_cData[1];
	PtrDataBuffer()
	{
		memset(this, 0, sizeof(PtrDataBuffer));
	}
};

CPtrQueue::CPtrQueue(int nTotal/* = 20*/)
			: CPtrList()
{
	m_nTotal = nTotal;
	if(m_nTotal <= 0)
	{
		m_nTotal = 20;
	}
}

CPtrQueue::~CPtrQueue()
{
	DeleteAll();
}

BOOL CPtrQueue::AddTail(const char* pBuffer, long lSize)
{
	if(GetCount() >= m_nTotal || pBuffer == NULL || lSize <= 0)
	{
		return FALSE;
	}
	
	PtrDataBuffer* pdBuffer = (PtrDataBuffer*)GlobalAllocPtr(GHND, lSize + sizeof(long));
	if(pdBuffer == NULL)
	{
		return FALSE;
	}
	pdBuffer->m_lSize = lSize;
	memcpy(pdBuffer->m_cData, pBuffer, lSize);
	CPtrList::AddTail(pdBuffer);
	return TRUE;
}

long CPtrQueue::GetHead(char* pBuffer, long lSize)
{
	if(pBuffer == NULL || lSize <= 0)
	{
		return 0;
	}
	if(!IsEmpty())
	{
		PtrDataBuffer* pdBuffer = (PtrDataBuffer*)RemoveHead();
		if(pdBuffer != NULL)
		{
			lSize = min(lSize, pdBuffer->m_lSize);
			memcpy(pBuffer, pdBuffer->m_cData, lSize);
			GlobalFreePtr(pdBuffer);
			return lSize;
		}
	}
	return 0;
}

long CPtrQueue::ExamHead()
{
	if(!IsEmpty())
	{
		PtrDataBuffer* pdBuffer = (PtrDataBuffer*)CPtrList::GetHead();
		if(pdBuffer != NULL)
		{
			return pdBuffer->m_lSize;
		}
	}
	return 0;
}

void CPtrQueue::DeleteAll()
{
	while (!IsEmpty())
	{
		PtrDataBuffer* pdBuffer = (PtrDataBuffer*)RemoveHead();
		if(pdBuffer != NULL)
		{
			GlobalFreePtr(pdBuffer);
		}
	}
}
