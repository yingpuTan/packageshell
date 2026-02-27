// DataFile.h: interface for the CHXDataFile class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DATAFILE_H__DAEADC1E_2D80_4A54_89C7_36D99B06E1A0__INCLUDED_)
#define AFX_DATAFILE_H__DAEADC1E_2D80_4A54_89C7_36D99B06E1A0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#pragma pack(1)

#define		IDS_LC_ERR_PWD_LEN		0x0001
#define		IDS_LC_ERR_BADVER		0x0002
#define		IDS_LC_ERR_PWD_EMPTY	0x0003
#define		IDS_LC_ERR_PWD_BAD		0x0004
#define		IDS_LC_ERR_NEWMEM		0x0005


enum {DATAFILE_OPEN, DATAFILE_CLOSE};

#define FFILE_FLAG      "HXLC"          // 数据文件头标志
#define FTABLE_FLAG     "HXTBL"         // 数据表头标志

// 版本1.0 使用的定义
#define FDF1_VERSION    0x10000         // 数据文件版本号
#define FDF1_HEADSIZE   200             // 1。0版本的数据文件头大小。

#define FDT1_VERSION    0x10000         // 数据表版本号
#define FDT1_HEADSIZE   100             // 1。0版本的数据文件头大小。

#define FDF_OLDVERSION		0x10001         // 无压缩老版本
#define	FDF_VERSION			0x10002			// 有压缩的当前版本

// 数据表中某一类的数据类型

enum FinaceDataType
{
	FDT_STRING = 0x0000,      // 字符串类型，
	FDT_DOUBLE = 0x0001,      // 浮点数,长度为8
	FDT_DWORD  = 0x0002,      // 4个字节长度整数，长度为4
	FDT_MASK   = 0x000f,       // 数据类型mask,//f是不确定类型,不能使用

	FDT_KEY    = 0x0010
};

enum TableType
{
	FTBL_WITHDATA = 0x00,      // 表有数据，
	FTBL_NODATA   = 0x01       // 该表相当于视图
};

enum TableError
{
	FERR_KEYDUP   = 1,      // 记录键字重复
	FERR_MEM      = 2       // 内存不足       
};


struct ListInfo
{
	DWORD	m_dwListOffset;  //数据表的偏移量
	DWORD   m_dwListSize;	 //数据表长度;
	DWORD	m_dwListType;	 //表类型
};				

struct FileHead
{
	char	m_szFlag[6];	//头标志
	WORD	m_wHeadSize;	//文件头长度
	char	m_szMac[128];   //报文头摘要数据
	DWORD   m_dwMagic;      //随机数，用来产生摘要
	DWORD	m_dwVersion;	//文件的版本，高8个字节代表主版本号，低8个//字节是次版本号
	char	m_szUserID[32];	//用户ID
	WORD	m_nListCount;   //文件中，数据表的个数
	char    m_cCrypted;     //是否加密1=Y，0=N
	char	m_cZip;			//是否压缩1=Y，2=N, 0x10002版开始添加:为与过渡版本兼容，若该值非2均视为压缩
	FileHead()
	{
		memset(this, 0, sizeof(FileHead));
		m_wHeadSize = sizeof(FileHead);
		memcpy(m_szFlag, "HXLC", 4);
		m_dwVersion = FDF1_VERSION;
	}
};

// 数据表头
struct DataListHead
{
	char	m_szFlag[6];  	//表的标志位
	DWORD	m_dwTableID;    //表类型，用来区分不同的表
	DWORD	m_dwVersion;  	//表结构版本号，高8位为主版本号，低8位为次版本号
	WORD	m_wHeadSize; 	//数据表的表头长度，(不包括列定义，应为sizeof(DataListHead))
	WORD	m_wRecordLen;	//单条记录长度
	DWORD	m_dwColCount; 	//表的列数
	DWORD	m_dwRowCount; 	//表的行数
	char    m_cCrypted;     //是否加密1=Y，0=N
	
	//列字段需要增加新的字段，增加列信息长度
	short   m_nColStrLen;   //列信息结构长度
/*	DataListHead()
	{
		memset(this, 0, sizeof(DataListHead));
		memcpy(m_szFlag, FTABLE_FLAG, 5);
		m_nColStrLen = sizeof(DataListHead);
		m_dwVersion = FDT1_VERSION;
		m_wHeadSize = FDT1_HEADSIZE;
	}
*/
};

