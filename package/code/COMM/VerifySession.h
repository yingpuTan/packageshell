// VerifySession.h: interface for the CVerifySession class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_VERIFYSESSION_H__DFFAB0FF_9203_4123_BA51_288A9F8FDE03__INCLUDED_)
#define AFX_VERIFYSESSION_H__DFFAB0FF_9203_4123_BA51_288A9F8FDE03__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "..\..\COMM\InterSession.h"

struct Param
{
	WPARAM	m_wParam;
	LPARAM	m_lParam;

	Param(WPARAM wParam = 0, LPARAM lParam = 0)
		: m_wParam(wParam), m_lParam(lParam)
	{
	}
};

#define WM_VERIFYSESSION_NOTIFY		(WM_USER + 123)
class CVerifySession : public CInterSession  
{
public:
	CVerifySession(HWND hNotifyWnd);
	virtual ~CVerifySession();

	virtual void OnProgressChange(int nType, LONG lValue, BYTE* pszData);

protected:
	HWND	m_hNotifyWnd;
};


class CDownloadSession : public CInterSession
{
public:
	CDownloadSession();
	virtual BOOL OnReadStart(CHttpFile* pFile);

	CString	GetTick() const;
	CString GetFileName() const;
protected:
	CString	GetHeaderValue(CHttpFile* pFile, LPCTSTR lpszHeader);
protected:
	CString	m_strTick;
	CString m_strFileName;
};

#endif // !defined(AFX_VERIFYSESSION_H__DFFAB0FF_9203_4123_BA51_288A9F8FDE03__INCLUDED_)
