#include "stdafx.h"

#include "message.h"

#include "errormsg.h"

#include "struct3.h"
#include "tools.h"
#include "fileobj.h"

#include <io.h>
#include <windowsx.h>
#include <sys/types.h>
#include <sys/stat.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#undef GlobalAllocPtr
#undef GlobalFreePtr
#define GlobalAllocPtr DebugGlobalAllocPtr
#define GlobalFreePtr  DebugGlobalFreePtr

/////////////////////////////////////////////////////////////////////////////
extern void RegulatePathString(CString& strPath);

/////////////////////////////////////////////////////////////////////////////
static char	 g_MessageChar[] = {'n',     'p',         'c',              'm',          'y',       'a',         't'};
static short g_MessageCode[] = {SD_NEWS, SD_BULLETIN, SD_SPECIFICATION, SD_MIDREPORT, SD_ANNALS, SD_SPSCHEME, SD_REVIEW };

/////////////////////////////////////////////////////////////////////////////
static CString DeleteFileExt(const char* pszFileName)
{
	if(pszFileName == NULL || pszFileName[0] == '\0')
	{
		return CString("");
	}
	int nLen = strlen(pszFileName);
	char* pTemp = new char[nLen + 1];
	strcpy(pTemp, pszFileName);
	char* p = pTemp;
	p = strtok(p, ";");
	char* pDot;
	CString strName;
	while(p != NULL)
	{
		if((pDot = strrchr(p, '.')) != NULL)
		{
			*pDot = '\0';
		}
		strName += p;
		strName += ';';
		p = strtok(NULL, ";");
	}
	delete[] pTemp;
	return strName;
}

static CString AddFileExt(const char* pszFileName, BOOL bHtml)
{
	if(pszFileName == NULL || pszFileName[0] == '\0')
	{
		return CString("");
	}
	char* p = (char*)pszFileName;
	CString strName;
	BOOL bDot = FALSE;
	while(1)
	{
		switch(*p)
		{
			case '.':
			{
				bDot = TRUE;
				break;
			}
			case '\0':
			case ';':
			{
				if(bDot)
				{
					bDot = FALSE;
				}
				else
				{
					if(bHtml)
					{
						CString strLast = strName;
						int nPos = strLast.ReverseFind(';');
						if(nPos >= 0)
						{
							strLast = strLast.Mid(nPos + 1);
						}
						strName += ".htm;";
						strName += strLast + ".html;";
						strName += strLast + ".txt";
					}
					else
					{
						strName += ".txt";
					}
				}
				break;
			}
		}
		if(*p == '\0')
		{
			break;
		}
		if(isgraph(*p))
		{
			strName += *p;
		}
		p++;
	}
	return strName;
}

/////////////////////////////////////////////////////////////////////////////
//CFilePathTree
CFilePathTree::CFilePathTree(const char* pszFileName)
{
	SetFileName(pszFileName);
}

void CFilePathTree::SetFileName(const char* pszFileName)
{
	if(pszFileName != NULL)
	{
		m_strFileName = pszFileName;
	}
}

CFilePathTree::~CFilePathTree()
{
	int nSize = m_ayChildren.GetSize();
	CFilePathTree* pChild;
	for(int i = 0; i < nSize; i++)
	{
		pChild = (CFilePathTree*)m_ayChildren.GetAt(i);
		if(pChild != NULL)
		{
			delete pChild;
		}
	}
	m_ayChildren.SetSize(0);
}

CPtrArray* CFilePathTree::GetChildrenArray()
{ 
	return m_ayChildren.GetSize() > 0 ? &m_ayChildren : NULL;
}

void CFilePathTree::GetFilePath(const char* pszParent, CStringArray& ayFilePath, int nMode)
{
	int nSize = m_ayChildren.GetSize();
	CFilePathTree* pChild;
	CString strPath;
	if(pszParent != NULL && pszParent[0] != '\0')
	{
		strPath = pszParent;
	}
	RegulatePathString(strPath);
	strPath += m_strFileName;
	RegulatePathString(strPath);
	for(int i = 0; i < nSize; i++)
	{
		pChild = (CFilePathTree*)m_ayChildren.GetAt(i);
		if(pChild != NULL)
		{
			CPtrArray* pArray = pChild->GetChildrenArray();
			if(pArray != NULL)
			{
				CString strParent;
				//if(nMode & MI_FULLPATH)
				{
					strParent = strPath;
				}
				pChild->GetFilePath(strParent, ayFilePath, nMode);// | MI_FULLPATH);
			}
			else
			{
				CString strFileName = strPath + pChild->GetFileName();
				struct _stat st;
				if(!(nMode & MI_NODIR) || (!_stat(strFileName, &st) && !(st.st_mode & _S_IFDIR)))
				{
					if(nMode & MI_FULLPATH)
					{
						ayFilePath.Add(strFileName);
					}
					else
					{
						ayFilePath.Add(pChild->GetFileName());
					}
				}
			}
		}
	}
}

