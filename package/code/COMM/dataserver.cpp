#include "stdafx.h"

#include <windowsx.h>
#include <io.h>
#include <share.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/utime.h>
#include <afxmt.h>

#include "phcomm3.h"
#include "dataserver.h"
#include "version.h"
#include "zippack.h"
#include "tools.h"
#include "defines.h"

#include "errormsg.h"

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
extern BOOL CheckMessageQueue(CWnd* pMsgWnd = NULL);
extern void RegulatePathString(CString& strPath);
/////////////////////////////////////////////////////////////////////////////
static int UnzipData(char* pZipData, long& lTotalSize, long lOffset, char** pData)
{
	if(pZipData == NULL || lOffset < 0 || lTotalSize <= lOffset)
	{
		return 0;
	}
	CFileInfoHeader* pInfo = (CFileInfoHeader*)(pZipData + lOffset);
	
	long lHead = lOffset;
	if(!memcmp(pInfo->m_szFlag, "ZIP", 3))
	{
		lHead += pInfo->m_lOffset;	
	}
	char* pTemp = NULL;
	size_t lSize = Unzip(pZipData + lHead, lTotalSize - lHead, &pTemp);
	if(pTemp == NULL)
	{
		return 0;
	}

	lTotalSize = lSize + lOffset;
	*pData = (char*)GlobalAllocPtr(GHND, lTotalSize);
	if(*pData == NULL)
	{
		FreeMiddle(&pTemp);
		return 0;
	}
	memcpy(*pData, pZipData, lOffset);
	memcpy(*pData + lOffset, pTemp, lSize);
	FreeMiddle(&pTemp);
	return 1;
}

static LRESULT SendSafeMessage(CWnd* pWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	if(pWnd != NULL && ::IsWindow(pWnd->m_hWnd))
	{
		return pWnd->SendMessage(message, wParam, lParam);
	}
	return 0;
}

/////////////////////////////////////////////////////////////////////////////
//CHqDataServer
CHqDataServer::CHqDataServer()
{
	m_bNeedSendNoticeText = FALSE;
	m_bReceivedNoticeText = FALSE;
	memset(&m_sInfoData, 0, sizeof(m_sInfoData));
	m_nPosition = HS_REMOTE;
	m_nOpenFileType = PF_DISK_FILE;
	m_pDataMutex = new CMutex;
	m_pMsgMutex  = new CMutex;

	m_hFinaDllInst = NULL;
	
	m_pfnFinaInit    = NULL;
	m_pfnFinaOpen    = NULL;
	m_pfnFinaClose   = NULL;
	m_pfnFinaQuery   = NULL;
	m_pfnFinaRelease = NULL;
	m_pfnFinaGetErr  = NULL;

	m_nDbConn = -1;

	m_nDTCount = 0;
}

CHqDataServer::~CHqDataServer()
{
	ExitFinanceDll();
	WriteMessageConfig();
	if(m_pDataMutex != NULL)
	{
		delete m_pDataMutex;
		m_pDataMutex = NULL;
	}
	if(m_pMsgMutex != NULL)
	{
		delete m_pMsgMutex;
		m_pMsgMutex = NULL;
	}
}

BOOL CHqDataServer::Create(const char* szPath, const char* szVersion, int nOpenFileType, BOOL bInit, int nPosition)
{
	if(szPath == NULL || szPath[0] == '\0')
	{
		m_strErrorMessage.LoadString(MSG_NO_PATH);
		return FALSE;
	}
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	m_strPath = szPath;
	m_nOpenFileType   = nOpenFileType;

	RegulatePathString(m_strPath);	
	
	if(szVersion != NULL && szVersion[0] != '\0')
	{
		m_strVersion = szVersion;
	}
	m_strNoticeFileName = m_strPath + "notice.txt";

	if(bInit)
	{
		m_wvVoice.ReadVoiceLib();
		m_mnNews.BuildKey();
	}
	
	m_ayBourse.DeleteAll();
	CBourseData* pBourse = new CBourseData;
	if(!pBourse->Create(SH_Bourse, szPath, szVersion, &m_wvVoice, nOpenFileType, bInit))
	{
		m_strErrorMessage = pBourse->GetLastErrorMessage();
		delete pBourse;
		lock.Unlock();
		return FALSE;
	}
	m_ayBourse.Add(pBourse);
	
	pBourse = new CBourseData;
	if(!pBourse->Create(SZ_Bourse, szPath, szVersion, &m_wvVoice, nOpenFileType, bInit))
	{
		m_strErrorMessage = pBourse->GetLastErrorMessage();
		delete pBourse;
		lock.Unlock();
		return FALSE;
	}
	m_ayBourse.Add(pBourse);

	//InitMessagePath();
	m_nPosition = nPosition;
	lock.Unlock();
	return TRUE;
}

void CHqDataServer::EndHqData()
{
	m_ayBourse.DeleteAll();
}

void CHqDataServer::SetClientVersionInfo(const char* szDownLoadPath)
{
	if(szDownLoadPath != NULL)
	{
		m_strDownloadPath = szDownLoadPath;	
	}
	m_arrayDispVersion.RemoveAll();
	if(!m_strDownloadPath.IsEmpty())
	{
		RegulatePathString(m_strDownloadPath);	
		
		CString strFileName = m_strDownloadPath + "*.exe";
		GetVersionInfo(strFileName, m_arrayDispVersion, VI_DISPLAY);
		strFileName = m_strDownloadPath + "*.dll";
		GetVersionInfo(strFileName, m_arrayDispVersion, VI_DISPLAY);
	}
}

BOOL CHqDataServer::InitData()
{
	m_wvVoice.ReadVoiceLib();
	m_mnNews.BuildKey();
	int nBourse = m_ayBourse.GetSize();
	for(int i = 0; i < nBourse; i++)
	{
		if(!m_ayBourse[i]->InitData())
		{
			m_strErrorMessage = m_ayBourse[i]->GetLastErrorMessage();
			return FALSE;
		}
	}
	return TRUE;
}

void CHqDataServer::OnTimer(CWnd* pMessageWnd/*= NULL */, long lMode/* = HQ_DOPANHOU*/)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	m_bNeedSendNoticeText = FALSE;
	if(m_bReceivedNoticeText)
	{
		m_bNeedSendNoticeText = TRUE;
		m_bReceivedNoticeText = FALSE;
	}
	lock.Unlock();
	int nSize = m_ayBourse.GetSize();
	CMessageGroup mgMessage;
	CMessageGroup* pMessage = NULL;
	if(GetMessageGroup(0, mgMessage))
	{
		pMessage = &mgMessage;
	}
	for(int i = 0; i < nSize; i++)
	{
		m_ayBourse[i]->OnTimer(pMessageWnd, pMessage, lMode);
	}
}

void CHqDataServer::BeforeSendData(BOOL bReadNow/* = FALSE*/)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	m_bNeedSendNoticeText = FALSE;
	if(m_bReceivedNoticeText)
	{
		m_bNeedSendNoticeText = TRUE;
		m_bReceivedNoticeText = FALSE;
	}
	lock.Unlock();
	int nSize = m_ayBourse.GetSize();
	int nFlag = 0;
	for(int i = 0; i < nSize; i++)
	{
		nFlag |= m_ayBourse[i]->BeforeSendData(bReadNow);
	}
	if(nFlag & HQ_INITINGDATA)
	{
		Sleep(3000L);
		for(i = 0; i < nSize; i++)
		{
			m_ayBourse[i]->InitData2();
		}
	}
}

CString CHqDataServer::GetNewVersionName(VersionInfo* pvInfo, int nCount)
{
	int nSize = m_arrayDispVersion.GetSize();
	CString strNewVersion;
	CString strVersion;
	VersionInfo vInfo;
	for(int i = 0; i < nSize; i++)
	{
		strVersion = m_arrayDispVersion[i];
		int nPos = strVersion.Find('\t');
		if(nPos >= 0)
		{
			memcpy(&vInfo, strVersion.Mid(nPos+1), sizeof(vInfo));
			BOOL bNew = TRUE;
			for(int j = 0; j < nCount; j++)
			{
				if(!memcmp(vInfo.m_szSerial, pvInfo[j].m_szSerial, sizeof(vInfo.m_szSerial)))
				{
					bNew = FALSE;
					if(memcmp(vInfo.m_szVersion, pvInfo[j].m_szVersion, sizeof(vInfo.m_szVersion)) > 0)
					{
						bNew = TRUE;
					}
					break;
				}
			}
			if(bNew)
			{
				strNewVersion += strVersion.Left(nPos);
				strNewVersion += "\r\n";
			}
		}
	}
	return strNewVersion;
}

CString CHqDataServer::GetNewVersionText(AskData* pAsk)
{
	if((m_nPosition == HS_LOCAL) || (pAsk == NULL) || IsVersionEmpty() ||
		(pAsk->m_nType & 0xFF00) != ENVIROMENT || pAsk->m_nType < NEWENVIROMENT)
	{
		return CString("");
	}
 	int nSize = pAsk->m_nSize - 1;
	if(nSize <= 0)
	{
		return CString("");
	}
	
	VersionInfo* pvInfo = (VersionInfo*)&pAsk->m_pCode[1];
	CString strNewName = GetNewVersionName(pvInfo, nSize);
	if(strNewName.IsEmpty())
	{
		return CString("");
	}
	
	CString strText;
	strText.Format(MSG_UPDATE_VERSION, strNewName);
	return strText;
}


