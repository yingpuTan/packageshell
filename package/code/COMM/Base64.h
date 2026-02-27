// Base64.h: interface for the CBase64 class.
// Author: Wes Clyburn (clyburnw@enmu.edu)
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_BASE64_H__FD6A25D1_EE0E_11D1_870E_444553540001__INCLUDED_)
#define AFX_BASE64_H__FD6A25D1_EE0E_11D1_870E_444553540001__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

// CBase64
// An encoding agent that handles Base64
//
class CBase64
{
public:
	CBase64(bool bAutoReleaseBuffer = true);
	virtual ~CBase64();

// Override the base class mandatory functions
	virtual BYTE* Decode( LPCTSTR szDecoding, int nLen, int& retLen );
	virtual CString Decode( CString& strDecode );
	
	virtual CString Encode( BYTE* szEncoding, int nSize );
	virtual CString Encode( CString& strEncoding );
	
	virtual GetEncodeAlphabet(int nIndex)
		{ return m_sBase64Alphabet[nIndex]; }
	virtual GetDecodeAlphabet(int nIndex)
		{ return m_sBase64Decode[nIndex]; }
	virtual GetPadding()
		{ return base64_pad; }

protected:
	static BYTE m_sBase64Alphabet[];
	static char m_sBase64Decode[];
	static char base64_pad;
	
private:
	BYTE*	m_pDecodeBuffer;
	bool	m_bAutoReleaseBuffer;
};

class CBase64Ex : public CBase64
{
public:
	CBase64Ex();
	virtual ~CBase64Ex();

	virtual GetEncodeAlphabet(int nIndex)
		{ return m_sBase64Alphabet[nIndex]; }
	virtual GetDecodeAlphabet(int nIndex)
		{ return m_sBase64Decode[nIndex]; }
	virtual GetPadding()
		{ return base64_pad; }

protected:
	static BYTE m_sBase64Alphabet[];
	static char m_sBase64Decode[];
	static char base64_pad;
	
private:
};


#endif // !defined(AFX_BASE64_H__FD6A25D1_EE0E_11D1_870E_444553540001__INCLUDED_)
