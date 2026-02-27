#ifndef __LIBHTTP_H__
#define __LIBHTTP_H__
#pragma  pack(1)
#ifndef __GENERIC_HTTP_CLIENT
#include "GenericHTTPClient.h"
#endif  //__GENERIC_HTTP_CLIENT

#include "SmartBuffer.h"

char *php_url_encode(char *s, int len, int *new_length);
int   php_url_decode(char *str, int len);

//回调函数定义
typedef void (WINAPI* HttpRequestCallback)(long nCode, LPVOID pData, long lLen, long lReserved);
typedef enum _HTTP_METHOD
{
	HTTP_METHOD_GET,
	HTTP_METHOD_POST,
	HTTP_METHOD_POST_MULTIPARTFORMDATA,
	HTTP_METHOD_UNKNOW
}HTTP_METHOD;


int RequestHttpData(LPCTSTR lpszUrl, HTTP_METHOD method, LPCTSTR lpszPostData, long lReserved, HttpRequestCallback callback, LPCTSTR lpszUploadFileNameMask = _T(""));
int RequestHttpData(LPCTSTR lpszUrl, HTTP_METHOD method, LPCTSTR lpszPostData, long lReserved, HWND hWnd, unsigned long lMsgID);

int SyncRequestHttp(LPCTSTR lpszUrl, HTTP_METHOD method, LPCTSTR lpszPostData, CSmartBuffer& buffer, LPCTSTR lpszUploadFileNameMask = "");
#pragma  pack()					
#endif  //__LIBHTTP_H__