// HttpSession2.h: interface for the CHttpSession2 class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_HTTPSESSION2_H__FE0B73A6_1BA6_4D89_8BCA_4353FC41CB8C__INCLUDED_)
#define AFX_HTTPSESSION2_H__FE0B73A6_1BA6_4D89_8BCA_4353FC41CB8C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#pragma pack(1)
struct DataNode
{
	BYTE*	m_pBuffer;
	int		m_cbData;
	DataNode*	m_pNext;
	DataNode()
	{
		ZeroMemory(this, sizeof(DataNode));
	}
	DataNode(int cbData) : m_cbData(cbData)
	{
		m_pBuffer = new BYTE[cbData];
		m_pNext = NULL;
	}
	~DataNode()
	{
		if (m_pBuffer != NULL)
			delete []m_pBuffer;
		m_cbData = 0;
		if (m_pNext != NULL)
		{
			delete m_pNext;
			m_pNext = NULL;
		}
	}
	void Alloc(int cbData)
	{
		if (m_pBuffer != NULL)
			delete []m_pBuffer;
		m_pBuffer	= new BYTE[cbData];
		m_cbData	= cbData;
	}
	void Append(DataNode* pDataNode)
	{
		m_pNext = pDataNode;
	}
	void Append(BYTE* pBuffer, int cbData)
	{
		m_pNext = new DataNode(cbData);
		memcpy(m_pNext->m_pBuffer, pBuffer, cbData);
	}
	void Memcpy(BYTE* pBuffer, int cbData)
	{
		Alloc(cbData);
		memcpy(m_pBuffer, pBuffer, cbData);
	}
	void Memcpy(char* pBuffer, int cbData)
	{
		Alloc(cbData);
		memcpy(m_pBuffer, pBuffer, cbData);
	}
	void Attach(BYTE* pBuffer, int cbData)
	{
		if (m_pBuffer != NULL)
			delete []m_pBuffer;
		m_pBuffer	= pBuffer;
		m_cbData	= cbData;
	}
	BYTE* Detach()
	{
		BYTE* pBuffer = m_pBuffer;
		m_pBuffer	= NULL;
		m_cbData	= 0;
		return pBuffer;
	}
};


class CHttpRequest2 : public CObject
{
	DECLARE_DYNCREATE(CHttpRequest2)

	enum REQSTATUS
	{
		REQ_REQUEST=0, REQ_HEADER, REQ_BODY, REQ_SIMPLE, REQ_DONE, REQ_ERROR
	};

public:
	CHttpRequest2();
	~CHttpRequest2();
	int	AddRef();
	int	Release();
	
	REQSTATUS ParseRequest(char* pszData, int cbData);
	CString GetHeaderValue(CString strName);

protected:
	static TCHAR* GetToken(TCHAR*& S, TCHAR C, TCHAR& cBreak);//, bool bMakeLower = true);
	static TCHAR* GotoNextLine(TCHAR*& S, bool bSkipRest);
	BOOL	ParseHeader(TCHAR*& pSrc, int nLength);
	TCHAR*	ParseURL(TCHAR*& pSrc, int nLength);
	BOOL	HasBody();

	BOOL	HandleBody(TCHAR*& pSrc, int nLength);
	void	ParsePostBody(TCHAR*& pSrc, int nLength);
public:
	CPtrList	m_lsRequests;	// the requests list, post method may send many packets

	char*	m_pBody;		// body
	int		m_cbBody;		// body length
	int		m_cbRead;		// body Read

	char*	m_pMethod;		// GET, HEAD or POST
	char*	m_pURL;			// URL
	char*	m_pVersion;		// HTTP/1.1
	char*	m_pArgs;		// string after '?'


	CString	m_strPeerAddress;	// host's address
	CString	m_strFullPath;		// full path

	UINT                m_uStatus;
	CTime               m_timeReq; // time of request

	DWORD               m_dwExecute; // executable type
	
	UINT				m_nWebPort;
	
	CMapStringToString  m_mapHeaders;
	CMapStringToString	m_mapParams;
	enum AppFlags 
	{	
		APP_NONE = 0x0000, APP_EXECUTE = 0x0001,
		APP_MONI = 0x0002, APP_SETTING = 0x0004,
		APP_GETTING = 0x0008
	};	
	
	REQSTATUS   m_reqStatus;
protected:		

	long     m_nRefs;

	CCriticalSection	m_csParse;
};
#pragma pack()

#include "listensessionnotify.h"

class CHttpSession2 : public CListenSessionNotify  
{
public:
	CHttpSession2(CWnd *pParentWnd, CommuData* pmuData, 
		          BOOL bListen = TRUE, int nOpenMode = CL_OPEN_MODE_STREAM);
	~CHttpSession2();

	BOOL	IsKeepOpen();
	int		ParseRequest(char* pszData, int cbData);
	void	ReleaseRequest();
	CHttpRequest2*	GetRequest() const {return m_pRequest;}
protected:
	virtual CListenSessionNotify* ConstructSession();
	
	virtual BOOL IsValidUser(const char* pszData, int cbData);
	virtual void OnReceivedData(const char* pszData, int cbData);

protected:
	CHttpRequest2*	m_pRequest; // request object
	

};

#endif // !defined(AFX_HTTPSESSION2_H__FE0B73A6_1BA6_4D89_8BCA_4353FC41CB8C__INCLUDED_)
