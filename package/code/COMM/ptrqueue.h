//ptrqueue.h --
#ifndef INC_PTRQUEUE_H
#define INC_PTRQUEUE_H

#include <afxcoll.h>

class CPtrQueue : public CPtrList
{
public:
	CPtrQueue(int nTotal = 20);
	~CPtrQueue();

	BOOL AddTail(const char* pBuffer, long lSize);
	long GetHead(char* pBuffer, long lSize);
	long ExamHead();
	void DeleteAll();
	int  GetMaxCount() { return m_nTotal; }
protected:
	int	 m_nTotal;
};

#endif