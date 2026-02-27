#ifndef INC_YMODEM_PROTOCOL_H
#define INC_YMODEM_PROTOCOL_H

#include <stdio.h>
#include <afxmt.h>
#include "mprot.h"

#define PACKET_FLAG '\xfd'
#define PACKET_FLAG_NUM	4

#define MAX_PACKET_DATA_LEN	20480
#define MIN_PACKET_DATA_LEN	256
#define MAX_PACKET_SIZE (PACKET_FLAG_NUM + 11 + MAX_PACKET_DATA_LEN)
/*
  ****(flag)
  len, ~len
  crc
  type
*/  
#define RECEIVE_FILE_SUBDIR ""

#define DEFAULT_MAX_ERROR_NUMBER	5
#define DEFAULT_MAX_NO_ACK_NUMBER	5
#define DEFAULT_MAX_WAIT_PACKET_TIME	1200 //
#define DEFAULT_WINDOW_SIZE		10
#define DEFAULT_MAX_WAIT_RING_TIME 5000

struct CTransmitStatus
{
	BOOL m_bSend;
	CString m_strCurFile;
	DWORD m_dwFileID;
	char *m_pszData;
	long m_lCurFilePos;
	long m_lDataTransmited;
	long m_lDataTotal;
	CTransmitStatus()
	{
		m_bSend = FALSE;
		m_dwFileID = 0;
		m_pszData = NULL;
		m_lCurFilePos = 0;
		m_lDataTransmited = 0;
		m_lDataTotal = 0;
	}
};
  
struct CZModemDataBuffer
{
	char *m_pszBuffer;
	int m_cbBuffer;
	CZModemDataBuffer()
	{
		m_pszBuffer = NULL;
		m_cbBuffer = 0;
	}
	~CZModemDataBuffer()
	{
		if (m_pszBuffer)
		{
			delete [] m_pszBuffer;
		}
	}
};

typedef void (WINAPI *ZMODEMHOOK)(void *, void *);

class ZModem : public CComProtocol
{
public:
	ZModem(void *pUserData = NULL);
	~ZModem();
public:
	void Receive(CStringArray *pReceiveFiles = NULL, BOOL bWait = TRUE);
	void Send(char *pSendFiles[], int nReturnCode = 0, const char *pszReturnText = NULL);
	
public:
	//functions used in WIN32
	virtual void OnConnect();
	virtual void OnDisconnect();
	virtual void OnException();
	virtual void OnReceive();
	virtual void OnSend();
	void CancelOperation()
    {
    	m_bCancelOperation = TRUE;
	}
    void ResumeOperation()
	{
    	m_bCancelOperation = FALSE;
	}
	void SetPromptHook(ZMODEMHOOK fnPromptHook)
	{
		m_pPromptProc = fnPromptHook;
	}
	virtual void ServerTransmitProc();
    virtual void ClientTransmitProc();
    int GetErrorCode()
    {
    	return m_nErrorCode;
    }
    int GetReturnCode(CString *pstrReturnText = NULL)
    {
    	if (pstrReturnText != NULL)
    	{
    		*pstrReturnText = m_strReturnText;
    	} 
    	return m_nReturnCode;
    }
    BOOL IsBusy(int *pnAction = NULL)
	{
		if (m_bIsTransmiting && pnAction != NULL)
		{
			*pnAction = m_nAction;
		}
		return m_bIsTransmiting;
	}
	
	const char *MakeMemFileName(const char *pAddr, long lSize, long lMemAlloc = 0, DWORD lSessionID = 0)
	{
		if (lMemAlloc == 0)
		{
			lMemAlloc = lSize;
		}
		sprintf(m_szMemFileNameBuf, "#%lx:%lx:%lx:%lx", (long)pAddr, lSize, lMemAlloc, lSessionID);
		return m_szMemFileNameBuf;
	}	
	static void GetMemFileInfo(const char *pszFileName, char * &pAddr, long &lSize)
	{
		long lAddr;
		char *psz = (char *)pszFileName;
		psz++;
		lAddr  = strtol(psz, &psz, 16);
		pAddr = (char *)lAddr;
		psz++;
		lSize = strtol(psz, &psz, 16);
		//sscanf(pszFileName, "#%lx:%lx", &lAddr, &lSize);
	}
	static void GetMemFileInfo(const char *pszFileName, char * &pAddr, long &lSize, long & lMemAlloc, DWORD &lSessionID)
	{
		long lAddr;
		char *psz = (char *)pszFileName;
		psz++;
		lAddr  = strtol(psz, &psz, 16);
		psz++;
		lSize = strtol(psz, &psz, 16);
		if (*psz == '\0')
		{
			return;
		}
		psz++;
		lMemAlloc = strtol(psz, &psz, 16);
		//sscanf(pszFileName, "#%lx:%lx:%lx", &lAddr, &lSize, &lMemAlloc);
		pAddr = (char *)lAddr;
		//
		lSessionID = 0;
		if (*psz != '\0')
		{
			psz++;
			lSessionID = (DWORD)strtol(psz, &psz, 16);
		}
	}
#ifdef _WIN32
	DWORD GetTransmitThreadID()
	{
		return m_dwTransmitThreadID;
	}
#endif
	// 
	BOOL CreateRing();
	virtual BOOL HasRing();
	BOOL PeerHasDataToSend()
	{
		return m_bPeerHasDataToSend;
	}
	BOOL PassRing(BOOL bHasDataToSend = TRUE);
	BOOL ReceivedPacket();

