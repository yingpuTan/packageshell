
#ifndef INC_COMDLV_STRUCT_H
#define INC_COMDLV_STRUCT_H

#pragma pack(1)

#define PT_Login				0x0001	// -->
#define PT_Link_Open			0x0002	// -->
#define PT_Link_Listen			0x0004	// -->
#define PT_Link_Accept			0x0008	// -->
#define PT_Link_Connect			0x0010	// -->
#define PT_Link_Disconnect		0x0020	// -->
#define PT_Link_Send			0x0040	// -->
#define PT_Link_Close			0x0080	// -->
#define PT_Link_Status			0x0100
#define PT_Link_OnAccept		0x0200	// <--
//#define PT_Link_Accept_Result	0x0400	// <--
#define PT_Link_OnConnect		0x0800	// <--
#define PT_Link_OnReceive		0x1000	// <--
#define PT_Link_OnSend			0x2000	
#define PT_Link_OnDisconnect	0x4000	// <--
#define PT_Logout				0x8000	// -->
//
#define PT_Proxy_Restart		0x10000
#define PT_Link_Reopen			0x20000
#define PT_Link_Priority		0x40000
#define PT_Link_Options			0x80000

struct CComPacket
{
	long m_nSize;
	long m_nType;
	long m_nId;
	short m_nChannel;
	CComPacket()
	{
		m_nSize = sizeof(CComPacket);
		m_nType = 0;
		m_nId = 0;
		m_nChannel = 0;
	}
};

struct CLinkListen
{
	CComPacket m_hd;
	long m_nPort;
	char m_szAddr[20];
};

struct CLinkReopen
{
	CComPacket m_hd;
	char m_bListen;
	char m_bConnect;
	long m_nPort;
	char m_szAddr[20];
};

struct CLinkAccept
{
	CComPacket m_hd;
	long m_nNewLinkId;
};
/*
struct CLinkAcceptResult
{
	CComPacket m_hd;
	short m_bSucc;	
	long m_nPeerPort;
	char m_szPeerAddr[20];
};
*/
struct CLinkConnect
{
	CComPacket m_hd;
	long m_nPeerPort;
	char m_szPeerAddr[20];
};

struct CLinkSend
{
	CComPacket m_hd;
	long m_nFlag;
	long m_nDataSize;
	char m_szData[1];
};

struct CLinkStatus
{
	CComPacket m_hd;
	short m_nStatus;
	long m_nPeerPort;
	char m_szPeerAddr[20];
};

struct CLinkOnConnect
{
	CComPacket m_hd;
	short m_bSucc;	
	long m_nPeerPort;
	char m_szPeerAddr[20];
};

struct CLinkOnReceive
{
	CComPacket m_hd;
	long m_nFlag;
	long m_nDataSize;
	char m_szData[1];
};

struct CLinkPriority
{
	CComPacket m_hd;
	unsigned short m_nPriority;
};

struct CLinkOptions
{
	CComPacket m_hd;
	UINT	m_nOp;
	DWORD	m_dwValue;
	
	CLinkOptions()
	{
		m_hd.m_nType = PT_Link_Options;
		m_nOp = 0;
		m_dwValue = 0;
	}
};

struct CLinkOnSend
{
	DWORD m_nTransTotalBytes;
	DWORD m_nTransRate;
	DWORD m_nTransRequest;
	DWORD m_nTransTimes;
	DWORD m_nMaxMinuteTimes;
	DWORD m_nLastMinuteTimes;
	DWORD m_dwStart;
	DWORD m_dwLast;
};

#pragma pack()

#endif