// 数据表的字段信息
struct ListColInfo
{
	DWORD	m_dwColID;  	//列ID
	char	m_szColName[17];//列名称
	WORD	m_wDataType;	//数据类型
	WORD	m_wDataLen; 	//数据长度
	WORD	m_wOffset;		//数据在记录中的偏移量
	//2002、08、01新增一些显示属性
	char	m_cDecimal;		//小数点位数
	char	m_cWidth;		//列宽度
	unsigned char	m_bIsHide;	//是否为隐藏列 1 隐藏 0 显示
	unsigned char   m_nIndex;	//显示时候的索引值
	int		m_fmt;				//对齐格式 LVCFMT_CENTER
	
	//2002/12/31 新增字段别名
	char	m_szAlias[17];	
};

enum FILTER_TYPE
{
	FTYPE_EQ,    // 等于		=
	FTYPE_LG,    // 大于		>
	FTYPE_LE,    // 大于等于	>=
	FTYPE_SE,    // 小于等于	<=
	FTYPE_SM,	 // 小于		<
	FTYPE_CN,	 // 包含		in
	FTYPE_NE	 // 不等于		!=
};

struct Query
{
	DWORD	m_dwColID;		//列ID
	DWORD	m_dwMask;		//数据有限值	类型同DATAFILE.H相同定义
	DWORD	m_dwLongData;	//整型数据
	double	m_fDoubleData;	//浮点数据
	FILTER_TYPE type;  //  Added By GuHaiwei, 过滤类型
	UINT	m_nDec;
	CString m_strStringData;//字符数据
	struct Query()
	{
		m_dwColID = 0;
		m_dwMask  = 0;
		m_dwLongData = 0;
		m_fDoubleData = 0.0f;
		type = FTYPE_EQ;
		m_nDec = 0;
		m_strStringData.Empty();
	}
};

// 数据表类
class CTableFile
{

public:		//一些全局的变量定义
	static int m_nDecimal;		//浮点型数据格式化时保留的小数点,默认3位

public:
	CTableFile* GetSumTable(const CString& strColAlias,const CString& strFunction,const CString& strNum); 	// 参数 - 汇总条件,汇总公式,汇总列
	CTableFile* GetSumTableByID(const CString& strColIds,const CString& strNumIds);	
	double ParseFunc(const CString &strFunc);
	BOOL MovePrev();
	BOOL InsertColumn(ListColInfo* pColInfo, int nCount);
	CString QueryData(const TCHAR* strAliasIn, 
						const TCHAR* strValueIn, 
						const TCHAR* strAliasOut);	//返回strAliasIn='strKeyValue'的第一行中strAliasOut列的内容
	CString QueryData(const DWORD dwIDIn, 
						const TCHAR* strValueIn, 
						const DWORD dwIDOut);	//返回dwIDIn='strKeyValue'的第一行中dwIDOut列的内容
	BOOL DeleteAllRecords();
	char* GetRecord();						//返回当前记录的指针，不要随便调用这个函数
	BOOL AddTable(CTableFile* pSource);		//从pSource中拷贝或者更新表记录(要求表结构相同)
	int  CopyTable(CTableFile* pSource);	//从pSource中拷贝或者更新表记录(表结构可以不同，只拷贝共有的字段)

	BOOL IsValid();
	BOOL DeleteAllViews();
	CTableFile* FilterTable(Query* pQuery, int nCount);
	long GetSumItems();
	BOOL FindSign(DWORD dwSign);
	DWORD GetItemSign();
	
	void ClearRecord(char *pRecord=NULL);
	char* CheckSign(unsigned long lSign);
	CTableFile(int nOption=FTBL_WITHDATA);
	~CTableFile();

	BOOL Dup(CTableFile *pTable);        // 复制自己的表结构到pTable去

	int GetHeadSize();
	BOOL Create(DataListHead *pHead, ListColInfo *pList);
	int ReadFromBuf(char *szBuf, DWORD dwSize, const char* szPwd = NULL, DWORD dwVer = 0x10000, bool bZip=false);    // 从buf中读出数据
	DWORD WriteToBuf(char *szBuf, DWORD dwSize, const char* szPwd = NULL);   // 写到buf中
	DWORD WriteToBufZip(DWORD& dwRetSize, char *szBuf, DWORD dwSize, const char* szPwd = NULL);
	DWORD GetBufferSize();
    unsigned long GenSign(char *pRecord, int nSize);
	unsigned long GenSign(char *pRecord, int nSize, ListColInfo *pCol);

