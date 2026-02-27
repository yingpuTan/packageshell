   // InterSession.cpp: implementation of the CInterSession class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "InterSession.h"
#ifdef _USE_ZLIB
#include "zlib.h"
#endif

#include <AFXINET.H>

#include "HttpHandler.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CInterException::CInterException(DWORD dwErrorCode)
: m_dwErrorCode(dwErrorCode)
{
}

CInterException::~CInterException()
{

}

void ThrowInterException(int nCode)
{
	CInterException* pEx = new CInterException(nCode);
	throw pEx;
}

CInterSession::CInterSession(LPCTSTR pszAppName, int nMethod)
	: CInternetSession(pszAppName, 1, nMethod, NULL, NULL, INTERNET_FLAG_DONT_CACHE)
{
	m_dwSessionStatus = 0;
	m_bTerminate = FALSE;
}

CInterSession::~CInterSession()
{

}

long CInterSession::OnProgressChange(int nType, LONG lValue, BYTE* pszData)
{
	return 0;
}

BOOL CInterSession::OnReadStart(CHttpFile* pFile)
{
//	if(!m_strPrompt.IsEmpty())
//	{
//		if(AfxMessageBox(m_strPrompt, MB_YESNO | MB_ICONQUESTION) != IDYES)
//		{
//			return FALSE;
//		}
//	}
	long lBufferLen = 0;
	CString strTemp;
	if (pFile->QueryInfo(HTTP_QUERY_CONTENT_LENGTH, strTemp))
	{
		lBufferLen = _ttol(strTemp);
	}

	return TRUE;
}

void CInterSession::OnStatusCallback(DWORD dwContext, DWORD dwInternetStatus,
		LPVOID lpvStatusInfomration, DWORD dwStatusInformationLen)
{
	switch(dwInternetStatus)
	{
	case INTERNET_STATUS_RESOLVING_NAME:		
		break;
	case INTERNET_STATUS_NAME_RESOLVED:
		break;
	case INTERNET_STATUS_CONNECTING_TO_SERVER:
		break;
	case INTERNET_STATUS_CONNECTED_TO_SERVER:
		{
			m_dwSessionStatus |= INTER_STATUS_CONNECTED;
		}
		break;
	case INTERNET_STATUS_SENDING_REQUEST:
		break;
	case INTERNET_STATUS_REQUEST_SENT:
		break;
	case INTERNET_STATUS_RECEIVING_RESPONSE:
		break;
	case INTERNET_STATUS_RESPONSE_RECEIVED:
		{
			m_dwSessionStatus |= INTER_STATUS_RESPONSE;
		}
		break;
	case INTERNET_STATUS_CTL_RESPONSE_RECEIVED:
		break;
	case INTERNET_STATUS_PREFETCH:
		break;
	case INTERNET_STATUS_CLOSING_CONNECTION:
		break;
	case INTERNET_STATUS_CONNECTION_CLOSED:
		break;
	case INTERNET_STATUS_HANDLE_CREATED:
		break;
	case INTERNET_STATUS_HANDLE_CLOSING:
		break;
	case INTERNET_STATUS_REQUEST_COMPLETE:
		break;
	case INTERNET_STATUS_REDIRECT:
		break;
	case INTERNET_STATUS_INTERMEDIATE_RESPONSE:
		break;
	case INTERNET_STATUS_STATE_CHANGE:
		break;
	}
}

void CInterSession::SetHttpHandler(CHttpHandler* pHttpHandler)
{
	m_pHttpHandler = pHttpHandler;
}

void CInterSession::ResetTimeout()
{
	if(m_pHttpHandler)
	{
		m_pHttpHandler->ResetTimeout();
	}
}

void CInterSession::SetTimeout()
{
	m_bTerminate = TRUE;
	if(m_pHttpHandler)
	{
		m_pHttpHandler->SetTimeout();
	}	
}

#ifdef _USE_ZLIB

int WINAPI guncompress(Bytef *dest, uLongf *destLen, const Bytef *source, uLong sourceLen)
{
	if (NULL == dest || *destLen == 0)
	{
		uLong* ptail = (uLong*)(source + sourceLen);
		*destLen = *(--ptail);
		return Z_OK;
	}

	z_stream stream;
	int err;

	stream.next_in = (Bytef*)(source + 10);
	stream.avail_in = (uInt)sourceLen - 10 - sizeof(uLong) * 2;

    stream.next_out = dest;
    stream.avail_out = (uInt)*destLen;

    stream.zalloc = (alloc_func)0;
    stream.zfree = (free_func)0;
	stream.opaque = (voidpf)0;

    err = inflateInit2(&stream, -MAX_WBITS);
	if (err != Z_OK) return err;

	err = inflate(&stream, Z_FINISH);
	if (err != Z_STREAM_END)
	{
		deflateEnd(&stream);
		return err == Z_OK ? Z_BUF_ERROR : err;
	}
	
	*destLen = stream.total_out;
    err = inflateEnd(&stream);
    return err;
}