void CFilePathTree::ReadDir(const char* pszParent, const char* pszFileName, int nMode, CTime* ptmBegin, CTime* ptmEnd)
{
	WIN32_FIND_DATA fd;
	// find the first file that matches the mask....
	CString strParent, strFileName;
	if(pszParent != NULL && pszParent[0] != '\0')
	{
		strParent = pszParent;
	}
	RegulatePathString(strParent);
	strParent += m_strFileName;
	RegulatePathString(strParent);
	
	strFileName = strParent + "*.*";
	HANDLE fh = FindFirstFile(strFileName, &fd );
	if ( fh != INVALID_HANDLE_VALUE )
	{
		do
		{
			if ( lstrcmp( fd.cFileName, "." ) && lstrcmp( fd.cFileName, ".." )
					&& (fd.dwFileAttributes & FILE_ATTRIBUTE_HIDDEN) == 0 )
			{
				BOOL isDir = fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY;
				CTime timeFile(fd.ftLastWriteTime);
				if(isDir || 
					((ptmBegin == NULL || timeFile >= *ptmBegin) && 
					  (ptmEnd == NULL  || timeFile <= *ptmEnd)    &&
					  _mwcstrcmp(pszFileName, fd.cFileName) == 0))
				{
					CFilePathTree* pChild = new CFilePathTree(fd.cFileName);
					if(isDir)
					{
						if(nMode & MI_SUBDIR)
						{
							pChild->ReadDir(strParent, pszFileName, nMode, ptmBegin, ptmEnd);
						}
						else if(nMode & MI_SAMEDIR)
						{							
							strFileName = DeleteFileExt(pszFileName);
							if(_mwcstrcmp(strFileName, fd.cFileName) == 0)
							{
								int nNewMode = nMode;
								nNewMode &= ~MI_SAMEDIR;
								nNewMode |= MI_SUBDIR;
								pChild->ReadDir(strParent, "*.*", nNewMode, ptmBegin, ptmEnd);
							}
						}
						if((nMode & MI_NODIR) && (pChild->GetChildrenArray() == NULL))
						{
							delete pChild;
							pChild = NULL;
						}
					}
					if(pChild != NULL)
					{
						m_ayChildren.Add(pChild);
					}
				}
			}
		}while ( FindNextFile( fh, &fd ) );
		FindClose(fh);
	}
}

/////////////////////////////////////////////////////////////////////////////
//CMessageInfo
CMessageInfo::CMessageInfo()
{
	m_nCode = 0;
	m_lOptions = 0;
	m_strName  = "";
	m_strPath  = "";
}

CMessageInfo::CMessageInfo(short nCode, const char* pszName, const char* pszPath, long lOptions)
{
	m_nCode = nCode;
	m_lOptions = lOptions;
	if(pszName != NULL)
	{
		m_strName  = pszName;
	}
	if(pszPath != NULL)
	{
		m_strPath  = pszPath;
	}
}

const CMessageInfo& CMessageInfo::operator=(const CMessageInfo& dataSrc)
{
	m_nCode       = dataSrc.m_nCode;
	m_lOptions    = dataSrc.m_lOptions;
	m_strName     = dataSrc.m_strName;
	m_strPath     = dataSrc.m_strPath;
	m_tmLastTime  = dataSrc.m_tmLastTime;
	m_strSchedule = dataSrc.m_strSchedule;
	return *this;
}

CString CMessageInfo::GetMessageParentPath()
{
	if(!m_strPath.IsEmpty())
	{
		int nPos = m_strPath.ReverseFind('\\');
		return m_strPath.Left(nPos + 1);
	}
	return CString("");
}

BOOL CMessageInfo::GetMessageFileName(const char* pName, int nMode, CStringArray& ayFileName, CTime* ptmBegin, CTime* ptmEnd)
{
	if(m_strPath.IsEmpty())
	{
		return FALSE;
	}
	int nPos = m_strPath.ReverseFind('\\');
	CString strPath = m_strPath.Left(nPos + 1);
	CString strDefaultName = m_strPath.Mid(nPos + 1);
	if(pName != NULL && pName[0] != '\0')
	{
		strDefaultName = pName;
	}
	strDefaultName = AddFileExt(strDefaultName, nMode & MI_HTML);	
	if(nMode & MI_READ)
	{		
		if(!IsInSchedule(ptmEnd))
		{
			return FALSE;
		}
		if(strDefaultName.IsEmpty() || strDefaultName.GetAt(strDefaultName.GetLength() - 1) == '\\')
		{
			strDefaultName = "*.*";
		}
		CFilePathTree  fpTree(strPath);
		fpTree.ReadDir(NULL, strDefaultName, nMode, ptmBegin, ptmEnd);
		fpTree.GetFilePath(NULL, ayFileName, nMode);
	}
	else if(!strDefaultName.IsEmpty() && strDefaultName.GetAt(strDefaultName.GetLength() - 1) != '\\')
	{
		int nPos = strDefaultName.Find(';');
		if(nPos > 0)
		{
			strDefaultName = strDefaultName.Left(nPos);
		}
		strPath += strDefaultName;
		if(_access(strPath, 0))
		{
			_smkdir(strPath);
		}
		ayFileName.RemoveAll();
		ayFileName.Add(strPath);
	}
	else
	{
		return FALSE;
	}
	return TRUE;
}

static char g_szTimeFormat[] = "%d-%02d-%02d %02d:%02d:%02d";

void CMessageInfo::SetLastTimeString(const char* pszTime)
{
	struct tm tmTime;
	memset(&tmTime, 0, sizeof(tmTime));
	sscanf(pszTime, g_szTimeFormat, 
		        &tmTime.tm_year, &tmTime.tm_mon, &tmTime.tm_mday, 
				&tmTime.tm_hour, &tmTime.tm_min, &tmTime.tm_sec);
	tmTime.tm_year -= 1900;
	tmTime.tm_mon  -= 1;

	time_t t = mktime(&tmTime);
	if(t > SS_MINTIME)
	{
		CTime ctm(t);
		m_tmLastTime = ctm;
	}
}

CString CMessageInfo::GetLastTimeString()
{
	CTime ctm;
	if(m_tmLastTime.GetTime() > SS_MINTIME)
	{
		ctm = m_tmLastTime;
	}
	else
	{
		CTime nowTime = CTime::GetCurrentTime();
		ctm = CTime(nowTime.GetYear(), nowTime.GetMonth(), nowTime.GetDay(), 0, 0, 0);
	}
	
	CString strTime;
	strTime.Format(g_szTimeFormat, 
				ctm.GetYear(), ctm.GetMonth(), ctm.GetDay(),
				ctm.GetHour(), ctm.GetMinute(), ctm.GetSecond());
	return strTime;
}
	
