//xbase.h
#ifndef INC_XBASE_H
#define INC_XBASE_H

#include <time.h>

//struct for xbase
#define DBF_OPEN_ERROR		-1
#define DBF_LOCK_ERROR		-2
#define DBF_UNLOCK_ERROR	-3
#define DBF_INVALID			-4
#define DBF_NOTOPEN			-5
#define DBF_GERNEL_ERROR	-6
#define DBF_ACCESS_ERROR	-7

#define DBF_ACCESS_READ	    0x0001
#define DBF_ACCESS_UPDATE	0x0002
#define DBF_ACCESS_DELETE	0x0004
#define DBF_ACCESS_APPEND	0x0008

#define DBF_ACCESS_ALL		0x000F

#define DBF_OPEN_EXCLON		0x0100
#define DBF_OPEN_EXCLOFF	0x0200
#define DBF_OPEN_READONLY	0x0400


#define DBF_TOP		0
#define DBF_EOF		-1


struct FileFlag
{
  unsigned char  flag;           //0x03
  unsigned char  date[3];        //Record date
  long  		 RecordSum;     //Total record sum
  unsigned short dbfHeadSize;   //The size of *.dbf file's head
  unsigned short RecordLen;     //A single record's size
  unsigned char  Reserve[20];   //Reserved
};

struct FieldDescr
{
     char          FieName[11]; // field  name
     unsigned char FieType;     // field type  example:N;C;D etc
     unsigned long BegPos;       // The first field is 1 ,the others is BegPos + Seglen
     unsigned char FieLen;      // field length
     unsigned char DotLen;      //float dot length
     unsigned char reserve[14];
};

class DataBase
{
public:
	DataBase();
	~DataBase();
	long	Open(const char* dbfName,int nMode = DBF_OPEN_READONLY);
	void	Close();
	long	Append(int nCount = 1, const char* pData = NULL);
	long	Update(const char* pData);
	long	Update(const char* pData, const char* strFieName);
	long	Update(double dData, const char* strFieName);
	long	Update(long   lData, const char* strFieName);
	long	Submit();
	long	DeleteAll();

	char*	LocateFor(const char* strKey, const char* strValue,int nValLen);
	char*	Continue();
	char*	GoTop();
	char*	GoBottom();
	char*	GoTo(long nRecord);
	char*	Skip(long nStep = 1);
	BOOL	Refresh();

	char*	GetFieldBuffer(int nFieCode,int& nFieLen);
	char*	GetFieldBuffer(const char* strFieName,int& nFieLen);

	char*	CompFieldBuffer(int nFieCode,const char* pRecord,int& nFieLen);
	char*	CompFieldBuffer(const char* strFieName,const char* pRecord,int& nFieLen);

	int		CompRecord(const char* pRecord);
#ifdef _WIN32
	long	CopyToMemory(char* pMemory,long nFirst = -1,long nCount = -1);
#else
	long	CopyToMemory(char _huge* pMemory,long nFirst = -1,long nCount = -1);
#endif		
	long	GetRecordNum();
	int		GetRecordLength();
	long	GetTotalLength();
	time_t	GetLastUpdateDate();
	
protected:
	unsigned char LockRecord(int nHandle,long lOffset,unsigned short nLen);
	unsigned char UnLockRecord(int nHandle,long lOffset);
	
	void BulidDbfBuffer(const char* pData, int nBufferLen, int nDataLen = -1);
	long GetRecordOffset(long nRecord);
	FieldDescr* GetFieldDescr(const char* strFieName);
	
protected:
	FILE*	m_dbfFP;
	char*	m_pRecordBuffer;
	char*	m_pFileHead;
	long	m_nCurpos;
	int		m_nMode;

	char*	m_strValue;
	int		m_nOffset;

	HANDLE	m_hInitData;
	char*	m_pBuffer;
};

#endif
