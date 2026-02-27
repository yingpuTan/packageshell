
#ifndef INC_HPPIPE_H
#define INC_HPPIPE_H

#include <afxmt.h>

#pragma pack(1)

struct CDataPipeInfo
{
	int m_nInstance;
	char m_nStatus[1];
};

struct CPipeInstInfo
{
	long m_lTotalSize;
	long m_lStartAddr;
	long m_lDataSize;
	HWND m_hwndNotify;
};

struct CPipeDataBuffer
{
	char *m_pszBuffer;
	long m_cbBuffer;
	long m_nIndex;
	CPipeDataBuffer()
	{
		m_pszBuffer = NULL;
		m_cbBuffer = 0;
		m_nIndex = 0;	
	}
	~CPipeDataBuffer()
	{
		if (m_pszBuffer)
		{
			delete [] m_pszBuffer;
			m_cbBuffer = 0;
			m_nIndex = 0;
		}
	}
};

#define PR_NO_DATA	0
#define PR_PART_RECORD	1
#define PR_FULL_RECORD	2

class CPipeNotifyWnd;
class CDataPipeInst : public CObject
{
public:
	CDataPipeInst();
	~CDataPipeInst();
	BOOL Open(const char *pszName = NULL);
	void Close();
	int Read(char *pszBuffer, long cbBuffer, long *pcbRead);	
	BOOL Write(char *pszData, long cbData);
	int WritePendingData();
	BOOL GetNextRecordInfo(BOOL &bNew, long & lDataRemained);
	virtual void OnReceive();
	virtual void OnSend();
	void SetPacketQueueSize(int nSize);
public:
	char *m_pszReadBuffer;
	long m_cbReadBufLen;
	long m_nReadBufIndex;
	//
	unsigned short m_nPriority;
protected:
	//
	friend BOOL CreateDataPipe(const char *pszName, CDataPipeInst *pInstance, int nInstance, long cbInBuf, long cbOutBuf);
protected:
	long GetNextRecordInfo2(CPipeInstInfo *pInfo);

protected:
	BOOL m_bServer;
	CMutex *m_pReadMutex;
	CMutex *m_pWriteMutex;
	HANDLE m_hReadFile;
	HANDLE m_hWriteFile;
	char *m_pszReadAddr;
	char *m_pszWriteAddr;	
	BOOL m_bReadPending;
	long m_lReadRemained;
	CPtrList m_lsPendingData;
	CPipeNotifyWnd *m_pwndNotify;
	//
	CString m_strPipeName;
	int m_nPipeID;
	//
	CMutex m_mutex;
	//
	int m_nQueueSize;
};

extern BOOL CreateDataPipe(const char *pszName, CDataPipeInst *pInstance, int nInstance, long cbInBuf, long cbOutBuf);

#pragma pack()

#endif