	//////////////////////////////////////////////////////////////////////////	
	//以下函数是为了处理方便，但是不能检测数据的存在性，
	//在数据不存在的情况下 默认返回分别是"",0,0.0f;
	CString GetDataItemText(const TCHAR* pszField);
	CString GetDataItemText(DWORD dwDataID);

	long GetDataItemLong(const TCHAR* pszField);
	long GetDataItemLong(DWORD dwDataID);

	double GetDataItemDouble(const TCHAR* pszField);
	double GetDataItemDouble(DWORD dwDataID);
	//////////////////////////////////////////////////////////////////////////
	

	BOOL GetDataItem(const TCHAR* pszField, int& nData);
	BOOL GetDataItem(const TCHAR* pszField, DWORD& dwData);
	BOOL GetDataItem(const TCHAR* pszField, CString &str);
	BOOL GetDataItem(const TCHAR* pszField, long &l);
	BOOL GetDataItem(const TCHAR* pszField, double &d);

	BOOL GetDataItem(DWORD dwDataID, int& nData);
	BOOL GetDataItem(DWORD dwDataID, DWORD& dwData);
	BOOL GetDataItem(DWORD dwDataID, CString &str);
	BOOL GetDataItem(DWORD dwDataID, long &l);
	BOOL GetDataItem(DWORD dwDataID, double &d);

	BOOL SetDataItem(DWORD dwDataID, char* pData, long lSize, char *p=NULL);
	BOOL SetDataItem(DWORD dwDataID, const char *szDataItem, char *p=NULL);
	BOOL SetDataItem(DWORD dwDataID, long l, char *p=NULL);
	BOOL SetDataItem(DWORD dwDataID, double d, char *p=NULL);

	BOOL SetDataItem(const TCHAR* pszField, char* pData, long lSize, char *p=NULL);
	BOOL SetDataItem(const TCHAR* pszField, const char *szDataItem, char *p=NULL);
	BOOL SetDataItem(const TCHAR* pszField, long l, char *p=NULL);
	BOOL SetDataItem(const TCHAR* pszField, double d, char *p=NULL);
	
	char* GetDataItem(const TCHAR* pszField);
	char* GetDataItem(DWORD dwDataID);

	BOOL Update();

	DWORD GetTableID () { return m_tableHead.m_dwTableID; };

	BOOL Append(char* pszRecord, BOOL bForceUpdate = FALSE);
	BOOL Append(BOOL bForceUpdate = FALSE);
	BOOL Delete();

	BOOL MoveFirst();
	BOOL MoveNext();
	BOOL MoveToNotDeleted(int nIndex);
	BOOL IsEof();
	BOOL IsDelete();

	void CheckMemory();
	int  GetCount();
	BOOL IsEmpty() {return GetCount() <= 0;}

	DataListHead* GetHeadInfo() { return &m_tableHead; };
	CPtrArray *  GetRecordArray() { return &m_aryRecord; };
	ListColInfo* GetListColInfo() { return m_pListColInfo;}
	ListColInfo* FindColInfo(DWORD dwColID);           // 根据字段ID来取字段的信息
	ListColInfo* FindColInfo(const char* szColName);   // 根据字段名字取字段的信息
	ListColInfo* GetColInfo(int nIndex);               // 根据字段中的序号来取字段信息
	ListColInfo* FindColInfoEx(const char* szAlias);   // 根据字段别名取字段的信息

	void Sort(DWORD dwKey, BOOL bAscend = TRUE);
	void Sort(DWORD dwKey[], int n, BOOL bAscend = TRUE);
	int  Compare(char *p, char *q, ListColInfo *pCol,UINT nDec = 0);
	int  GetError() { return m_nError; };

	long GetPostion() { return m_pos; };
	void SetPostion(long lPos);


	int  GetRecordSize();
	void  GetSearchKey(ListColInfo* pColInfo[], int& n, DWORD dwKey[]);
	BOOL Search(ListColInfo *pColInfo[], Query* pQuery, int n, char *pRecord);
	BOOL SearchNext(ListColInfo *pColInfo[], Query* pQuery, int n, char *pRecord);

	CTableFile *CreateView(ListColInfo *pColInfo[], Query* pQuery, int n, char *pRecord);
	BOOL DeleteView(CTableFile *pTableView);

