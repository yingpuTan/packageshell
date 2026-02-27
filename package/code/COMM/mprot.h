
#ifndef INC_COM_PROTOCOL_H
#define INC_COM_PROTOCOL_H

#include "PortObj.h"

class CComProtocol : public CObject
{
public:
	CComProtocol(void *pUserData = NULL)
	{
		m_pPort = NULL;
		m_pUserData = pUserData;
	}
	~CComProtocol()
	{
		if (m_pPort != NULL)
		{
			delete m_pPort;
			m_pPort = NULL;
		}
	}
	
public:
	virtual void OnConnect()
	{
	}
	virtual void OnDisconnect()
	{
	}
	virtual void OnReceive()
	{
	}
	virtual void OnSend()
	{
	}
	virtual void OnException()
	{
	}
//implementation 
public:
	virtual void SetPortObject(CPortObject *pPort)
	{
		m_pPort = pPort;
	}

	CPortObject *GetPortObject()
	{
		return m_pPort;
	}	
protected:
	CPortObject *m_pPort;	
	void * m_pUserData;
};

#endif
