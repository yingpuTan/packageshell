#ifndef dbffile_h
#define dbffile_h
#include <afxmt.h>

class CDbfFile : public CFile
{
public:
	CDbfFile();
	CDbfFile(int hFile);
	CDbfFile(LPCTSTR lpszFileName, UINT nOpenFlags);
	CDbfFile(LPCTSTR lpszFileName, long lRecordLen, long lRecordSum);

// Operations
	BOOL OpenMapFile(LPCTSTR lpszFileName, long lRecordLen, long lRecordSum);
	long UpdateRecord(UINT nRecord,char* pData);
	long ReadRecord(char* pData, UINT nRecord);

	virtual LONG Seek(LONG lOff, UINT nFrom);
	virtual UINT Read(void* lpBuf, UINT nCount);
	virtual void Write(const void* lpBuf, UINT nCount);

	virtual void LockRange(DWORD dwPos, DWORD dwCount);
	virtual void UnlockRange(DWORD dwPos, DWORD dwCount);

	virtual void Close();

	long	GetRecordLen();
	long	GetRecordSum();

	BOOL IsOpen();
protected:
	HANDLE	m_hMapHandle;	
	char*	m_pMapBuffer;
	char*	m_pMapBufferMaped;
	HANDLE	m_hMapEvent;
	long	m_lRecordLen;
	long	m_lRecordSum;
	long	m_lPosition;

	CMutex	m_mutex;
};


#endif