void CMessageInfo::SetSchedule(const char* pszSchedule)
{
	m_strSchedule.Empty();
	if(pszSchedule != NULL && pszSchedule[0] != '\0')
	{
		m_strSchedule = pszSchedule;
	}
	m_lOptions |= MI_VERSION2;
}

static char g_szScheduleFormat[] = "%02d:%02d - %02d:%02d";
BOOL CMessageInfo::IsInSchedule(CTime* ptNow)
{
	if(m_strSchedule.IsEmpty() || ptNow == NULL || ptNow->GetTime() <= SS_MINTIME)
	{
		return TRUE;
	}
	int nNow = ptNow->GetHour() * 60 + ptNow->GetMinute();
	CString strTemp = m_strSchedule;
	while(!strTemp.IsEmpty())
	{
		int nPos = strTemp.Find(_T(','));
		CString strSch;
		if(nPos < 0)
		{
			strSch = strTemp;
			strTemp.Empty();
		}
		else
		{
			strSch  = strTemp.Left(nPos);
			strTemp = strTemp.Mid(nPos + 1);
		}
		
		int nBeginH = 0, nBeginM = 0, nBegin = 0;
		int nEndH = 0, nEndM = 0, nEnd = 0;
		sscanf(strSch, g_szScheduleFormat, 
					&nBeginH, &nBeginM, &nEndH, &nEndM);
		nBegin = nBeginH * 60 + nBeginM;
		nEnd   = nEndH * 60 + nEndM;
		if(nNow == nBegin || (nNow > nBegin && nNow <= nEnd))
		{
			return TRUE;
		}
	}
	return FALSE;
}

CArchive& AFXAPI operator<<(CArchive& ar, CMessageInfo msg)
{
	ar << msg.m_nCode;
	ar << msg.m_lOptions;
	ar << msg.m_strName;
	ar << msg.m_strPath;
	ar << msg.m_tmLastTime;
	WORD wVersion = LOWORD(msg.m_lOptions);
	if(wVersion == MI_VERSION2)
	{
		ar << msg.m_strSchedule;
	}
	return ar;
}

CArchive& AFXAPI operator>>(CArchive& ar, CMessageInfo& rmsg)
{
	ar >> rmsg.m_nCode;
	ar >> rmsg.m_lOptions;
	ar >> rmsg.m_strName;
	ar >> rmsg.m_strPath;
	ar >> rmsg.m_tmLastTime;
	
	WORD wVersion = LOWORD(rmsg.m_lOptions);
	if(wVersion == MI_VERSION2)
	{
		ar >> rmsg.m_strSchedule;
	}
	return ar;
}

/////////////////////////////////////////////////////////////////////////////
//CMessageGroup
static int szCode[] = 
{
	MS_QSXX1, MS_QSXX2, MS_QSZL, 
	SHBourse | MS_NEWS | MS_COMBO | MS_CAPTION, SHBourse | MS_BASE, 
	SZBourse | MS_NEWS | MS_COMBO | MS_CAPTION, SZBourse | MS_BASE,
	MS_CYNEWS | MS_COMBO | MS_CAPTION
};

static char* szName[] =
{
	"券商信息1",
	"券商信息2",
	"金融资讯",
	"上证新闻",
	"上证个股资料",
	"深证新闻",
	"深证个股资料",
	"代办股份信息"
};

static char* szDefaultFileName[] =
{
	"qsxx1",
	"qsxx2",
	"index",
	"shnews",
	"",
	"sznews",
	"",
	"cynews"
};

IMPLEMENT_SERIAL(CMessageGroup, CObject, 0)

CMessageGroup::CMessageGroup()
{
	m_pMessage = NULL;
	InitMessageGroup(NULL);
}

CMessageGroup::CMessageGroup(const char* pszMessageName,  const char* pszParentPath, long lOptions)
{
	if(pszMessageName != NULL && pszMessageName[0] != '\0')
	{
		m_strMessageName = pszMessageName;
	}
	m_pMessage = NULL;
	InitMessageGroup(pszParentPath, lOptions);
}

CMessageGroup::~CMessageGroup()
{
	if(m_pMessage != NULL)
	{
		delete[] m_pMessage;
	}
}
	
BOOL CMessageGroup::InitMessageGroup(const char* pszParentPath, long lOptions)
{
	int nCount = GetMessageInfoCount();
	if(m_pMessage == NULL)
	{
		if(nCount > 0)
		{
			m_pMessage = new CMessageInfo[nCount];
			for(int i = 0; i < nCount; i++)
			{
				m_pMessage[i].m_nCode    = szCode[i];
				m_pMessage[i].m_strName  = szName[i];
				m_pMessage[i].m_lOptions = lOptions;
			}
		}
	}
	if(m_pMessage == NULL)
	{
		return FALSE;
	}
	if(pszParentPath != NULL && pszParentPath[0] != '\0')
	{
		CString strPath = pszParentPath;
		RegulatePathString(strPath);
		if(!m_strMessageName.IsEmpty())
		{
			strPath += m_strMessageName + '\\';
		}
		for(int i = 0; i < nCount; i++)
		{
			m_pMessage[i].m_strPath = strPath;
			if(!m_pMessage[i].m_strName.IsEmpty())
			{
				m_pMessage[i].m_strPath += m_pMessage[i].m_strName + '\\';
			}
			m_pMessage[i].m_strPath += szDefaultFileName[i];
		}
	}
	return TRUE;
}

int CMessageGroup::GetMessageInfoCount()
{
	return (sizeof(szCode) / sizeof(szCode[0]));
}

