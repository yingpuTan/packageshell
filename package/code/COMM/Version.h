//version.h  -- 版本管理函数
#ifndef INC_VERSION_H
#define INC_VERSION_H
#pragma	pack(1)

#define VI_DISPLAY	1
#define VI_TRANS	2

//版本信息共用七位可见字符表示
//0-2：产品代号
//		0：	 产品存在形式，D-动态库   E-可执行文件   L-静态库
//		1-2：产品内部序号
//  3：主版本号
//  4：主副版本号分隔符
//5-6：副版本号 		

struct VersionInfo
{
	TCHAR	m_szSerial[3];
	TCHAR	m_szVersion[4];
	
	VersionInfo()
	{
		memset(this, 0, sizeof(VersionInfo));
	}
};

struct VersionInfoInFile
{
	TCHAR	m_szCopyRight[64];
	TCHAR	m_szProductName[64];
	TCHAR	m_szVersion[16];
	VersionInfoInFile()
	{
		memset(this, 0, sizeof(VersionInfoInFile));
	}
};

struct NewVersion
{
	CString	m_strOldVersion;
	CString m_strComments;
	CString	m_strCompanyName;
	CString	m_strFileDescription;
	CString	m_strFileVersion;
	CString	m_strInternalName;
	CString	m_strLegalCopyright;
	CString	m_strLegalTrademarks;
	CString	m_strOriginalFilename;
	CString m_strPrivateBuild;
	CString	m_strProductName;
	CString	m_strProductVersion;
	CString m_strSpecialBuild;
};

int CompareVersion(LPCTSTR lpszVer1, LPCTSTR lpszVer2);

BOOL GetVersionFromBuffer(char* pBuffer, DWORD dwLength, VersionInfoInFile& vInfo);
BOOL GetVersionInfo(const TCHAR* szPath, CStringArray& vArray, int nMode);
BOOL GetVersionFromFile(TCHAR* szFileName, VersionInfoInFile& vInfo);
CString GetVerInfo();
CString GetVerSpecialBuild();
BOOL GetFullVersionInfo(NewVersion& nvInf);

void CopyIniFile(const char *szFrom, const char *szTo);

CString GetFileVersion(LPCTSTR lpszFileName);	// 取文件版本，日期

#pragma pack()
#endif






















