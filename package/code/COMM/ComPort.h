
#ifndef INC_COM_PORT_H
#define INC_COM_PORT_H

#include "PortObj.h"

#define XON_CHAR '\x11'
#define XOFF_CHAR '\x13'

#define ESCAPE_CHAR '\xdc'

#define XON_LIMIT	100
#define XOFF_LIMIT	100

class CComPort : public CPortObject
{
public:
	CComPort();
	~CComPort();
	virtual BOOL Open(LPCSTR lpszPortName, int cbInQueue, int cbOutQueue, DWORD dwBaudRate = 0);
	virtual BOOL Close();
	//
	virtual int Send(LPSTR lpszBuffer, int cbBuffer);
	// return value : bytes of data sended, less than 0 if error occurs
	virtual int Receive(LPSTR lpszBuffer, int cbBuffer);
	// return value : bytes of data received, less than 0 if error occurs
	//
	virtual void FlushCommBuffer(BOOL bClearInput, BOOL bClearOutput);
	//
	virtual int GetCountOfBytesInInQueue(int nRef);
	virtual BOOL IsOutQueueEmpty();
	//
	virtual BOOL IsDuplex()
	{
		return TRUE;
	}

protected:
	BOOL ConfigurePort();
	void Cleanup(); // cleanup resources allocated
	virtual BOOL Reopen();
	BOOL Open();
protected:
	int m_cbInQueue;
	int m_cbOutQueue;
	DWORD m_dwBaudRate;
	char *m_pszOutBuffer;
};

#endif
