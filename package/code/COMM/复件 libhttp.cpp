         
#include "StdAfx.h"
#include "libhttp.h"
#include "SmartBuffer.h"

#include <afxmt.h>

static CMutex   Request;
static BOOL		Running = FALSE;

typedef struct _RequestData
{
	CString		m_strUrl;
	CString		m_strPostData;
	HTTP_METHOD m_nMethod;
	HttpRequestCallback m_fpnCallback;
	HWND		m_hMsgWnd;
	unsigned long m_lRevData;
	unsigned long m_lMsgID;
	_RequestData()
	{
		m_nMethod = HTTP_METHOD_UNKNOW;
		m_fpnCallback = NULL;
		m_lRevData = 0;
		m_hMsgWnd = NULL;
		m_lMsgID  = 0;
	}
}RequestData;

DWORD WINAPI DoHttpRequestProc(LPVOID pParam)
{
	RequestData* pRequest = (RequestData *)pParam;
	if(pRequest == NULL)
		return 0;

	try
	{
		CSmartBuffer buffer;
		int nCode = -1;
		nCode = SyncRequestHttp(pRequest->m_strUrl, pRequest->m_nMethod, pRequest->m_strPostData, buffer);

		if(pRequest->m_fpnCallback)
			(*pRequest->m_fpnCallback)(nCode, (LPVOID)buffer.GetBuffer(), buffer.GetBufferLen(), pRequest->m_lRevData);
		else if(::IsWindow(pRequest->m_hMsgWnd))
		{
			::SendMessage(pRequest->m_hMsgWnd, pRequest->m_lMsgID, 
				pRequest->m_lRevData, (LPARAM)(nCode == 0 ? buffer.GetBuffer() : 0));
		}
	
		if(pRequest)
			delete pRequest;
		pRequest = NULL;

	}
	catch(...)
	{
		if(pRequest)
			delete pRequest;

		return 0;
	}

	return 0;
}

int RequestHttpData(LPCTSTR lpszUrl, HTTP_METHOD method, LPCTSTR lpszPostData, long lReserved, HWND hWnd, unsigned long lMsgID)
{
	if(!::IsWindow(hWnd))
		return -1;
	
	RequestData* pRequest = new RequestData;
	pRequest->m_strUrl = lpszUrl;
	pRequest->m_strPostData = lpszPostData;	
	pRequest->m_nMethod = method;
	pRequest->m_hMsgWnd = hWnd;
	pRequest->m_lMsgID  = lMsgID;
	pRequest->m_lRevData= lReserved;

	DWORD dwThreadID;
	if(::CreateThread(NULL, 0, DoHttpRequestProc, (LPVOID)pRequest, 0, &dwThreadID))
		return 0;

	return -1;
}

int RequestHttpData(LPCTSTR lpszUrl, HTTP_METHOD method, LPCTSTR lpszPostData, long lReserved, HttpRequestCallback callback)
{
	if(callback == NULL)
		return -1;

	RequestData* pRequest = new RequestData;
	pRequest->m_strUrl = lpszUrl;
	pRequest->m_strPostData = lpszPostData;
	pRequest->m_fpnCallback = callback;	
	pRequest->m_lRevData= lReserved;
	pRequest->m_nMethod = method;

	DWORD dwThreadID;
	if(::CreateThread(NULL, 0, DoHttpRequestProc, (LPVOID)pRequest, 0, &dwThreadID))
		return 0;

	return -1;
}

int SyncRequestHttp(LPCTSTR lpszUrl, HTTP_METHOD method, LPCTSTR lpszPostData, CSmartBuffer& buffer)
{
	GenericHTTPClient httphdl;

	int req_method = GenericHTTPClient::RequestGetMethod;

	if(method == HTTP_METHOD_POST)
		req_method = GenericHTTPClient::RequestPostMethod;
	else if(method != HTTP_METHOD_GET)
		req_method = GenericHTTPClient::RequestUnknown;

	CSmartBuffer header;
	httphdl.AddPostData(lpszPostData);
	if(!httphdl.Request(lpszUrl, header, buffer, req_method))
		return httphdl.GetLastError();

	return 0;
}

//////////////////////////////////////////////////////////////////////////
static unsigned char hexchars[] = "0123456789ABCDEF";

/**
 * \fn char *php_url_encode(char *s, int len, int *new_length)
 * 实现url编码的函数
 * \warning 返回的指针在使用完之后，需要是free(...)函数将其分配的内存释放
 */
char *php_url_encode(char *s, int len, int *new_length)
{
	register int x, y;
	unsigned char *str;

	str = (unsigned char *) malloc(3 * len + 1);
	for (x = 0, y = 0; len--; x++, y++) {
		str[y] = (unsigned char) s[x];
		if (str[y] == ' ') {
			str[y] = '+';
#ifndef CHARSET_EBCDIC
		} else if ((str[y] < '0' && str[y] != '-' && str[y] != '.') ||
				   (str[y] < 'A' && str[y] > '9') ||
				   (str[y] > 'Z' && str[y] < 'a' && str[y] != '_') ||
				   (str[y] > 'z')) {
			str[y++] = '%';
			str[y++] = hexchars[(unsigned char) s[x] >> 4];
			str[y] = hexchars[(unsigned char) s[x] & 15];
		}
#else /*CHARSET_EBCDIC*/
		} else if (!isalnum(str[y]) && strchr("_-.", str[y]) == NULL) {
			/* Allow only alphanumeric chars and '_', '-', '.'; escape the rest */
			str[y++] = '%';
			str[y++] = hexchars[os_toascii[(unsigned char) s[x]] >> 4];
			str[y] = hexchars[os_toascii[(unsigned char) s[x]] & 0x0F];
		}
#endif /*CHARSET_EBCDIC*/
	}
	str[y] = '\0';
	if (new_length) {
		*new_length = y;
	}
	return ((char *) str);
}