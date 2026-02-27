// HttpSession2.cpp: implementation of the CHttpSession2 class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "HttpSession2.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


extern void WriteErrorData(const char* pszMessage, void* pData, int nLen, BOOL bTime = TRUE);
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
// CHttpRequest2
IMPLEMENT_DYNCREATE(CHttpRequest2, CObject)

CHttpRequest2::CHttpRequest2()
{
	m_pBody		= NULL;		// body

	m_pMethod	= NULL;		// GET, HEAD or POST
	m_pURL		= NULL;		// URL
	m_pVersion	= NULL;		// HTTP/1.1
	m_pArgs		= NULL;		// string after '?'

	m_uStatus	= 0;
	m_timeReq	= CTime::GetCurrentTime();
	m_dwExecute	= APP_NONE;
	m_nWebPort	= 80;
	m_nRefs		= 0;
	m_cbBody	= 0;
	m_cbRead	= 0;
	AddRef();
	m_reqStatus	= REQ_REQUEST;
}

CHttpRequest2::~CHttpRequest2()
{
	char* pRequest = NULL;
	POSITION pos = m_lsRequests.GetHeadPosition();
	while(pos)
	{
		pRequest = (char*)m_lsRequests.GetNext(pos);
		if (pRequest != NULL)
			delete []pRequest;
	}
	if (m_pBody != NULL)
	{
		delete []m_pBody;
		m_pBody = NULL;
	}
}

int	CHttpRequest2::AddRef()
{
	return InterlockedIncrement(&m_nRefs);
}

int	CHttpRequest2::Release()
{
	int nRet = InterlockedDecrement(&m_nRefs);
	if (nRet == 0)
		delete this;
	return nRet;
}

#define IS_BLANK(a)		((a) == _T(' ') || (a) == _T('\t'))
#define IS_NEWLINE(a)	((a) == _T('\r') || (a) == _T('\n'))
#define IS_BREAK(a)		(IS_BLANK(a) || IS_NEWLINE(a))
#define IS_END(a)		((a) == _T('\0'))

CHttpRequest2::REQSTATUS CHttpRequest2::ParseRequest(char* pszData, int cbData)
{
	CSingleLock lock(&m_csParse);
	lock.Lock();
	int nCatchPos = 0;
#ifndef _DEBUG
	try
	{
#endif
	m_lsRequests.AddTail(pszData);

	nCatchPos = 1;
	char* pSrc = pszData;
	char* pToken = NULL;
	int nLength = cbData;

	nCatchPos = 2;
	while(nLength > 0 && ParseHeader(pSrc, nLength))
		nLength = cbData - (pSrc - pszData);
	nCatchPos = 3;
#ifndef _DEBUG
	}
	catch (...)
	{
		CString strText;
		strText.Format("CHttpRequest2::ParseRequest catch = %d ", nCatchPos);
		WriteErrorData(strText, NULL, 0);
	}
#endif
	lock.Unlock();
	return m_reqStatus;
}

TCHAR* CHttpRequest2::GotoNextLine(TCHAR*& S, bool bSkipRest)
{
	if (bSkipRest)
	{
		while(*S != _T('\n') && *S != _T('\0'))
			++S;
	}
	return (*S == _T('\0')) ? NULL : ++ S;
}

BOOL CHttpRequest2::ParseHeader(TCHAR*& pSrc, int nLength)
{
	BOOL bRet = TRUE;
	TCHAR cBreak;
	TCHAR* pStart = pSrc;
	int nCatchPos = 0;
#ifndef _DEBUG
	try
	{
#endif
	switch(m_reqStatus)
	{
	case REQ_REQUEST:
		{
			m_pMethod	= GetToken(pSrc, _T(' '), cBreak);
			m_pURL		= ParseURL(pSrc, nLength - (pSrc - pStart));
			m_pVersion	= GetToken(pSrc, _T(' '), cBreak);
			GotoNextLine(pSrc, cBreak != _T('\n'));
			nCatchPos = 1;
#ifdef _WEB_SERVER
			if (m_pArgs != NULL)
				ParsePostBody(m_pArgs, _tcslen(m_pArgs));
#endif
			if (m_pURL != NULL && m_pURL[0] != _T('\0'))
				m_reqStatus = REQ_HEADER;
			else
			{
				bRet = FALSE;
				m_reqStatus = REQ_ERROR;
			}
		}
		break;
	case REQ_HEADER:
		{
			char* pKey		= NULL;
			char* pValue	= NULL;
			do{
				pKey	= GetToken(pSrc, _T(':'), cBreak);
				nCatchPos = 2;
				pValue	= GetToken(pSrc, _T('\n'), cBreak);
				if (pKey != NULL && pValue != NULL)
				{
					m_mapHeaders.SetAt(pKey, pValue);
					nCatchPos = 3;
					GotoNextLine(pSrc, cBreak != _T('\n'));
					
				}
				else if (pKey == NULL && pValue == NULL)
				{
					nCatchPos = 4;
					GotoNextLine(pSrc, true);
					break;
				}
				else
				{
					GotoNextLine(pSrc, cBreak != _T('\n'));
				}
			}while(cBreak != _T('\0'));

			nCatchPos = 5;
			if (HasBody())
				m_reqStatus = REQ_BODY;
			else
				m_reqStatus = REQ_DONE;
			nCatchPos = 6;
		}
		break;
	case REQ_BODY:
		nCatchPos = 7;
		bRet = HandleBody(pSrc, nLength);
		break;
	case REQ_DONE:
		if(nLength > 16 && m_cbBody <= 0)
		{
			m_cbBody = nLength;
			if (m_cbBody != 0)
			{
				m_pBody = new char[m_cbBody];
				AddRef();
			}

			bRet = HandleBody(pSrc, nLength);
			break;
		}
	default:
		bRet = FALSE;
		break;
	}
#ifndef _DEBUG
	}
	catch(...)
	{
		CString strText;
		strText.Format("CHttpRequest2::ParseHeader catch = %d ", nCatchPos);
		WriteErrorData(strText, NULL, 0);
		bRet = FALSE;
		m_reqStatus = REQ_ERROR;
	}
#endif
	return bRet;
}

