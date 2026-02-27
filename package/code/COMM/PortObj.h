
#ifndef INC_PORT_OBJECT_H
#define INC_PORT_OBJECT_H

class CPortObject : public CObject
{
public:
	CPortObject();
	virtual ~CPortObject();
	//
	virtual BOOL Open(LPCSTR lpszPortName, int cbInQueue, int cbOutQueue, DWORD dwBaudRate = 0) = 0;
	virtual BOOL Close()
	{
		return FALSE;
	}
	//
	BOOL CanSend(); // determine whether we can send data now
	virtual int Send(LPSTR lpszBuffer, int cbBuffer) = 0;
	// return value : bytes of data sended, less than 0 if error occurs
	virtual int Receive(LPSTR lpszBuffer, int cbBuffer) = 0;
	// return value : bytes of data received, less than 0 if error occurs
	//
	BOOL UnReceive(LPCSTR lpszBuffer, int cbBufer);
	virtual void FlushCommBuffer(BOOL bClearInput, BOOL bClearOutput) = 0;
	//
	virtual int GetCountOfBytesInInQueue(int nRef) = 0;
	BOOL IsInQueueEmpty()
	{
		return GetCountOfBytesInInQueue(1) == 0;
	}
	virtual BOOL IsOutQueueEmpty()
	{
		return FALSE;
	}
	//
	BOOL WritePendingData();
	//	
	virtual BOOL IsDuplex() = 0;
	//
	virtual void SetIoDirection(int nDirection)
	{
	}

protected:
	void Cleanup();
	virtual BOOL Reopen() = 0;
	//
	int WriteComm(HANDLE hComm, LPCSTR lpszBuffer, int cbBuffer);
	int ReadComm(HANDLE hComm, LPSTR lpszBuffer, int cbBuffer);
protected:
	CString m_strPortName;
	HANDLE m_hComm;
	//
	OVERLAPPED m_ReadOverlapped;
	OVERLAPPED m_WriteOverlapped;
	BOOL m_bWriteBlocked;
	//
	char m_szUnReceiveBuffer[20];
	int m_nUnReceiveIndex;
};

#endif