long CHqDataServer::GetDate(char cBourseCode /* = 0*/)
{
	if(m_ayBourse.GetSize() > 0)
	{
		CBourseData* pBourse = NULL;
		if(cBourseCode == 0)
		{
			pBourse = m_ayBourse[0];
		}
		else
		{
			pBourse = m_ayBourse.FindBourse(cBourseCode);
		}
		if(pBourse != NULL)
		{
			CBourseInfo biInfo;
			pBourse->GetBourseInfo(biInfo);
			return biInfo.GetDate();
		}
	}
	return 0;
}

BOOL CHqDataServer::GetBourseInfo(CBourseInfo& biInfo, char cBourseCode)
{
	CBourseData* pBourse = m_ayBourse.FindBourse(cBourseCode);
	if(pBourse != NULL)
	{
		pBourse->GetBourseInfo(biInfo);
		return TRUE;
	}
	return FALSE;
}

CBourseData* CHqDataServer::GetBourseData(char cBourseCode)
{
	return m_ayBourse.FindBourse(cBourseCode);
}

int CHqDataServer::GetBourseCount()
{
	return m_ayBourse.GetSize();
}

BOOL CHqDataServer::GetNowData(FileNowData& nowData, char cBourseCode, int nIndex)
{
	CBourseData* pBourse = m_ayBourse.FindBourse(cBourseCode);
	if(pBourse != NULL)
	{
		return pBourse->GetNowData(nowData, nIndex);
	}
	return FALSE;
}

BOOL CHqDataServer::GetNowData(FileNowData& nowData, const CodeInfo* pCode)
{
	CBourseData* pBourse = m_ayBourse.FindBourse(pCode->m_cCodeType & 0xF0);
	if(pBourse != NULL)
	{
		return pBourse->GetNowData(nowData, pCode);
	}
	return FALSE;
}

long CHqDataServer::GetCurrentVolumn(char cBourseCode, int nIndex)  //读取股票当前成交量
{
	CBourseData* pBourse = m_ayBourse.FindBourse(cBourseCode);
	if(pBourse != NULL)
	{
		return pBourse->GetCurrentVolumn(nIndex);
	}
	return 0;
}

long CHqDataServer::GetCurrentVolumn(const CodeInfo* pCode)  //读取股票当前成交量
{
	CBourseData* pBourse = m_ayBourse.FindBourse(pCode->m_cCodeType & 0xF0);
	if(pBourse != NULL)
	{
		return pBourse->GetCurrentVolumn(pCode);
	}
	return 0;
}

short CHqDataServer::GetMinuteFromOpen(char cCodeType)
{
	CBourseInfo biInfo;
	if(GetBourseInfo(biInfo, cCodeType & 0xF0))
	{
		return biInfo.GetMinuteFromOpen(cCodeType);
	}
	return -1;
}

BOOL CHqDataServer::IsNeedInitData()
{
	int nSize = m_ayBourse.GetSize();
	for(int i = 0; i < nSize; i++)
	{
		if(m_ayBourse[i]->IsNeedInitData())
		{
			return TRUE;
		}
	}
	return FALSE;
}

BOOL CHqDataServer::IsInitDataOK()
{
	int nSize = m_ayBourse.GetSize();
	if(nSize <= 0)
	{
		m_strErrorMessage.LoadString(MSG_NO_DATA);
		return FALSE;
	}
	m_strErrorMessage.Empty();
	for(int i = 0; i < nSize; i++)
	{
		if(!m_ayBourse[i]->IsInitDataOK())
		{
			m_strErrorMessage.LoadString(MSG_INITING_DATA);
			return FALSE;
		}
	}
	return TRUE;
}

BOOL CHqDataServer::IsMarketDataNormal(long lDate, int nMinute, int nInitLimit, int nBreakLimit)
{
	int nSize = m_ayBourse.GetSize();
	if(nSize <= 0)
	{
		return FALSE;
	}
	for(int i = 0; i < nSize; i++)
	{
		if(!m_ayBourse[i]->IsMarketDataNormal(lDate, nMinute, nInitLimit, nBreakLimit))
		{
			return FALSE;
		}
	}
	return TRUE;
}

void CHqDataServer::ClearDataSession()
{
	int nSize = m_ayBourse.GetSize();
	for(int i = 0; i < nSize; i++)
	{
		m_ayBourse[i]->SetLastSession(0);
	}
}

BOOL CHqDataServer::IsBigDataChanged()
{
	int nSize = m_ayBourse.GetSize();
	for(int i = 0; i < nSize; i++)
	{
		if(m_ayBourse[i]->IsBigDataChanged())
		{
			return TRUE;
		}
	}
	return FALSE;
}

BOOL CHqDataServer::IsMarketClosed(char cBourseCode)
{
	CBourseInfo biInfo;
	if(GetBourseInfo(biInfo, cBourseCode))
	{
		return biInfo.IsClosed();
	}
	return TRUE;
}

BOOL CHqDataServer::IsMarketTradeTime(char cBourseCode)
{
	CBourseData* pBourse = GetBourseData(cBourseCode);
	if(pBourse != NULL)
	{
		return pBourse->IsTradeTime();
	}
	return FALSE;
}

BOOL CHqDataServer::IsNewNoticeText(BOOL bRece)
{
	BOOL bNew = FALSE;
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(!m_strNoticeFileName.IsEmpty() && (_access(m_strNoticeFileName, 0) == 0))
	{
		struct _stat stBuff;
		if(_stat(m_strNoticeFileName, &stBuff) == 0)
		{
			CTime tmNow = CTime::GetCurrentTime();
			CTime tmFile(stBuff.st_mtime);

			CTimeSpan ts = tmNow - tmFile;
			if(ts.GetDays() >= 1)
			{
				remove(m_strNoticeFileName);
			}
			else if(bRece && tmNow.GetDay() != tmFile.GetDay())
			{
				remove(m_strNoticeFileName);
			}
			else
			{
				bNew = TRUE;
			}
		}
	}
	lock.Unlock();
	return bNew;
}

void CHqDataServer::OnReceivedNoticeText(const char* szText, int lTextLength, int nValidDay)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(!m_strNoticeFileName.IsEmpty())
	{
		m_strNoticeText = szText;
		m_bReceivedNoticeText = TRUE;
		IsNewNoticeText(TRUE);
		FILE* fp = _fsopen(m_strNoticeFileName, "ab", _SH_DENYNO);
		if(fp != NULL)
		{
			fprintf(fp, "%s\r\n", "==========================");
			CTime tmNow = CTime::GetCurrentTime();
			fprintf(fp, "%d-%02d-%02d  %02d:%02d:%02d\r\n",
						tmNow.GetYear(), tmNow.GetMonth(), tmNow.GetDay(),
						tmNow.GetHour(), tmNow.GetMinute(), tmNow.GetSecond());
			fwrite(m_strNoticeText, sizeof(char), strlen(m_strNoticeText), fp);
			fprintf(fp, "\r\n");
			if(nValidDay > 1)
			{
				struct _utimbuf ut;
				ut.actime = tmNow.GetTime();
				tmNow += CTimeSpan(nValidDay - 1, 0, 0, 0);
				ut.modtime = tmNow.GetTime();
				_futime(fileno(fp), &ut);
			}
			fclose(fp);
		}
	}
	lock.Unlock();
}

BOOL CHqDataServer::IsNeedSendNoticeText()
{ 
	return m_bNeedSendNoticeText; 
}
CString CHqDataServer::GetCurrentNoticeText()
{ 
	return m_strNoticeText; 
}

void CHqDataServer::GetServerInfoData(ServerInfo& sInfo)
{
	if(IsNewNoticeText(FALSE))
	{
		m_sInfoData.m_lOtherInfo |= SI_JJTEXT;
	}
	else
	{
		m_sInfoData.m_lOtherInfo &= ~SI_JJTEXT;
	}
	memcpy(&sInfo, &m_sInfoData, sizeof(ServerInfo));
}

void CHqDataServer::SetServerInfoData(ServerInfo& sInfo)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	memcpy(&m_sInfoData, &sInfo, sizeof(ServerInfo));
	lock.Unlock();
}

CString CHqDataServer::GetServicePort(int nMode)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	CString strPort;
	if(m_sInfoData.m_lOtherInfo & nMode)
	{
		switch(nMode)
		{
			case SI_HTTP:
			{
				strPort = CString(m_sInfoData.m_pWebPort, sizeof(m_sInfoData.m_pWebPort));
			}
			case SI_CHAT:
			{
				strPort = CString(m_sInfoData.m_pChatPort, sizeof(m_sInfoData.m_pChatPort));
				if(strPort.IsEmpty())
				{
					strPort = "1";
				}
			}
		}
	}
	lock.Unlock();
	return strPort;
}

BOOL CHqDataServer::GetMessageFileName(const char* szMsgName, char cMessageCode, 
		           const char* pFileName, int nMode, CStringArray& ayFileName, CTime* ptmBegin, CTime* ptmEnd)
{
	if((cMessageCode & 0x00FF) == MS_JJGG)
	{
		ayFileName.Add(m_strNoticeFileName);
		return TRUE;
	}
	
	CMessageGroup mgMessage;
	if(GetMessageGroup(szMsgName, mgMessage, TRUE))
	{
		CMessageInfo* pMessageInfo = mgMessage.FindMessageInfo(cMessageCode);
		if(pMessageInfo != NULL)
		{
			return pMessageInfo->GetMessageFileName(pFileName, nMode, ayFileName, ptmBegin, ptmEnd);
		}
	}
	return FALSE;
}