	void SetWindowSize(int nWindowSize)
	{
		m_nWindowSize = nWindowSize;
	}
public:
 	BOOL m_bServer;
 	
protected:
	void SendFile();
	void ReceiveFile();
	int GetReceiveData(BOOL bWait);
	int GetReceiveData2(BOOL bWait);
	unsigned short CRC(char *s,int len);
	int CheckPacket();
	void BuildPacket(BOOL bPassRing, BOOL bHasDataToSend = TRUE);
	void SendPacket();
	int SendFileData();
	void InitSend();
	void EscapePacketFlag(char *pszBuffer, int nLen, int cbBuffer, int & nNewLen, int & nBytesPut);
	BOOL IsUserBreak(BOOL bPrompt = FALSE);	
	int TreateReceiveFileName();
	int SaveDataToFile(const char *pszBuffer, int cbBuffer);
	void WritePendingData();
	BOOL SwitchToReceive();

public:
	enum TransferErrorCode
	{
		EC_UserBreak = 1, 
		EC_PeerCancel,
		EC_NoAck,
		EC_TooManyErrors, 
		EC_ReadFileError,
		EC_LineDisconnected, 
		EC_PeerSend, 
		EC_NoPacket
	};

protected:
	enum PacketType
	{
		PT_FileName = 1, 
		PT_SendFromStart, 
		PT_SendFromPos, 
		PT_NextFile, 
		PT_DataPacket, 
		PT_AskAck,
		PT_NAK,
		PT_NAK2,
		PT_ACK,
		PT_FileAck, 
		PT_AllFileAck, 
		PT_AskCancelSend, 
		PT_FileEnd, 
		PT_AllFileEnd,
		PT_StartSend, 
	};
	enum TransferStatus
	{
		SS_InitSend = 1, 
		SS_StartSend, 
		SS_NextFile, 
		SS_SendFileName, 
		SS_WaitFileNameAck,
		SS_SendData, 
		SS_WaitSendDataAck, 
		SS_SendAskAck, 
		SS_SendFileEnd, 
		SS_WaitFileEndAck, 
		SS_SendAllFileEnd, 
		SS_WaitAllFileEndAck, 
		SS_CancelSend, 
		SS_AllEnd,
		SS_AllOver, 
		CS_SendRing,
		RS_InitReceive, 
		RS_ReceiveFileName, 
		RS_TreateFileName, 
		RS_AskNewFile, 
		RS_AskOldFile, 
		RS_AskNextFile, 
		RS_WaitNameReceiveData, 
		RS_TreateReceiveData, 
		RS_WaitDataReceive, 
		RS_SendAck, 
		RS_SendNak,
		RS_SendNak2, 
		RS_SendFileNameAck, 
		RS_AllEnd,
		RS_SendFileEndAck,  
		RS_SendAllFileEndAck, 
		RS_CancelReceive, 
		RS_AllOver,
	};
	enum SendFileDataResult
	{
		SD_SendContinue, 
		SD_SendEnd
	};
	enum FileStatus
	{
		TFN_NewFile, 
		TFN_OldFile, 
		TFN_ExistFile, 
		TFN_FileError	
	};
	enum ReceiveDataResult
	{
		RD_CancelTransfer,
		RD_NoData, 
		RD_ReceiveError, 
		RD_ReceiveDataOK,
		RD_OverRun
	};
    
#ifdef _WIN32
    HANDLE m_hTransmitThread;
	DWORD m_dwTransmitThreadID;
#endif
    //
    BOOL m_bCancelOperation;
	BOOL m_bIsTransmiting;	
	int m_nAction;
	//
	FILE *m_pfCurrentFile;    
	long m_lStartPos;
	//
	char **m_pstrSendFile;
	int m_nFileIndex;
	//
	int m_nTransferStatus;
	int m_nErrorCode;
	int m_nErrorNumber;
	int m_nMaxErrorNumber;
	int m_nNoAckNumber;
	int m_nMaxNoAckNumber;
	//
	char m_szReceiveBuf[MAX_PACKET_SIZE];
	int m_nReceiveDataSize;
	char m_szSendBuf[MAX_PACKET_SIZE];
	int m_nSendPacketSize;
	//
	int m_nWindowSize;
	int m_nWindowNumber;
	//
	int m_nPacketDataLen;
	//
	int m_nMaxWaitPacketTime; // milli second
	//
	CString m_strFileName;
	CTime m_tmFile;
	int m_nFileAttrib;
	//
	long m_lDataTransmited;
	long m_lDataTotal;
	int m_nTransmitFileNum;
	//	
	int m_nReturnCode;
	CString m_strReturnText;
	CStringArray *m_pReceiveFiles;
	CString m_strReceiveFilePath;
	//
	BOOL m_bReceiveWait;
	//
	char *m_pszMemData;
	long m_lMemData;
	long m_lMemAlloc;
	BOOL m_bMemFile;
	DWORD m_lSessionID;
	//
	char m_szMemFileNameBuf[40];
	//
	ZMODEMHOOK m_pPromptProc;
	//
	BOOL m_bHasRing;
	DWORD m_dwMaxWaitRingTime;
	//
	DWORD m_dwLastReceiveTime;
	BOOL m_bEverReceived;
	BOOL m_bPeerHasDataToSend;
	//
	CPtrList m_lsSendData;
	CPtrList m_lsReceiveData;
};

#endif

