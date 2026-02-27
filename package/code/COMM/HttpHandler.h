// HttpHandler.h: interface for the CHttpHandler class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_HTTPHANDLER_H__09845E4A_7C64_4681_A179_B71E574CF31C__INCLUDED_)
#define AFX_HTTPHANDLER_H__09845E4A_7C64_4681_A179_B71E574CF31C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <afxmt.h>

#ifndef ERROR_INTERNET_SEC_CERT_REV_FAILED
#define ERROR_INTERNET_SEC_CERT_REV_FAILED (INTERNET_ERROR_BASE + 57)
#endif

#define TIMEOUTTICK  10000

class CInterSession;
class CHttpFile;
class CHttpConnection;
class CHttpHandler  
{
public:
	CHttpHandler();
	virtual ~CHttpHandler();
	
	int		OpenURL(CInterSession* pSession,
		LPCTSTR pszURL, int nVerb, LPCTSTR pszRequestHeader,
		LPVOID lpOptional, DWORD dwOptionalLen, BOOL bAynsc = FALSE);
	void	CloseConnection();
	
	
	LONG	GetReturnBuffer(BYTE*& pszBuffer) {pszBuffer = m_pszBuffer; return m_lBufferLen;}
	
	void	DetachBuffer() { m_pszBuffer = NULL; m_lBufferLen = 0;}
	
	void	SetTimeout();
	void	ResetTimeout();
	
	DWORD	m_dwLastAliveTime;
protected:
	void	Release();
	static	long WINAPI ThreadOpenURLProc(LPVOID lpVoid);
	long	OpenURLProc();
protected:
	BYTE*				m_lpOptional;
	DWORD				m_dwOptionalLen;
	CString				m_strRequestHeader;
	
	HANDLE				m_hThread;
	
	DWORD				m_dwTimeOut;
	
	DWORD				m_dwErrorCode;
	
	CInterSession*		m_pSession;
	CHttpFile*			m_pHttpFile;
	CHttpConnection*	m_pConnection;
	
	BYTE*				m_pszBuffer;
	long				m_lBufferLen;
	
	CMutex				m_mtxFile;
};