BOOL CHqDataServer::GetMessageFileName(int nIndex, char cMessageCode, 
		           const char* pFileName, int nMode, CStringArray& ayFileName, CTime* ptmBegin, CTime* ptmEnd)
{
	if((cMessageCode & 0x00FF) == MS_JJGG)
	{
		ayFileName.Add(m_strNoticeFileName);
		return TRUE;
	}
	CMessageGroup mgMessage;
	if(GetMessageGroup(nIndex, mgMessage))
	{
		CMessageInfo* pMessageInfo = mgMessage.FindMessageInfo(cMessageCode);
		if(pMessageInfo != NULL)
		{
			return pMessageInfo->GetMessageFileName(pFileName, nMode, ayFileName, ptmBegin, ptmEnd);
		}
	}
	return FALSE;
}

void CHqDataServer::SetOpenFileType(int nMode, int nOpenFileType)
{
	switch(nMode)
	{
		case SV_MSGDATA:
		{
			m_nOpenFileType = nOpenFileType;
			break;
		}
		case SV_SSDATA:
		case SV_PHDATA:
		{
			int nSize = m_ayBourse.GetSize();
			for(int i = 0; i < nSize; i++)
			{
				m_ayBourse[i]->SetOpenFileType(nMode, nOpenFileType);
			}
			break;
		}
	}
}

int CHqDataServer::GetOpenFileType(int nMode)
{
	int nOpenFileType = 0;
	switch(nMode)
	{
		case SV_MSGDATA:
		{
			nOpenFileType = m_nOpenFileType;
			break;
		}
		case SV_SSDATA:
		case SV_PHDATA:
		{
			int nSize = m_ayBourse.GetSize();
			if(nSize > 0)
			{
				nOpenFileType = m_ayBourse[0]->GetOpenFileType(nMode);
			}
			break;
		}
	}
	return nOpenFileType;
}

void CHqDataServer::SetPriceRate(double fRate, short nIndex, char cBourseCode)
{
	CBourseData* pBourse = GetBourseData(cBourseCode);
	if(pBourse != NULL)
	{
		pBourse->SetPriceRate(fRate, nIndex);
	}
}

void CHqDataServer::WriteMessageInfo(MessageInfoTransfer* pInfo, char* pBuffer)
{
	if(pInfo == NULL)
	{
		return;
	}
	
	CMessageGroup mgMessage;
	if(!GetMessageGroup(pInfo->m_szMessageName, mgMessage, TRUE))
	{
		return;
	}
	char cMessageCode = (char)pInfo->m_nFileType;
	CMessageInfo* pMessageInfo = mgMessage.FindMessageInfo(cMessageCode);
	if(pMessageInfo == NULL)
	{
		return;
	}
	if(pInfo->m_nFileType & MS_AMBIGUOUS)
	{
		pInfo->m_nFileType &= ~MS_AMBIGUOUS;
		CTime tmLast;
		if(mgMessage.GetMessageInfoLastTime(cMessageCode, tmLast))
		{
			CTime cc = CTime::GetCurrentTime();
			CString strLast = tmLast.Format("%Y%m%d");
			CString strCur  = cc.Format("%Y%m%d");
			if(strLast == strCur)
			{
				pInfo->m_nFileType |= MS_APPEND;
			}
			SetMessageInfoLastTime(pInfo->m_szMessageName, cMessageCode, cc);
		}
	}

	CSupperFileObj sFile;
	int nOpenFileType = GetOpenFileType(SV_MSGDATA);
	if(!(pInfo->m_nFileType & MS_APPEND))
	{
		nOpenFileType |= PF_OPEN_TRUN;
	}
	int nMode = MI_FULLPATH | MI_NODIR;
	if((pInfo->m_nFileType & MS_HTML) && !(pInfo->m_nFileType & MS_CAPTION))
	{
		nMode |= MI_HTML;
	}
	CStringArray ayFileName;
	if(pBuffer == NULL)
	{
		pBuffer = pInfo->m_cText;
	}
	if(pMessageInfo->GetMessageFileName(pInfo->m_szFileName, nMode, ayFileName))
	{
		if(sFile.Open(ayFileName[0], nOpenFileType))
		{
			sFile.SeekToEnd();
			sFile.Write(pBuffer, pInfo->m_lSize);
			sFile.Write("\r\n", 2);
			sFile.Close();
		}
	}
	if(pInfo->m_nFileType & MS_CAPTION)
	{
		ayFileName.RemoveAll();
		nMode |= MI_HTML;		
		if(pMessageInfo->GetMessageFileName(pInfo->m_szFileName, nMode, ayFileName))
		{
			CString strBourseName = "交易所";
			CBourseData* pBourse = GetBourseData(cMessageCode);
			if(pBourse != NULL)
			{
				strBourseName = pBourse->GetBourseName();
			}
			m_mnNews.HandleNews(ayFileName[0], nOpenFileType, strBourseName, pBuffer, pInfo->m_lSize);
		}
	}
}

void CHqDataServer::GetDefaultBigMainIndex(CByteArray& byIndex)
{
	int nSize = m_ayBourse.GetSize();
	byIndex.SetSize(nSize);
	for(int i = 0; i < nSize; i++)
	{
		byIndex[i] = m_ayBourse[i]->GetDefaultBigMainIndex();
	}
}

int CHqDataServer::GetMessageGroupName(CStringArray& ayName)
{
	int nLength = 0;
	int nSize = m_ayMessage.GetSize();
	ayName.RemoveAll();
	CString strName;
	CMessageGroup* pMessage;

	for(int i = 0; i < nSize; i++)
	{
		pMessage = m_ayMessage.FindMessage(i);
		if(pMessage != NULL)
		{
			strName = pMessage->GetMessageGroupName();
			nLength += strName.GetLength() + 1;
			ayName.Add(strName);
		}
	}
	return nLength;
}

int CHqDataServer::DoPanHou(CWnd* pMessageWnd, BOOL bForce)
{
	int nSize = m_ayBourse.GetSize();
	int nRet = 0;
	CMessageGroup mgMessage;
	CMessageGroup* pMessage = NULL;
	if(GetMessageGroup(0, mgMessage))
	{
		pMessage = &mgMessage;
	}

	for(int i = 0; i < nSize; i++)
	{
		nRet = m_ayBourse[i]->DoPanHou(pMessageWnd, bForce, pMessage);
		if(nRet != 0)
		{
			m_strErrorMessage = m_ayBourse[i]->GetLastErrorMessage();
			return nRet;
		}
	}
	return nRet;
}

BOOL CHqDataServer::CanDoPanHouAsk()
{
	int nSize = m_ayBourse.GetSize();
	if(nSize <= 0)
	{
		m_strErrorMessage.LoadString(MSG_NO_DATA);
		return FALSE;
	}
	BOOL bPanhouOK = TRUE;
	int nRet = 0;
	for(int i = 0; i < nSize; i++)
	{
		nRet = m_ayBourse[0]->CanDoPanHou();
		if(nRet != 0)
		{
			m_strErrorMessage = m_ayBourse[i]->GetLastErrorMessage();
		}
		else
		{
			m_strErrorMessage.LoadString(MSG_NOT_PANHOU);
		}
		if((nRet != PH_ERROR_DONE) && nRet != PH_ERROR_STOP)
		{
			bPanhouOK = FALSE;
			break;
		}
	}

	if(!bPanhouOK && m_nDTCount > 0)
	{
		CTime cur = CTime::GetCurrentTime();
		long lMinute = cur.GetHour() * 60 + cur.GetMinute();
		for(int i = 0; i < m_nDTCount; i++)
		{
			if(lMinute >= m_dtDownload[i].m_lBegMinute && lMinute < m_dtDownload[i].m_lEndMinute)
			{
				return TRUE;
			}
		}
	}
	return bPanhouOK;
}

void CHqDataServer::SetDownloadTime(LPCTSTR lpszTime)
{
	m_nDTCount = 0;
	if(lpszTime != NULL && lpszTime[0] != _T('\0'))
	{
		long lLen = _tcslen(lpszTime);
		TCHAR* pTemp = new TCHAR[lLen + 1];
		_tcscpy(pTemp, lpszTime);
		TCHAR* p = _tcstok(pTemp, _T(","));
		int n = 0;
		long lBegHour = 0;
		long lBegMinu = 0;
		long lEndHour = 0;
		long lEndMinu = 0;
		while(p && m_nDTCount < HDS_MAX_DDTIME)
		{
			_stscanf(p, _T("%d:%d-%d:%d"), 
						&lBegHour, &lBegMinu, &lEndHour, &lEndMinu);
			m_dtDownload[m_nDTCount].m_lBegMinute = lBegHour * 60 + lBegMinu;
			m_dtDownload[m_nDTCount].m_lEndMinute = lEndHour * 60 + lEndMinu;

			m_nDTCount++;
			p = _tcstok(NULL, _T(","));
		}
	}
}

