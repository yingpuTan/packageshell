//mempage.h  -- data struct for data file
#ifdef  _USE_MEMPAGE
#ifndef INC_MEMPAGE_H
#define INC_MEMPAGE_H
#pragma	pack(1)
//页面定义
#define PF_PAGE_SIZE	512		//页面大小
#define PF_HASH_BUCKET	97		//页面文件哈希表桶的个数

struct CPageInfo;
struct CPageBufferHeadInfo	//页面内存头结构
{
	char	m_szBufferID[16];		//页面内存ID
	long	m_nPageTotal;			//页面总数
	long	m_nPageLow;				//页面使用最高阀值
	short	m_nMaxWrite;			//同时写的最大页面数
	short	m_nSwapSpeed;			//页面交换速度
	long	m_nCurValPage;			//当前可用页面数
	short	m_nHoldTime;			//无用页面最长保留时间(秒)
	short	m_nScanTime;			//扫描页面时间间隔(秒)
	long	m_nValPageHead;			//可用页面链表头
	long	m_nUsePageHead;			//已用页面链表头
	long	m_nUsePageTail;			//已用页面链表尾
	short	m_nFileTotal;			//页面文件总数
	CPageBufferHeadInfo()
	{
		memset(this, 0, sizeof(CPageBufferHeadInfo));
		strcpy(m_szBufferID, "yyyKernelPage");
		m_nPageTotal = 4096;
		m_nPageLow   = (long)(m_nPageTotal * 0.2);
		m_nMaxWrite  = 2;
		m_nCurValPage = m_nPageTotal;
		m_nHoldTime  = 120;
		m_nScanTime	 = 60;
		m_nValPageHead = 0;
		m_nUsePageHead = -1;
		m_nUsePageTail = -1;
		m_nFileTotal = 20;
	}
};

struct CPageInfo	//页面结构
{
	long	m_nNextPhyPage;		//下一个物理页面索引：指的是页面的物理位置单向链表
	long	m_nNextLogPage;		//下一个逻辑页面索引：指的是被文件引用的页面双向链表
	long	m_nPrevLogPage;		//前一个逻辑页面索引：指的是被文件引用的页面双向链表
	short	m_nFile;			//引用本页面的文件索引
	
	char	m_nUseCount;		//使用频率
	char	m_nSwapFlag;		//磁盘交换标志：可以交换、交换完毕可以释放

	long	m_lPageNo;			//页面所代表的文件物理位置
	DWORD	m_dwStartTime;		//最近一次磁盘交换时间
	char	m_pBuffer[PF_PAGE_SIZE];		//页面内容
	CPageInfo()
	{
		InitData();
	}
	void InitData()
	{
		memset(this, 0, sizeof(CPageInfo));
		
		m_nNextPhyPage = -1;
		m_nNextLogPage = -1;
		m_nPrevLogPage = -1;
		m_nFile		   = -1;
		m_dwStartTime  = time(NULL);
	}
};

class CPageFileWnd : public CWnd	//页面文件定时扫描窗口
{
// Construction
public:
	CPageFileWnd(int nScanTime);

// Attributes
public:
// Operations
public:
	BOOL Create();
// Implementation
public:
	virtual ~CPageFileWnd();
protected:	
	int		m_nMinutes;
	int		m_nScanTime;
protected:
	// Generated message map functions
	//{{AFX_MSG(CPageFileWnd)
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnDestroy();
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

struct CPageFileSharedData		//页面文件共享数据结构
{
	char	m_szFileName[128];		//文件名
	short	m_nReference;			//文件引用数
	long	m_lFileLength;			//文件长度
	long	m_pHashHead[PF_HASH_BUCKET];	//哈希表
	CPageFileSharedData()
	{
		InitData();
	}
	void InitData()
	{
		memset(this, 0, sizeof(CPageFileSharedData));
		for(int i = 0; i < PF_HASH_BUCKET; i++)
		{
			m_pHashHead[i] = -1;
		}
	}
};

class CPageFile		//页面文件结构
{
public:
	CPageFile();
	BOOL  IsOpened();
	void  InitData(CPageFileSharedData* pSharedData = NULL);
	long  Read(char *pszBuffer, long cbBuffer, long lOffset);
	long  Write(char *pszBuffer, long cbBuffer, long lOffset);	
	long  GetFileLength();
	BOOL  GetStatus(struct _stat* pStatus);
	BOOL  SetFileLength(long lLength);
	int   Close(BOOL bAll = FALSE);

	CString GetFilePath();

private:
	BOOL  Open(const char * pszName, UINT nMode);
	void  WritePageToFile(BOOL bAll = FALSE);
	int   WriteToFile(void * pBuffer, long lBuffer, long lOffset, BOOL bCanOutside);
	void  FreePage(long nIndex);
	int   ReadFromFile(void * pBuffer, long lBuffer, long lOffset);
	long  Lookup(long lPageNo, BOOL bAutoAdd = FALSE);	
private:
	int		m_hFileHandle;			//文件句柄
	int		m_nReference;			//文件引用数
	CPageFileSharedData* m_pSharedData;	//共享数据

	friend CPageFile* gpfOpenPageFile(const char* pszName, UINT nMode);
	friend class CPageFileWnd;
};

#endif
#endif // _USE_MEMPAGE
