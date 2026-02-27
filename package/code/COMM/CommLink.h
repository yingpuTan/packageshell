
#ifndef INC_COMM_LINK_IMPL
#define INC_COMM_LINK_IMPL

#include "scommapi.h"

struct CDataBuffer
{
	char *m_pszBuffer;
	DWORD m_cbAlloc;
	DWORD m_cbBuffer;
	DWORD m_nIndex;
	int   m_nFlag;
	DWORD m_dwTime;
	CDataBuffer();
	~CDataBuffer();
	void Free();
	DWORD GetSize()
	{				
		return m_cbBuffer;
	}
	char *GetBuffer(DWORD nSizeNeeded);
	BOOL ReleaseBuffer(DWORD nRealSize);
	BOOL Append(const char *pszData, DWORD cbData);
	void Pack();
};

struct CRecvDataBuffer : CDataBuffer
{
	BOOL m_bGetLength;
	char m_szLength[10];
	int m_nLenIndex;
	int m_nPacketFlagReceived;
	CRecvDataBuffer()
	{
		m_nLenIndex = 0;
		m_bGetLength = FALSE;
		m_nPacketFlagReceived = 0;
	}
};

class CCommLinkImpl : public CCommLink
{
public:
	CCommLinkImpl(CCommLinkNotify *pNotify, int nOpenMode);
	~CCommLinkImpl();
	virtual int SwitchMode(int nMode);	
protected:
	BOOL MakePacket(const char *pszData, int cbData, CDataBuffer *pPacket, int nMode = 0);
	BOOL UnPacket(const char *pszData, int cbData, int & nProcessed, CRecvDataBuffer *pBuf = NULL, int nMode = 0);
protected:
	int m_nOpenMode;
	CCommLinkNotify *m_pNotify;
	//
	CRecvDataBuffer m_ReceivedData;
	CRecvDataBuffer m_OOBData;	
	
	int m_nErrorCode;
};

#endif