void CHqDataServer::DoReceivedPanHouAsk(CPHRequest* pRequest, CPtrArray& phArray, CWnd* pMessageWnd)
{
	CPHSingleRequest* pSingleData = NULL;
	char* pData = (char*)(pRequest->m_phRequest);
	
	CodeInfo* pInfo;
	CBourseData* pBourse;
	SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOXIAZAI | PM_START, 
			                     (LPARAM)pRequest->m_nSize);
	m_strErrorMessage.LoadString(MSG_HANDLE_DOING);
	SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE, PM_DOXIAZAI | PM_MESSAGE, 
			                    (LPARAM)m_strErrorMessage.GetBuffer(0));
	m_strErrorMessage.ReleaseBuffer();
	m_strErrorMessage.Empty();
	BOOL bSuccess = TRUE;
	CMessageGroup* pMessage = NULL;
	
	for(int i = 0; i < pRequest->m_nSize; i++)
	{
		SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOXIAZAI | PM_DOING, (LPARAM)i);
		pSingleData = (CPHSingleRequest*)pData;
		pMessage = NULL;
		for(int j = 0; j < pSingleData->m_nCode; j++)
		{
			pInfo = &pSingleData->m_ciStockCode[j];
			pBourse = GetBourseData(pInfo->m_cCodeType);
			switch(pSingleData->m_nDataType & 0x0F00)
			{
				case PH_DAYDATA:		//日线数据
				case PH_HISTEND:		//历史分时数据
				case PH_VOLUMEDATA:
				case PH_HISTRACE:
				{
					HandlePhDayData(pSingleData, pInfo, pBourse, phArray);
					break;
				}
				case PH_TEXTDATA:		//文本信息
				{
					HandlePhOldTextData(pSingleData, pInfo, pBourse, phArray);
					break;
				}
				case PH_TOTALDATA:
				{
					HandlePhTotalData(pSingleData->m_nDataType, pBourse, phArray);
					break;
				}
				case PH_NEWTEXTDATA:
				{
					if(j == 0)
					{
						pMessage = GetMessageGroup((const char*)pInfo, TRUE);
						j = PH_TEXTHEAD;
					}
					else if(pMessage != NULL)
					{
						HandlePhTextData(pMessage, pSingleData, pInfo, pBourse, phArray);
					}
					break;
				}
				case FINANCEDATA:
				{
					break;
				}
			}
		}
		
		if((pSingleData->m_nDataType & 0x0F00) == PH_NEWPROGRAM)
		{
			HandlePhNewProgramData(pSingleData, phArray);
		}
		if(!CheckMessageQueue(pMessageWnd))
		{
			bSuccess = FALSE;
			break;
		}
		pData += (long)sizeof(CPHSingleRequest) + (long)(pSingleData->m_nCode - 1)* sizeof(CodeInfo);
	}
	SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOXIAZAI | PM_DOING, (LPARAM)pRequest->m_nSize);
	if(bSuccess)
	{
		m_strErrorMessage.LoadString(MSG_HANDLE_END);
	}
	else
	{
		m_strErrorMessage.LoadString(MSG_HANDLE_PAUSE);
	}
	SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE, PM_DOXIAZAI | PM_MESSAGE, 
			                     (LPARAM)m_strErrorMessage.GetBuffer(0));
	m_strErrorMessage.ReleaseBuffer();
	m_strErrorMessage.Empty();
	SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOXIAZAI | PM_END, (LPARAM)0);
}

BOOL CHqDataServer::DeletePanhouData(CodeInfo* pciInfo, CTime cBegin, CTime cEnd, CWnd* pMessageWnd/* = NULL*/)
{
	CBourseData* pBourse = GetBourseData(pciInfo->m_cCodeType);
	if(pBourse == NULL)
	{
		return FALSE;
	}
	return pBourse->DeletePanhouData(pciInfo, cBegin, cEnd, pMessageWnd);
}

BOOL CHqDataServer::ClearupPanhouData(CodeInfo* pciInfo, CWnd* pMessageWnd/* = NULL*/)
{
	CBourseData* pBourse = GetBourseData(pciInfo->m_cCodeType);
	if(pBourse == NULL)
	{
		return FALSE;
	}
	return pBourse->ClearupPanhouData(pciInfo, pMessageWnd);
}

BOOL CHqDataServer::ConvertDayData(CodeInfo* pciInfo, short nPeriod, CTime cBegin, CTime cEnd, CWnd* pMessageWnd/* = NULL*/)
{
	CBourseData* pBourse = GetBourseData(pciInfo->m_cCodeType);
	if(pBourse == NULL)
	{
		return FALSE;
	}
	return pBourse->ConvertDayData(pciInfo, nPeriod, cBegin, cEnd, pMessageWnd);
}

void CHqDataServer::ClearPanHouTempPath(const char* pszTempPath)
{
	CString strPath;
	if(pszTempPath == NULL || pszTempPath[0] == '\0')
	{
		strPath = GetPhParentTempDataPath();
	}
	else
	{
		strPath = pszTempPath;
	}
	RegulatePathString(strPath);
	CString strFileName;
	strFileName.Format("%s*.*", strPath);
	struct _finddata_t find;
	long done = _findfirst(strFileName, &find);
	BOOL bFind = done > 0 ? TRUE : FALSE;
	while(bFind)
	{
		strFileName  = strPath;
		strFileName += find.name;
		remove(strFileName);	
		bFind = (_findnext(done,&find) == 0);
	}
	_findclose(done);
}

void CHqDataServer::WriteTempPanHouData(void* pData, long lSize, const char* pszTempPath)
{
	CString strPath;
	if(pszTempPath == NULL || pszTempPath[0] == '\0')
	{
		strPath = GetPhParentTempDataPath();
	}
	else
	{
		strPath = pszTempPath;
	}
	if(strPath[strPath.GetLength() - 1] == '\\')
	{
		char* tmpFileName = _tempfname(strPath, "ph", "tmp");
		strPath = tmpFileName;
	}
	CSupperFileObj sFile;
	if(sFile.Open(strPath, PF_DISK_FILE))
	{
		sFile.SeekToEnd();
		sFile.Write(pData, lSize);
		sFile.Close();
	}
}

void CHqDataServer::HandlePanHouData(CWnd* pMessageWnd, const char* pszTempPath)
{
	CString strPath;
	if(pszTempPath == NULL || pszTempPath[0] == '\0')
	{
		strPath = GetPhParentTempDataPath();
	}
	else
	{
		strPath = pszTempPath;
	}
	CString strFileName = strPath;
	if(strPath.GetAt(strlen(strPath)-1) == '\\')
	{
		strFileName += "*.*";
	}
	struct _finddata_t find;
	long done = _findfirst(strFileName, &find);
	BOOL bFind = done > 0 ? TRUE : FALSE;
	CSupperFileObj sFile;
	CPanHouHead* pBuffer;
	char* pData = NULL;
	long lSize;
	long lOffset;
	while(bFind)
	{
		strFileName  = strPath;
		strFileName += find.name;
		if(sFile.Open(strFileName, PF_OPEN_ONLY | PF_DISK_FILE))
		{
			lSize = sFile.GetLength();
			if(lSize > 0)
			{
				pBuffer = (CPanHouHead*)GlobalAllocPtr(GHND, lSize);
				if(pBuffer != NULL)
				{
					lSize = sFile.Read(pBuffer, lSize);
					if(pBuffer->m_nFlag == PHCOMM_FLAG)
					{
						if(pBuffer->m_nType & PH_ZIP)
						{
							switch(pBuffer->m_nType & 0x0F00)
							{
								case PH_TEXTDATA:
								{
									lOffset = -1;
									break;
								}
								case PH_NEWTEXTDATA:		//文本信息
								{
									lOffset = sizeof(CPHReplyNewTextData);
									break;
								}
								default:
								{
									lOffset = sizeof(CPanHouHead);
									break;
								}
							}
							if(UnzipData((char*)pBuffer, lSize, lOffset, &pData))
							{
								GlobalFreePtr(pBuffer);
								pBuffer = (CPanHouHead*)pData;
							}
							else
							{
								lSize = 0;
							}
						}
						if(lSize > 0)
						{
							SavePanHouData(pBuffer, lSize, pMessageWnd);
						}
					}
					GlobalFreePtr(pBuffer);
					pBuffer = NULL;
				}
			}
			sFile.Close();
		}
		remove(strFileName);	
		if(!CheckMessageQueue(pMessageWnd))
		{
			break;
		}
		bFind = (_findnext(done,&find) == 0);
	}
	_findclose(done);
}

void CHqDataServer::SavePanHouData(void* pPHData, long lTotalSize, CWnd* pMessageWnd)
{
	CPanHouHead* pHead = (CPanHouHead*)pPHData;
	short nType = pHead->m_nType;
	if(!(nType & PH_REPLY))
	{
		return;
	}
	switch(nType & 0x0F00)
	{
		case PH_VOLUMEDATA:
		case PH_HISTRACE:
		case PH_DAYDATA:		//日线数据
			WritePhDayData((CPHReplyDayData*)pPHData, lTotalSize,pMessageWnd, nType);
			break;
		case PH_HISTEND://历史分时数据
			WritePhTendData((CPHReplyTendData*)pPHData, lTotalSize,pMessageWnd);
			break;
		case PH_NEWTEXTDATA://个股基本资料
			WritePhTextData((CPHReplyNewTextData*)pPHData, lTotalSize,pMessageWnd, nType);
			break;
		case PH_TOTALDATA://当日全部实时行情数据
			WritePhTotalData((CPHReplyTotalData*)pPHData, lTotalSize,pMessageWnd);
			break;
	}	
}

