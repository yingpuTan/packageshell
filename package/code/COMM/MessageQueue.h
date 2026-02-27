#ifndef  _MESSAGE_QUEUE_H
#define  _MESSAGE_QUEUE_H
#include <list>
#pragma pack(1)
template<typename T, int time = 5000>
class CMessageQueue
{
public:
	CMessageQueue(){};
	virtual ~CMessageQueue()
	{
		empty();
	};

public:
	bool  push_data(T* pData)
	{
		CSingleLock lock(&m_mutext);
		if(!lock.Lock(time))
			return false;

		m_data.push_back(pData);

		lock.Unlock();
		return true;
	}

	T*	  pop_data()
	{
		T* pData = NULL;

		CSingleLock lock(&m_mutext);
		if(!lock.Lock(time))
			return NULL;

		if(m_data.empty())
			return NULL;

		pData = *(m_data.begin());
		m_data.pop_front();		

		lock.Unlock();
		return pData;
	}

	void empty()
	{
		CSingleLock lock(&m_mutext);
		if(!lock.Lock(time))
			return;

		std::list<T*>::iterator iter = m_data.begin();
		while(iter != m_data.end())
		{
			delete *iter;
			iter ++;
		}

		m_data.erase(m_data.begin(), m_data.end());
		lock.Unlock();
	}
protected:
	std::list<T*> m_data;
	CMutex		    m_mutext;
};
#pragma pack()
#endif