void CMessageGroup::SetMessageInfoPath(short nCode, const char* pszPath)
{
	CMessageInfo* pMessage = FindMessageInfo(nCode);
	if(pMessage != NULL && pszPath != NULL)
	{
		pMessage->m_strPath = pszPath;
	}
}

void CMessageGroup::SetMessageInfoPath(const char* pszName, const char* pszPath)
{
	CMessageInfo* pMessage = FindMessageInfo(pszName);
	if(pMessage != NULL && pszPath != NULL)
	{
		pMessage->m_strPath = pszPath;
	}
}
	
void CMessageGroup::SetMessageInfoLastTime(short nCode, CTime tm)
{
	CMessageInfo* pMessage = FindMessageInfo(nCode);
	if(pMessage != NULL)
	{
		pMessage->m_tmLastTime = tm;
	}
}

BOOL CMessageGroup::GetMessageInfoLastTime(short nCode, CTime& tm)
{
	CMessageInfo* pMessage = FindMessageInfo(nCode);
	if(pMessage != NULL)
	{
		if(pMessage->m_tmLastTime.GetTime() > SS_MINTIME)
		{
			tm = pMessage->m_tmLastTime;
			return TRUE;
		}
	}
	return FALSE;
}

CMessageInfo* CMessageGroup::FindMessageInfo(short nCode)
{
	int nIndex = FindMessageInfoIndex(nCode);
	if(nIndex >= 0)
	{
		return &m_pMessage[nIndex];
	}
	return NULL;
}

CMessageInfo* CMessageGroup::FindMessageInfo(const char* pszName)
{
	int nIndex = FindMessageInfoIndex(pszName);
	if(nIndex >= 0)
	{
		return &m_pMessage[nIndex];
	}
	return NULL;
}
	
CMessageInfo* CMessageGroup::GetMessageInfoBuffer()
{
	return m_pMessage;
}

void CMessageGroup::Serialize(CArchive& ar)
{
	CObject::Serialize(ar);
	int nCount = GetMessageInfoCount();
	if (ar.IsStoring())
	{
		ar << m_strMessageName;
		if(m_pMessage == NULL)
		{
			nCount = 0;
		}
		ar << (DWORD)nCount;
		for(int i = 0; i < nCount; i++)
		{
			ar << m_pMessage[i];
		}
	}
	else
	{
		DWORD dwTemp;
		ar >> m_strMessageName;
		ar >> dwTemp;
		if(m_pMessage != NULL && nCount != (int)dwTemp)
		{
			delete m_pMessage;
			m_pMessage = NULL;
		}
		if(m_pMessage == NULL)
		{
			nCount = max(nCount, (int)dwTemp);
			m_pMessage = new CMessageInfo[nCount];
		}
		for(int i = 0; i < (int)dwTemp; i++)
		{
			ar >> m_pMessage[i];
		}
	}
}

int  CMessageGroup::FindMessageInfoIndex(short nCode)
{
	int nCount = GetMessageInfoCount();
	if(m_pMessage == NULL || nCount <= 0)
	{
		return -1;
	}
	for(int i = 0; i < nCount; i++)
	{
		if((m_pMessage[i].m_nCode & 0x00FF) == (nCode & 0x00FF))
		{
			return i;
		}
	}
	return -1;
}

int CMessageGroup::FindMessageInfoIndex(const char* pszName)
{
	int nCount = GetMessageInfoCount();
	if(m_pMessage == NULL || nCount <= 0 || pszName == NULL || pszName[0] == '\0')
	{
		return -1;
	}
	for(int i = 0; i < nCount; i++)
	{
		if(m_pMessage[i].m_strName == pszName)
		{
			return i;
		}
	}
	return -1;
}

const CMessageGroup& CMessageGroup::operator=(const CMessageGroup& dataSrc)
{
	m_strMessageName = dataSrc.m_strMessageName;
	if(dataSrc.m_pMessage != NULL)
	{
		int nCount = GetMessageInfoCount();
		if(m_pMessage == NULL)
		{
			m_pMessage = new CMessageInfo[nCount];
		}
		for(int i = 0; i < nCount; i++)
		{
			m_pMessage[i] = dataSrc.m_pMessage[i];
		}
	}
	else if(m_pMessage != NULL)
	{
		delete[] m_pMessage;
		m_pMessage = NULL;
	}
	return *this;
}

////////////////////////////////////////////////////////////////////////////
// CMessageGroupArray - base class 
IMPLEMENT_SERIAL(CMessageGroupArray, CObArray, 0)

CMessageGroupArray::~CMessageGroupArray()
{
	DeleteAll();
}

void CMessageGroupArray::DeleteAll()
{
	CMessageGroup* pMessage = NULL;
	for(int i = 0; i < m_nSize; i++)
	{
		pMessage = (CMessageGroup*)m_pData[i];
		if(pMessage != NULL)
		{
			delete pMessage;
		}
	}
	SetSize(0);      
}

int CMessageGroupArray::FindMessageIndex(const char* szMessageName)
{
	if(szMessageName == NULL || szMessageName[0] == '\0')
	{
		return -1;
	}
	CMessageGroup* pMessage;
	for(int i = 0; i < m_nSize; i++)
	{
		if(m_pData[i] != NULL)
		{
			pMessage = (CMessageGroup*)m_pData[i];
			if(pMessage->GetMessageGroupName() == szMessageName)
			{
				return i;
			}
		}
	}
	return -1;
}

CMessageGroup* CMessageGroupArray::FindMessage(const char* szMessageName)
{
	int nIndex = 0;
	if(szMessageName != NULL && szMessageName[0] != '\0')
	{
		nIndex = FindMessageIndex(szMessageName);
	}
	return FindMessage(nIndex);
}

CMessageGroup* CMessageGroupArray::FindMessage(int nIndex)
{
	if(nIndex < 0 || nIndex >= m_nSize)
	{
		return NULL;
	}
	return (CMessageGroup*)GetAt(nIndex);
}

