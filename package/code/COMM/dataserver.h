#ifndef _INC_DATASERVER_H
#define _INC_DATASERVER_H

#include "hqmanage.h"
#include "message.h"
/////////////////////////////////////////////////////////////////////////////
typedef BOOL (WINAPI* LPFNDLLINIT)();
typedef int (WINAPI* LPFNDLLOPEN)(const TCHAR* pszServer, const TCHAR* pszDB,
					  const TCHAR* pszUser, const TCHAR* pszPwd);
typedef BOOL (WINAPI* LPFNDLLCLOSE)(int nDBConn);
typedef void* (WINAPI* LPFNDLLQUERY)(int nDBConn,
					  const TCHAR* pszSQL, long& lLength);
typedef BOOL (WINAPI* LPFNDLLRELEASE)(void* pData);
typedef long (WINAPI* LPFNDLLUPDATE)(int nDBConn,
					  void *pData, const TCHAR* pszTable);
typedef TCHAR* (WINAPI* LPFNDLLGETERR)();
/////////////////////////////////////////////////////////////////////////////
//CHqDataServer
#define HS_REMOTE	1
#define HS_LOCAL	2

struct VersionInfo;
struct CPHRequest;
struct CPHReplyDayData;
struct CPHReplyTendData;
struct CPHReplyTextData;
struct CPHReplyTotalData;
struct CPHReplyNewTextData;
struct CPHSingleRequest;

struct CPHXiazaiInfo;

#define HDS_MAX_DDTIME		8	//最大时间段
struct CDowloadTime
{
	long	m_lBegMinute;		//开始下载(自动升级)的时间
	long	m_lEndMinute;		//开始下载(自动升级)的时间

	CDowloadTime()
	{
		memset(this, 0, sizeof(CDowloadTime));
	}
};

class CHqDataServer : public CObject
{
public:
	CHqDataServer();
	~CHqDataServer();
	BOOL  Create(const char* szPath, const char* szVersion, int nOpenFileType = PF_DISK_FILE, BOOL bInit = TRUE, int nPosition = HS_REMOTE);
	BOOL  InitData();
	void  OnTimer(CWnd* pMessageWnd = NULL, long lMode = HQ_DOPANHOU);
	void  BeforeSendData(BOOL bReadNow = FALSE);
	
	void  EndHqData();
	
//行情主站数据
public:

	CBourseData* GetBourseData(char cBourseCode);
	int          GetBourseCount();
	
	long  GetDate(char cBourseCode = 0);
	BOOL  GetBourseInfo(CBourseInfo& biInfo, char cBourseCode);
	BOOL  GetNowData(FileNowData& nowData, char cBourseCode, int nIndex);
	BOOL  GetNowData(FileNowData& nowData, const CodeInfo* pCode);
	long  GetCurrentVolumn(char cBourseCode, int nIndex);  //读取股票当前成交量
	long  GetCurrentVolumn(const CodeInfo* pCode);  //读取股票当前成交量
	short GetMinuteFromOpen(char cCodeType);

	BOOL IsNeedInitData();
	BOOL IsInitDataOK();
	BOOL IsBigDataChanged();
	BOOL IsMarketClosed(char cBourseCode = SH_Bourse);

	BOOL IsMarketDataNormal(long lDate, int nMinute, int nInitLimit, int nBreakLimit);
	BOOL IsMarketTradeTime(char cBourseCode);
	void ClearDataSession();

	void GetDefaultBigMainIndex(CByteArray& byIndex);

	void SetOpenFileType(int nMode, int nOpenFileType);
	int  GetOpenFileType(int nMode);

	void SetPriceRate(double fRate, short nIndex, char cBourseCode);

	int GetCodeInfo2(CodeInfo* pciInfo);
	int GetCodeInfo(CodeInfo* pciInfo, int nSize);
	int GetCodeInfo(CodeInfo* pciInfo, CString& strCode);
//信息源
	CString GetMessageConfigFile();
	void    SetMessageConfigFile(const char* pszFileName);

	BOOL GetMessageFileName(const char* szMsgName, char cMessageCode, 
		                    const char* pFileName, int nMode, CStringArray& ayFileName, CTime* ptmBegin = NULL, CTime* ptmEnd = NULL);
	BOOL GetMessageFileName(int nIndex, char cMessageCode, 
		                    const char* pFileName, int nMode, CStringArray& ayFileName, CTime* ptmBegin = NULL, CTime* ptmEnd = NULL);

	int  GetMessageGroupName(CStringArray& ayName);
	void WriteMessageInfo(MessageInfoTransfer* pInfo, char* pBuffer = NULL);

	CMessageGroup* GetMessageGroup(int nIndex);
	CMessageGroup* GetMessageGroup(const char* pszMsgName, BOOL bDefault);

	BOOL GetMessageGroup(int nIndex, CMessageGroup& message);
	BOOL GetMessageGroup(const char* pszMsgName, CMessageGroup& message, BOOL bDefault);
	
	BOOL AddMessageGroup(CMessageGroup* pMessage);
	void DeleteMessageGroup(int nIndex);
	void DeleteMessageGroup(const char* pszMsgName);
	
	void InitMessagePath();
	void WriteMessageConfig();

	void SetMessageInfoLastTime(const char* pszMsgName, short nCode, CTime tm);
protected:
	CWordVoice			m_wvVoice;
	CBourseDataArray	m_ayBourse;
	CMessageGroupArray	m_ayMessage;

	CMessageNews		m_mnNews;

	int	m_nOpenFileType;
	CString m_strMessageConfigFileName;
	
	CMutex*		m_pMsgMutex;
//财经数据
public:
	void* FindFinanceData(FinanceAskData* pAsk, long& lLength);
	void* ExecuteFinanceSQL(const char* pszSQL, long& lLength);
	
