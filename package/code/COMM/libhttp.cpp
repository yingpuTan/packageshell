		 
#include "StdAfx.h"
#include "libhttp.h"
#include "SmartBuffer.h"

#include <afxmt.h>

static char szTimeOut[] = {"BsQFCWkKMmVLcOzHCnNxd6FkUxPzCm0HZEzuZlNxqNULdlGLUnJ+BvPhZOI+BvhlcWktZX8LC9UKYOQwZfNxyfGxUE1lZlNxkaLQN72DLrGxBnkHev0iCb1zcj8HcnFJy9PhZOI+"};

static CMutex	Request;
static BOOL 	Running = FALSE;

typedef struct _RequestData
{
	CString 	m_strUrl;
	CString 	m_strPostData;
	HTTP_METHOD m_nMethod;
	HttpRequestCallback m_fpnCallback;
	HWND		m_hMsgWnd;
	unsigned long m_lRevData;
	unsigned long m_lMsgID;

	CString		m_strUploadFileNameMask;
	
	_RequestData()
	{
		m_nMethod = HTTP_METHOD_UNKNOW;
		m_fpnCallback = NULL;
		m_lRevData = 0;
		m_hMsgWnd = NULL;
		m_lMsgID  = 0;
	}
}RequestData;

void  ReturnData(RequestData* pRequest, int nCode, void* pData = _T(""), long lLen = 0)
{
	if(pRequest->m_fpnCallback)
		(*pRequest->m_fpnCallback)(nCode, pData, lLen, pRequest->m_lRevData);
	else if(::IsWindow(pRequest->m_hMsgWnd))
	{
		::SendMessage(pRequest->m_hMsgWnd, pRequest->m_lMsgID, 
			pRequest->m_lRevData, (LPARAM)(nCode == 0 ? pData : 0));
	}
}

DWORD WINAPI DoHttpRequestProc(LPVOID pParam)
{
	RequestData* pRequest = (RequestData *)pParam;
	if(pRequest == NULL)
		return 0;

	try
	{
		CSmartBuffer buffer;
		int nCode = -1;
		nCode = SyncRequestHttp(pRequest->m_strUrl, pRequest->m_nMethod, pRequest->m_strPostData, buffer, pRequest->m_strUploadFileNameMask);

		ReturnData(pRequest, nCode, buffer.GetBuffer(), buffer.GetBufferLen());
		/*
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
		*/
	}
	catch(...)
	{
//		if(pRequest)
//			delete pRequest;

		return 0;
	}

	return 0;
}


DWORD WINAPI DoHttpRequestLoop(LPVOID pParam)
{
	RequestData* pRequest = (RequestData *)pParam;
	if(pRequest == NULL)
		return 0;
		
	DWORD  dwThreadID;
	HANDLE hThread = 0;
	if((hThread = ::CreateThread(NULL, 0, DoHttpRequestProc, (LPVOID)pParam, 0, &dwThreadID)) == NULL)
		return -1;

	// 设置超时时间为5分钟
	DWORD dwRet = WaitForSingleObject(hThread, 1000 * 60 * 5);
	if(dwRet == WAIT_TIMEOUT)
	{
		TerminateThread(hThread, -1);
		ReturnData(pRequest, 0, szTimeOut, sizeof(szTimeOut));
	}
	
	if(pRequest)
		delete pRequest;
	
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
	pRequest->m_lMsgID	= lMsgID;
	pRequest->m_lRevData= lReserved;

	DWORD dwThreadID;
//	if(::CreateThread(NULL, 0, DoHttpRequestProc, (LPVOID)pRequest, 0, &dwThreadID))
//		return 0;
	
	if(::CreateThread(NULL, 0, DoHttpRequestLoop, (LPVOID)pRequest, 0, &dwThreadID))
		return 0;	
		

	return -1;
}

int RequestHttpData(LPCTSTR lpszUrl, HTTP_METHOD method, LPCTSTR lpszPostData, long lReserved, HttpRequestCallback callback, LPCTSTR lpszUploadFileNameMask)
{
	if(callback == NULL)
		return -1;

	RequestData* pRequest = new RequestData;
	pRequest->m_strUrl = lpszUrl;
	pRequest->m_strPostData = lpszPostData;
	pRequest->m_fpnCallback = callback; 
	pRequest->m_lRevData= lReserved;
	pRequest->m_nMethod = method;

	pRequest->m_strUploadFileNameMask = lpszUploadFileNameMask;
	
	DWORD dwThreadID;
	if(::CreateThread(NULL, 0, DoHttpRequestLoop, (LPVOID)pRequest, 0, &dwThreadID))
		return 0;

	return -1;
}

