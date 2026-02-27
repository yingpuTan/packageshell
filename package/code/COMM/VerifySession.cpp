// VerifySession.cpp: implementation of the CVerifySession class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "VerifySession.h"
#include "hexin.h"
#include <WinInet.h>

#pragma comment (lib, "wininet.lib")

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CVerifySession::CVerifySession(HWND hNotifyWnd)
	: m_hNotifyWnd(hNotifyWnd), CInterSession(_T("Verify Session"), PRE_CONFIG_INTERNET_ACCESS)
{
	
}

CVerifySession::~CVerifySession()
{

}

void CVerifySession::OnProgressChange(int nType, LONG lValue, BYTE* pszData)
{
	if (m_hNotifyWnd != NULL && ::IsWindow(m_hNotifyWnd))
	{
		Param p;
		p.m_wParam = (WPARAM)lValue;
		p.m_lParam = (LPARAM)pszData;
		::SendMessage(m_hNotifyWnd, WM_VERIFYSESSION_NOTIFY, (WPARAM)nType, (LPARAM)&p);
	}
}


CDownloadSession::CDownloadSession()
	:CInterSession(_T("Header Session"), PRE_CONFIG_INTERNET_ACCESS)
{
	
}

BOOL CDownloadSession::OnReadStart(CHttpFile* pFile)
{
	m_strTick = GetHeaderValue(pFile, "Download-Tick");
	m_strFileName = GetHeaderValue(pFile, "FileName");
	return TRUE;
}

CString CDownloadSession::GetTick() const
{
	return m_strTick;
}

CString CDownloadSession::GetFileName() const
{
	return m_strFileName;
}

CString	CDownloadSession::GetHeaderValue(CHttpFile* pFile, LPCTSTR lpszHeader)
{
	CString strReturn;;
	char buffer[256];
	DWORD len = 256;
	DWORD index = 0;

	strcpy(buffer, lpszHeader);
	
	if (!HttpQueryInfo(*pFile, HTTP_QUERY_CUSTOM, buffer, &len, &index))
	{
		if (GetLastError() == ERROR_INSUFFICIENT_BUFFER)
		{
			char *newbuf = new char[len+1];
			strcpy(newbuf, lpszHeader);
			if (HttpQueryInfo(*pFile, HTTP_QUERY_CUSTOM, newbuf, &len, &index))
			{
				strReturn = newbuf;
			}
			delete [] newbuf;
		}
	}
	else
		strReturn = buffer;
	return strReturn;
}