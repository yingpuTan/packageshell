// HttpHandler.cpp: implementation of the CHttpHandler class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "HttpHandler.h"
#include "InterSession.h"
#ifdef _USE_ZLIB
#include "zlib.h"
#endif

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

extern void ThrowInterException(int nCode);

//////////////////////////////////////////////////////////////////////
// class CHttpHandler
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CHttpHandler::CHttpHandler()
{
	m_lpOptional = NULL;
	m_dwOptionalLen	= 0;

	m_pSession	= NULL;
	m_pHttpFile	= NULL;
	m_pszBuffer = NULL;
	m_lBufferLen	= 0;
	m_pConnection	= NULL;

	m_dwTimeOut	= TIMEOUTTICK;
	m_dwErrorCode = 0;

	m_hThread = NULL;

	m_dwLastAliveTime = 0;
}

CHttpHandler::~CHttpHandler()
{
	Release();
}

void CHttpHandler::Release()
{
	CloseConnection();
	if (m_pszBuffer != NULL)
	{
		delete []m_pszBuffer;
		m_pszBuffer = NULL;
	}
	m_lBufferLen = 0;

	if (m_lpOptional != NULL)
	{
		delete []m_lpOptional;
		m_lpOptional = NULL;
	}
	m_dwOptionalLen = 0;
	m_strRequestHeader.Empty();
}

void CHttpHandler::CloseConnection()
{
	if (m_pHttpFile != NULL)
	{
		m_pHttpFile->Close();
		delete m_pHttpFile;
		m_pHttpFile = NULL;
		
	}
	if (m_pConnection != NULL)
	{
		m_pConnection->Close();
		delete m_pConnection;
		m_pConnection = NULL;
		
	}
}

int CHttpHandler::OpenURL(CInterSession* pSession,
		LPCTSTR pszURL, int nVerb, LPCTSTR pszRequestHeader,
		LPVOID lpOptional, DWORD dwOptionalLen, BOOL bAynsc)
{
	if (m_hThread != NULL)
		return -1;

	int nRetCode = 0;

	CString strServerName;
	CString strObject;
	INTERNET_PORT nPort;
	DWORD dwServiceType;
	try
	{
		if (!AfxParseURL(pszURL, dwServiceType, strServerName, strObject, nPort) ||
			(dwServiceType != AFX_INET_SERVICE_HTTP && dwServiceType != AFX_INET_SERVICE_HTTPS))
		{
			TRACE(_T("Error: can only use URLs beginning with http://\n"));
			ThrowInterException(0);
		}

		m_pSession	= pSession;
		m_strRequestHeader = pszRequestHeader;
		// enable status callback
		VERIFY(m_pSession->EnableStatusCallback(TRUE));
		m_pSession->SetHttpHandler(this);

		m_pConnection = m_pSession->GetHttpConnection(strServerName, nPort);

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
		m_pHttpFile = m_pConnection->OpenRequest(nVerb, strObject, NULL, 1, NULL, NULL, dwFlags);

		if (dwServiceType == AFX_INET_SERVICE_HTTPS)
		{
			m_pHttpFile->QueryOption(INTERNET_OPTION_SECURITY_FLAGS, dwFlags);
			dwFlags |= SECURITY_FLAG_IGNORE_UNKNOWN_CA;
			m_pHttpFile->SetOption(INTERNET_OPTION_SECURITY_FLAGS, dwFlags);
		}


		m_dwOptionalLen = dwOptionalLen;
		m_lpOptional = new BYTE[m_dwOptionalLen];
		memcpy(m_lpOptional, lpOptional, m_dwOptionalLen);
	}
	catch (CInternetException* pEx)
	{
		// catch errors from WinINet
		TCHAR szErr[1024];
		pEx->GetErrorMessage(szErr, 1024);
		TRACE(_T("Error: (%d)\n"), pEx->m_dwError);
		TRACE(_T("%s\n"), szErr);

		if(m_pSession)
			m_pSession->OnProgressChange(CInterSession::INTER_PROGRESS_ERROR, pEx->m_dwError, (BYTE*)szErr);

		pEx->Delete();
		nRetCode = -1;
		Release();
	}
	catch (CInterException* pEx)
	{
		// catch things wrong with parameters, etc

		nRetCode = pEx->m_dwErrorCode;
		TRACE("Error: Exiting with CInterException(%d)\n", nRetCode);
		pEx->Delete();
		Release();
	}
	DWORD dwThreadId = 0;
	m_hThread = ::CreateThread(NULL, 0,	(LPTHREAD_START_ROUTINE)ThreadOpenURLProc, (void*)this,	0, &dwThreadId);

	BOOL bTimeOut = FALSE;
	if (bAynsc)
	{
		m_dwLastAliveTime = GetTickCount();
		MSG msg;
		int nRet = 0;
		
		do
		{ 
			if (PeekMessage( &msg, NULL, 0, 0, PM_REMOVE ))
			{
				TranslateMessage(&msg); 
				DispatchMessage(&msg); 
			}
			if (::WaitForSingleObject(m_hThread, 10) == WAIT_OBJECT_0)
				break;
			if (m_dwLastAliveTime != 0 && GetTickCount() - m_dwLastAliveTime > m_dwTimeOut)
			{
				::TerminateThread(m_hThread, 0);
				
				Release();
				m_pSession->Close();
				m_dwLastAliveTime = 0;
				bTimeOut = TRUE;
			}
		}while(TRUE);			
	}
	else
	{
		if ( WaitForSingleObject ( m_hThread, m_dwTimeOut ) == WAIT_TIMEOUT )
		{
			Release();
			m_pSession->Close();
			WaitForSingleObject (m_hThread, INFINITE );
			bTimeOut = TRUE;
		}
		else
		{
			GetExitCodeThread(m_hThread, (DWORD*)&nRetCode);
		}
	}
	::CloseHandle(m_hThread);


	if (bTimeOut && pSession != NULL)
	{	
		nRetCode = -1;
		if(pSession->m_bTerminate)
		{
			pSession->OnProgressChange(CInterSession::INTER_PROGRESS_ERROR, INTER_ERROR_TIMEOUT,(BYTE*) _T("任务被中止"));
		}
		else
		{
			pSession->OnProgressChange(CInterSession::INTER_PROGRESS_ERROR, INTER_ERROR_TIMEOUT,(BYTE*) _T("连接服务器超时"));
		}
	}
	m_hThread = NULL;

	return nRetCode;
}