#endif

/*

*/
int GetResponseFromHttpServer(CInterSession* pSession,
		LPCTSTR pszURL, int nVerb, LPCTSTR pszRequestHeader,
		LPVOID lpOptional, DWORD dwOptionalLen,
		BYTE*& pszBuffer, LONG& lBufferLen)
{
	int nRetCode = 0;
	CHttpConnection* pServer = NULL;
	CHttpFile* pFile = NULL;
	pszBuffer = NULL;
	try
	{
		CString strServerName;
		CString strObject;
		INTERNET_PORT nPort;
		DWORD dwServiceType;
		if (!AfxParseURL(pszURL, dwServiceType, strServerName, strObject, nPort)
			|| (dwServiceType != AFX_INET_SERVICE_HTTP && dwServiceType != AFX_INET_SERVICE_HTTPS))
		{
			TRACE(_T("Error: can only use URLs beginning with http://\n"));
			ThrowInterException(INTER_ERROR_URL);
		}

		// enable status callback
		VERIFY(pSession->EnableStatusCallback(TRUE));

		pServer = pSession->GetHttpConnection(strServerName, nPort);

		DWORD dwFlags = INTERNET_FLAG_EXISTING_CONNECT;
		if (dwServiceType == AFX_INET_SERVICE_HTTPS)
		{
			 dwFlags	|= INTERNET_FLAG_SECURE
						|INTERNET_FLAG_IGNORE_CERT_CN_INVALID
						|INTERNET_FLAG_IGNORE_CERT_DATE_INVALID
						|INTERNET_FLAG_IGNORE_REDIRECT_TO_HTTPS
						|INTERNET_FLAG_IGNORE_REDIRECT_TO_HTTP;
			 
		}
		// only text/* type is accepted and no auto redirect
		pFile = pServer->OpenRequest(nVerb, strObject, NULL, 1, NULL, NULL, dwFlags);

		if (dwServiceType == AFX_INET_SERVICE_HTTPS)
		{
			pFile->QueryOption(INTERNET_OPTION_SECURITY_FLAGS, dwFlags);
			dwFlags |= SECURITY_FLAG_IGNORE_UNKNOWN_CA;
			pFile->SetOption(INTERNET_OPTION_SECURITY_FLAGS, dwFlags);
		}
		
		CString strHeader = _T("Accept-Encoding: gzip, deflate\r\n");
		strHeader += pszRequestHeader;
		pFile->SendRequest(strHeader, lpOptional, dwOptionalLen);

		DWORD dwRet;
		pFile->QueryInfoStatusCode(dwRet);

		while (dwRet == HTTP_STATUS_DENIED)
		{
			DWORD dwPrompt;
			dwPrompt = pFile->ErrorDlg(NULL, ERROR_INTERNET_INCORRECT_PASSWORD,
				FLAGS_ERROR_UI_FLAGS_GENERATE_DATA | FLAGS_ERROR_UI_FLAGS_CHANGE_OPTIONS, NULL);

			// if the user cancelled the dialog, bail out
			if (dwPrompt != ERROR_INTERNET_FORCE_RETRY)
			{
				TRACE(_T("Access denied: Invalid password\n"));
				ThrowInterException(INTER_ERROR_RETRY);
			}
			pFile->SendRequest();
			pFile->QueryInfoStatusCode(dwRet);
		}

		pSession->OnProgressChange(CInterSession::INTER_PROGRESS_SETLENGTH, 100, NULL);
		pSession->OnProgressChange(CInterSession::INTER_PROGRESS_SETLENGTH, 10, NULL);

		TRACE(_T("Status Code is %d\n"), dwRet);

		CString strTemp;
		if (pFile->QueryInfo(HTTP_QUERY_CONTENT_LENGTH, strTemp))
		{
			lBufferLen = _ttol(strTemp);
		}

		BOOL bGzip = FALSE;
		if (pFile->QueryInfo(HTTP_QUERY_CONTENT_ENCODING, strTemp))
		{
			if (strTemp.Find(_T("gzip")) != -1)
				bGzip = TRUE;
		}

		if (!pSession->OnReadStart(pFile))
			ThrowInterException(INTER_ERROR_HEADER);

		if (lBufferLen > 0)
		{
			pszBuffer = new BYTE[lBufferLen + 1];
		
			if (NULL == pszBuffer)
			{
				ThrowInterException(INTER_ERROR_NOMEMORY);
			}
			memset(pszBuffer, 0, lBufferLen + 1);
			pSession->OnProgressChange(CInterSession::INTER_PROGRESS_SETLENGTH, lBufferLen, NULL);

			BYTE* pStart = pszBuffer;
			LONG lRead = 0;
			LONG lReadThis = 0;
			while (( lReadThis = pFile->Read(pStart, min(4096, lBufferLen - lRead))) > 0)
			{
				lRead += lReadThis;
				pSession->OnProgressChange(CInterSession::INTER_PROGRESS_SETPOS, lRead, pStart);
				pStart = pszBuffer + lRead;
			}
		}
		else
		{
			BYTE szBuffer[4096];
			LONG lRead = 0;
			LONG lReadThis = 0;
			CString strBuffer;
			TCHAR* pBuffer;
			while (( lReadThis = pFile->Read(szBuffer, 4096)) > 0)
			{
				pBuffer = strBuffer.GetBuffer(lRead + lReadThis);
				memcpy(pBuffer + lRead, szBuffer, lReadThis);
				lRead += lReadThis;
				strBuffer.ReleaseBuffer(lRead);
				
				if (lReadThis == 4096)
					pSession->OnProgressChange(CInterSession::INTER_PROGRESS_SETLENGTH, lRead + lReadThis * 5, NULL);
				else
					pSession->OnProgressChange(CInterSession::INTER_PROGRESS_SETLENGTH, lRead, NULL);
				pSession->OnProgressChange(CInterSession::INTER_PROGRESS_SETPOS, lRead, szBuffer);
			}
			
			pszBuffer = new BYTE[lRead];
			memcpy(pszBuffer, strBuffer.GetBuffer(0), lRead);
			lBufferLen = lRead;

			pSession->OnProgressChange(CInterSession::INTER_PROGRESS_SETLENGTH, lBufferLen, NULL);
			pSession->OnProgressChange(CInterSession::INTER_PROGRESS_SETPOS, lRead, NULL);
		}
		pSession->OnProgressChange(CInterSession::INTER_PROGRESS_OVER, lBufferLen, pszBuffer);


#ifdef _USE_ZLIB
		if (bGzip)
		{
			BYTE* pDest = NULL;
			DWORD  uDest = 0;
			if (guncompress(NULL, &uDest, pszBuffer, lBufferLen) == Z_OK)
			{
				pDest = new BYTE[uDest];
				if (guncompress(pDest, &uDest, pszBuffer, lBufferLen) == Z_OK)
				{
					delete []pszBuffer;
					pszBuffer = pDest;
					lBufferLen = uDest;
				}
				else
				{
					delete []pDest;
					pDest = NULL;
				}
			}
			if (pszBuffer != pDest && pszBuffer != NULL)
			{
				pFile->Close();
				pServer->Close();
				delete []pszBuffer;
				pszBuffer = NULL;
				ThrowInterException(INTER_ERROR_UNCOMPRESS);
			}

		}
#endif
		pFile->Close();
		pServer->Close();
	}
	catch (CInternetException* pEx)
	{
		// catch errors from WinINet
		TCHAR szErr[1024];
		pEx->GetErrorMessage(szErr, 1024);
		TRACE(_T("Error: (%d)\n"), pEx->m_dwError);
		TRACE(_T("%s\n"), szErr);

		pSession->OnProgressChange(CInterSession::INTER_PROGRESS_ERROR, pEx->m_dwError, (BYTE*)szErr);

		pEx->Delete();
		nRetCode = -1;
	}
	catch (CInterException* pEx)
	{
		// catch things wrong with parameters, etc

		nRetCode = pEx->m_dwErrorCode;
		TRACE("Error: Exiting with CInterException(%d)\n", nRetCode);
		pEx->Delete();

		lBufferLen = 0;
		if (pszBuffer != NULL)
		{
			delete []pszBuffer;
			pszBuffer = NULL;
		}
	}

	if (pFile != NULL)
		delete pFile;
	if (pServer != NULL)
		delete pServer;
	pSession->Close();
	return nRetCode;
}