static int HexCharToNumber(char c)
{
	return c >= 'A' ? c - 'A' + 10 : c - '0';
}

// Decode URL and seperate args
TCHAR* CHttpRequest2::ParseURL(TCHAR*& pSrc, int nLength)
{
	TCHAR* pEnd = pSrc + nLength;
	while (IS_BLANK(*pSrc))
	{
		++ pSrc;
		-- nLength;
	}
	if (IS_NEWLINE(*pSrc) || IS_END(*pSrc))
		return NULL;

	TCHAR* pURL = pSrc;

	for(int i = 0; pSrc < pEnd && !IS_BLANK(*pSrc) && !IS_NEWLINE(*pSrc) && !IS_END(*pSrc); ++i, ++pSrc)
	{
		switch(*pSrc)
		{
		case _T('+'):
			pURL[i] = _T(' ');
			break;
		case _T('?'):
			pURL[i] = _T('\0');
			m_pArgs = pURL + i + 1;
			m_dwExecute = APP_EXECUTE;
			break;
		case _T('%'):
			if (*(pSrc + 1) == _T('%'))
			{
				pURL[i] = *pSrc++;
			}
			else if (pSrc + 2 < pEnd)
			{
				int n1 = HexCharToNumber(*(++pSrc));
				int n2 = HexCharToNumber(*(++pSrc));
				pURL[i] = (char)((n1<< 4) | n2);
			}
			else
				pSrc = pEnd;
			break;
		default:
			if (m_pArgs == NULL && *pSrc >= 'A' && *pSrc <= 'Z')
				pURL[i] = *pSrc + 0x20;
			else
				pURL[i] = *pSrc;
			break;
		}
	}
	pURL[i] = _T('\0');
	*pSrc++ = _T('\0');
	return pURL;
}

TCHAR* CHttpRequest2::GetToken(TCHAR*& S, TCHAR C, TCHAR& cBreak)
{
	cBreak = _T('\0');
	// is not a valid string
	while (IS_BLANK(*S))
		++S;
	if (IS_NEWLINE(*S) || IS_END(*S))
	{
		cBreak = *S;
		return NULL;
	}

	TCHAR* pBlank = NULL;
	TCHAR* tok = S;
	while (*S != C && *S != _T('\0') && !IS_NEWLINE(*S))
	{
		if (*S >= 'A' && *S <= 'Z')
			*S += 0x20; // 'a' - 'A' = 0x20
		else if (IS_BLANK(*S) && pBlank != NULL)
			pBlank = S;
		else
			pBlank = NULL;
		++S;
	}
	if (*S != _T('\0'))
	{
		cBreak = *S;
		if (pBlank != NULL)
		{
			*pBlank = _T('\0');
			++ S;
		}
		else
			*S++ = _T('\0');
	}
	return tok;
}


CString CHttpRequest2::GetHeaderValue(CString strName)
{
	CString strValue;
	strName.MakeLower();
	m_mapHeaders.Lookup(strName, strValue);
	return strValue;
}


BOOL CHttpRequest2::HasBody()
{
	CString strValue = GetHeaderValue(_T("Content-Length"));
	if ( !strValue.IsEmpty() )
	{
		m_cbBody = atoi( strValue );
		if (m_cbBody != 0)
		{
			m_pBody = new char[m_cbBody];
			AddRef();
		}
	}
	return m_cbBody != 0;
}


BOOL CHttpRequest2::HandleBody(TCHAR*& pSrc, int nLength)
{
	memcpy(m_pBody + m_cbRead, pSrc, nLength);
	m_cbRead += nLength;
	pSrc += nLength;
	if (m_cbBody == m_cbRead)	// read over
	{
#ifdef _DEBUG
		FILE* fp = fopen(_T("g:\\work\\webserver\\log.dat"), _T("wb"));
		if (fp != NULL)
		{
			fwrite(m_pBody, m_cbBody, 1, fp);
			fclose(fp);
		}
#endif
		CString strContentType = GetHeaderValue(_T("Content-Type"));
		if (strContentType.Compare(_T("application/x-www-form-urlencoded")) == 0)
		{
			TCHAR* pStart = m_pBody;
			ParsePostBody(pStart, m_cbBody);
			// 数据都已经存到m_mapParams中，不需要m_pBody对象了。
			delete []m_pBody;
			m_pBody	= NULL;
			m_cbBody = 0;
			m_cbRead = 0;
		}
		else// if (strContentType.Find(_T("multipart/form-data")) != -1)
		{
			// 暂时不支持
//			return FALSE;
		}
		Release();
		m_reqStatus = REQ_DONE;
	}			
	return 0;
}

