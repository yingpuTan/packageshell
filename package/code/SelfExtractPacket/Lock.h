
#pragma once

#include <Windows.h>

class CMutex
{
	CRITICAL_SECTION m_cs;
public:
	void lock();
	void unlock();
	CMutex();
	~CMutex();
};


class CLock
{
	CMutex*	m_pMutex;
public:
	CLock();
	CLock(CMutex& mutex);
	~CLock();

	void Lock(CMutex& mutex);
};