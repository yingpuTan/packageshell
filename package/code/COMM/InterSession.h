// InterSession.h: interface for the CInterSession class.
//
//////////////////////////////////////////////////////////////////////

#ifndef INC_INTERSESSION_H_
#define INC_INTERSESSION_H_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <AFXINET.H>

#define	INTER_ERROR_URL			0x0001
#define INTER_ERROR_RETRY		0x0002
#define INTER_ERROR_REDIRECT	0x0003
#define INTER_ERROR_NOMEMORY	0x0004
#define INTER_ERROR_HEADER		0x0005
#define INTER_ERROR_UNCOMPRESS	0x0006
#define INTER_ERROR_TIMEOUT		0x0007
#define INTER_ERROR_STATUS 		0x0008	// 错误的返回代码,正确的应为200
#define INTER_ERROR_UNKNOWN		0x0009


void ThrowInterException(int nCode);

class CInterException : public CException  
{
public:
	CInterException(DWORD dwErrorCode);
	virtual ~CInterException();

	DWORD	m_dwErrorCode;
};


//Session的状态
#define INTER_STATUS_CONNECTED		0x0001			//已经连接上
#define INTER_STATUS_RESPONSE		0x0002			//已经收到过应答

class CHttpHandler;
class CInterSession : public CInternetSession  
{
public:
	CInterSession(LPCTSTR pszAppName, int nMethod);
	virtual ~CInterSession();

	
	virtual void OnStatusCallback(DWORD dwContext, DWORD dwInternetStatus,
		LPVOID lpvStatusInfomration, DWORD dwStatusInformationLen);
	
	enum
	{
		INTER_PROGRESS_SETLENGTH	= 0,
		INTER_PROGRESS_SETPOS		= 1,
		INTER_PROGRESS_OVER			= 2,
		INTER_PROGRESS_STATUS		= 3,
		INTER_PROGRESS_ERROR		= 4,

		INTER_SESSION_CONNECTED		= 5,
		INTER_SESSION_CLOSED		= 6,
	};

	virtual long OnProgressChange(int nType, LONG lValue, BYTE* pszData);
	virtual BOOL OnReadStart(CHttpFile* pFile);

	void SetTimeout();

	void SetHttpHandler(CHttpHandler* pHttpHandler);
	
	BOOL m_bTerminate;
protected:
	DWORD	m_dwSessionStatus;
	
	void ResetTimeout();
	CHttpHandler* m_pHttpHandler;
};


#endif // !defined(INC_INTERSESSION_H_)
