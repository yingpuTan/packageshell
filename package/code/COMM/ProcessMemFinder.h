// ProcessMemFinder.h: interface for the CProcessMemFinder class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PROCESSMEMFINDER_H__DEF69EA8_A30D_4F50_AC28_19C298E3BC06__INCLUDED_)
#define AFX_PROCESSMEMFINDER_H__DEF69EA8_A30D_4F50_AC28_19C298E3BC06__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "stdafx.h"

class CProcessMemFinder  
{
public:
	void Init(HANDLE hProcess);
	virtual PBYTE Find(const PBYTE pFindContext,int nFindSize,PBYTE pStartPos = (PBYTE)0x00401000,PBYTE pEndPos = (PBYTE)0x00FFFFFF);
	CProcessMemFinder();
	CProcessMemFinder(HANDLE hProcess);
	virtual ~CProcessMemFinder();
protected:
	HANDLE	m_hProcess;		// ½ø³ÌµÄ¾ä±ú
};

#endif // !defined(AFX_PROCESSMEMFINDER_H__DEF69EA8_A30D_4F50_AC28_19C298E3BC06__INCLUDED_)