void CHqDataServer::WritePhDayData(CPHReplyDayData* pPHData, long lTotalSize, CWnd* pMsgWnd, short nType)
{
	int nRecord = 0;
	switch(nType & 0x0F00)
	{
		case PH_VOLUMEDATA:
		{
			nRecord = sizeof(StockStatVolumeData);
			break;
		}
		case PH_HISTRACE:
		{
			nRecord = sizeof(StockHistoryTraceData);
			break;
		}
		case PH_DAYDATA:
		{
			nRecord = sizeof(StockDay);
			break;
		}
	}
	if(nRecord == 0)
	{
		return;
	}
	
	char* pData = (char*)pPHData->m_phDayData;

	CRuningPromptData rpData;
	strcpy(rpData.m_strContent, "");
	rpData.m_lTotalSize = lTotalSize;
	rpData.m_lDone = 0;
	SendSafeMessage(pMsgWnd, WM_RUNING_PROMPT, nType, (LPARAM)&rpData);
	
	CPHSingleDayData* pSingleDay;
	CBourseData* pBourse;
	long lStep;
	for(int i = 0; i < pPHData->m_nCode; i++)
	{
		pSingleDay = (CPHSingleDayData*)pData;
		pBourse = GetBourseData(pSingleDay->m_ciStockCode.m_cCodeType);
		if(pBourse != NULL)
		{
			_strncpy(rpData.m_strContent, pSingleDay->m_ciStockCode.m_cCode, 6);	
			SendSafeMessage(pMsgWnd, WM_RUNING_PROMPT, 0, (LPARAM)&rpData);
			pBourse->WriteDayData(pSingleDay->m_sdData, pSingleDay->m_nSize, nType & 0x0FFF, 
				                  &pSingleDay->m_ciStockCode, TRUE);
		}
		lStep = (long)pSingleDay->m_nSize* nRecord + sizeof(CPHSingleDayData) - sizeof(StockDay);
		rpData.m_lDone += lStep;
		SendSafeMessage(pMsgWnd, WM_RUNING_PROMPT, 0, (LPARAM)&rpData);
		pData += lStep;
		if(!CheckMessageQueue(pMsgWnd))
		{
			break;
		}
	}
	if(rpData.m_lDone < lTotalSize)
	{
		rpData.m_lDone = lTotalSize;
		SendSafeMessage(pMsgWnd, WM_RUNING_PROMPT, 0, (LPARAM)&rpData);
	}
}

void CHqDataServer::WritePhTendData(CPHReplyTendData* pPHData, long lTotalSize, CWnd* pMsgWnd)
{
	if(pPHData == NULL || (pPHData->m_phHead.m_nType & 0x0F00) != PH_HISTEND)
	{
		return;
	}
	char* pData = (char*)pPHData->m_phTendData;

	CRuningPromptData rpData;
	strcpy(rpData.m_strContent, "");
	rpData.m_lTotalSize = lTotalSize;
	rpData.m_lDone = 0;
	SendSafeMessage(pMsgWnd, WM_RUNING_PROMPT, 0, (LPARAM)&rpData);
	
	CStockTrendFile stFile;
	CPHSingleTendData* pSingleTend;
	CBourseData* pBourse;
	CString strTendFile;
	int nOpenFileType;
	long lStep;
	for(int i = 0; i < pPHData->m_nCode; i++)
	{
		lStep = 0;
		pSingleTend = (CPHSingleTendData*)pData;
		pBourse = GetBourseData(pSingleTend->m_ciStockCode.m_cCodeType);
		if(pBourse != NULL)
		{
			_strncpy(rpData.m_strContent, pSingleTend->m_ciStockCode.m_cCode, 6);	
			SendSafeMessage(pMsgWnd, WM_RUNING_PROMPT, 0, (LPARAM)&rpData);
			strTendFile = pBourse->GetPhDataFile(HISTEND, &pSingleTend->m_ciStockCode);
			nOpenFileType = pBourse->GetOpenFileType();
			if(stFile.Open(strTendFile, nOpenFileType))
			{
				char* pData = (char*)pSingleTend->m_shData;
				int nStep = 0;
				StockHistoryTend*  pTend;
				for(int j = 0; j < pSingleTend->m_nSize; j++)
				{
					pTend = (StockHistoryTend*)pData;
					nStep = sizeof(StockHistoryTend) + 
							(pTend->m_shHead.m_nSize - 1) * sizeof(StockCompHistoryData);
					stFile.WriteData(pTend);
				
					pData += nStep;
					lStep += nStep;
					rpData.m_lDone += nStep;
					SendSafeMessage(pMsgWnd, WM_RUNING_PROMPT, 0, (LPARAM)&rpData);
					if(!CheckMessageQueue(pMsgWnd))
					{
						stFile.Close();
						return;
					}
				}	
				stFile.Close();
			}
		}
		lStep += sizeof(CPHSingleTendData) - sizeof(StockHistoryTend);
		rpData.m_lDone += sizeof(CPHSingleTendData) - sizeof(StockHistoryTend);
		SendSafeMessage(pMsgWnd, WM_RUNING_PROMPT, 0, (LPARAM)&rpData);
		pData += lStep;
		if(!CheckMessageQueue(pMsgWnd))
		{
			break;
		}
	}
	if(rpData.m_lDone < lTotalSize)
	{
		rpData.m_lDone = lTotalSize;
		SendSafeMessage(pMsgWnd, WM_RUNING_PROMPT, 0, (LPARAM)&rpData);
	}
}

void CHqDataServer::WritePhTextData(CPHReplyNewTextData* pPHData, long lTotalSize, CWnd* pMsgWnd, short nType)
{
	if((nType & 0x0F00) != PH_NEWTEXTDATA)
	{
		return;
	}
	CRuningPromptData rpData;
	strcpy(rpData.m_strContent, "");
	rpData.m_lTotalSize = lTotalSize;
	rpData.m_lDone = 0;
	SendSafeMessage(pMsgWnd, WM_RUNING_PROMPT, nType, (LPARAM)&rpData);

	WriteMessageInfo(&pPHData->m_miMessage);
	rpData.m_lDone = lTotalSize;
	SendSafeMessage(pMsgWnd, WM_RUNING_PROMPT, 0, (LPARAM)&rpData);
}

void CHqDataServer::WritePhTotalData(CPHReplyTotalData* pPHData, long lTotalSize, CWnd* pMsgWnd)
{
	short nType = pPHData->m_phHead.m_nType;
	if((nType & 0x0F00) != PH_TOTALDATA)
	{
		return;
	}
	char cBourseCode = (char)(nType & 0xFF);
	CBourseData* pBourse = GetBourseData(cBourseCode);
	if(pBourse == NULL)
	{
		return;
	}

	CRuningPromptData rpData;
	strcpy(rpData.m_strContent, pBourse->GetBourseName());
	rpData.m_lTotalSize = lTotalSize;
	rpData.m_lDone = 0;
	SendSafeMessage(pMsgWnd, WM_RUNING_PROMPT, nType, (LPARAM)&rpData);
	pBourse->WriteTotalInitData(&pPHData->m_mtData);
	rpData.m_lDone = lTotalSize;
	SendSafeMessage(pMsgWnd, WM_RUNING_PROMPT, nType, (LPARAM)&rpData);
}

void CHqDataServer::SetDiskCacheParentPath(const char* pszPath)
{
	int nBourse = m_ayBourse.GetSize();
	for(int i = 0; i < nBourse; i++)
	{
		m_ayBourse[i]->SetDiskCacheParentPath(pszPath);
	}
}

void CHqDataServer::SetDiskCacheOptions(int nCacheHoldDay, int nMaxDownloadSize)
{
	int nBourse = m_ayBourse.GetSize();
	for(int i = 0; i < nBourse; i++)
	{
		m_ayBourse[i]->m_nCacheHoldDay    = nCacheHoldDay;
		m_ayBourse[i]->m_nMaxDownloadSize = nMaxDownloadSize;
	}
}

void CHqDataServer::SetPhParentDataPath(const char* pszPath)
{
	int nBourse = m_ayBourse.GetSize();
	for(int i = 0; i < nBourse; i++)
	{
		m_ayBourse[i]->SetPhParentDataPath(pszPath);
	}
}

CString CHqDataServer::GetDiskCacheParentPath()
{
	if(m_ayBourse.GetSize() > 0)
	{
		return m_ayBourse[0]->GetDiskCacheParentPath();
	}
	return CString("");
}

CString CHqDataServer::GetPhParentDataPath()
{
	if(m_ayBourse.GetSize() > 0)
	{
		return m_ayBourse[0]->GetPhParentDataPath();
	}
	return CString("");
}

CString CHqDataServer::GetPhParentTempDataPath()
{
	CString strPath = GetDiskCacheParentPath() + "phtemp\\";
	_smkdir(strPath);
	return strPath;
}

int	CHqDataServer::GetDiskCacheHoldDay()
{
	if(m_ayBourse.GetSize() > 0)
	{
		return m_ayBourse[0]->m_nCacheHoldDay;
	}
	return 0;
}

int CHqDataServer::GetMaxDownloadSize()
{
	if(m_ayBourse.GetSize() > 0)
	{
		return m_ayBourse[0]->m_nMaxDownloadSize;
	}
	return 0;
}

int	CHqDataServer::DeleteDiskCache()
{
	int nBourse = m_ayBourse.GetSize();
	int nRet = 0;
	for(int i = 0; i < nBourse; i++)
	{
		nRet += m_ayBourse[i]->DeleteDiskCache();
	}
	return nRet;
}

