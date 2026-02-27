// PySearch.h: interface for the CPySearch class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PYSEARCH_H__1E9AD143_4E0D_4123_A164_F94C64DA3F26__INCLUDED_)
#define AFX_PYSEARCH_H__1E9AD143_4E0D_4123_A164_F94C64DA3F26__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <stdio.h>

#ifndef TCHAR
typedef char TCHAR;
#endif


struct GlossaryWordInfo
{
	char*	szBuffer;
	int		nWordSize;
	int 	nReturn;

	GlossaryWordInfo()
	{
		szBuffer = NULL;
		nWordSize = 0;	
		nReturn = 0;
	}
};

class CPySearch  
{
public:
	CPySearch(const char* lpszPath);
	virtual ~CPySearch();
	
	int  GetPYJC(const TCHAR* pBuffer, int nBufferSize, TCHAR* strReturn, long nMaxLen);

	static void FiltrateASCIIToSee(TCHAR* strTarget);
protected:
	bool CheckSpChar(char p);

	void Big52Gb(unsigned char *szBuffer, const int& nBuffer);
	bool     TryGetPyJC(char* &pBuffer, char* pPyjc, int& nNamePos, int& nPyPos, int nLeft);

	int  GetPyFirst(char* pBuffer);
	int  SearchSpWord(char* pBuffer);
	int  SearchBigValue(char* pBuffer);

//	void LoadMulPyList(LPCTSTR lpszPath);
//	void LoadCurrentGlossary(LPCTSTR lpszPath);

//	bool InsertMulPy(int nPos, MulPyjc* pInsert);
//	bool CompareInfo(MulPyjc* pInsert, MulPyjc* pComp);
	bool CompareDWORD(unsigned short dwInsert, unsigned short dwComp);


protected:	
	char*		m_pVoice;
//	MulPyjc*	m_pMulVoice;
	unsigned char*		pBIGTable;

	long		m_nMulSize;

};

#endif // !defined(AFX_PYSEARCH_H__1E9AD143_4E0D_4123_A164_F94C64DA3F26__INCLUDED_)
