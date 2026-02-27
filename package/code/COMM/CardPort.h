// NewCardPort.h: interface for the CNewCardPort class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_NEWCARDPORT_H__D68316D0_2F7A_4629_8E05_08F06A97E774__INCLUDED_)
#define AFX_NEWCARDPORT_H__D68316D0_2F7A_4629_8E05_08F06A97E774__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#pragma pack(1)

#include <afxtempl.h>
#include <afxmt.h>

#include "PortObj.h"
#include "Packet32.h"
#include "zmodem.h"

#define		MAX_ONERECV			409600


#define		SEND_ID1			0xF100
#define		SEND_ID2			0xF200
#define		SEND_ID3			0xF300
#define		SEND_ID4			0xF400

#define		READ_ID1			0x00F1
#define		READ_ID2			0x00F2
#define		READ_ID3			0x00F3
#define		READ_ID4			0x00F4

#define		TP_SENDFILE			0x00010000

//发送文件
#define		FL_READY			0x0001
#define		FL_BEGIN			0x0002
#define		FL_CONTENT			0x0003
#define		FL_END				0x0004

#define		FL_OK				0x0005
#define		FL_FAILED			0x0006

#define		ONESENDPACK			200

class CCardPort;
typedef struct  _ThreadInfo
{
	LPADAPTER	m_pAdapter;
	PULONG		m_pFlag;
	int			m_nSize;
	CCardPort*	m_pCardPort;
	_ThreadInfo()
	{	
		m_pFlag = NULL;
		m_nSize = 0;
		m_pCardPort = NULL;
	}
}ThreadInfo;

typedef struct  _PacketHead
{
	unsigned char  m_szDestMac[6];
	unsigned char  m_szSourceMac[6];
	WORD	 m_wServered;	//低位是08,高位是包类型
	WORD	 m_cSize;
	DWORD    m_dwPacketID;		
	DWORD	 m_dwPacketLength;	
	_PacketHead()
	{
		m_wServered = 0x08;
		m_cSize = sizeof(_PacketHead);
	}
}PacketHead;

typedef	struct _CommHead
{
	DWORD	m_nType;
	long    m_lPacketSize;
}CommHead;

typedef struct _FileHead
{
	CommHead m_hd;
	
	DWORD	m_dwSign;
	long	m_lSumLength;	
	long	m_lSessionID;
}FileHead;

typedef struct _FileContent
{
	CommHead m_hd;

	long	 m_lStartPos;
	long	 m_lSumLength;
	DWORD    m_dwSign;
	
	long	 m_lOffset;
	long	 m_lLength;
	char	 m_pData[1];
}FileContent;

typedef void (WINAPI *CARDHOOK)(void *, void *);

class CCardPort : public CPortObject  
{
public:
	void OnIdle();
	void SetCardPromptHook(CARDHOOK pFunc);
	void SendFile(char* pszBuffer, int cbBuffer, long lSessionID = 0);
	BOOL Create();
	void ReceiveData(void* pszBuffer, int cbBuffer);
	virtual void FlushCommBuffer(BOOL bClearInput, BOOL bClearOutput){return;}	
	virtual int  Receive(LPSTR lpszBuffer, int cbBuffer){return 0;}	
	virtual int  GetCountOfBytesInInQueue(int nRef){return 0;}	
	virtual BOOL CanSend(){return TRUE;}
	virtual BOOL IsOutQueueEmpty(){return TRUE;}
	virtual int  Send(LPSTR lpszBuffer, int cbBuffer);
	virtual BOOL Close();
	virtual BOOL Open(LPCSTR lpszPortName, int cbInQueue, int cbOutQueue, DWORD dwBaudRate = 0);
	virtual BOOL IsDuplex();

	BOOL    IsSendingFile(){return m_wSendStatus != 0;}	
	CCardPort();
	virtual ~CCardPort();

//系统改造部分	
	DWORD			m_dwConnectID;
	LPADAPTER		m_pAdapter;	
//test
	long			m_lSumSend;
	long			m_lSumRecv;
//SEND FILE
	char*			m_pSendFileBuf;
	int				m_nSendFileLen;
	int				m_nHaveSendLen;
	WORD			m_wSendStatus;
	UINT			m_nSendMaxLen;

	char*			m_pRecvFileBuf;
	int				m_nRecvFileLen;
	long			m_lSessionID;
	UINT			m_nInMaxLen;
protected:
	void SendAnsID(WORD wID = FL_OK);
	void ReceiveFile(void* pszBuffer, int cbBuffer);
	void SendFile(BOOL bSuccess = TRUE);
	int Send();
	virtual BOOL	Reopen();	

	CMutex*		m_pDataMutex;
	CARDHOOK    m_pCardHook;
private:
	unsigned char m_pSendBuffer[1600];
	int			  m_nSendLength;
	
	LPPACKET	  m_lpSendPacket;
	LPPACKET	  m_lpRecvPacket;

	DWORD			m_dwSendStatus;
	DWORD			m_dwRecvStatus;

	long			m_nBigPacketLength;
	ULONG			m_ulDataSign;

	DWORD			m_dwSendTime;	//发送时间
};

#pragma pack()
#endif // !defined(AFX_NEWCARDPORT_H__D68316D0_2F7A_4629_8E05_08F06A97E774__INCLUDED_)