#ifdef _USE_ZLIB
extern int WINAPI guncompress(Bytef *dest, uLongf *destLen, const Bytef *source, uLong sourceLen);
#endif

long CHttpHandler::ThreadOpenURLProc(LPVOID lpVoid)
{
	CHttpHandler* pHandler = (CHttpHandler*)lpVoid;
	return pHandler->OpenURLProc();	
}

long CHttpHandler::OpenURLProc()
{
	int nRetCode = 0;

	try
	{
#ifdef _USE_ZLIB
		CString strHeader = _T("Accept: */*\r\nAccept-Language: zh-cn\r\nAccept-Encoding: gzip, deflate\r\nUser-Agent: Mozilla/4.0 (compatible; MSIE 6.0; Windows NT 5.1; SV1; .NET CLR 2.0.50727; .NET CLR 3.0.04506.648; .NET CLR 3.5.21022)\r\n");
#else
		CString strHeader = _T("Accept: */*\r\nAccept-Language: zh-cn\r\nUser-Agent: Mozilla/4.0 (compatible; MSIE 6.0; Windows NT 5.1; SV1; .NET CLR 2.0.50727; .NET CLR 3.0.04506.648; .NET CLR 3.5.21022)\r\n");
#endif
		strHeader += m_strRequestHeader;
		m_pHttpFile->SendRequest(strHeader, m_lpOptional, m_dwOptionalLen);

		DWORD dwRet;
		m_pHttpFile->QueryInfoStatusCode(dwRet);

		while (dwRet == HTTP_STATUS_DENIED)
		{
			DWORD dwPrompt;
			dwPrompt = m_pHttpFile->ErrorDlg(NULL, ERROR_INTERNET_INCORRECT_PASSWORD,
				FLAGS_ERROR_UI_FLAGS_GENERATE_DATA | FLAGS_ERROR_UI_FLAGS_CHANGE_OPTIONS, NULL);

			// if the user cancelled the dialog, bail out
			if (dwPrompt != ERROR_INTERNET_FORCE_RETRY)
			{
				TRACE(_T("Access denied: Invalid password\n"));
				ThrowInterException(INTER_ERROR_RETRY);
			}
			m_pHttpFile->SendRequest();
			m_pHttpFile->QueryInfoStatusCode(dwRet);
		}

		m_pSession->OnProgressChange(CInterSession::INTER_PROGRESS_SETLENGTH, 100, NULL);
		m_pSession->OnProgressChange(CInterSession::INTER_PROGRESS_SETLENGTH, 10, NULL);

		TRACE(_T("Status Code is %d\n"), dwRet);

		if (dwRet != HTTP_STATUS_OK)
			ThrowInterException(dwRet);

		CString strTemp;
		if (m_pHttpFile->QueryInfo(HTTP_QUERY_CONTENT_LENGTH, strTemp))
		{
			m_lBufferLen = _ttol(strTemp);
		}
#ifdef _USE_ZLIB
		BOOL bGzip = FALSE;
		if (m_pHttpFile->QueryInfo(HTTP_QUERY_CONTENT_ENCODING, strTemp))
		{
			if (strTemp.Find(_T("gzip")) != -1)
				bGzip = TRUE;
		}
#endif

		if (m_pSession && !m_pSession->OnReadStart(m_pHttpFile))
			ThrowInterException(INTER_ERROR_HEADER);

		if (m_lBufferLen > 0)
		{
			if(m_pszBuffer)
			{
				delete[] m_pszBuffer;
				m_pszBuffer = NULL;
			}
			m_pszBuffer = new BYTE[m_lBufferLen + 1];
		
			if (NULL == m_pszBuffer)
			{
				ThrowInterException(INTER_ERROR_NOMEMORY);
			}
			memset(m_pszBuffer, 0, m_lBufferLen + 1);
			m_pSession->OnProgressChange(CInterSession::INTER_PROGRESS_SETLENGTH, m_lBufferLen, NULL);

			BYTE* pStart = m_pszBuffer;
			LONG lRead = 0;
			LONG lReadThis = 0;
			while (( lReadThis = m_pHttpFile->Read(pStart, min(4096, m_lBufferLen - lRead))) > 0)
			{
				lRead += lReadThis;
				m_pSession->OnProgressChange(CInterSession::INTER_PROGRESS_SETPOS, lRead, pStart);
				pStart = m_pszBuffer + lRead;
			}
		}
		else
		{
			BYTE szBuffer[4096];
			LONG lRead = 0;
			LONG lReadThis = 0;
			CString strBuffer;
			TCHAR* pBuffer;
			while (( lReadThis = m_pHttpFile->Read(szBuffer, 4096)) > 0)
			{
				pBuffer = strBuffer.GetBuffer(lRead + lReadThis);
				memcpy(pBuffer + lRead, szBuffer, lReadThis);
				lRead += lReadThis;
				strBuffer.ReleaseBuffer(lRead);
				
				if (lReadThis == 4096)
				{
					m_pSession->OnProgressChange(CInterSession::INTER_PROGRESS_SETLENGTH, lRead + lReadThis * 5, NULL);
				}
				else
				{
					m_pSession->OnProgressChange(CInterSession::INTER_PROGRESS_SETLENGTH, lRead, NULL);
				}
				m_pSession->OnProgressChange(CInterSession::INTER_PROGRESS_SETPOS, lRead, szBuffer);
			}
			
			if(m_pszBuffer)
			{
				delete[] m_pszBuffer;
				m_pszBuffer = NULL;
			}
			m_pszBuffer = new BYTE[lRead];
			memcpy(m_pszBuffer, strBuffer.GetBuffer(0), lRead);
			m_lBufferLen = lRead;

			m_pSession->OnProgressChange(CInterSession::INTER_PROGRESS_SETLENGTH, m_lBufferLen, NULL);
			m_pSession->OnProgressChange(CInterSession::INTER_PROGRESS_SETPOS, lRead, NULL);
		}
//		m_pSession->OnProgressChange(CInterSession::INTER_PROGRESS_OVER, m_lBufferLen, m_pszBuffer);

#ifdef _USE_ZLIB
		if (bGzip)
		{
			BYTE* pDest = NULL;
			DWORD  uDest = 0;
			if (guncompress(NULL, &uDest, m_pszBuffer, m_lBufferLen) == Z_OK)
			{
				pDest = new BYTE[uDest];
				if (guncompress(pDest, &uDest, m_pszBuffer, m_lBufferLen) == Z_OK)
				{
					delete []m_pszBuffer;
					m_pszBuffer = pDest;
					m_lBufferLen = uDest;
				}
				else
				{
					delete []pDest;
					pDest = NULL;
				}
			}
			if (m_pszBuffer != pDest && m_pszBuffer != NULL)
			{
				m_pHttpFile->Close();
				m_pConnection->Close();
				delete []m_pszBuffer;
				m_pszBuffer = NULL;
				ThrowInterException(INTER_ERROR_UNCOMPRESS);
			}
		}
#endif
		CloseConnection();
	}
	catch (CInternetException* pEx)
	{
		// catch errors from WinINet
		TCHAR szErr[1024];
		pEx->GetErrorMessage(szErr, 1024);
		TRACE(_T("Error: (%d)\n"), pEx->m_dwError);
		TRACE(_T("%s\n"), szErr);

		//测试代码
//		::TerminateThread(m_hThread, 0);
//		return -1;

//		if(m_pSession)
//			m_pSession->OnProgressChange(CInterSession::INTER_PROGRESS_ERROR, pEx->m_dwError, (BYTE*)szErr);

		pEx->Delete();
		nRetCode = -1;
		Release();
	}
	catch (CInterException* pEx)
	{
		// catch things wrong with parameters, etc

		nRetCode = pEx->m_dwErrorCode;
		TRACE("Error: Exiting with CInterException(%d)\n", nRetCode);
		pEx->Delete();
		Release();
	}
	m_pSession->OnProgressChange(CInterSession::INTER_PROGRESS_OVER, m_lBufferLen, m_pszBuffer);
	return nRetCode;
}


void CHttpHandler::ResetTimeout()
{
	m_dwLastAliveTime = GetTickCount();
}

void CHttpHandler::SetTimeout()
{
	m_dwLastAliveTime = GetTickCount() - m_dwTimeOut;
}