/*
template<unsigned long Grow = 4096>
class ExtendBuffer
{
public:
	ExtendBuffer()
	{
		m_uMemLength = m_uDataLength = 0;
		m_pData = NULL;
	}
	~ExtendBuffer()
	{
		Release();
	}

	void	Append(const void* pData, const unsigned long uLen)
	{
		FixLength(m_uDataLength + uLen);
		memcpy((BYTE*)m_pData + m_uDataLength, pData, uLen);
		m_uDataLength += uLen;
	}

	void*	GetBuffer() const
	{
		return m_pData;
	}
	long	GetDataLength() const
	{
		return m_uDataLength;
	}

	void	Attach(const void* pData, const unsigned long uLen)
	{
		Release();
		m_uMemLength = m_uDataLength = uLen;
		m_pData = pData;
	}

	void*	Detach()
	{
		void* pData = m_pData;
		m_pData = NULL;
		m_uMemLength = m_uDataLength = 0;
		return pData;
	}

	void	Release()
	{
		if (m_pData != NULL)
		{
			delete []m_pData;
			m_pData = NULL;
		}
		m_uMemLength = m_uDataLength = 0;
	}

protected:
	void	FixLength(const unsigned long uDataLength)
	{
		if (uDataLength > m_uMemLength)
		{
			m_uMemLength = uDataLength + Grow;
			void* pData = new BYTE[m_uMemLength];
			if (m_pData != NULL)
			{
				memcpy(pData, m_pData, m_uDataLength);
				delete []m_pData;
			}
			memset((BYTE*)pData + m_uDataLength, 0, m_uMemLength - m_uDataLength);
			m_pData = pData;
		}
	}
protected:
	unsigned long m_uMemLength;
	unsigned long m_uDataLength;
	void*	m_pData;
};


template<unsigned long Grow = 16384>
class DefaultHandler
{
public:
	LONG	GetReturnBuffer(BYTE*& pszBuffer)
	{
		pszBuffer = (BYTE*)m_Buffer.GetBuffer();
		return m_Buffer.GetDataLength();
	}
	void	DetachBuffer()
	{
		m_Buffer.Detach();
	}
protected:
	void	Release()
	{
		m_Buffer.Release();
	}

	void	OnReceive(const void* pData, const unsigned long uLength)
	{
		m_Buffer.Append(pData, uLength);
	}
protected:
	ExtendBuffer<Grow>	m_Buffer;
};

template<class DataHandler = DefaultHandler<16384>,
		bool SupportZlib = false
		>
class HttpHandler : public DataHandler
{
public:
	HttpHandler(const DWORD dwTimeOut = TIMEOUTTICK) :  m_dwTimeOutSet(dwTimeOut)
	{
		m_lpOptional = NULL;
		m_dwOptionalLen	= 0;

		m_pSession	= NULL;
		m_pHttpFile	= NULL;
		m_dwTimeOut = m_dwTimeOutSet;
		m_pConnection	= NULL;
		m_hThread = NULL;
		m_dwErrorCode = 0;
	}
	virtual ~HttpHandler()
	{
		Release();
	}

	int		OpenURL(CInterSession* pSession,
		LPCTSTR pszURL, int nVerb, LPCTSTR pszRequestHeader,
		LPVOID lpOptional, DWORD dwOptionalLen, BOOL bAynsc = FALSE)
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
			if (!AfxParseURL(pszURL, dwServiceType, strServerName, strObject, nPort)
				|| (dwServiceType != AFX_INET_SERVICE_HTTP && dwServiceType != AFX_INET_SERVICE_HTTPS))
			{
				TRACE(_T("Error: can only use URLs beginning with http://\n"));
				ThrowInterException(INTER_ERROR_URL);
			}

			m_pSession	= pSession;
			m_strRequestHeader = pszRequestHeader;
			// enable status callback
			VERIFY(m_pSession->EnableStatusCallback(TRUE));
//			m_pSession->SetHttpHandler(this);
			
			m_pConnection = m_pSession->GetHttpConnection(strServerName, nPort);

			DWORD dwFlags = INTERNET_FLAG_EXISTING_CONNECT | INTERNET_FLAG_DONT_CACHE ;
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


			if(dwOptionalLen != 0 && lpOptional != NULL)
			{
				m_dwOptionalLen = dwOptionalLen;
				m_lpOptional = new BYTE[m_dwOptionalLen];
				memcpy(m_lpOptional, lpOptional, m_dwOptionalLen);
			}
		}
		catch (CInternetException* pEx)
		{
			// catch errors from WinINet
			TCHAR szErr[1024];
			pEx->GetErrorMessage(szErr, 1024);
			TRACE(_T("Error: (%d)\n"), pEx->m_dwError);
			TRACE(_T("%s\n"), szErr);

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
		if (nRetCode == 0)
		{
			DWORD dwThreadId = 0;
			m_hThread = ::CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)ThreadOpenURLProc, (void*)this, 0,	&dwThreadId);

			CSingleLock lock(&m_mtxFile);
			BOOL bTimeOut = FALSE;
			if (bAynsc)
			{
				DWORD dwTickCount = GetTickCount();
				MSG msg;
				int nRet = 0;
				BOOL bRelease = FALSE;
				do
				{ 
					if (PeekMessage( &msg, NULL, 0, 0, PM_REMOVE ))
					{
						TranslateMessage(&msg); 
						DispatchMessage(&msg);
						if (msg.message == WM_QUIT)
						{
							Release();
							m_pSession->Close();
							m_dwTimeOut = 0;
						}
					}
					DWORD dwWait = ::WaitForSingleObject(m_hThread, 10);
					if(dwWait == WAIT_OBJECT_0 || dwWait == WAIT_FAILED)
					{
						break;
					}
					if (m_dwTimeOut != 0 && dwTickCount != 0
						&& GetTickCount() - dwTickCount > m_dwTimeOut)
					{
						if (lock.Lock(0))
						{
							Release();
							m_pSession->Close();
							dwTickCount = 0;
							bTimeOut = TRUE;
						}
						else
						{
							dwTickCount = 0;
						}
					}
					
				}while(TRUE);			
			}
			else
			{
				if ( WaitForSingleObject ( m_hThread, m_dwTimeOut ) == WAIT_TIMEOUT )
				{
					if (m_dwTimeOut != 0 && lock.Lock(0))
					{

						Release();
						m_pSession->Close();
						WaitForSingleObject (m_hThread, INFINITE );
						bTimeOut = TRUE;
					}
					else
					{
						WaitForSingleObject ( m_hThread, INFINITE );
					}
				}
			}
			GetExitCodeThread(m_hThread, (DWORD*)&nRetCode);
			::CloseHandle(m_hThread);


			if (bTimeOut && pSession != NULL)
			{	
				CString strTimeOut = _T("error:timeout");
				pSession->OnProgressChange(CInterSession::INTER_PROGRESS_ERROR, INTER_ERROR_TIMEOUT, (BYTE*)strTimeOut.GetBuffer(0));
				nRetCode = 0;
			}
			

			m_hThread = NULL;
		}

		m_dwTimeOut = m_dwTimeOutSet;

		return nRetCode;		
	}
	void	CloseConnection()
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

	DWORD	GetErrorCode() const
	{
		return m_dwErrorCode;
	}

protected:
	void	Release()
	{
		CloseConnection();
		DataHandler::Release();

		if (m_lpOptional != NULL)
		{
			delete []m_lpOptional;
			m_lpOptional = NULL;
		}
		m_pSession = NULL;
		m_dwOptionalLen = 0;		
		m_dwTimeOut = m_dwTimeOutSet;
		m_hThread = NULL;
		m_dwErrorCode = 0;
		m_strRequestHeader.Empty();
	}
	static	long WINAPI ThreadOpenURLProc(LPVOID lpVoid)
	{
		HttpHandler* pHandler = (HttpHandler*)lpVoid;
		return pHandler->OpenURLProc();		
	}
	long	OpenURLProc()
	{
		int nRetCode = 0;
		LONG lRead = 0;
		CSingleLock	lock(&m_mtxFile);
		try
		{
			CString strHeader;
			if (SupportZlib)
				strHeader = _T("Accept-Encoding: gzip, deflate\r\n");
			strHeader += m_strRequestHeader;		
	send:
			try
			{
				m_pHttpFile->SendRequest(strHeader, m_lpOptional, m_dwOptionalLen);
			}
			catch(CInternetException* pEx)
			{
				if (pEx->m_dwError == ERROR_INTERNET_INVALID_CA)
				{
					DWORD dwFlags;
					m_pHttpFile->QueryOption(INTERNET_OPTION_SECURITY_FLAGS, dwFlags);
					dwFlags |= SECURITY_FLAG_IGNORE_UNKNOWN_CA;
					m_pHttpFile->SetOption(INTERNET_OPTION_SECURITY_FLAGS, dwFlags);
					pEx->Delete();
					goto send;
				}
				else if (pEx->m_dwError == ERROR_INTERNET_SEC_CERT_REV_FAILED)
				{
					DWORD dwFlags;
					m_pHttpFile->QueryOption(INTERNET_OPTION_SECURITY_FLAGS, dwFlags);
					dwFlags |= SECURITY_FLAG_IGNORE_REVOCATION;
					m_pHttpFile->SetOption(INTERNET_OPTION_SECURITY_FLAGS, dwFlags);
					pEx->Delete();
					goto send;

				}
				else
				{
					throw pEx;
				}
			}
			catch(...)
			{
				ThrowInterException(INTER_ERROR_UNKNOWN);
			}
			if (lock.Lock(0))
			{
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

				if (dwRet != HTTP_STATUS_OK)
					ThrowInterException(INTER_ERROR_STATUS);

				m_dwTimeOut = 0;

				
				m_pSession->OnProgressChange(CInterSession::INTER_PROGRESS_SETLENGTH, 100, NULL);
				m_pSession->OnProgressChange(CInterSession::INTER_PROGRESS_SETLENGTH, 10, NULL);

				if (m_pHttpFile == NULL)
					ThrowInterException(INTER_ERROR_TIMEOUT);

				long lBufferLen = 0;
				CString strTemp;
				if (m_pHttpFile->QueryInfo(HTTP_QUERY_CONTENT_LENGTH, strTemp))
				{
					lBufferLen = _ttol(strTemp);
				}

				if (!m_pSession->OnReadStart(m_pHttpFile))
					ThrowInterException(INTER_ERROR_HEADER);
				
				if (lBufferLen > 0)
					m_pSession->OnProgressChange(CInterSession::INTER_PROGRESS_SETLENGTH, lBufferLen, NULL);
				else
					m_pSession->OnProgressChange(CInterSession::INTER_PROGRESS_SETLENGTH, 4096, NULL);
		
				BYTE szBuffer[4096];
				LONG lReadThis = 0;
				while((lReadThis = m_pHttpFile->Read(szBuffer, sizeof(szBuffer))) > 0)
				{
					DataHandler::OnReceive(szBuffer, lReadThis);
					lRead += lReadThis;
					if(lBufferLen == 0)
						m_pSession->OnProgressChange(CInterSession::INTER_PROGRESS_SETLENGTH, lRead + lReadThis * 5, 0);

					if(m_pSession->OnProgressChange(CInterSession::INTER_PROGRESS_SETPOS, lRead, 0) < 0)
					{
						ThrowInterException(INTER_ERROR_STATUS);
					}
				}
				m_pSession->OnProgressChange(CInterSession::INTER_PROGRESS_SETLENGTH, lRead, NULL);
				m_pSession->OnProgressChange(CInterSession::INTER_PROGRESS_SETPOS, lRead, NULL);
				
				CloseConnection();
				m_pSession->OnProgressChange(CInterSession::INTER_PROGRESS_OVER, lRead, NULL);
			}
		}
		catch (CInternetException* pEx)
		{
			// catch errors from WinINet
			TCHAR szErr[1024];
			pEx->GetErrorMessage(szErr, 1024);
			TRACE(_T("Error: (%d)\n"), pEx->m_dwError);
			TRACE(_T("%s\n"), szErr);

			m_pSession->OnProgressChange(CInterSession::INTER_PROGRESS_ERROR, pEx->m_dwError, (BYTE*)szErr);

			pEx->Delete();
			nRetCode = -1;
			Release();
		}
		catch (CInterException* pEx)
		{
			// catch things wrong with parameters, etc		
			TRACE("Error: Exiting with CInterException(%d)\n", nRetCode);
			pEx->Delete();
			m_dwErrorCode = pEx->m_dwErrorCode;
			nRetCode = -1;
			Release();
			
		}
		return nRetCode;
	}
protected:
	BYTE*				m_lpOptional;
	DWORD				m_dwOptionalLen;
	CString				m_strRequestHeader;
	
	HANDLE				m_hThread;
	
	DWORD				m_dwTimeOut;
	DWORD				m_dwErrorCode;
	const DWORD			m_dwTimeOutSet;
	
	CInterSession*		m_pSession;
	CHttpFile*			m_pHttpFile;
	CHttpConnection*	m_pConnection;	
	CMutex				m_mtxFile;
};

class CHttpHandler2 : public HttpHandler<>
{
	typedef HttpHandler<> BaseHandler;
public:
	CHttpHandler2(const DWORD dwTimeOut = TIMEOUTTICK)
	{
		m_dwTimeOut = dwTimeOut;
	}
//	CString	GetErrorMessage();

//	void ResetTimeout();
//	void SetTimeout();
};
*/

#endif // !defined(AFX_HTTPHANDLER_H__09845E4A_7C64_4681_A179_B71E574CF31C__INCLUDED_)
