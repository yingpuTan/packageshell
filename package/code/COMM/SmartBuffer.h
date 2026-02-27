// SmartBuffer.h: interface for the CSmartBuffer class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SMARTBUFFER_H__76947AB1_164A_4622_8880_CF5315B4DB62__INCLUDED_)
#define AFX_SMARTBUFFER_H__76947AB1_164A_4622_8880_CF5315B4DB62__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

const  int  NOR_STEP = 32;		//对于普通应用每次最小分配的内存大小
const  int  BIG_BUF  = 4096;	//对于大的内存使用的最小分配尺寸
class CSmartBuffer  
{
public:
	CSmartBuffer(int nInitLen = 32, bool bigBuf = true);
	CSmartBuffer(const char* pData, int cbSize);

	virtual ~CSmartBuffer();

	char*	GetBuffer()
	{
		return m_pBuffer;
	}
	long	GetBufferLen()
	{
		return m_nCurLen;
	}

	BOOL	Append(const char* pData, int cbData = 0);	//追加内容	
	BOOL	AllocBuffer(long len, BOOL bDelOld = TRUE);	//准备len长的空间
														//bDelOld 指明是否将数据置0
	BOOL	SetData(void * pData, int cbData)
	{
		Empty();
		return Append((const char *)pData, cbData);
	}
	void	Empty();

	CSmartBuffer& operator = (const CSmartBuffer& buffer);
	friend bool operator == (CSmartBuffer& b1, CSmartBuffer& b2);

	CSmartBuffer& operator << (const char* val)
	{		
		this->Append((LPCTSTR)val);
		return *this;
	}

	CSmartBuffer& operator << (long val)
	{
		char szBuf[64];
		sprintf(szBuf, "%d",  val);
		this->Append(szBuf);
		return *this;
	}

	CSmartBuffer& operator << (double val)
	{
		char szBuf[64];
		sprintf(szBuf, "%f",  val);
		this->Append(szBuf);
		return *this;
	}
protected:
	BOOL ReAllocBuffer(int nDeltaLen);		//重新分配内存

protected:
	char*	m_pBuffer;	//数据区
	int		m_nCurLen;	//当前使用长度
	int		m_nMaxLen;	//最大可用长度
	bool	m_bBigBuf;
};

bool operator == (CSmartBuffer& b1, CSmartBuffer& b2);

#endif // !defined(AFX_SMARTBUFFER_H__76947AB1_164A_4622_8880_CF5315B4DB62__INCLUDED_)