//信息源
void CHqDataServer::InitMessagePath()
{
	CSingleLock lock(m_pMsgMutex);
	lock.Lock();
	try
	{
		CString strConfigFile = GetMessageConfigFile();
		CFileException fe;
		CFile sFile;
		
		m_ayMessage.DeleteAll();
		try
		{
			if(sFile.Open(strConfigFile, CFile::modeRead|CFile::shareDenyWrite, &fe) && 
						sFile.GetLength() > 0)
			{
				CArchive loadArchive(&sFile, CArchive::load | CArchive::bNoFlushOnDelete);
				loadArchive.m_pDocument = NULL;
				loadArchive.m_bForceFlat = FALSE;
				m_ayMessage.Serialize(loadArchive);
				loadArchive.Close();
				sFile.Close();
			}
		}
		catch(...)
		{
			m_ayMessage.DeleteAll();
		}
		
		if(m_ayMessage.GetSize() <= 0)
		{
			CString strDefault;
			strDefault.LoadString(MSG_DEFAULT_MESSAGE);
			CMessageGroup defMessage(strDefault, m_strPath);
			int nBourse = m_ayBourse.GetSize();
			CString strVersion;
			CString strDataPath;
			if(nBourse > 0)
			{
				strVersion  = m_ayBourse[0]->GetVersion();
				strDataPath = m_ayBourse[0]->GetPhParentDataPath();
			}
			else
			{
				strDataPath = m_strPath;
			}
			CString strPath;
			strPath = strDataPath;
			if(strVersion.IsEmpty() || strVersion.Find("GW") != -1)
			{
				strPath += "qsinfo\\qsxx";
			}
			else
			{
				strPath += "mlinfo\\qsxx";
			}
			defMessage.SetMessageInfoPath(MS_QSXX1, strPath);
			strPath = strDataPath;
			if(strVersion.IsEmpty() || strVersion.Find("GW") != -1)
			{
				strPath += "qsinfo\\qsxx2";
			}
			else
			{
				strPath += "mlinfo\\";
				CString strFileName = strPath + "date.lst";
				FILE* fp = _fsopen(strFileName, "rb", _SH_DENYNO);
				BOOL bExist = FALSE;
				if(fp != NULL)
				{
					int nSize = (int)filelength(fileno(fp));
					if(nSize > 0)
					{
						char* szName = new char[nSize + 1];
						memset(szName, 0, nSize+1);
						fread(szName, sizeof(char), nSize,fp);
						fclose(fp);
						for(int i = 0; i < nSize; i++)
						{
							if(isprint(szName[i]))
							{
								strPath += szName[i];
								bExist = TRUE;
							}
						}
						delete[] szName;
					}
				}
				if(!bExist)
				{
					strPath += "qsxx2";
				}
			}
			defMessage.SetMessageInfoPath(MS_QSXX2, strPath);
			strPath = strDataPath + "zlInfo\\index";
			defMessage.SetMessageInfoPath(MS_QSZL, strPath);
			CBourseData* pBourse = GetBourseData(SH_Bourse);
			if(pBourse != NULL)
			{
				strPath = pBourse->GetHqDataFile(MP_HQ_NEWS);
				defMessage.SetMessageInfoPath(SH_Bourse | MS_NEWS, strPath);
				strPath = pBourse->GetPhDataPath() + "base\\";
				defMessage.SetMessageInfoPath(SH_Bourse | MS_BASE, strPath);
			}
			pBourse = GetBourseData(SZ_Bourse);
			if(pBourse != NULL)
			{
				strPath = pBourse->GetHqDataFile(MP_HQ_NEWS);
				defMessage.SetMessageInfoPath(SZ_Bourse | MS_NEWS, strPath);
				strPath = pBourse->GetPhDataPath() + "base\\";
				defMessage.SetMessageInfoPath(SZ_Bourse | MS_BASE, strPath);
			}
			m_ayMessage.Add(&defMessage);
		}
	}
	catch(...)
	{
	}
	lock.Unlock();
}

void CHqDataServer::WriteMessageConfig()
{
	CSingleLock lock(m_pMsgMutex);
	lock.Lock();
	try
	{
		CString strConfigFile = GetMessageConfigFile();
		CFileException fe;
		CFile sFile;
		
		if(sFile.Open(strConfigFile, CFile::modeCreate |
									 CFile::modeReadWrite | CFile::shareExclusive, &fe))
		{
			CArchive saveArchive(&sFile, CArchive::store | CArchive::bNoFlushOnDelete);
			saveArchive.m_pDocument = NULL;
			saveArchive.m_bForceFlat = FALSE;
			m_ayMessage.Serialize(saveArchive);
			saveArchive.Close();
			sFile.Close();
		}
	}
	catch(...)
	{
	}
	lock.Unlock();
}

CString CHqDataServer::GetMessageConfigFile()
{
	CSingleLock lock(m_pMsgMutex);
	lock.Lock();
	if(m_strMessageConfigFileName.IsEmpty())
	{
		m_strMessageConfigFileName = GetPhParentDataPath() + "message.cfg";
	}
	lock.Unlock();
	return m_strMessageConfigFileName;
}

void CHqDataServer::SetMessageConfigFile(const char* pszFileName)
{
	if(pszFileName == NULL)
	{
		return;
	}
	CSingleLock lock(m_pMsgMutex);
	lock.Lock();
	m_strMessageConfigFileName = pszFileName;
	lock.Unlock();
}

CMessageGroup* CHqDataServer::GetMessageGroup(int nIndex)
{
	CSingleLock lock(m_pMsgMutex);
	lock.Lock();
	CMessageGroup* pGroup = m_ayMessage.FindMessage(nIndex);
	lock.Unlock();
	return pGroup;
}


CMessageGroup* CHqDataServer::GetMessageGroup(const char* pszMsgName, BOOL bDefault)
{
	CSingleLock lock(m_pMsgMutex);
	lock.Lock();
	CMessageGroup* pMessage = m_ayMessage.FindMessage(pszMsgName);
	if(pMessage == NULL && bDefault)
	{
		pMessage = m_ayMessage.FindMessage(0);
	}
	lock.Unlock();
	return pMessage;
}


BOOL CHqDataServer::GetMessageGroup(int nIndex, CMessageGroup& message)
{
	CSingleLock lock(m_pMsgMutex);
	lock.Lock();
	CMessageGroup* pGroup = GetMessageGroup(nIndex);
	if(pGroup)
	{
		message = *pGroup;
		lock.Unlock();
		return TRUE;
	}
	lock.Unlock();
	return FALSE;
}

BOOL CHqDataServer::GetMessageGroup(const char* pszMsgName, CMessageGroup& message, BOOL bDefault)
{
	CSingleLock lock(m_pMsgMutex);
	lock.Lock();
	CMessageGroup* pGroup = GetMessageGroup(pszMsgName, bDefault);
	if(pGroup)
	{
		message = *pGroup;
		lock.Unlock();
		return TRUE;
	}
	lock.Unlock();
	return FALSE;
}

void CHqDataServer::SetMessageInfoLastTime(const char* pszMsgName, short nCode, CTime tm)
{
	CSingleLock lock(m_pMsgMutex);
	lock.Lock();
	CMessageGroup* pGroup = GetMessageGroup(pszMsgName, FALSE);
	if(pGroup)
	{
		pGroup->SetMessageInfoLastTime(nCode, tm);
	}
	lock.Unlock();
}

BOOL CHqDataServer::AddMessageGroup(CMessageGroup* pMessage)
{
	CSingleLock lock(m_pMsgMutex);
	lock.Lock();
	BOOL bRet = m_ayMessage.Add(pMessage) >= 0 ? TRUE : FALSE;
	lock.Unlock();
	return bRet;
}

void CHqDataServer::DeleteMessageGroup(int nIndex)
{
	CSingleLock lock(m_pMsgMutex);
	lock.Lock();
	m_ayMessage.RemoveAt(nIndex);
	lock.Unlock();
}

void CHqDataServer::DeleteMessageGroup(const char* pszMsgName)
{
	CSingleLock lock(m_pMsgMutex);
	lock.Lock();
	m_ayMessage.RemoveAt(pszMsgName);
	lock.Unlock();
}

void CHqDataServer::HandlePhDayData(CPHSingleRequest* pSingleData, CodeInfo* pInfo, CBourseData* pBourse, CPtrArray& phArray)
{
	if(pBourse == NULL || pInfo == NULL || pSingleData == NULL)
	{
		return;
	}
	unsigned short nDataType = pSingleData->m_nDataType;
	short nStatus = 0;
	CString strFileName = pBourse->WriteXiazaiDataFile(nDataType, nStatus, 
							     pSingleData->m_lBeginDate, pSingleData->m_lEndDate, pInfo);
	if(!strFileName.IsEmpty())
	{
		CPHXiazaiInfo* pXiazaiInfo = new CPHXiazaiInfo;
		pXiazaiInfo->m_pHead = new CPanHouHead;
		pXiazaiInfo->m_pHead->m_nType = nDataType | PH_REPLY;
		pXiazaiInfo->m_nHeadLen = sizeof(CPanHouHead);
		pXiazaiInfo->m_strFileName = strFileName;
		pXiazaiInfo->m_nStatus |= nStatus;
		phArray.Add(pXiazaiInfo);
	}
}

