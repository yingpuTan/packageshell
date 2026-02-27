
#ifndef INC_XIADAN_MANAGER
#define INC_XIADAN_MANAGER
#include <afxmt.h>

#define LI_JIAOYI	0
#define LI_TONGXUN	1

#include "struct3.h"

class CXiaDanManager;
struct CXiaDanUser
{
	long m_lId;
	unsigned char m_szKey1[8];
	unsigned char m_szKey2[8];
	long m_lSequence;
	long m_lPeerTime;
	long m_lPeerSequence;
	CTime m_tmLast;
	int m_nStatus;
	void *m_pPrivateData;
	CTime m_tmStart;
	CString m_strPeerName;
	unsigned char m_nVer;
	unsigned char m_szRSAKey[514];
	CString m_strAccount;
	unsigned char m_szAccountDigest[16];
	CString m_strOtherAccount;
	int m_nError;
	short m_nRequestId;
	char m_szPrivKey[1440];
	BOOL m_bBusy;
	BOOL m_bVerified;
	int m_nPendingRequest;
	BOOL m_bDead;
	CXiaDanManager *m_pManager;
	CPtrList	m_lstCode;
	CXiaDanUser(CXiaDanManager *pManager)
	{
		m_pManager = pManager;
		m_lId = 0;
		m_lSequence = 0;
		m_lPeerTime = 0;
		m_lPeerSequence = 0;
		m_tmLast = CTime::GetCurrentTime();
		m_nStatus = 0;
		m_pPrivateData = NULL;
		m_tmStart = CTime::GetCurrentTime();
		m_nVer = 1;
		m_nError = 0;
		m_nRequestId = 0;
		m_bBusy = FALSE;
		m_bVerified = FALSE;
		m_nPendingRequest = 0;
		m_bDead = FALSE;

	}
	~CXiaDanUser()
	{
		if(m_pPrivateData != NULL)
		{
			delete[] m_pPrivateData;
		}
		while (!m_lstCode.IsEmpty())
		{
			char *pCode = (char *)m_lstCode.RemoveHead();
			delete[] pCode;
		}
	}
};

struct ExCodeInfo : public CodeInfo
{
	long		m_lCanbuy;
	float		m_fLimit;
	ExCodeInfo()
	{
		memset(this, 0, sizeof(ExCodeInfo));
	}
};

class CHqDataServer;
class CXiaDanManager : public CObject
{
public:
	CXiaDanManager(long lArg);
	~CXiaDanManager();
	BOOL OnRequest(void *pAsk, long nLen, void *pPrivateData = NULL);
	int GetPendingRequestCount()
	{
		return m_nPendingRequest;
	}
	virtual BOOL CanClose()
	{
		return GetPendingRequestCount() == 0;
	}
	void XiaDanProc(CXiaDanUser *pUserInfo, void *pAsk, long nLen, void *pPrivateData);
	virtual void OnTimer();
	static long GetPacketId(void *pData, int nLen);
	BOOL SetPacketId(void *pData, int nLen);
	virtual void SendData(void *pData, long nLen, void *pPrivateData);
	void SetHashSize(int nSize);
	virtual void *GetMyPubKey()
	{
		return NULL;
	}
	virtual void *GetMyPrivKey()
	{
		return NULL;
	}
	void SetWeiTuoMode(int nMode)
	{
		m_nWeiTuoMode = nMode;
	}
	int GetWeiTuoMode()
	{
		return m_nWeiTuoMode;
	}
	virtual void SendUserStockData(CXiaDanUser *pUserInfo = NULL, ExCodeInfo* pciInfo = NULL)
	{
	}

protected:
	virtual BOOL DoMore(void *pAsk, long nLen, void *pPrivateData);
	virtual void SubmitRequest(CXiaDanUser *pUserInfo, void *pAsk, long nLen, void *pPrivateData);
	virtual unsigned short GetRequestId(CXiaDanUser *pUser);
	BOOL IsValidOldPacket(void *pszData, long nLen, CXiaDanUser * &pUser);
	BOOL IsValidPacket(void *pszData, long nLen, CXiaDanUser * &pUser);
	CString IsValidPacket2(void *pszData, long nLen, CXiaDanUser * &pUser, BOOL bPlanText = FALSE);
	void EncodePacket(CXiaDanUser *pUserInfo, char *pszSrc, char * pszDest, long & nLen);
	void EncodePacket2(CXiaDanUser *pUserInfo, char *pszSrc, char * pszDest, long & nLen);
	void CreateKey2(unsigned char *pszKey);
	
	BOOL GenerateKeyPair(const char *pszPassword, char *pszPubKey, char *pszPrivKey);
	virtual void OnUserLogin(CXiaDanUser *pUser, void *pAsk, int nLen)
	{
	}
	virtual void OnUserLogout(CXiaDanUser *pUser)
	{
	}
	virtual BOOL IsAccountLocked(const char* szAccount, CString& strError, int nMode)
	{
		return FALSE;
	}
	virtual BOOL LockAccount(const char* szAccount, int nMode)
	{
		return TRUE;
	}
	virtual BOOL UnLockAccount(const char* szAccount, int nMode)
	{
		return TRUE;
	}
	virtual void WriteRequestTrace(CXiaDanUser *pUserInfo, void *pAsk, long nLen, const char* pszError)
	{
	}
protected:
	long m_lArg;
	CMapPtrToPtr m_map;
	int m_nPendingRequest;
	CTime m_tmLast;
	//
	static CMutex m_DesMutex;
	static CMutex m_RsaMutex;
	//
	int m_nWeiTuoMode;
	int	m_nMaxLinkTime;
	//
	static DWORD m_dwInstanceCounter;
	DWORD m_dwInstanceID;

	//
	CString	m_strServerDes;
};
#endif

