//pagefile.h  -- data struct for data file
#ifndef INC_PAGEFILE_H
#define INC_PAGEFILE_H
#pragma	pack(1)

#include <fcntl.h>
class CPageFile;
struct CFileReference
{
	CPageFile *m_pFile;
	long m_lFilePos;
	CFileReference()
	{
		m_pFile = NULL;
		m_lFilePos = 0;
	}
};

struct CPageInfo
{
	CPageInfo *m_pNextPhyPage;
	CPageInfo *m_pNextLogPage;
	CPageInfo *m_pPrevLogPage;
	char m_nUseCount;
	char m_nSwapFlag;

	char _huge* m_pBuffer;
	long m_lPageNo;
	DWORD m_dwStartTime;
	CPageFile *m_pFile;
	CPageInfo()
	{
		m_pNextPhyPage = NULL;
		m_pNextLogPage = NULL;
		m_pPrevLogPage = NULL;
		m_nUseCount = 0;
		m_nSwapFlag = 0;
		m_pBuffer = NULL;		
		m_lPageNo = 0;
		m_dwStartTime = GetTickCount();
		m_pFile = NULL;
	}
};

class CPageFile : public CObject
{
public:
	CPageFile(int nBuckets = 0);
	~CPageFile();
	CFileReference*  Open(const char *pszName, int nMode, int shFlag);
	long  Read(char _huge *pszBuffer, long cbBuffer, long lOffset);
	long  Write(char _huge *pszBuffer, long cbBuffer, long lOffset);	
	int   Close(CFileReference* pRefr);
	BOOL  CanClose();
	long  GetFileLength();
	void WritePageToFile(BOOL bAll = FALSE);
	CString GetFileName() { return m_strFileName; }
	void FreePage(CPageInfo *pPage);
	int  WriteToFile(void * pBuffer, unsigned int lBuffer, long lOffset);
protected:
	CPtrArray	m_pFileRefr;
	CString		m_strFileName;
	long		m_lFileLength;
	int			m_hFileHandle;
	CPtrArray	m_pFileRefrs;
protected:
	int  ReadFromFile(void * pBuffer, unsigned int lBuffer, long lOffset);
protected:
	CPageInfo* Lookup(long lPageNo, BOOL bAutoAdd = FALSE);	
protected:
	CPageInfo _huge**  m_ppHashHead;
	int		m_nBuckets;
};

class CPageFileWnd : public CWnd
{
// Construction
public:
	CPageFileWnd();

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
protected:
	// Generated message map functions
	//{{AFX_MSG(CPageFileWnd)
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnDestroy();
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

#define PAGEFILE CFileReference

PAGEFILE* pgfOpen(const char* pszName, int nMode, int shFlag);

long pgfRead(void _huge* pBuffer, long cbBuffer, PAGEFILE* pfRefr);		
long pgfWrite(void _huge* pBuffer, long cbBuffer, PAGEFILE* pfRefr);
long pgfSeek(PAGEFILE* pfRefr, long lOffset, int nOrgin);
long pgfTell(PAGEFILE* pfRefr);
long pgfLength(PAGEFILE* pfRefr);
BOOL pgfClose(PAGEFILE* pfRefr);

#pragma pack()
#endif