int CMessageGroupArray::Add(CMessageGroup* pMessage)
{
	if(pMessage == NULL)
	{
		return -1;
	}
	CMessageGroup* pOld = FindMessage(pMessage->GetMessageGroupName());
	if(pOld != NULL)
	{
		return -1;
	}
	pOld = new CMessageGroup;
	*pOld = *pMessage;
	return CObArray::Add(pOld);
}

void CMessageGroupArray::RemoveAt(const char* szMessageName)
{
	int nIndex = FindMessageIndex(szMessageName);
	RemoveAt(nIndex);	
}

void CMessageGroupArray::RemoveAt(int nIndex)
{
	if(nIndex >= 0 && nIndex < m_nSize)
	{
		CMessageGroup* pMessage = (CMessageGroup*)GetAt(nIndex);
		CObArray::RemoveAt(nIndex, 1);
		delete pMessage;
	}
}

////////////////////////////////////////////////////////////////////////////
// CMessageNews - base class 

CMessageNews::CMessageNews()
{
	m_pTitleKey = NULL;
	m_nTitleKey = 0;
	m_pClassKey = NULL;
	m_nClassKey = 0;
}

CMessageNews::~CMessageNews()
{
	EmptyKey();
}

void CMessageNews::BuildKey(const char* pszConfigFile)
{
	CString strFileName;
	if(pszConfigFile == NULL || pszConfigFile[0] == '\0')
	{
		strFileName = ".\\title.txt";
	}
	else
	{
		strFileName = pszConfigFile;
	}
	EmptyKey();
	const char* pszSection = "Title";
	char szEntry[64];
	char szItem[256];
	m_nTitleKey = ::GetPrivateProfileInt(pszSection, "Count", 0, strFileName);
	if(m_nTitleKey > 0)
	{
		m_pTitleKey = new TitleKey[m_nTitleKey];
		for(int i = 0; i < m_nTitleKey; i++)
		{
			sprintf(szEntry, "String%d", i);
			::GetPrivateProfileString(pszSection, szEntry, "" , szItem, sizeof(szItem), strFileName);
			if(szItem[0] != '\0')
			{
				char* p = strtok(szItem, ";");
				m_pTitleKey[i].m_nSearchLine = (short)atoi(p);
				p = strtok(NULL, ";");
				if(p != NULL)
				{
					strcpyn(m_pTitleKey[i].m_szKeyWord, sizeof(m_pTitleKey[i].m_szKeyWord), p);
					p = strtok(NULL, ";");
					if(p != NULL)
					{
						m_pTitleKey[i].m_nTitleLine = (short)atoi(p);
						p = strtok(NULL, ";");
						if(p != NULL)
						{
							strcpyn(m_pTitleKey[i].m_szTitleBegin, sizeof(m_pTitleKey[i].m_szTitleBegin), p);
						}
					}
				}
			}
		}
	}
	pszSection = "Class";
	char szBuf[512];
	::GetPrivateProfileString(pszSection, NULL , "", szBuf, sizeof(szBuf), strFileName);
	m_nClassKey = 0;
	char* p = szBuf;
 
	int nLen;
	while(*p != '\0')
	{
		nLen = strlen(p) + 1;
		p += nLen;
		m_nClassKey++;
	}
	if(m_nClassKey > 0)
	{
		m_pClassKey = new ClassKey[m_nClassKey];
		p = szBuf;
		for(int i = 0; i < m_nClassKey; i++)
		{
			m_pClassKey[i].m_cCode = *p;
			strcpyn(m_pClassKey[i].m_szName, sizeof(m_pClassKey[i].m_szName), p + 1);
			::GetPrivateProfileString(pszSection, p , "", szItem, sizeof(szItem), strFileName);	
			strcpyn(m_pClassKey[i].m_szKeyWord, sizeof(m_pClassKey[i].m_szKeyWord), szItem);
			int nLen = strlen(m_pClassKey[i].m_szKeyWord);
			for(int j = 0; j < nLen; j++)
			{
				if(m_pClassKey[i].m_szKeyWord[j] == ';')
				{
					m_pClassKey[i].m_szKeyWord[j] = '\0';
				}
			}
			p += strlen(p) + 1;
		}
	}
	pszSection = "Split";
	::GetPrivateProfileString(pszSection, "LeftInclude" , "", 
		          m_SplitCode.m_szLeftInclude, sizeof(m_SplitCode.m_szLeftInclude), strFileName);
	nLen = strlen(m_SplitCode.m_szLeftInclude);
	for(int i = 0; i < nLen; i++)
	{
		if(m_SplitCode.m_szLeftInclude[i] == ';')
		{
			m_SplitCode.m_szLeftInclude[i] = '\0';
		}
	}
	::GetPrivateProfileString(pszSection, "RightInclude" , "", 
		          m_SplitCode.m_szRightInclude, sizeof(m_SplitCode.m_szRightInclude), strFileName);
	nLen = strlen(m_SplitCode.m_szRightInclude);
	for(i = 0; i < nLen; i++)
	{
		if(m_SplitCode.m_szRightInclude[i] == ';')
		{
			m_SplitCode.m_szRightInclude[i] = '\0';
		}
	}
	
	::GetPrivateProfileString(pszSection, "Exclusion" , "", 
		          m_SplitCode.m_szExclusion, sizeof(m_SplitCode.m_szExclusion), strFileName);
	nLen = strlen(m_SplitCode.m_szExclusion);
	for(i = 0; i < nLen; i++)
	{
		if(m_SplitCode.m_szExclusion[i] == ';')
		{
			m_SplitCode.m_szExclusion[i] = '\0';
		}
	}
}