void CHqDataServer::HandlePhOldTextData(CPHSingleRequest* pSingleData, CodeInfo* pInfo, CBourseData* pBourse, CPtrArray& phArray)
{
	if(pInfo == NULL || pSingleData == NULL)
	{
		return;
	}
	CMessageGroup mgMessage;
	if(!GetMessageGroup(0, mgMessage))
	{
		return;
	}
	CTime* pBegin = NULL, *pEnd = NULL;
	char cMessageCode = 0;
	CString strName;
	switch(pSingleData->m_nDataType & 0x0FFF)					
	{
		case PH_SHATEXTDATA:	//上海证交所信息
		{
			cMessageCode = SH_Bourse | MS_NEWS;
			break;
		}
		case PH_SZNTEXTDATA:	//深圳证交所信息
		{
			cMessageCode = SZ_Bourse | MS_NEWS;
			break;
		}
		case PH_QLTEXTDATA:		//乾隆信息(券商信息2)
		{
			cMessageCode = MS_QSXX2;
			break;
		}
		case PH_QSTEXTDATA:		//券商信息(券商信息1)
		{
			cMessageCode = MS_QSXX1;
			break;
		}
		case PH_ZLTEXTDATA:		//个股资料
		{
			cMessageCode = (pInfo->m_cCodeType & 0xF0) | MS_BASE;
			if((pBourse != NULL) && (pInfo->m_cCode[0] == '\0'))
			{
				pBourse->GetCodeInfo(pInfo, strName);
			}
			else
			{
				for(int k = 0; k < sizeof(pInfo->m_cCode); k++)
				{
					if(isgraph(pInfo->m_cCode[k]))
					{
						strName += pInfo->m_cCode[k];
					}
				}
			}
			break;
		}
	}
	CMessageInfo* pMessageInfo = mgMessage.FindMessageInfo(cMessageCode);
	if(pMessageInfo != NULL)
	{
		int nMode = MI_READ | MI_NODIR | MI_FULLPATH;
		CStringArray ayFileName;
		if(pMessageInfo->GetMessageFileName(strName, nMode, ayFileName, pBegin, pEnd))
		{
			int nSize = ayFileName.GetSize();
			CodeInfo cInfo;
			for(int i = 0; i < nSize; i++)
			{
				CPHReplyTextData* pTextHead = new CPHReplyTextData;
				pTextHead->m_phHead.m_nType = pSingleData->m_nDataType | PH_REPLY;
				pTextHead->m_nSize = 1;
				memset(&pTextHead->m_phTextData[0].m_ciStockCode, 0, sizeof(CodeInfo));
				if(pBourse != NULL && ((cMessageCode & 0xF) == MS_BASE))
				{
					int nPos = ayFileName[i].ReverseFind('\\');
					int nLast = ayFileName[i].ReverseFind('.');
					CString strCode = ayFileName[i].Mid(nPos + 1, nLast - nPos - 1);
					memset(&cInfo, 0, sizeof(CodeInfo));
					strcpyn(cInfo.m_cCode, sizeof(cInfo.m_cCode), strCode);
					pBourse->GetCodeInfo(&cInfo, 1);
					memcpy(&pTextHead->m_phTextData[0].m_ciStockCode, &cInfo, sizeof(CodeInfo));
				}
				pTextHead->m_phTextData[0].m_nType = pTextHead->m_phHead.m_nType;
				CPHXiazaiInfo* pXiazaiInfo = new CPHXiazaiInfo;
				pXiazaiInfo->m_pHead = (CPanHouHead*)pTextHead;
				pXiazaiInfo->m_nHeadLen = sizeof(CPHReplyTextData) - 1;
				pXiazaiInfo->m_strFileName = ayFileName[i];
				struct _stat st;
				if(!_stat(pXiazaiInfo->m_strFileName, &st))
				{
					pTextHead->m_phTextData[0].m_lSize = st.st_size;
				}
				phArray.Add(pXiazaiInfo);
			}
		}
	}
	if(pBegin != NULL)
	{
		delete pBegin;
	}
	if(pEnd != NULL)
	{
		delete pEnd;
	}
}

void CHqDataServer::HandlePhTotalData(unsigned short nDataType, CBourseData* pBourse, CPtrArray& phArray)
{
	if(pBourse != NULL)
	{
		CString strFileName = pBourse->BuildTotalData();
		OutputDebugString(strFileName);
		if(!strFileName.IsEmpty())
		{
			CPHXiazaiInfo* pXiazaiInfo = new CPHXiazaiInfo;
			pXiazaiInfo->m_pHead = new CPanHouHead;
			pXiazaiInfo->m_pHead->m_nType  = nDataType | PH_ZIP | PH_REPLY;
			pXiazaiInfo->m_pHead->m_nType |= pBourse->GetBourseCode();
			pXiazaiInfo->m_nHeadLen = sizeof(CPanHouHead);
			pXiazaiInfo->m_strFileName = strFileName;
			phArray.Add(pXiazaiInfo);
		}
	}
}

void CHqDataServer::HandlePhTextData(CMessageGroup* pMessage, CPHSingleRequest* pSingleData, CodeInfo* pInfo, CBourseData* pBourse, CPtrArray& phArray)
{
	if(pMessage == NULL || pInfo == NULL || pSingleData == NULL)
	{
		return;
	}
	CTime* pBegin = NULL, *pEnd = NULL;
	if(pSingleData->m_lBeginDate > 0)
	{
		time_t tt = LongToTime(pSingleData->m_lBeginDate);
		if(tt > SS_MINTIME)
		{
			pBegin = new CTime(tt);
		}
	}
	if(pSingleData->m_lEndDate > 0)
	{
		time_t tt = LongToTime(pSingleData->m_lEndDate);
		if(tt > SS_MINTIME)
		{
			pEnd = new CTime(tt);
			*pEnd += CTimeSpan(0, 23, 59, 59);
		}
	}
	char cMessageCode = (char)(pSingleData->m_nDataType & 0xFF);
	CMessageInfo* pMessageInfo = pMessage->FindMessageInfo(cMessageCode);
	if(pMessageInfo != NULL)
	{
		int nMode = MI_READ | MI_NODIR;
		if(pSingleData->m_nDataType & PH_HTML)
		{
			nMode |= MI_HTML | MI_SAMEDIR;
		}
		CStringArray ayFileName;
		CString strParentPath = pMessageInfo->GetMessageParentPath();
		CString strName;
		if((pSingleData->m_nDataType & 0xF) == MS_BASE &&
							   (pInfo->m_cCode[0] == '\0') && pBourse != NULL)
		{
			pBourse->GetCodeInfo(pInfo, strName);
		}
		else
		{
			for(int k = 0; k < sizeof(pInfo->m_cCode); k++)
			{
				if(isgraph(pInfo->m_cCode[k]))
				{
					strName += pInfo->m_cCode[k];
				}
			}
		}
		if(pMessageInfo->GetMessageFileName(strName, nMode, ayFileName, pBegin, pEnd))
		{
			int nSize = ayFileName.GetSize();
			struct _stat st;
			for(int k = 0; k < nSize; k++)
			{
				strName = strParentPath + ayFileName[k];
				if(!_stat(strName, &st))
				{
					CPHReplyNewTextData* pTextHead = new CPHReplyNewTextData;
					pTextHead->m_phHead.m_nType = pSingleData->m_nDataType | PH_REPLY;
					strcpyn(pTextHead->m_miMessage.m_szMessageName, sizeof(pTextHead->m_miMessage.m_szMessageName), 
											               pMessage->GetMessageGroupName());
					strcpyn(pTextHead->m_miMessage.m_szFileName, sizeof(pTextHead->m_miMessage.m_szFileName), 
											               ayFileName[k]);
					pTextHead->m_miMessage.m_nFileType = cMessageCode;
					if(nMode & MI_HTML)
					{
						pTextHead->m_miMessage.m_nFileType |= MS_HTML;
					}
					if(st.st_size > TS_MAXUNZIPSIZE)
					{
						CString strZipFileName = strName + ".zip";
						struct _stat zst;
						pTextHead->m_phHead.m_nType |= PH_ZIP;
						if(_stat(strZipFileName, &zst) || zst.st_mtime < st.st_mtime)
						{
							if(!ZipupFile(strName, strZipFileName))
							{
								pTextHead->m_phHead.m_nType &= ~PH_ZIP;
							}
						}
						if(pTextHead->m_phHead.m_nType & PH_ZIP)
						{
							_stat(strZipFileName, &zst);
							st.st_size = zst.st_size;
							strName = strZipFileName;
						}
					}
					pTextHead->m_miMessage.m_lDate = st.st_mtime;
					pTextHead->m_miMessage.m_lSize = st.st_size;
					CPHXiazaiInfo* pXiazaiInfo = new CPHXiazaiInfo;
					pXiazaiInfo->m_pHead = (CPanHouHead*)pTextHead;
					pXiazaiInfo->m_nHeadLen = sizeof(CPHReplyNewTextData) - 1;
					pXiazaiInfo->m_strFileName = strName;
					phArray.Add(pXiazaiInfo);
				}
			}
		}
	}
	if(pBegin != NULL)
	{
		delete pBegin;
	}
	if(pEnd != NULL)
	{
		delete pEnd;
	}
}

void CHqDataServer::HandlePhNewProgramData(CPHSingleRequest* pSingleData, CPtrArray& phArray)
{
	if(pSingleData == NULL || pSingleData->m_nCode <= 0)
	{
		return;
	}
	unsigned short nDataType = pSingleData->m_nDataType;
	
	VersionInfo* pvInfo = (VersionInfo*)pSingleData->m_ciStockCode;
	CString strNewFileName = GetNewVersionName(pvInfo, pSingleData->m_nCode);
	if(!strNewFileName.IsEmpty())
	{
		//char* p = (char*)(const char*)strNewFileName;
		//p = strtok(p, "\r");
		const char* szTok = "\r\n";
		int nTokLen = strlen(szTok);
		int nPos = strNewFileName.Find(szTok);
		while(nPos >= 0)
		{
			CString strFileName = strNewFileName.Left(nPos);
			int nPosBegin = strFileName.ReverseFind('('); 
			int nPosEnd   = strFileName.ReverseFind(')');
			int nCount = nPosEnd - nPosBegin - 1;
			if(nPosBegin >= 0 && nCount > 0)
			{
				strFileName = strFileName.Mid(nPosBegin + 1, nCount);
				
				CPHReplyProgramData* pProgramHead = new CPHReplyProgramData;
				pProgramHead->m_nInstallPath = PH_PROGRAM_PATH_CURRENT;
				pProgramHead->m_nOperator    = PH_PROGRAM_OPERATOR_OVERLAP;
				pProgramHead->m_lSize        = 0;
				memset(pProgramHead->m_szReserved, 0, sizeof(pProgramHead->m_szReserved));
				strcpyn(pProgramHead->m_szFileName, sizeof(pProgramHead->m_szFileName), 
										strFileName);

				CPHXiazaiInfo* pXiazaiInfo = new CPHXiazaiInfo;
				pXiazaiInfo->m_pHead = (CPanHouHead*)pProgramHead;
				pXiazaiInfo->m_pHead->m_nType = nDataType | PH_REPLY;
				pXiazaiInfo->m_nHeadLen = sizeof(CPHReplyProgramData) - 1;
				pXiazaiInfo->m_strFileName = m_strDownloadPath + strFileName;

				struct _stat st;
				if(!_stat(pXiazaiInfo->m_strFileName, &st))
				{
					pProgramHead->m_lSize = st.st_size;
				}
				phArray.Add(pXiazaiInfo);
			}
			strNewFileName = strNewFileName.Mid(nPos + nTokLen);
			nPos = strNewFileName.Find(szTok);
		}
	}
}

