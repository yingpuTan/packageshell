// SmartBuffer.cpp: implementation of the CSmartBuffer class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SmartBuffer.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSmartBuffer::CSmartBuffer(int nInitLen/* = 32*/, bool bigBuf/* = true*/)
{
	m_pBuffer = NULL;
	m_nCurLen = 0;
	m_nMaxLen = 0;
	m_bBigBuf = bigBuf;

	ReAllocBuffer(nInitLen);
}

CSmartBuffer::CSmartBuffer(const char* pData, int cbSize)
{
	m_pBuffer = NULL;
	m_nCurLen = 0;
	m_nMaxLen = 0;
	m_bBigBuf = false;
	
	if(pData != NULL && cbSize > 0)
	{
		Append(pData, cbSize);
	}
	else
	{
		ReAllocBuffer(32);
	}
}

CSmartBuffer::~CSmartBuffer()
{
	if(m_pBuffer != NULL)
	{
		delete[] m_pBuffer;
		m_pBuffer = NULL;
	}
}

void CSmartBuffer::Empty()
{
	if(m_pBuffer)
	{
		memset(m_pBuffer, 0, m_nMaxLen);
	}
	m_nCurLen = 0;
}

BOOL CSmartBuffer::AllocBuffer(long len, BOOL bDelOld /*= TRUE*/)
{
	if(len > m_nMaxLen)
	{
		if(!ReAllocBuffer(len - m_nMaxLen))
			return FALSE;
	}
	if(bDelOld)
		Empty();
	
	m_nCurLen = len;
	
	return TRUE;
}

BOOL CSmartBuffer::ReAllocBuffer(int nDeltaLen)
{
	int nSetp = m_bBigBuf ? BIG_BUF : NOR_STEP;

	if(nDeltaLen < nSetp)
		nDeltaLen = nSetp;

	long  lNewSize = m_nMaxLen + nDeltaLen;
	char* pBuffer = new char[lNewSize];
	ASSERT(pBuffer);

	if(pBuffer == NULL)
		return FALSE;

	memset(pBuffer, 0, lNewSize);
	if(m_pBuffer != NULL)
	{
		memcpy(pBuffer, m_pBuffer, m_nCurLen);
		delete[] m_pBuffer;
	}

	m_nMaxLen = lNewSize;
	m_pBuffer = pBuffer;
	return TRUE;
}

BOOL CSmartBuffer::Append(const char* pData, int cbData)
{
	if(cbData <= 0)
		cbData = _tcslen(pData);

	if(cbData <= 0)
		return FALSE;
	
	if(m_nCurLen + cbData >= m_nMaxLen)
	{
		if(!ReAllocBuffer(cbData))
			return FALSE;
	}

	memcpy(m_pBuffer + m_nCurLen, pData, cbData);
	m_nCurLen += cbData;
	return TRUE;
}

CSmartBuffer& CSmartBuffer::operator = (const CSmartBuffer& buffer)
{
	Empty();
	Append(buffer.m_pBuffer, buffer.m_nCurLen);
	return *this;
}

bool operator == (CSmartBuffer& b1, CSmartBuffer& b2)
{
	if(b1.GetBufferLen() != b2.GetBufferLen())
		return false;

	return memcmp(b1.GetBuffer(), b2.GetBuffer(), b1.GetBufferLen()) == 0;
}
