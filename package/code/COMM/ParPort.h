
#ifndef INC_PAR_PORT_H
#define INC_PAR_PORT_H

#include "PortObj.h"

class CParPort : public CPortObject
{
public:
	~CParPort()
	{
		Close();
	}
	virtual BOOL Open(LPCSTR lpszPortName, int cbInQueue, int cbOutQueue, DWORD dwBaudRate = 0);
	virtual BOOL Close();
	//
	virtual int Send(LPSTR lpszBuffer, int cbBuffer)
	{
		return abs(WriteComm(m_hComm, lpszBuffer, cbBuffer));
	}
	// return value : bytes of data sended, less than 0 if error occurs
	virtual int Receive(LPSTR lpszBuffer, int cbBuffer);
	// return value : bytes of data received, less than 0 if error occurs
	//
	virtual void FlushCommBuffer(BOOL bClearInput, BOOL bClearOutput)
	{
	}
	//
	virtual int GetCountOfBytesInInQueue(int nRef);
	virtual BOOL IsOutQueueEmpty();
	//
	virtual BOOL IsDuplex()
	{
		return FALSE;
	}
	//
	virtual void SetIoDirection(int nDirection);
protected:
	virtual BOOL Reopen()
	{
		return TRUE;
	}
};

#endif