void CMessageNews::EmptyKey()
{
	if(m_pTitleKey != NULL)
	{
		delete[] m_pTitleKey;
		m_pTitleKey = NULL;
		m_nTitleKey = 0;
	}
	if(m_pClassKey != NULL)
	{
		delete[] m_pClassKey;
		m_pClassKey = NULL;
		m_nClassKey = 0;
	}
	memset(&m_SplitCode, 0 , sizeof(m_SplitCode));
}

void CMessageNews::HandleNews(const char* pszFileName, int nOpenFileType, const char* pszTitle, const char* pszText, int nLen)
{
	if(pszFileName == NULL || pszFileName[0] == '\0' || pszText == NULL || pszText[0] == '\0' || nLen <= 0)
	{
		return;
	}
	CStringArray ayText;
	int nLine = SplitTextToLine(pszText, nLen, ayText);
	if(nLine <= 0)
	{
		return;
	}
	CString strTitle = PickTitle(ayText, 0, nLine);
	if(strTitle.IsEmpty())
	{
		return;
	}
	
	CSupperFileObj sFile;
	if(!sFile.Open(pszFileName, nOpenFileType))
	{
		return;
	}
	if(sFile.GetLength() <= 0)
	{
		BuildEmptyTitleHtml(&sFile, pszTitle);
	}
	long lLength = sFile.GetLength();
	if(lLength <= 0)
	{
		return;
	}
	char* szHtmlTitle = (char*)GlobalAllocPtr(GHND, lLength + 1);
	if(szHtmlTitle == NULL)
	{
		return;
	}
	sFile.SeekToBegin();
	lLength = sFile.Read(szHtmlTitle, lLength);
	CStringArray ayHtml;
	
	SplitTextToLine(szHtmlTitle, lLength + 1, ayHtml, FALSE);
	
	CPtrArray ayCode;
	int nCode = SplitCodeInText(ayText, ayCode);
	CString strFullPath = pszFileName;
	int nPos = strFullPath.ReverseFind('\\');
	if(nPos >= 0)
	{
		strFullPath = strFullPath.Left(nPos + 1);
	}
	UINT uIDContentTitle = MSG_SHNEWS_CONTENT_TITLE;
	UINT uIDContentRefer = MSG_SHNEWS_CONTENT_REFER;
	if(pszTitle != NULL && strstr(pszTitle, "深圳") != NULL)
	{
		uIDContentTitle = MSG_SZNEWS_CONTENT_TITLE;
		uIDContentRefer = MSG_SZNEWS_CONTENT_REFER;
	}
	
	CTime curTime = CTime::GetCurrentTime();
	CString strTime = curTime.Format ("%Y%m%d");
	char szFileName[256];
	CString strHtml;
	if(nCode <= 0)
	{
		int nClass = ClassText(ayText, 0, nLine);
		sprintf(szFileName, "%c%sp", m_pClassKey[nClass].m_cCode, strTime);
		char* p = _tempfname(strFullPath, szFileName, "htm");
		if(WriteHtmlFile(p, ayText, 0, nLine))
		{
			strcpy(szFileName, p);
			p = strrchr(szFileName, '\\');
			if(p != NULL)
			{
				p++;
				strHtml.Format(uIDContentTitle, p, strTitle);
				InsertHtmlContent(ayHtml, strHtml, m_pClassKey[nClass].m_szName);
			}
		}
	}
	else if(nCode == 1)
	{
		CodeText* pCode = (CodeText*)ayCode[0];
		int nClass = ClassText(ayText, pCode->m_nBeginLine, pCode->m_nEndLine);
		sprintf(szFileName, "%s%c%s%s.htm", strFullPath, m_pClassKey[nClass].m_cCode, strTime, pCode->m_szCode);
		if(WriteHtmlFile(szFileName, ayText, pCode->m_nBeginLine, pCode->m_nEndLine))
		{
			char* p = strrchr(szFileName, '\\');
			if(p != NULL)
			{
				p++;
				strHtml.Format(uIDContentTitle, p, strTitle);
				InsertHtmlContent(ayHtml, strHtml, m_pClassKey[nClass].m_szName);
			}
		}
	}
	else
	{
		int nClass = ClassText(ayText, 0, nLine);
		sprintf(szFileName, "%c%st", m_pClassKey[nClass].m_cCode, strTime);
		char* p = _tempfname(strFullPath, szFileName, "htm");
		CString strExtra;
		if(WriteHtmlFile(p, ayText, 0, nLine))
		{
			strcpy(szFileName, p);
			p = strrchr(szFileName, '\\');
			if(p != NULL)
			{
				p++;
				strExtra.Format(uIDContentRefer, p, strTitle);
			}
		}
		CodeText* pCode = NULL;
		for(int i = 0; i < nCode; i++)
		{
			pCode = (CodeText*)ayCode[i];
			nClass = ClassText(ayText, pCode->m_nBeginLine, pCode->m_nEndLine);
			sprintf(szFileName, "%s%c%s%s.htm", strFullPath, m_pClassKey[nClass].m_cCode, strTime, pCode->m_szCode);
			if(WriteHtmlFile(szFileName, ayText, pCode->m_nBeginLine, pCode->m_nEndLine, strExtra))
			{
				char* p = strrchr(szFileName, '\\');
				if(p != NULL)
				{
					p++;
					strTitle = PickTitle(ayText, pCode->m_nBeginLine, pCode->m_nEndLine);
					strHtml.Format(uIDContentTitle, p, strTitle);
					InsertHtmlContent(ayHtml, strHtml, m_pClassKey[nClass].m_szName);
				}
			}
		}
	}
	GlobalFreePtr(szHtmlTitle);
	sFile.SetLength(0);
	sFile.SeekToBegin();
	for(int i = 0; i < ayHtml.GetSize(); i++)
	{
		sFile.Write(ayHtml[i], strlen(ayHtml[i]));
	}
	sFile.Close();
	CodeText* pCode = NULL;
	for(i = 0; i < nCode; i++)
	{
		pCode = (CodeText*)ayCode[i];
		delete[] pCode;
	}
	ayCode.SetSize(0);
}