void CHttpRequest2::ParsePostBody(TCHAR*& pSrc, int nLength)
{
	TCHAR* pEnd = pSrc + nLength;
	TCHAR* key = pSrc;
	TCHAR* value = NULL;
	TCHAR* pDest = pSrc;
	for (int i = 0; pSrc < pEnd; ++ i, ++ pSrc)
	{
		switch(*pSrc)
		{
		case _T('='):
			pDest[i] = _T('\0');
			value = pDest + i + 1;
			break;	
		case _T('&'):
		case _T('\r'):
		case _T('\n'):
			pDest[i] = _T('\0');
			if (value != NULL)
				m_mapParams.SetAt(key, value);
			key = pDest + i + 1;
			value = NULL;
			break;
		case _T('+'):
			pDest[i] = _T(' ');
			break;
		case _T('%'):
			if(*(pSrc+ 1) == '%')
			{
				pDest[i] = *pSrc++;
			}
			else if(pSrc + 2 < pEnd)
			{
				int n1 = HexCharToNumber(*(++pSrc));
				int n2 = HexCharToNumber(*(++pSrc));
				pDest[i] = (char)((n1<< 4) | n2);
			}
			else
				pSrc = pEnd;
			break;
		default:
			if (value == NULL && *pSrc >= 'A' && *pSrc <= 'Z')
				pDest[i] = *pSrc + 0x20;
			else
				pDest[i] = *pSrc;
			break;
		}
	}
	if (value != NULL)
	{
		if (pDest + i != pSrc)
		{
			pDest[i] = _T('\0');
			m_mapParams.SetAt(key, value);
		}
		else
		{
			CString strValue(value, pSrc - value);
			m_mapParams.SetAt(key, strValue);
		}
	}
	m_dwExecute = APP_EXECUTE;
}
////////////////////////////////////////////////////////////////////////
// CHttpSession2
CHttpSession2::CHttpSession2(CWnd *pParentWnd, CommuData* pmuData, BOOL bListen, int nOpenMode)
			: CListenSessionNotify(pParentWnd, pmuData, bListen, nOpenMode)
{
	m_pRequest	= NULL;
}

CHttpSession2::~CHttpSession2()
{
	if(m_pRequest != NULL)
	{
		if(m_pRequest->Release() != 0)
			delete m_pRequest;

		m_pRequest = NULL;
	}
}

CListenSessionNotify* CHttpSession2::ConstructSession()
{
	return new CHttpSession2(m_pParentWnd, NULL, FALSE, m_nOpenMode);
}

BOOL CHttpSession2::IsValidUser(const char* pszData, int cbData)
{
	OnReceivedData(pszData, cbData);
	return TRUE;
}

BOOL CHttpSession2::IsKeepOpen()
{
	if (m_pRequest != NULL)
	{
		CString strValue = m_pRequest->GetHeaderValue("Keep-Open");
		return !strValue.IsEmpty();
	}
	return FALSE;
}

void CHttpSession2::OnReceivedData(const char* pszData, int cbData)
{
	if (pszData == NULL || cbData == 0)
		return;

	if (pszData != NULL && cbData != 0)
	{
		CReceivedDataInfo rdInfo;
		rdInfo.m_pSession = this;
		rdInfo.m_pData = pszData;
		rdInfo.m_lLength = cbData;
		m_pParentWnd->SendMessage(WM_LISTENSESSIONNOTIFY,
			SESSION_RECEIVE, (LPARAM)&rdInfo);
	}

}

int CHttpSession2::ParseRequest(char* pszData, int cbData)
{
	if (pszData == NULL || cbData == 0)
		return FALSE;

	if ( m_pRequest == NULL )
	{
		// new request....
		m_pRequest = new CHttpRequest2;
		m_pRequest->m_strPeerAddress = GetSessionName(LS_PEERNAME);
	}
	else
		m_pRequest->AddRef();

	CHttpRequest2::REQSTATUS reqStatus = m_pRequest->ParseRequest(pszData, cbData);
	if( reqStatus == CHttpRequest2::REQ_DONE)
//		&& _tcsncmp(m_pRequest->m_pMethod, _T("get"), 4) == 0)
	{	
		return 1;
	}
	else if (reqStatus == CHttpRequest2::REQ_BODY)
		return 0;
	// 暂时不对post/head做处理
	return -1;
}

void CHttpSession2::ReleaseRequest()
{
	if (m_pRequest != NULL)
	{
		if (m_pRequest->Release() == 0)
			m_pRequest = NULL;
	}
}