void* CHqDataServer::FindFinanceData(FinanceAskData* pAsk, long& lLength)
{
	if(pAsk == NULL)
	{
		return NULL;
	}
	
	char szTemp[1024];
	CString strSQL;
	strSQL.Format("select [%d] ", pAsk->m_nFinace);
	CString strWhere = "where";
	if(pAsk->m_lBeginDate > SS_MINDATE && pAsk->m_lEndDate > SS_MINDATE)
	{
		sprintf(szTemp, " [%d] >= %ld and [%d] <= %ld", 
			CJ_BBRQ, pAsk->m_lBeginDate, CJ_BBRQ, pAsk->m_lEndDate);
		strWhere += szTemp;
	}
	else if(pAsk->m_lBeginDate > SS_MINDATE)
	{
		sprintf(szTemp, " [%d] = %ld", CJ_BBRQ, pAsk->m_lBeginDate);
		strWhere += szTemp;
	}
	else if(pAsk->m_lEndDate > SS_MINDATE)
	{
		sprintf(szTemp, " [%d] <= %ld", CJ_BBRQ, pAsk->m_lEndDate);
		strWhere += szTemp;
	}
	if(pAsk->m_nCode > 0)
	{
		if(strWhere.GetLength() > 6)
		{
			strWhere += " and";
		}
		strWhere += " ( ";
		for(int i = 0; i < pAsk->m_nCode; i++)
		{
			memset(szTemp, 0, sizeof(szTemp));
			memcpy(szTemp, pAsk->m_pCode[i].m_cCode, sizeof(pAsk->m_pCode[i].m_cCode));
			if(i != 0)
			{
				strWhere += " or";
			}
			sprintf(&szTemp[10], " [%d] = '%s'", CJ_ZQDM, szTemp);
			strWhere += &szTemp[10];
		}
		strWhere += " ) ";
	}
	if(strWhere.GetLength() > 6)
	{
		strSQL += strWhere;
	}
	
	return ExecuteFinanceSQL(strSQL, lLength);
}

void* CHqDataServer::ExecuteFinanceSQL(const char* pszSQL, long& lLength)
{
	lLength = 0;
	if(pszSQL == NULL || pszSQL[0] == '\0')
	{
		return NULL;
	}
	if(!OpenFinanceDatabase() || m_pfnFinaQuery == NULL)
	{
		return NULL;
	}

	return (*m_pfnFinaQuery)(m_nDbConn, pszSQL, lLength);
}

void CHqDataServer::ReleaseFinanceBuffer(void* pBuffer)
{
	if(m_pfnFinaRelease != NULL)
	{
		(*m_pfnFinaRelease)(pBuffer);
	}
}

BOOL CHqDataServer::InitFinanceDll()
{
	if(m_hFinaDllInst != NULL)
	{
		return TRUE;
	}
	if((m_hFinaDllInst = LoadLibrary("finance.dll")) == NULL)
	{
		return FALSE;
	}
	
	m_pfnFinaInit    = (LPFNDLLINIT)GetProcAddress(m_hFinaDllInst, "SQL_Initialize");
	m_pfnFinaOpen    = (LPFNDLLOPEN)GetProcAddress(m_hFinaDllInst, "SQL_OpenDB");
	m_pfnFinaClose   = (LPFNDLLCLOSE)GetProcAddress(m_hFinaDllInst, "SQL_CloseDB");
	m_pfnFinaQuery   = (LPFNDLLQUERY)GetProcAddress(m_hFinaDllInst, "SQL_Query");
	m_pfnFinaRelease = (LPFNDLLRELEASE)GetProcAddress(m_hFinaDllInst, "SQL_Release");
	m_pfnFinaGetErr  = (LPFNDLLGETERR)GetProcAddress(m_hFinaDllInst, "SQL_GetLastSQLError");
			
	if(m_pfnFinaInit == NULL || !(*m_pfnFinaInit)())
	{
		ExitFinanceDll();
		return FALSE;
	}
	return TRUE;
}

void CHqDataServer::ExitFinanceDll()
{
	CloseFinanceDatabase();
	if(m_hFinaDllInst)
	{
		FreeLibrary(m_hFinaDllInst);
	}
	
	m_hFinaDllInst = NULL;
	
	m_pfnFinaInit    = NULL;
	m_pfnFinaOpen    = NULL;
	m_pfnFinaClose   = NULL;
	m_pfnFinaQuery   = NULL;
	m_pfnFinaRelease = NULL;
	m_pfnFinaGetErr  = NULL;

}

void CHqDataServer::CloseFinanceDatabase()
{
	if(m_nDbConn >= 0 && m_pfnFinaClose != NULL)
	{
		(*m_pfnFinaClose)(m_nDbConn);
	}
	m_nDbConn = -1;
}

BOOL CHqDataServer::OpenFinanceDatabase(const char* pszServer, const char* pszDB, 
								   const char* pszUID, const char* pszPwd)
{
	if(pszServer != NULL)
	{
		m_strDbServerName = pszServer;
	}
	if(pszDB != NULL)
	{
		m_strDbName = pszDB;
	}
	if(pszUID != NULL)
	{
		m_strDbUID = pszUID;
	}
	if(pszPwd != NULL)
	{
		m_strDbPwd = pszPwd;
	}
	return OpenFinanceDatabase();
}

BOOL CHqDataServer::OpenFinanceDatabase()
{	
	if(!InitFinanceDll())
	{
		return FALSE;
	}

	if(m_pfnFinaOpen != NULL)
	{
		int nDbConn = (*m_pfnFinaOpen)(m_strDbServerName, m_strDbName, 
				                                m_strDbUID, m_strDbPwd);
		if(nDbConn >= 0)
		{
			CloseFinanceDatabase();
			m_nDbConn = nDbConn;
			return TRUE;
		}
	}
	return FALSE;
}

int CHqDataServer::GetCodeInfo(CodeInfo* pciInfo, int nSize)
{
	if(pciInfo == NULL || nSize <= 0)
	{
		return 0;
	}
	if(pciInfo->m_cCodeType != 0)
	{
		CBourseData* pBourse = GetBourseData(pciInfo->m_cCodeType & 0xF0);
		if(pBourse == NULL)
		{
			return 0;
		}
		return pBourse->GetCodeInfo(pciInfo, nSize);
	}
	CodeInfo cInfo;
	memcpy(&cInfo, pciInfo, sizeof(CodeInfo));
	int nBourse = m_ayBourse.GetSize();
	int nTotal = 0;
	for(int i = 0; i < nBourse; i++)
	{
		nTotal += m_ayBourse[i]->GetCodeInfo(&pciInfo[nTotal], nSize - nTotal);
		if(nTotal >= nSize)
		{
			break;
		}
		memcpy(&pciInfo[nTotal], &cInfo, sizeof(CodeInfo));
	}
	return nTotal;
}

int CHqDataServer::GetCodeInfo2(CodeInfo* pciInfo)
{
	if(pciInfo == NULL )
	{
		return 0;
	}
	if(pciInfo->m_cCodeType != 0)
	{
		CBourseData* pBourse = GetBourseData(pciInfo->m_cCodeType & 0xF0);
		if(pBourse == NULL)
		{
			return 0;
		}
		return pBourse->GetCodeInfo(pciInfo, 1);
	}

	int nBourse = m_ayBourse.GetSize();
	CodeInfo cinfo;
	
	for(int i = 0; i < nBourse; i++)
	{
		memcpy(&cinfo, pciInfo, sizeof(cinfo));
		int n = m_ayBourse[i]->GetCodeInfo(&cinfo, 1);
		if (n == 1 &&  cinfo.m_cCodeType != SH_Bourse &&
			cinfo.m_cCodeType != SZ_Bourse)
		{
			memcpy(pciInfo, &cinfo, sizeof(*pciInfo));
			return 1;
		}
	}
	return 0;
}


int CHqDataServer::GetCodeInfo(CodeInfo* pciInfo, CString& strCode)
{
	if(pciInfo == NULL)
	{
		return 0;
	}
	if(pciInfo->m_cCodeType != 0)
	{
		CBourseData* pBourse = GetBourseData(pciInfo->m_cCodeType & 0xF0);
		if(pBourse == NULL)
		{
			return 0;
		}
		return pBourse->GetCodeInfo(pciInfo, strCode);
	}
	int nBourse = m_ayBourse.GetSize();
	int nTotal = 0;
	CString strTemp;
	for(int i = 0; i < nBourse; i++)
	{
		strTemp.Empty();
		nTotal += m_ayBourse[i]->GetCodeInfo(pciInfo, strTemp);
		strCode += strTemp;
	}
	return nTotal;
}

void CHqDataServer::SetSortParam(short nMaxData, short nInterval)
{
	int nBourse = m_ayBourse.GetSize();
	for(int i = 0; i < nBourse; i++)
	{
		m_ayBourse[i]->SetSortParam(nMaxData, nInterval);
	}
}