int CMessageNews::SplitTextToLine(const char* pszText, int nLen, CStringArray& ayText, BOOL bChange)
{
	ayText.RemoveAll();
	if(pszText == NULL || pszText[0] == '\0' || nLen <= 0)
	{
		return 0;
	}
	char* pBegin = (char*)pszText;
	char* pEnd   = (char*)pszText;
	pEnd[nLen - 1] = '\0';
	while(1)
	{
		if(*pEnd == '\r' || *pEnd == '\n' || *pEnd == '\0')
		{
			if(*pEnd != '\0')
			{
				if(*pEnd == '\r' && bChange)
				{
					*pEnd = ' ';
				}
				pEnd++;
				if(*pEnd == '\r' || *pEnd == '\n')
				{
					if(*pEnd == '\r' && bChange)
					{
						*pEnd = ' ';
					}
					pEnd++;
				}
			}
			int nLen = pEnd - pBegin;
			if(nLen > 0)
			{
				CString strLine(pBegin, nLen);
				if(bChange)
				{
					int nPos = strLine.Find('\n');
					if(nPos > 0)
					{
						strLine = strLine.Left(nPos);
					}
				}
				ayText.Add(strLine);
			}
			if(*pEnd == '\0')
			{
				break;
			}
			pBegin = pEnd;
		}
		else
		{
			pEnd++;
		}
	}
	return ayText.GetSize();
}

CString CMessageNews::PickTitle(CStringArray& ayText, int nBeginLine, int nEndLine)
{
	int nLine = ayText.GetSize();
	if(m_pTitleKey == NULL || m_nTitleKey <= 0 || nLine <= 0)
	{
		return CString("");
	}
	if(nBeginLine < 0)
	{
		nBeginLine = 0;
	}
	nEndLine = min(nLine, nEndLine);
	for(int i = 0; i < m_nTitleKey; i++)
	{
		if(m_pTitleKey[i].m_szKeyWord[0] != '\0')
		{
			int nSearchLine = min(m_pTitleKey[i].m_nSearchLine + nBeginLine, nEndLine);
			for(int j = nBeginLine; j < nSearchLine; j++)
			{
				if(ayText[j].Find(m_pTitleKey[i].m_szKeyWord) >= 0)
				{
					nSearchLine = min(m_pTitleKey[i].m_nTitleLine + nBeginLine, nEndLine);
					CString strTitle = ayText[nSearchLine];
					int nLeft = 0;
					if(isdigit(m_pTitleKey[i].m_szTitleBegin[0]))
					{
						nLeft = atoi(m_pTitleKey[i].m_szTitleBegin);
					}
					else
					{
						nLeft = strTitle.Find(m_pTitleKey[i].m_szTitleBegin);
						if(nLeft >= 0)
						{
							nLeft += strlen(m_pTitleKey[i].m_szTitleBegin);
						}
					}
					if(nLeft > 0 && nLeft < strTitle.GetLength())
					{
						strTitle = strTitle.Mid(nLeft);
					}
					return strTitle;
				}
			}
		}
	}
	return ayText[nBeginLine];
}

int CMessageNews::SplitCodeInText(CStringArray& ayText, CPtrArray& ayCode)
{
	int nLine = ayText.GetSize();
	if(nLine <= 0)
	{
		return 0;
	}
	int nCodeLen = 0;
	CodeText* pOldCode = NULL;
	for(int i = 0; i < nLine; i++)
	{
		int nLen = ayText[i].GetLength();
		nCodeLen = 0;
		for(int j = 0; j < nLen; j++)
		{
			char ch = ayText[i][j];
			if(!(ch & 0x80) && isdigit(ch))
			{
				nCodeLen++;
			}
			else if((nCodeLen == 4 || nCodeLen == 6) && ch != '.')
			{
				CString strRight = ayText[i].Mid(j);
				CString strLeft  = ayText[i].Left(j - nCodeLen);
				int k = i + 1;
				while(strRight.GetLength() < 10 && k < nLine)
				{
					strRight += ayText[k++];
				}
				k = i - 1;
				while(strLeft.GetLength() < 10 && k >= 0)
				{
					strLeft = ayText[k] + strLeft;
				}
				char* p = m_SplitCode.m_szLeftInclude;
				BOOL bCode = FALSE;
				while(*p != '\0')
				{
					if((strLeft.Find(p) + strlen(p)) == strlen(strLeft))
					{
						bCode = TRUE;
						break;
					}
					p += strlen(p) + 1;
				}
				if(!bCode)
				{
					p = m_SplitCode.m_szRightInclude;
					while(*p != '\0')
					{
						if(strRight.Find(p) == 0)
						{
							bCode = TRUE;
							break;
						}
						p += strlen(p) + 1;
					}
				}
				if(bCode)
				{
					strRight = strRight.Left(8);
					strLeft  = strLeft.Right(8);
					p = m_SplitCode.m_szExclusion;
					while(*p != '\0')
					{
						if(strRight.Find(p) >= 0 || strLeft.Find(p) >= 0)
						{
							bCode = FALSE;
							break;
						}
						p += strlen(p) + 1;
					}
				}
				if(bCode)
				{
					CString strCode = ayText[i].Mid(j - nCodeLen, nCodeLen);
					CodeText* pCode = new CodeText;
					strcpy(pCode->m_szCode, strCode);
					pCode->m_nBeginLine = 0;
					pCode->m_nEndLine   = nLine;
					if(pOldCode != NULL)
					{
						if(!strcmp(pCode->m_szCode, pOldCode->m_szCode))
						{
							delete pCode;
							pCode = NULL;
						}
						else
						{
							strcpy(pCode->m_szCode, strCode);
							pOldCode->m_nEndLine = i;
							pCode->m_nBeginLine  = i;
						}
					}
					if(pCode != NULL)
					{
						ayCode.Add(pCode);
						pOldCode = pCode;
					}
					break;
				}
				nCodeLen = 0;
			}
			else
			{
				nCodeLen = 0;
			}
		}
	}
	return ayCode.GetSize();
}