	void SetCrypted(BOOL b) { m_cCrypted = (b == FALSE ? 0:1); };
	

	BOOL MultiSearch(Query* pQuery, int nCount, BOOL bNext = FALSE);
	DWORD GetIDFromAlias(const TCHAR* pszName);
	
	void Empty();		//清空表中所有数据
	CTableFile& operator = (CTableFile& otherTable);	//将otherTable的所有信息拷贝到当前表
protected:
	void DoParse(const CString &strFunction, CTableFile *pSumTable,	CMapStringToPtr& map);
	DWORD GetDataID(char* pRecord,ListColInfo* pMaskCol);
	void quick(CPtrArray* array, int llimit, int rlimit,ListColInfo* pCol,BOOL bAscend);
	
    char *SearchNextRecord(ListColInfo *pList[], Query* pQuery, int n, char *pRecord);

	ListColInfo *m_pListColInfo;    // 字段数据结构
	CPtrList  m_listView;    // 表的视图
	
	
	CPtrArray m_aryRecord;      // 记录集合
	char* m_pRecord;         // 当前记录指针
	char* m_pBuffer;         // 缓冲当前记录

	DataListHead m_tableHead;
	char* AllocRecord();
	long m_pos;

	int  m_nOption;           // 表类型,如果是withdata，该表能alloc记录
	                          // 如果是nodata, 该表相当视图。
	BOOL m_bHasKey;
	int  m_nError;
	BOOL m_cCrypted;          // 是否加密
};


class CHXDataFile  
{
public:		
	bool IsZip(const FileHead& fileHead);
	int GetTableCount();
	CTableFile* GetNextTable(CTableFile* pTable);
	CTableFile* GetFirstTable();
	BOOL SaveQueryData(CHXDataFile* pQueryDataFile, TCHAR* pszName);		//将pQueryDataFile中内容保存到本datafile中，名为pszName
	BOOL GetQueryData(CHXDataFile* pQueryDataFile, TCHAR* pszName);		//从本datafile中取出名为pszName的datafile，放到pQueryDataFile中
	
	BOOL WriteToBuffer(char* pBuffer, long lBufSize, const char* szPwd = NULL);
	long GetBufferSize();
	BOOL WriteNewFile(const char *szFile, const char *szPwd=NULL);
	BOOL IsFileOpened();
	int AddTable(CTableFile* pTable);
	BOOL Open(const char* pszBuffer, UINT cbBuffer, const char* pszPwd = NULL);
	CTableFile* AllocTable();
	CHXDataFile();
	virtual ~CHXDataFile();

	BOOL Open(const char *szFile, const char *szPwd=NULL);
	BOOL WriteToFile(const char *szFile, const char *szPwd=NULL, bool bZip=false); // 将数据表中所有内容写盘
	void Close();
//	void AddTableFile(CTableFile *);        // 增加一个数据表
	int DeleteTableFile(DWORD dwTableID);   // 删除一个数据表
	CTableFile *GetTable(DWORD dwTableID);  // 根据ID找一个数据表	
	CTableFile* GetTable(const TCHAR* pszTableName); //根据表名的MAA值找对应的表
	int  GetHeadSize();

	void SetPwd(const char *szPwd) { m_strPwd = szPwd;};
	void SetCrypted(BOOL b) { m_cCrypted = (b == FALSE ? 0:1); };
	BOOL GetCrypted(){return m_cCrypted == 1;}

	CString GetErrorMesg();

	DWORD GetVersion(){return m_fileHead.m_dwVersion;}	//得到文件版本号
	void  SetVersion(DWORD dwVer){m_fileHead.m_dwVersion = dwVer;}	//设置文件版本号
protected:
	CPtrList  m_listTable;       // 数据表对象
	CString   m_strFile;         // 数据文件名
	CString   m_strPwd;          // 数据文件的密码
	ListInfo *m_pListInfo; 
	FileHead  m_fileHead;       
	UINT      m_uError;
	CString   m_strError;

private:
	BOOL   ReadFileHead(CFile &file);
	void   SetFileError(CFileException* e);
	void   SetError(UINT e);
	int   m_nStatus;              
	char  m_cCrypted;
};

#pragma pack()
#endif // !defined(AFX_DATAFILE_H__DAEADC1E_2D80_4A54_89C7_36D99B06E1A0__INCLUDED_)
