#include "stdafx.h"
#include "Lock.h"


///////////////////////////////////////////////////////////////////////////////
// CMutex Implement
///////////////////////////////////////////////////////////////////////////////
void CMutex::lock()
{
	EnterCriticalSection(&m_cs);
}

void CMutex::unlock()
{
	LeaveCriticalSection(&m_cs);
}

CMutex::CMutex()
{
	InitializeCriticalSection(&m_cs);
}

CMutex::~CMutex()
{
	DeleteCriticalSection(&m_cs);
}


///////////////////////////////////////////////////////////////////////////////
// CLock Implement
///////////////////////////////////////////////////////////////////////////////

CLock::CLock() : m_pMutex(NULL)
{

}

CLock::CLock(CMutex& mutex) : m_pMutex(&mutex)
{
	if(m_pMutex)
		m_pMutex->lock();
}

CLock::~CLock() 
{
	if(m_pMutex)
		m_pMutex->unlock();
}

void CLock::Lock(CMutex& mutex)
{
	m_pMutex = &mutex;

	if(m_pMutex)
		m_pMutex->lock();
}