int CMessageNews::ClassText(CStringArray& ayText, int nBeginLine, int nEndLine)
{
	int nLine = ayText.GetSize();
	if(m_pClassKey == NULL || m_nClassKey <= 0 || nLine <= 0)
	{
		return 0;
	}
	if(nBeginLine < 0)
	{
		nBeginLine = 0;
	}
	nEndLine = min(nEndLine, nLine);
	for(int i = nBeginLine; i < nEndLine; i++)
	{
		for(int j = 0; j < m_nClassKey; j++)
		{
			char* p = m_pClassKey[j].m_szKeyWord;
			while(*p != '\0')
			{
				if(ayText[i].Find(p) >= 0)
				{
					return j;
				}
				p += strlen(p) + 1;
			}
		}
	}
	return 0;
}

BOOL CMessageNews::BuildEmptyTitleHtml(CSupperFileObj* pFile, const char* pszTitle)
{
	if(pFile == NULL || !pFile->IsOpen() || m_pClassKey == NULL || m_nClassKey <= 0)
	{
		return FALSE;
	}
	CString strHtml;
	strHtml.LoadString(MSG_NEWS_B_HTML);
	pFile->Write(strHtml, strHtml.GetLength());
	if(pszTitle != NULL)
	{
		strHtml.Format(MSG_NEWS_TOTAL_TITLE, pszTitle);
		pFile->Write(strHtml, strlen(strHtml));
	}
	for(int i = (m_nClassKey - 1); i >= 0; i--)
	{
		strHtml.Format(MSG_NEWS_CLASS_TITLE, m_pClassKey[i].m_szName, m_pClassKey[i].m_szName);
		pFile->Write(strHtml, strlen(strHtml));
	}
	strHtml.LoadString(MSG_NEWS_E_HTML);
	pFile->Write(strHtml, strlen(strHtml));
	return TRUE;
}

BOOL CMessageNews::WriteHtmlFile(const char* pszFileName, CStringArray& ayText, int nBeginLine, int nEndLine, const char* pszExtra)
{
	CSupperFileObj tmpFile;
	if(!tmpFile.Open(pszFileName, PF_DISK_FILE))
	{
		return FALSE;
	}
	tmpFile.SeekToEnd();
	CString strHtml;
	strHtml.LoadString(MSG_NEWS_B_HTML);
	tmpFile.Write(strHtml, strlen(strHtml));
	nEndLine = min(ayText.GetSize(), nEndLine);
	if(nBeginLine < 0)
	{
		nBeginLine = 0;
	}
	strHtml.LoadString(MSG_NEWS_END_LINE);
	for(int i = nBeginLine; i < nEndLine; i++)
	{
		tmpFile.Write(ayText[i], strlen(ayText[i]));
		tmpFile.Write(strHtml, strlen(strHtml));
	}
	if(pszExtra != NULL && pszExtra[0] != '\0')
	{
		tmpFile.Write(pszExtra, strlen(pszExtra));
	}
	strHtml.LoadString(MSG_NEWS_E_HTML);
	tmpFile.Write(strHtml, strlen(strHtml));
	tmpFile.Close();
	return TRUE;
}

void CMessageNews::InsertHtmlContent(CStringArray& ayHtml, const char* pszHtml, const char* pszName)
{
	if(pszHtml == NULL || pszName == NULL)
	{
		return;
	}

	CString strHtml;
	strHtml.Format(MSG_NEWS_CLASS_TITLE, pszName, pszName);
	int nLine = ayHtml.GetSize();
	for(int i = 0; i < nLine; i++)
	{
		CString strTemp = ayHtml[i];
		if(ayHtml[i] == strHtml)
		{
			i++;
			break;
		}
	}
	ayHtml.InsertAt(i, pszHtml);
}

CString CMessageNews::SplitFileNameToData(const char* pszFileName, short& nMessageCode, long& lDate)
{
	nMessageCode = 0;
	lDate = 0;
	if(pszFileName == NULL || pszFileName[0] == '\0' || szCode == NULL || strlen(pszFileName) < 9)
	{
		return CString("");
	}
	
	for(int i = 0; i < sizeof(g_MessageChar); i++)
	{
		if(tolower(pszFileName[0]) == g_MessageChar[i])
		{
			break;
		}
	}
	if(i >= sizeof(g_MessageChar))
	{
		return CString("");
	}
	nMessageCode = g_MessageCode[i];
	char szDate[32];
	memset(szDate, 0, sizeof(szDate));
	memcpy(szDate, &pszFileName[1], 8);
	lDate = atol(szDate);
	memset(szDate, 0, sizeof(szDate));
	strcpy(szDate, &pszFileName[9]);
	char* p = strchr(szDate, '.');
	if(p != NULL)
	{
		*p = '\0';
	}
	return CString(szDate);
}

CString CMessageNews::BuildFileName(short nMessageCode, const char* pszCode, long lDate)
{
	if(pszCode == NULL)
	{
		return CString("");
	}
	char cChar = '?';
	for(int i = 0; i < sizeof(g_MessageChar); i++)
	{
		if(nMessageCode == g_MessageCode[i])
		{
			cChar = g_MessageChar[i];
			break;
		}
	}
	CString strName;
	strName.Format("%c%ld%s.htm", cChar, lDate, pszCode);
	return strName;
}