	void ReleaseFinanceBuffer(void* pBuffer);
	BOOL OpenFinanceDatabase(const char* pszServer, const char* pszDB, 
					const char* pszUID = NULL, const char* pszPwd = NULL);
protected:
	BOOL InitFinanceDll();
	void ExitFinanceDll();
	
	BOOL OpenFinanceDatabase();
	void CloseFinanceDatabase();
protected:
	CString	m_strDbServerName;
	CString	m_strDbName;
	CString	m_strDbUID;
	CString	m_strDbPwd;
	
	HINSTANCE		m_hFinaDllInst;

	int	m_nDbConn;
	
	LPFNDLLINIT		m_pfnFinaInit;
	LPFNDLLOPEN		m_pfnFinaOpen;
	LPFNDLLCLOSE	m_pfnFinaClose;
	LPFNDLLQUERY	m_pfnFinaQuery;
	LPFNDLLRELEASE	m_pfnFinaRelease;
	LPFNDLLGETERR	m_pfnFinaGetErr;

//紧急公告
public:
	BOOL IsNewNoticeText(BOOL bRece);
	BOOL IsNeedSendNoticeText();
	void OnReceivedNoticeText(const char* szText, int lTextLength, int nValidDay);
	CString GetCurrentNoticeText();
protected:	
	CString m_strNoticeText;
	BOOL	m_bNeedSendNoticeText;
	BOOL	m_bReceivedNoticeText;
	CString m_strNoticeFileName;
//主站信息
public:
	void GetServerInfoData(ServerInfo& sInfo);
	void SetServerInfoData(ServerInfo& sInfo);
	CString GetServicePort(int nMode);
	CString GetServerPath() { return m_strPath; }
	int GetServerPosition() { return m_nPosition; }
protected:	
	ServerInfo	m_sInfoData;
	CString		m_strPath;
	CString		m_strVersion;
	int			m_nPosition;

	CMutex*		m_pDataMutex;
///////////////////////////////////////////////////////////////////////////////////////
//
public:
	void	SetDownloadTime(LPCTSTR lpszTime);
protected:
	CDowloadTime	m_dtDownload[HDS_MAX_DDTIME];
	int				m_nDTCount;
//用户端版本管理
public:
	void	SetClientVersionInfo(const char* szDownLoadPath);
	BOOL	IsVersionEmpty() { return m_arrayDispVersion.GetSize() > 0 ? FALSE : TRUE; }
	CString GetNewVersionName(VersionInfo* pvInfo, int nCount);
	CString GetNewVersionText(AskData* pAsk);
protected:
	CStringArray	m_arrayDispVersion;
	CString			m_strDownloadPath;
public:
//盘后数据下载
	BOOL CanDoPanHouAsk();
	int  DoPanHou(CWnd* pMessageWnd, BOOL bForce = FALSE);
	void DoReceivedPanHouAsk(CPHRequest* pRequest, CPtrArray& phArray, CWnd* pMessageWnd);
	BOOL DeletePanhouData(CodeInfo* pciInfo, CTime cBegin, CTime cEnd, CWnd* pMessageWnd = NULL);
	BOOL ClearupPanhouData(CodeInfo* pciInfo, CWnd* pMessageWnd = NULL);
	BOOL ConvertDayData(CodeInfo* pciInfo, short nPeriod, CTime cBegin, CTime cEnd, CWnd* pMessageWnd = NULL);

	void ClearPanHouTempPath(const char* pszTempPath = NULL);
	void WriteTempPanHouData(void* pData, long lSize, const char* pszTempPath = NULL);
	void HandlePanHouData(CWnd* pMessageWnd, const char* pszTempPath = NULL);
	
	void SetDiskCacheParentPath(const char* pszPath);
	void SetDiskCacheOptions(int nCacheHoldDay, int nMaxDownloadSize);
	void SetPhParentDataPath(const char* pszPath);
	
	CString GetDiskCacheParentPath();
	CString GetPhParentDataPath();
	CString GetPhParentTempDataPath();
	int	    GetDiskCacheHoldDay();
	int	    GetMaxDownloadSize();
	int		DeleteDiskCache();

	void SetSortParam(short nMaxData, short nInterval);

protected:
	void SavePanHouData(void* pPHData, long lTotalSize, CWnd* pMessageWnd);
	
	void WritePhDayData(CPHReplyDayData* pPHData, long lTotalSize, CWnd* pMsgWnd, short nType);
	void WritePhTendData(CPHReplyTendData* pPHData, long lTotalSize, CWnd* pMsgWnd);
	void WritePhTextData(CPHReplyNewTextData* pPHData, long lTotalSize, CWnd* pMsgWnd, short nType);
	void WritePhTotalData(CPHReplyTotalData* pPHData, long lTotalSize, CWnd* pMsgWnd);

	void HandlePhDayData(CPHSingleRequest* pSingleData, CodeInfo* pInfo, CBourseData* pBourse, CPtrArray& phArray);
	void HandlePhOldTextData(CPHSingleRequest* pSingleData, CodeInfo* pInfo, CBourseData* pBourse, CPtrArray& phArray);
	void HandlePhTotalData(unsigned short nDataType, CBourseData* pBourse, CPtrArray& phArray);
	void HandlePhTextData(CMessageGroup* pMessage, CPHSingleRequest* pSingleData, CodeInfo* pInfo, CBourseData* pBourse, CPtrArray& phArray);
	void HandlePhNewProgramData(CPHSingleRequest* pSingleData, CPtrArray& phArray);
//错误信息
public:
	CString GetLastErrorMessage() { return m_strErrorMessage; }
protected:
	CString		m_strErrorMessage;
};

#endif