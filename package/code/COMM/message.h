#ifndef _INC_MESSAGE_H
#define _INC_MESSAGE_H

/////////////////////////////////////////////////////////////////////////////
#define	MI_READ			0x0001		
#define	MI_HTML			0x0002

#define	MI_SUBDIR		0x0100
#define	MI_SAMEDIR		0x0200		
#define	MI_NODIR		0x0400
#define	MI_FULLPATH		0x0800

#define MI_VERSION2		1
/////////////////////////////////////////////////////////////////////////////
//CFilePathTree
class CFilePathTree
{
public:
	CFilePathTree(const char* pszFileName);
	~CFilePathTree();
	
	CString GetFileName() { return m_strFileName; }
	void SetFileName(const char* pszFileName);
	CPtrArray* GetChildrenArray();

	void ReadDir(const char* pszParent, const char* pszFileName, int nMode, CTime* ptmBegin = NULL, CTime* ptmEnd = NULL);
	void GetFilePath(const char* pszParent, CStringArray& ayFilePath, int nMode);
protected:
	CString		m_strFileName;
	CPtrArray	m_ayChildren;
};
/////////////////////////////////////////////////////////////////////////////
//CMessageInfo
class CMessageGroup;
class CMessageInfo
{
public:
	CMessageInfo();
	CMessageInfo(short nCode, const char* pszName, const char* pszPath, long lOptions = 0);

	BOOL GetMessageFileName(const char* pName, int nMode, CStringArray& ayFileName, CTime* ptmBegin = NULL, CTime* ptmEnd = NULL);
	
	const CMessageInfo& operator=(const CMessageInfo& dataSrc);

	short	GetMessageInfoCode() { return m_nCode; }
	CString GetMessageInfoName() { return m_strName; }
	CString GetMessageInfoPath() { return m_strPath; }
	CString GetMessageParentPath();

	void SetLastTimeString(const char* pszTime);
	CString GetLastTimeString();
	
	void SetSchedule(const char* pszSchedule);
	CString GetSchedule() { return m_strSchedule; }
	BOOL IsInSchedule(CTime* ptNow);

	friend CArchive& AFXAPI operator<<(CArchive& ar, CMessageInfo msg);
	friend CArchive& AFXAPI operator>>(CArchive& ar, CMessageInfo& rmsg);
protected:
	short	m_nCode;
	long	m_lOptions;
	CString	m_strName;
	CString m_strPath;
	CTime	m_tmLastTime;
	CString	m_strSchedule;
	
	friend class CMessageGroup;
};

/////////////////////////////////////////////////////////////////////////////
//CMessageGroup
class CMessageGroup : public CObject
{
protected:
	DECLARE_SERIAL(CMessageGroup)
	CMessageGroup();
public:
	CMessageGroup(const char* pszMessageName, const char* pszParentPath = NULL, long lOptions = 0);
	~CMessageGroup();
	
	BOOL InitMessageGroup(const char* pszParentPath, long lOptions = 0);
	CString GetMessageGroupName() { return m_strMessageName; }

	int GetMessageInfoCount();				

	void SetMessageInfoPath(short nCode, const char* pszPath);
	void SetMessageInfoPath(const char* pszName, const char* pszPath);
	
	void SetMessageInfoLastTime(short nCode, CTime tm);
	BOOL GetMessageInfoLastTime(short nCode, CTime &tm);

	CMessageInfo* FindMessageInfo(short nCode);
	CMessageInfo* FindMessageInfo(const char* pszName);
	
	CMessageInfo* GetMessageInfoBuffer();

	const CMessageGroup& operator=(const CMessageGroup& dataSrc);
	
	virtual void Serialize(CArchive& ar);
protected:
	int  FindMessageInfoIndex(short nCode);
	int  FindMessageInfoIndex(const char* pszName);
protected:
	CMessageInfo* m_pMessage;

	CString m_strMessageName;
};

////////////////////////////////////////////////////////////////////////////
// CMessageGroupArray - base class 
class CMessageGroupArray : public  CObArray
{
	DECLARE_SERIAL(CMessageGroupArray)
public:
	CMessageGroupArray() : CObArray() {}
	~CMessageGroupArray();
    void DeleteAll();
	CMessageGroup* FindMessage(const char* szMessageName);
	CMessageGroup* FindMessage(int nIndex);
	int Add(CMessageGroup* pMessage);
	void RemoveAt(const char* szMessageName);
	void RemoveAt(int nIndex);
protected:
	int FindMessageIndex(const char* szMessageName);
};

////////////////////////////////////////////////////////////////////////////
// CMessageNews - base class 
//提取标题时的判断依据
//标题只有一行
struct TitleKey
{
	short	m_nSearchLine;			//查询文本中的前几行
	char	m_szKeyWord[17];		//查询的关键词
	short	m_nTitleLine;			//文本中的第几行做为标题
	char	m_szTitleBegin[9];		//标题从起始行的第几个字符开始或从某字符串后开始
	TitleKey()
	{
		memset(this, 0, sizeof(TitleKey));
		m_nSearchLine = 1;
	}
};

//内容分类时的判断依据
struct ClassKey
{
	char	m_cCode;				//分类代码
	char	m_szName[17];			//分类名称
	char	m_szKeyWord[128];		//查询关键字
	ClassKey()
	{
		memset(this, 0, sizeof(ClassKey));
	}
};

//提取代码时的判断依据
//合法的含义是此数字串为代码
struct SplitCode
{
	char	m_szLeftInclude[128];		//代码左边的合法字符
	char	m_szRightInclude[128];		//代码右边的合法字符
	char	m_szExclusion[128];			//代码两边八个字符内的不合法字符
	SplitCode()
	{
		memset(this, 0, sizeof(SplitCode));
	}
};

//提取的代码
struct CodeText
{
	char	m_szCode[7];		//证券代码
	int		m_nBeginLine;		//开始的行（含）
	int		m_nEndLine;			//结束的行（不含）	
	CodeText()
	{
		memset(this, 0, sizeof(CodeText));
	}
};

class CSupperFileObj;
class CMessageNews
{
public:
	CMessageNews();
	virtual ~CMessageNews();
	void BuildKey(const char* pszConfigFile = NULL);
	void HandleNews(const char* pszFileName, int nOpenFileType, const char* pszTitle, const char* pszText, int nLen);

	static CString SplitFileNameToData(const char* pszFileName, short& nMessageCode, long& lDate);
	static CString BuildFileName(short nMessageCode, const char* pszCode, long lDate);
protected:
	void EmptyKey();
	BOOL BuildEmptyTitleHtml(CSupperFileObj* pFile, const char* pszTitle);
	int  SplitTextToLine(const char* pszText, int nLen, CStringArray& ayText, BOOL bChange = TRUE);
	
	int  SplitCodeInText(CStringArray& ayText, CPtrArray& ayCode);
	int  ClassText(CStringArray& ayText, int nBeginLine, int nEndLine);
	
	CString PickTitle(CStringArray& ayText, int nBeginLine, int nEndLine);

	BOOL WriteHtmlFile(const char* pszFileName, CStringArray& ayText, int nBeginLine, int nEndLine, const char* pszExtra = NULL);
	void InsertHtmlContent(CStringArray& ayHtml, const char* pszHtml, const char* pszName);
protected:
	TitleKey*	m_pTitleKey;
	int			m_nTitleKey;
	
	ClassKey*	m_pClassKey;
	int			m_nClassKey;
	
	SplitCode	m_SplitCode;
};

#endif