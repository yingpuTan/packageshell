//fileobj.h  -- data struct for data file
#ifndef INC_FILEOBJ_H
#define INC_FILEOBJ_H
#pragma	pack(1)

//文件打开方式
//所有文件都以只读或读写、共享、二进制方式打开
//缺省方式：创建一个新文件，如果文件存在，内容不变。
#define PF_OPEN_ONLY	0x0001	//如果文件不存在，打开失败。
#define PF_OPEN_TRUN	0x0002	//如果文件存在，长度置为零。
#define PF_READ_ONLY	0x0004	//打开文件，只读。
#define PF_CREATE_ONLY	0x0008	//如果文件存在，打开失败，否则创建一个新文件。

//文件类型
#ifdef  _USE_MEMPAGE
#define PF_PAGE_FILE	0x1000		//内存页面读写缓冲文件
#endif

#define PF_DISK_FILE	0x2000		//磁盘文件
#define PF_MEM_FILE		0x3000		//内存文件
#define PF_MAP_FILE		0x4000		//内存共享文件

/////////////////////////////////////////////////////////////////////////////
// 内存共享文件

#define MF_SENDING		0x10000		//正在发送
#define MF_RECEIVED		0x40000		//收到数据
#define MF_SENDOVER		0x80000		//发送数据完毕


struct MapFileHead
{
	DWORD	m_dwSize;		//共享内存总长度
	USHORT	m_nHeadSize;	//结构‘MapFileHead’的大小
	short	m_nReference;	//已经打开的个数
	DWORD	m_dwStatus;		//当前状态 MF_XXXXX
	DWORD	m_dwLength;		//实际使用的长度

	MapFileHead()
	{
		memset(this, 0, sizeof(MapFileHead));
	}
};

struct MapFileObj
{
	HANDLE	m_hMapHandle;				//共享内存句柄
	HANDLE	m_hMapEvent;				//加锁事件句柄
		
	MapFileHead*	m_pMapHead;			//文件头
	char*			m_pDataBuffer;		//文件内容

	MapFileObj()
	{
		memset(this, 0, sizeof(MapFileObj));
	}
};

/////////////////////////////////////////////////////////////////////////////
// CSupperFileObj

class CFile;

#ifdef  _USE_MEMPAGE
class CPageFile;
#endif

class CSupperFileObj : public CObject
{
protected:
	DECLARE_DYNCREATE(CSupperFileObj)
public:
// Constructors
	CSupperFileObj();
	CSupperFileObj(int hFile);
#ifdef  _USE_MEMPAGE
	CSupperFileObj(CPageFile* pPageFile);
#endif
	CSupperFileObj(void* pBuffer, long lCount);
	CSupperFileObj(LPCTSTR lpszFileName, UINT nOpenFlags);

// Attributes
	BOOL IsOpen() const; 
	long GetPosition() const;
	BOOL GetStatus(CFileStatus& rStatus) const;

	CString GetFileDirPath() const;
	CString GetFileName() const;
	CString GetFileTitle() const;
	CString GetFilePath() const;

// Operations
	virtual BOOL Open(LPCTSTR lpszFileName, UINT nOpenFlags);

	virtual BOOL OpenMapFile(LPCTSTR lpszFileName, UINT nOpenFlags, DWORD dwLength);

	BOOL ReOpen();
	long SeekToEnd();
	void SeekToBegin();

	BOOL CopyFile(const TCHAR* szFileName);
	BOOL CopyFile(CSupperFileObj* pFile);
// Overridables

	virtual LONG Seek(LONG lOff, UINT nFrom);
	virtual long SetLength(long lNewLen);
	virtual long GetLength();

	virtual long Read(void* lpBuf, long lCount);
	virtual long Write(const void* lpBuf, long lCount, long lRepeat = 1);
	virtual long Insert(const void* lpBuf, long lCount, long lRepeat = 1);

	virtual void Close();

	virtual BOOL IsValidFile() 
	{ 
		return (m_pFileObj != NULL);
	}
//only for memory files
	void* GetDataBuffer();
	BOOL  WriteToDisk(CFile* pFile);
	BOOL  WriteToDisk(const TCHAR* lpszFileName);
	BOOL  ReadFromDisk(CFile* pFile);
	BOOL  ReadFromDisk(const TCHAR* lpszFileName);
protected:
//only for map files
	BOOL WaitForStatus(DWORD dwStatus, DWORD dwValue, long lTimeOut = 0);
	BOOL SetStatus(DWORD dwStatus, DWORD dwValue);
// Implementation
public:
	virtual ~CSupperFileObj();

protected:
	UINT	m_nOpenFlags;
	CString	m_strFileName;
private:
	char*	m_pFileObj;
	long	m_lLength;
	long	m_lPosition;
};

#pragma pack()
#endif