int SyncRequestHttp(LPCTSTR lpszUrl, HTTP_METHOD method, LPCTSTR lpszPostData, CSmartBuffer& buffer, LPCTSTR lpszUploadFileNameMask)
{
	CString strUploadFileNameMask = lpszUploadFileNameMask;
	
	GenericHTTPClient httphdl;

	int req_method = GenericHTTPClient::RequestGetMethod;

	if(method == HTTP_METHOD_POST)
		req_method = GenericHTTPClient::RequestPostMethod;
	else if(method == HTTP_METHOD_POST_MULTIPARTFORMDATA)
		req_method = GenericHTTPClient::RequestPostMethodMultiPartsFormData;
	else if(method != HTTP_METHOD_GET)
		req_method = GenericHTTPClient::RequestUnknown;

	CSmartBuffer header;
	if(req_method == GenericHTTPClient::RequestPostMethodMultiPartsFormData)
	{
		CString strPostData = lpszPostData;

		strPostData += _T("&");
		int nPos = strPostData.Find(_T("&"));
		while(nPos >=0 )
		{
			CString strTemp = strPostData.Left(nPos);
			int nPos2 = strTemp.Find(_T("="));
			if(nPos2 >= 0)
			{
				CString strName = strTemp.Left(nPos2);
				CString strValue = strTemp.Mid(nPos2 + 1);
				CString strNameMask = _T("|") + strName + _T("|");
				BOOL bBinary = (strUploadFileNameMask.Find(strNameMask) >= 0);
				httphdl.AddPostArguments(strName, strValue, bBinary);
			}
			strPostData = strPostData.Mid(nPos + 1);
			nPos = strPostData.Find(_T("&"));
		}
	}
	else
		httphdl.AddPostData(lpszPostData);

	if(!httphdl.Request(lpszUrl, header, buffer, req_method))
		return httphdl.GetLastError();

	return 0;
}

//////////////////////////////////////////////////////////////////////////
/* {{{ php_htoi
 */
static int php_htoi(char *s)
{
	int value;
	int c;

	c = s[0];
	if (isupper(c))
		c = tolower(c);
	value = (c >= '0' && c <= '9' ? c - '0' : c - 'a' + 10) * 16;
	
	c = s[1];
	if (isupper(c))
		c = tolower(c);
	value += c >= '0' && c <= '9' ? c - '0' : c - 'a' + 10;
	
	return (value);
}
/* }}} */

static unsigned char hexchars[] = "0123456789ABCDEF";
/* {{{ php_url_encode
 */
char *php_url_encode(char *s, int len, int *new_length)
{
	register int x, y;
	unsigned char *str;

	str = (unsigned char *) new char[3 * len + 1];
	for (x = 0, y = 0; len--; x++, y++) {
		str[y] = (unsigned char) s[x];
		if (str[y] == ' ') {
			str[y] = '+';
			
		} else if ((str[y] < '0' && str[y] != '-' && str[y] != '.') ||
				   (str[y] < 'A' && str[y] > '9') ||
				   (str[y] > 'Z' && str[y] < 'a' && str[y] != '_') ||
				   (str[y] > 'z')) {
			str[y++] = '%';
			str[y++] = hexchars[(unsigned char) s[x] >> 4];
			str[y] = hexchars[(unsigned char) s[x] & 15];
		}
	}
	str[y] = '\0';
	if (new_length) {
		*new_length = y;
	}
	return ((char *) str);
}
/* }}} */

int php_url_decode(char *str, int len)
{
	char *dest = str;
	char *data = str;
	
	while (len--) {
		if (*data == '+')
			*dest = ' ';
		else if (*data == '%' && len >= 2 && isxdigit((int) *(data + 1)) && isxdigit((int) *(data + 2))) {
			*dest = (char) php_htoi(data + 1);
			data += 2;
			len -= 2;
		} else
			*dest = *data;
		data++;
		dest++;
	}
	*dest = '\0';
	return dest - str;
}
/* }}} */