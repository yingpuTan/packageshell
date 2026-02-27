#include "stdafx.h"
#include <windowsx.h>
#include <share.h>
#include <io.h>
#include <dos.h>
#include <direct.h>

#if defined(_WIN32)
#define _huge  
#endif

#include "phcomm.h"
#include "tools.h"
#include "pagefile.h"
#include "version.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//extern char _huge* _hstrncpy(char _huge* string1, const char _huge* string2, int nCount);
/////////////////////////////////////////////////////////////////////////////
//initialization

static char QLPath[128] = "f:\\ml30\\";
static char SZFileNowName[128];
static char SHFileNowName[128];
static char SZFileTraName[128];
static char SHFileTraName[128];
static char SZFileInfoName[128];
static char SHFileInfoName[128];
static char SZFileHisName[128];
static char SHFileHisName[128];

static char SZFileMsgName[128];
static char SHFileMsgName[128];
static char FileQsxxName[128];
static char CYFileMsgName[128];

static char SZFileCdpName[128];
static char SHFileCdpName[128];

static char SZFileDayPath[128];
static char SHFileDayPath[128];

static char szGAOTextPath[128];

static char szDataPath[128];

static int nVersionOffset = 0;

static BOOL bNewProgram = FALSE;
static CString	g_strUpdate;

extern void ConvertBourseInfo(BourseInfo* pbiInfo);
///////////////////////////////////////////////////////////
//
static int MakeDir(char* FullPath)
{
   char* dir;
   char fpath[_MAX_PATH];
   int oldDrive;
   int drive;
   char oldPath[_MAX_PATH];
   
   strcpy(fpath, FullPath);
   char* c = strrchr(fpath, '\\');
   if(c != NULL)
   {
   		*c = '\0';
   }
   dir = strtok(fpath,"\\");
   dir[0] = toupper(dir[0]);
   drive = dir[0] - 'A' + 1;
   oldDrive = _getdrive();
   _getcwd(oldPath,_MAX_PATH);
   
   _chdrive(drive);
   chdir("\\");
   dir=strtok(NULL,"\\");
   if(!dir) return 0;
   while(dir)
    {
       if(chdir(dir))
	  {
	    mkdir(dir);
	    chdir(dir);
	  }
       dir=strtok(NULL,"\\");
    }
   _chdrive(oldDrive);
   _chdir(oldPath);
  
  return 0;
}

#define SS_MINTIME				100000000	//最小时间
CTime LongToDate(long lDate)
{
	time_t tm = ::LongToTime(lDate);
	if(tm < SS_MINTIME)
	{
		tm = time(NULL);
	}
	return CTime(tm);
}

static int GetCodeLen(CodeInfo* pciInfo)
{
	int nCodeLen = 6;
	if(!isdigit(pciInfo->m_cCode[5]))
	{
		nCodeLen = 4;
	}
	return nCodeLen;
}

static BOOL MakeDataPath()
{
	CWinApp *pApp = AfxGetApp();
	
	CString QianLongVersion = pApp->GetProfileString("System", "QianLongVersion", "");
	if(QianLongVersion == "QL3.04")
		nVersionOffset = 4;
	
	CString strPath = pApp->GetProfileString("System", "GAOTEXT", "");
	strcpy(szGAOTextPath, strPath);
	for (int i = strlen(szGAOTextPath) - 1; szGAOTextPath[i] == ' '; i--);
	if (szGAOTextPath[i] != '\\')
	{
		strcat(szGAOTextPath, "\\");
	}
	
	if(_access(szGAOTextPath, 0) != 0)
	{
		MakeDir(szGAOTextPath);
	}
	strPath = pApp->GetProfileString("System", "QianLongPath", "");
	if (strPath.IsEmpty())
	{
		if (GetModuleFileName(AfxGetInstanceHandle(), QLPath, sizeof(QLPath)) == 0)
		{
			return FALSE;
		}
	}
	else
	{
		strcpy(QLPath, strPath);
	}	
	for (i = strlen(QLPath) - 1; QLPath[i] == ' '; i--);
	if (QLPath[i] != '\\')
	{
		strcat(QLPath, "\\");
	}
	
	if(_access(QLPath, 0) != 0)
	{
		MakeDir(QLPath);
	}

	strPath = pApp->GetProfileString("System", "PanhouPath", "");
	if (strPath.IsEmpty())
	{
		strcpy(szDataPath, QLPath);
		strcat(szDataPath,"data\\");
	}
	else
	{
		strcpy(szDataPath, strPath);
		for (int i = strlen(szDataPath) - 1; szDataPath[i] == ' '; i--);
		if (szDataPath[i] != '\\')
		{
			strcat(szDataPath, "\\");
		}
	}

	strcpy(SZFileNowName, QLPath);
	strcpy(SHFileNowName, QLPath);
	strcpy(SZFileTraName, QLPath);
	strcpy(SHFileTraName, QLPath);
	strcpy(SZFileInfoName, QLPath);
	strcpy(SHFileInfoName, QLPath);
	strcpy(SZFileHisName, QLPath);
	strcpy(SHFileHisName, QLPath);
	
	strcpy(SZFileCdpName, szDataPath);
	strcpy(SHFileCdpName, szDataPath);
	strcpy(SZFileMsgName, QLPath);
	strcpy(SHFileMsgName, QLPath);
	strcpy(CYFileMsgName, QLPath);
	strcpy(FileQsxxName, szDataPath);
	strcpy(SZFileDayPath, szDataPath);
	strcpy(SHFileDayPath, szDataPath);
		
	if(QianLongVersion.IsEmpty() || (QianLongVersion == "GW2.00"))
	{
		strcat(SZFileNowName,  "dat\\sznow.dat");
		strcat(SHFileNowName,  "dat\\shnow.dat");
		strcat(SZFileTraName,  "dat\\sztrace.dat");
		strcat(SHFileTraName,  "dat\\shtrace.dat");
		strcat(SZFileInfoName, "dat\\szinfo.dat");
		strcat(SHFileInfoName, "dat\\shinfo.dat");
		strcat(SZFileHisName,  "dat\\szminute.dat");
		strcat(SHFileHisName,  "dat\\shminute.dat");
		
		strcat(SZFileMsgName,  "dat\\sznews.txt");
		strcat(SHFileMsgName,  "dat\\shnews.txt");
		strcat(CYFileMsgName,  "dat\\cynews.txt");
		strcat(FileQsxxName,   "qsinfo\\qsxx.txt");
		strcat(SZFileDayPath,  "sznse\\");
		strcat(SHFileDayPath,  "shase\\");
		strcat(SZFileCdpName,  "sznse\\szncdp.dat");
		strcat(SHFileCdpName,  "shase\\shacdp.dat");
	}	
	else
	{
		strcat(SZFileNowName,  "lond\\dat\\lonnow.szn");
		strcat(SHFileNowName,  "lond\\dat\\lonnow.sha");
		strcat(SZFileTraName,  "lond\\dat\\lontra.szn");
		strcat(SHFileTraName,  "lond\\dat\\lontra.sha");
		strcat(SZFileInfoName, "lond\\dat\\loninfo.szn");
		strcat(SHFileInfoName, "lond\\dat\\loninfo.sha");
		strcat(SZFileHisName,  "lond\\dat\\lonhis.szn");
		strcat(SHFileHisName,  "lond\\dat\\lonhis.sha");

		strcat(SZFileMsgName,  "lond\\dat\\sznmsg.txt");
		strcat(SHFileMsgName,  "lond\\dat\\shamsg.txt");
		strcat(FileQsxxName,   "mlinfo\\qsxx.txt");
		strcat(SZFileDayPath,  "sznse\\");
		strcat(SHFileDayPath,  "shase\\");
		strcat(SZFileCdpName,  "sznse\\loncdp.szn");
		strcat(SHFileCdpName,  "shase\\loncdp.sha");
	}
	
	if(_access(SZFileDayPath, 0) != 0)
	{
		MakeDir(SZFileDayPath);
	}
	if(_access(SHFileDayPath, 0) != 0)
	{
		MakeDir(SHFileDayPath);
	}
	if(_access(SZFileMsgName, 0) != 0)
	{
		MakeDir(SZFileMsgName);
	}
  	return TRUE;
}

static void GetKDataPath(char* strDayFile, CodeInfo _huge* pciInfo, short nPeriod)
{
	int nBourse = pciInfo->m_cCodeType & 0xF0;
	switch(nBourse)
	{
		case SZBourse:
 			strcpy(strDayFile,SZFileDayPath);
   			break;
		case SHBourse:
 			strcpy(strDayFile,SHFileDayPath);
  			break;
		default:
			strDayFile[0] = '\0';
			return;
	}
	if(pciInfo->m_cCode[0] == '\0')
	{
		strcat(strDayFile, "panhou\\");
	}
	char strSuffix[8];
	switch(nPeriod)
	{
		case PH_MINUTE5:
		case PH_MINUTE15:
		case PH_MINUTE30:
		case PH_MINUTE60:
		case PH_MINUTE120:
			strcat(strDayFile, "min\\");
			strcpy(strSuffix, ".nmn");
			break;
		case PH_DAY:
		case PH_HISDAY:
			strcat(strDayFile, "day\\");
			strcpy(strSuffix, ".day");
			break;
		case PH_WEEK:
			strcat(strDayFile, "week\\");
			strcpy(strSuffix, ".wek");
			break;
		case PH_MONTH:
			strcat(strDayFile, "month\\");
			strcpy(strSuffix, ".mnt");
			break;
		case PH_HISTEND:
			strcat(strDayFile, "tend\\");
			strcpy(strSuffix, ".ten");
			break;
		default:
			strDayFile[0] = '\0';
			return;
	}
	if(_access(strDayFile, 0) != 0)
	{
		MakeDir(strDayFile);
	}
	strncat(strDayFile,(const char*)pciInfo->m_cCode, GetCodeLen(pciInfo));
	strcat(strDayFile,strSuffix);
}

static void GetTextDataPath(char* strFileName, CodeInfo _huge* pciInfo, short nType)
{
	switch(nType)
	{
		case PH_SHATEXTDATA:	//上海证交所信息
			strcpy(strFileName,SHFileMsgName);
			break;
		case PH_SZNTEXTDATA:	//深圳证交所信息
			strcpy(strFileName,SZFileMsgName);
			break;
		case PH_CYTEXTDATA:	//创业板市场公告信息
			strcpy(strFileName,CYFileMsgName);
			break;
		case PH_QLTEXTDATA:   //乾隆信息
			{
				strcpy(strFileName,FileQsxxName);
				char* p = strrchr(strFileName,'.');
				if(p == NULL)
					return;
				strcpy(p,"2.txt");
				break;
 			}
		case PH_QSTEXTDATA:   //券商信息
			strcpy(strFileName,FileQsxxName);
			break;
		case PH_ZLTEXTDATA:   //上市公司资料信息
			{
		    	int nBourse = pciInfo->m_cCodeType & 0xF0;
 				
 				switch(nBourse)
				{
					case SZBourse:
						strcpy(strFileName, SZFileDayPath);
						strcat(strFileName, "base\\");
						strncat(strFileName, (const char*)pciInfo->m_cCode,
												GetCodeLen(pciInfo));
						strcat(strFileName,".txt");
						break;
		   			case SHBourse:
						strcpy(strFileName, SHFileDayPath);
						strcat(strFileName, "base\\");
						strncat(strFileName, (const char*)pciInfo->m_cCode,6);
						strcat(strFileName,".txt");
						break;
				}
				break;
 			}
		case PH_QTTEXTDATA:   //其他资料
/*
			{
 				strcpy(strFileName,szGAOTextPath);
 				char* pFile = (char*)&pAsk->m_pCode[0];
				if(*pFile == '\0')
					strcat(strFileName,"help");
				else
					strcat(strFileName,pFile);
				break;
			}
*/
		default:
			strFileName[0] = '\0';	

	}
}


static BOOL CheckMessageQueue(CWnd* pMsgWnd)
{
  MSG msg;
	while (::PeekMessage(&msg, NULL, 0, 0, PM_NOREMOVE))
	{
	    if(msg.message == WM_QUIT)
    	    return FALSE;
		AfxGetApp()->PumpMessage();
	}
/*
  MSG msg;
  while(::PeekMessage(&msg,NULL,0,0,PM_NOREMOVE))
  {
    if(msg.message == WM_QUIT)
        return FALSE;
      else
       {
         GetMessage(&msg,NULL,0,0);
         TranslateMessage(&msg);
         DispatchMessage(&msg);
       }
  }
*/
  return pMsgWnd == NULL ? TRUE : pMsgWnd->m_hWnd == NULL ? FALSE : TRUE;       
}

static void SendMsgMessage(CRuningPromptData* rpData, CWnd* pMsgWnd, short nType = 0)
{
	if(pMsgWnd != NULL)
	{
		pMsgWnd->SendMessage(WM_RUNING_PROMPT, nType, (LPARAM)rpData);
	}	
}

#if defined(_WIN32)
static size_t MyReadFile(void *pBuffer, size_t nSize, size_t lCount, FILE *fp)
{
	return fread(pBuffer, nSize, lCount, fp);
}

static size_t MyWriteFile(void *pBuffer, size_t nSize, size_t lCount, FILE *fp)
{
	return fwrite(pBuffer, nSize, lCount, fp);
}

static void _hmemcpy(void* dest, const void* src, size_t count)
{
	memcpy(dest, src, count);
}
#else
static long MyReadFile(void _huge *pBuffer, size_t nSize, long lCount, FILE *fp)
{
	long lLeft = lCount;
	long lTotal = 0;
	while (lLeft > 0)
	{ 
		int nWrite = 32000 / nSize;
		if (nWrite > lLeft)
		{
			nWrite = (int)lLeft;
		}
		if (fread((void*)pBuffer, nSize, nWrite, fp) != (size_t)nWrite)
		{
			break;
		}
		pBuffer = (void _huge*)((char _huge *)pBuffer + nWrite * nSize);
		lLeft -= nWrite;
		lTotal += nWrite;
	}
	return lTotal;
}

static long MyWriteFile(void _huge *pBuffer, size_t nSize, long lCount, FILE *fp)
{
	long lLeft = lCount;
	long lTotal = 0;
	while (lLeft > 0)
	{ 
		int nWrite = 32000 / nSize;
		if (nWrite > lLeft)
		{
			nWrite = (int)lLeft;
		}
		if (fwrite((const void*)pBuffer, nSize, nWrite, fp) != (size_t)nWrite)
		{
			break;
		}
		pBuffer = (void _huge*)((char _huge *)pBuffer + nWrite * nSize);
		lLeft -= nWrite;
		lTotal += nWrite;
	}
	return lTotal;
}

static void _hmemcpy(void _huge* dest, const void _huge* src, long count)
{
	hmemcpy(dest, src, count);
}

#endif

long WriteDayFile(StockDay* pData, long lCount, FILE *fp)
{
	long lTotal = 0;
	for(int i = 0; i < lCount; i++)
	{
		time_t t = LongToTime(pData[i].m_lDate);
		if(t > SS_MINTIME)
		{
			MyWriteFile(&pData[i], sizeof(StockDay), 1, fp);
			lTotal += sizeof(StockDay);
		}
	}
	return lTotal;
}

void Upgrade(StockDay* pData, long lSize)
{
	if(pData == NULL || lSize <= 0)
	{
		return;
	}
	if(pData[lSize-1].m_lDate < 1E8)
	{
		CTime cNow = CTime::GetCurrentTime();
		CTime cDate = LongToDate(pData[lSize-1].m_lDate);
		int nMonth1 = cNow.GetMonth();
		int nMonth2 = cDate.GetMonth();
		long lYear = cNow.GetYear() - 1990;
		if(nMonth1 < nMonth2)
		{
			lYear--;
		}
		for(long l = lSize - 1; l >= 0; l--)
		{
			if(pData[l].m_lDate > 1E8)
			{
				continue;
			}
			if(l > 0)
			{
				if(pData[l].m_lDate < pData[l-1].m_lDate)
				{
					pData[l].m_lDate += (long)(lYear * 1E8);
					lYear--;
					if(lYear < 0)
					{
						lYear = 0;
					}
				}
				else
				{
					pData[l].m_lDate += (long)(lYear * 1E8);
				}
			}
			else
			{
				pData[l].m_lDate += (long)(lYear * 1E8);
			}
		}
	}
}

void DoDayData(CPHReplyDayData _huge* pPHData, long lTotalSize, CWnd* pMsgWnd, short nType)
{
	CRuningPromptData rpData;
	strcpy(rpData.m_strContent, "");
	rpData.m_lTotalSize = lTotalSize;
	rpData.m_lDone = 0;
	SendMsgMessage(&rpData, pMsgWnd, nType);
	
	char _huge* pData = (char _huge*)pPHData->m_phDayData;
	CPHSingleDayData _huge* pSingleDay;
	char strDayFile[128];
	FILE* fp = NULL;
	long lStep;
	short nPeriod = nType & 0x00FF;
	for(int i = 0; i < pPHData->m_nCode; i++)
	{
		pSingleDay = (CPHSingleDayData _huge*)pData;
		_strncpy(rpData.m_strContent, (const char _huge*)pSingleDay->m_ciStockCode.m_cCode, 6);	
		SendMsgMessage(&rpData, pMsgWnd);
		GetKDataPath(strDayFile, &pSingleDay->m_ciStockCode, nPeriod);
		if (_access(strDayFile, 0) == 0)
		{
			fp = _fsopen(strDayFile, "r+b", _SH_DENYWR);
		}
		else
		{
			fp = _fsopen(strDayFile, "w+b", _SH_DENYWR);
		}
		if(fp != NULL)
		{
			long lStartDate = 0;
			long lEndDate = 0;
			long lFileLen = _filelength(fileno(fp));
			char _huge * pFileData = NULL;
			if(lFileLen > 0)
			{
				pFileData = (char _huge *)GlobalAllocPtr(GMEM_MOVEABLE, lFileLen);
				MyReadFile(pFileData, 1, lFileLen, fp);
				StockDay _huge* pTmp = (StockDay _huge*)pFileData;
				lStartDate = pTmp->m_lDate;
				pTmp = (StockDay _huge*)(pFileData + lFileLen - sizeof(StockDay));
				lEndDate = pTmp->m_lDate;
			}
			int nTotal = (int)(lFileLen/sizeof(StockDay));
			fclose(fp);
			fp = _fsopen(strDayFile, "wb", _SH_DENYNO);
			if((fp != NULL) && (pSingleDay->m_nSize > 0))
			{
				filelength(fileno(fp));
				fseek(fp, 0, SEEK_SET);
				StockDay _huge* pTmp = (StockDay _huge*)pFileData;
				
				if(nPeriod == PH_MINUTE5)
				{
					Upgrade(pTmp, nTotal);
					Upgrade(pSingleDay->m_sdData, pSingleDay->m_nSize);
				}
				
				long lStartDate2 = pSingleDay->m_sdData[0].m_lDate;
				long lEndDate2 = pSingleDay->m_sdData[pSingleDay->m_nSize - 1].m_lDate;
				
				for (int i = 0; i < nTotal && pTmp[i].m_lDate < lStartDate2; i++);
				for (int j = nTotal - 1; j >= 0 && pTmp[j].m_lDate > lEndDate2; j--);
				j++;
				
				if(i > 0)
				{
					WriteDayFile(pTmp, i, fp);
					//MyWriteFile(pTmp, sizeof(StockDay), i, fp);
				}
				WriteDayFile(pSingleDay->m_sdData, pSingleDay->m_nSize, fp);
				//MyWriteFile(pSingleDay->m_sdData, sizeof(StockDay), pSingleDay->m_nSize, fp);
				if(j < nTotal && j >= 0)
				{
					WriteDayFile(&pTmp[j], nTotal - j, fp);
					//MyWriteFile(&pTmp[j], sizeof(StockDay), nTotal - j, fp);
				}
			}
			if(fp != NULL)
			{
				fclose(fp);
			}
			if(pFileData != NULL)
			{
				GlobalFreePtr(pFileData);
				pFileData = NULL;
			}	
		}
		lStep = (long)(pSingleDay->m_nSize - 1)* sizeof(StockDay) + sizeof(CPHSingleDayData);
		rpData.m_lDone += lStep;
		SendMsgMessage(&rpData, pMsgWnd);
		pData += lStep;
		if(!CheckMessageQueue(pMsgWnd))
			break;
	}
	if(rpData.m_lDone < lTotalSize)
	{
		rpData.m_lDone = lTotalSize;
		SendMsgMessage(&rpData, pMsgWnd);
	}	
}

/*
void UpdateWeekFile(CPHSingleDayData _huge* pSingleDay, CodeInfo* pciInfo)
{
	char strDayFile[128];
	GetKDataPath(strDayFile, &pSingleDay->m_ciStockCode, PH_WEEK);
	FILE* fp;
	StockDay sDay;
	CTime cLast;
	CTime cNow;
	CTime cNLast;
	BOOL bExit;
	if(_access(strFile,0) == 0)
	{
 		fp = _fsopen(strFile,"r+b",_SH_DENYRW);
		if(fp == NULL)
			return -1;
		fseek(fp,-(long)sizeof(StockDay),SEEK_END);
		if(fread(&sDay,sizeof(StockDay),1,fp) == 1)
		{
			cLast  = LongToDate(sDay.m_lDate);
			cNow   = LongToDate(pDay->m_lDate);
			if((cLast.GetMonth() == cNow.GetMonth()) && (cLast.GetDay() == cNow.GetDay()))
			{
				fclose(fp);
				return 0;
			}
			cNLast = cNow - CTimeSpan(7,0,0,0);
			bExit = TRUE;
		}
		else
		{
			bExit = FALSE;
		}
	}
	 else
	{
 		fp = _fsopen(strFile,"w+b",_SH_DENYRW);
		if(fp == NULL)
			return -1;
		bExit = FALSE;
	}
	if(bExit && (cNow.GetDayOfWeek() >= cLast.GetDayOfWeek()) && (cNLast < cLast))
	{
		sDay.m_lDate = pDay->m_lDate;
		if(sDay.m_lOpenPrice == 0)
			sDay.m_lOpenPrice = pDay->m_lOpenPrice;
		if(pDay->m_lClosePrice != 0)
			sDay.m_lClosePrice = pDay->m_lClosePrice;
		if(sDay.m_lMaxPrice < pDay->m_lMaxPrice)
			sDay.m_lMaxPrice = pDay->m_lMaxPrice;
		if(sDay.m_lMinPrice > pDay->m_lMinPrice)
			sDay.m_lMinPrice = pDay->m_lMinPrice;
		sDay.m_lTotal += pDay->m_lTotal;
		fseek(fp,-(long)sizeof(StockDay),SEEK_END);
		fwrite(&sDay,sizeof(StockDay),1,fp);
		
		fwrite(pciInfo, sizeof(CodeInfo), 1, fpTempWeek);
		short nSize = 1;
		fwrite(&nSize, sizeof(short), 1, fpTempWeek);
		fwrite(&sDay,sizeof(StockDay),1,fpTempWeek);
	}
	else
	{
		fseek(fp,0,SEEK_END);
		fwrite(pDay,sizeof(StockDay),1,fp);
		fwrite(pciInfo, sizeof(CodeInfo), 1, fpTempWeek);
		short nSize = 1;
		fwrite(&nSize, sizeof(short), 1, fpTempWeek);
		fwrite(&pDay,sizeof(StockDay),1,fpTempWeek);
	}
	fclose(fp);
	return 0;
} 

*/

void DoTendData(CPHReplyTendData _huge* pPHData, long lTotalSize, CWnd* pMsgWnd)
{
	CRuningPromptData rpData;
	strcpy(rpData.m_strContent, "");
	rpData.m_lTotalSize = lTotalSize;
	rpData.m_lDone = 0;
	SendMsgMessage(&rpData, pMsgWnd, PH_HISTEND);	
	char _huge* pData = (char _huge*)pPHData->m_phTendData;
	
	CPHSingleTendData _huge* pSingleTend;
	char strDayFile[128];
	FILE* fp = NULL;
	long lStep;
	for(int i = 0; i < pPHData->m_nCode; i++)
	{
		lStep = 0;
		pSingleTend = (CPHSingleTendData _huge*)pData;
		_strncpy(rpData.m_strContent, (const char*)pSingleTend->m_ciStockCode.m_cCode, 6);	
		SendMsgMessage(&rpData, pMsgWnd);	
		GetKDataPath(strDayFile, &pSingleTend->m_ciStockCode, PH_HISTEND);
		if (_access(strDayFile, 0) == 0)
		{
			fp = _fsopen(strDayFile, "r+b", _SH_DENYWR);
		}
		else
		{
			fp = _fsopen(strDayFile, "w+b", _SH_DENYWR);
		}
		
		if(fp != NULL)
		{
			StockHistoryTendHead shHead;
			StockHistoryTend*  shTend;
			char* pTendData;
			while(1)
			{
				if(fread(&shHead, sizeof(StockHistoryTendHead), 1, fp) != 1)
					break;
				pTendData = (char*)pSingleTend->m_shData;
				for(int j = 0; j < pSingleTend->m_nSize; j++)
				{
					shTend = (StockHistoryTend*)pTendData;
					if(shHead.m_lDate == shTend->m_shHead.m_lDate)
					{
						shTend->m_shHead.m_lDate = 0;
					} 
					pTendData += sizeof(StockHistoryTend) + 
						     (shTend->m_shHead.m_nSize - 1) * sizeof(StockCompHistoryData);
				}
				fseek(fp, sizeof(StockCompHistoryData) * shHead.m_nSize, SEEK_CUR);
			}
			pTendData = (char*)pSingleTend->m_shData;
			fseek(fp, 0, SEEK_END);
			int nStep;
			for(int j = 0; j < pSingleTend->m_nSize; j++)
			{
				shTend = (StockHistoryTend*)pTendData;
				nStep = sizeof(StockHistoryTend) + 
							(shTend->m_shHead.m_nSize - 1) * sizeof(StockCompHistoryData);
				if(shTend->m_shHead.m_lDate != 0)
				{
					fwrite(shTend, 	1, nStep, fp);
				}				
				
				pTendData += nStep;
				rpData.m_lDone += nStep;
				lStep += nStep;
				SendMsgMessage(&rpData, pMsgWnd);
				if(!CheckMessageQueue(pMsgWnd))
				{
					if(fp != NULL)
						fclose(fp);
					return;
				}	
			}
			fclose(fp);
		}	
		lStep += sizeof(CPHSingleTendData) - sizeof(StockHistoryTend);
		rpData.m_lDone += sizeof(CPHSingleTendData) - sizeof(StockHistoryTend);
		SendMsgMessage(&rpData, pMsgWnd);
		pData += lStep;		
		if(!CheckMessageQueue(pMsgWnd))
			break;
	}
	if(rpData.m_lDone < lTotalSize)
	{
		rpData.m_lDone = lTotalSize;
		SendMsgMessage(&rpData, pMsgWnd);
	}	
}

void DoTextData(CPHReplyTextData _huge* pPHData, long lTotalSize, CWnd* pMsgWnd, short nType)
{
	CRuningPromptData rpData;
	strcpy(rpData.m_strContent, "");
	rpData.m_lTotalSize = lTotalSize;
	rpData.m_lDone = 0;
	SendMsgMessage(&rpData, pMsgWnd, nType);
	char _huge* pData = (char _huge*)pPHData->m_phTextData;
	CFormatTextData _huge* pTextData;
	char strFile[128];
	FILE* fp = NULL;
	long lStep;
	for(int i = 0; i < pPHData->m_nSize; i++)
	{
		pTextData = (CFormatTextData _huge*)pData;
		GetTextDataPath(strFile, &pTextData->m_ciStockCode, nType);
		_strncpy(rpData.m_strContent, (const char*)pTextData->m_ciStockCode.m_cCode, 6);	
		SendMsgMessage(&rpData, pMsgWnd);
		fp = _fsopen(strFile, "wb", _SH_DENYWR);
		if(fp != NULL)
		{
			MyWriteFile(pTextData->m_cData, 1, pTextData->m_lSize, fp);
			fclose(fp);
		}   
		lStep = (long)sizeof(CFormatTextData) + pTextData->m_lSize - 1;
		rpData.m_lDone += lStep;
		SendMsgMessage(&rpData, pMsgWnd);
		pData += lStep;		
		if(!CheckMessageQueue(pMsgWnd))
			break;
	}
	if(rpData.m_lDone < lTotalSize)
	{
		rpData.m_lDone = lTotalSize;
		SendMsgMessage(&rpData, pMsgWnd);
	}	
}
        
void DoNewProgram(CPHReplyProgramData _huge* pPHData, long lTotalSize, CWnd* pMsgWnd)
{
	if(pPHData == NULL)
	{
		return;
	}
	CRuningPromptData rpData;
	rpData.m_lTotalSize = lTotalSize;
	rpData.m_lDone = 0;
	SendMsgMessage(&rpData, pMsgWnd, PH_NEWPROGRAM);
	
	char szPath[256]; // 确定路径
	memset(szPath, 0, sizeof(szPath));
	switch(pPHData->m_nInstallPath)
	{
		case PH_PROGRAM_PATH_WINDOWS:
		{
			::GetWindowsDirectory(szPath, sizeof(szPath));
			break;
		}
		case PH_PROGRAM_PATH_SYSTEM:
		{
			::GetSystemDirectory(szPath, sizeof(szPath));
			break;
		}
		default:
		case PH_PROGRAM_PATH_CURRENT:
		{
			GetModuleFileName(AfxGetInstanceHandle(), szPath, sizeof(szPath));
			char* p = strrchr(szPath, '\\');
			if(p != NULL)
			{
				*(p + 1) = '\0';
			}
			break;
		}
	}
	if(szPath[strlen(szPath) - 1] != '\\')
	{
		strcat(szPath, "\\");
	}

	CString strFileName = szPath;
	
	
	VersionInfoInFile vInfo;
	if(GetVersionFromBuffer(pPHData->m_cText, pPHData->m_lSize, vInfo))
	{
		VersionInfoInFile vInfo2;
		GetVersionFromBuffer(NULL, 0, vInfo2);
		if(!memcmp(vInfo.m_szVersion, vInfo2.m_szVersion, 3))
		{
			sprintf(pPHData->m_szFileName, "%s.exe", AfxGetApp()->m_pszExeName);
		}
	}


	strFileName += pPHData->m_szFileName;
	CString strNewName = strFileName + ".old";
	if(!_access(strNewName, 0))
	{
		remove(strNewName);
	}
	rename(strFileName, strNewName);
	
	FILE* fp = _fsopen(strFileName, "wb", _SH_DENYNO);
	if(fp == NULL)
	{
		CString strTemp;
		strFileName = pPHData->m_szFileName;
		strNewName = strFileName + ".old";
		
		strTemp.Format("rename %s %s \r\n", strFileName, strNewName);
		g_strUpdate += strTemp;
		
		strNewName = strFileName + ".new";
		strTemp.Format("rename %s %s \r\n", strNewName, strFileName);
		g_strUpdate += strTemp;
		
		strNewName = szPath + strNewName;
		fp = _fsopen(strNewName, "wb", _SH_DENYNO);
	}
	if(fp != NULL)
	{
		fwrite(pPHData->m_cText, pPHData->m_lSize, 1, fp);
		fclose(fp);
	}
	
	if(rpData.m_lDone < lTotalSize)
	{
		rpData.m_lDone = lTotalSize;
		SendMsgMessage(&rpData, pMsgWnd);
	}	
	bNewProgram = TRUE;
}
        
void SavePanHouData(void _huge* pPHData, long lTotalSize, CWnd* pMsgWnd)
{
	CPanHouHead _huge* pHead = (CPanHouHead _huge*)pPHData;
	short nType = pHead->m_nType;
	if(!(nType & PH_REPLY))
		return;
	nType &= ~PH_REPLY;
	switch(nType & 0xFF00)
	{
		case PH_DAYDATA:		//日线数据
			DoDayData((CPHReplyDayData _huge*)pPHData, lTotalSize,pMsgWnd, nType);
			break;
		case PH_HISTEND://历史分时数据
			DoTendData((CPHReplyTendData _huge*)pPHData, lTotalSize,pMsgWnd);
			break;
		case PH_TEXTDATA://个股基本资料
			DoTextData((CPHReplyTextData _huge*)pPHData, lTotalSize,pMsgWnd, nType);
			break;
		case PH_NEWPROGRAM://新程序
			DoNewProgram((CPHReplyProgramData _huge*)pPHData, lTotalSize,pMsgWnd);
			break;
	}	
}   

void WriteTempPanHouData(void _huge* pPHData, long lTotalSize, const char* strTemp)
{
	FILE* fp = _fsopen(strTemp, "wb", _SH_DENYWR);
	if(fp != NULL)
	{
		MyWriteFile(pPHData, 1, lTotalSize, fp);
		fclose(fp);
	}
}        

CString HandlePanHouData(const char* strTempPath, CWnd* pMsgWnd)
{
	bNewProgram = FALSE;
	g_strUpdate.Empty();
	MakeDataPath();
	char strFilePath[128];
	strcpy(strFilePath, strTempPath);
	char* p = strrchr(strFilePath, '\\');
	if(p != NULL)
	{
		*(p + 1) = '\0';
	}
#if defined(_WIN32)
	struct _finddata_t find;
	long done = _findfirst(strTempPath,&find);
#else	
	struct _find_t find;
	long done = !_dos_findfirst(strTempPath,_A_NORMAL, &find);
#endif	
	FILE* fp;
	char strFileName[128];
	char _huge* pBuffer = NULL;
	long lFileLen;
	BOOL bFind = done > 0 ? TRUE : FALSE;
	while(bFind)
	{
		strcpy(strFileName, strFilePath);
		strcat(strFileName, find.name);
		fp = _fsopen(strFileName, "rb", _SH_DENYWR);
		if(fp != NULL)
		{
			lFileLen = _filelength(fileno(fp));
			if(lFileLen > 0)
			{
				pBuffer = (char _huge *)GlobalAllocPtr(GMEM_MOVEABLE, lFileLen + 100);
				MyReadFile(pBuffer, 1, lFileLen, fp);
				SavePanHouData(pBuffer, lFileLen, pMsgWnd);
				GlobalFreePtr(pBuffer);
				pBuffer = NULL;
			}
			fclose(fp);
			remove(strFileName);	
		}
		#if defined(_WIN32)
			bFind = (_findnext(done,&find) == 0);
		#else	
			bFind = (_dos_findnext(&find) == 0);
		#endif	
	}
#if defined(_WIN32)
	_findclose(done);
#endif
	
	CString strRet;

	if(bNewProgram)
	{
		char szPath[512];
		GetModuleFileName(AfxGetInstanceHandle(), szPath, sizeof(szPath));
		if(!g_strUpdate.IsEmpty())
		{
			g_strUpdate += szPath;
			g_strUpdate += "\r\n";
			char* p = strrchr(szPath, '\\');
			if(p != NULL)
			{
				*(p + 1) = '\0';
			}
			strcat(szPath, "update.bat");
			FILE* fp = _fsopen(szPath, "wb", _SH_DENYNO);
			if(fp != NULL)
			{
				CString strBat;
				strBat.Format(IDS_UPDATE_BAT, g_strUpdate);
				fwrite(strBat, 1, strlen(strBat), fp);
				fclose(fp);
			}
			else
			{
				szPath[0] = '\0';
			}
		}
		strRet = szPath;
	}
	return strRet;
}        
                
//盘后数据处理(主站)

static void MakePHDayData(CPHSingleRequest* pSingleData, CPanHouHead* phHead, CStringArray& fpArray)
{
	long lBeginDate   = pSingleData->m_lBeginDate;
	long lEndDate     = pSingleData->m_lEndDate;
	short nType       = pSingleData->m_nDataType & 0x00FF;
	CodeInfo* pciInfo = pSingleData->m_ciStockCode;
	char strFileName[128];
	char strDayPath[128];
	char strFullPath[128];
	char* pTemp;
	pTemp = _tempnam(".\\","ph");
	CString strTemp = pTemp;
	FILE* fpTmp = _fsopen(pTemp, "w+b", _SH_DENYWR);
	free(pTemp);
	long lTmpLen = 0;
	short nCode = 0;
	phHead->m_nType = pSingleData->m_nDataType | PH_REPLY;
	if(fpTmp != NULL)
	{
		fwrite(phHead, sizeof(CPanHouHead), 1, fpTmp);
		fwrite(&nCode, sizeof(short),1, fpTmp);
	}
	for(int i = 0; i < pSingleData->m_nCode; i++)
	{
		GetKDataPath(strFileName, &pciInfo[i], nType);
		_fullpath(strDayPath, strFileName, 127);
		char *p = strrchr(strDayPath, '\\');
		if(p != NULL)
		{
			*(p+1) = '\0';
		}
		if(pciInfo[i].m_cCode[0] == '\0')
		{
			CTimeSpan tsOneDay(1,0,0,0);
			CTime tmBegin  = LongToDate(lBeginDate);
			CTime tmEnd    = LongToDate(lEndDate);
			char strDayName[128];
			FILE* fp;
			long lFileLen;
			while(tmBegin <= tmEnd)
			{
				sprintf(strDayName, "%02d%02d%02d%02d.dat", tmBegin.GetYear()%100,
						tmBegin.GetMonth(), tmBegin.GetDay(), pciInfo[i].m_cCodeType);
				strcpy(strFullPath, strDayPath);
				strcat(strFullPath, strDayName);
				fp = _fsopen(strFullPath, "rb", _SH_DENYNO);
				if(fp != NULL)
				{
					lFileLen = _filelength(fileno(fp));
					if(lFileLen > 0)
					{
						char _huge* pBuffer = (char _huge*)GlobalAllocPtr(GMEM_MOVEABLE|GMEM_ZEROINIT, lFileLen);
						MyReadFile(pBuffer, 1, lFileLen, fp);
						memcpy(pBuffer, phHead, min(sizeof(CPanHouHead),(int)lFileLen));
						char* pTemp2;
						pTemp2 = _tempnam(".\\","ph");
						FILE* fpTemp = _fsopen(pTemp2, "w+b", _SH_DENYWR);
						if(fpTemp != NULL)
						{
							MyWriteFile(pBuffer, 1, lFileLen, fpTemp);
							fclose(fpTemp);
							fpArray.Add(pTemp2);
							free(pTemp2);
						}
						//Send(pBuffer, lFileLen);
						GlobalFreePtr(pBuffer);
					}  
					fclose(fp);
				}
				tmBegin += tsOneDay;			
			}
		}
		else
		{
			#if defined(_WIN32)
				struct _finddata_t find;
				long done = _findfirst(strFileName,&find);
			#else	
				struct _find_t find;
				long done = !_dos_findfirst(strFileName,_A_NORMAL, &find);
			#endif	
			FILE* fp;
			StockDay _huge* pDay = NULL;
			long lDaySize = 0;
			long lFileLen;
			CTime tmNow;
			CTime tmBegin  = LongToDate(lBeginDate);
			CTime tmEnd    = LongToDate(lEndDate);
			BOOL bFind = done > 0 ? TRUE : FALSE;
			while(bFind)
			{
				strcpy(strFullPath, strDayPath);
				strcat(strFullPath, find.name);
				fp = _fsopen(strFullPath, "rb", _SH_DENYWR);
				if(fp != NULL)
				{
					lFileLen = _filelength(fileno(fp));
					if(lFileLen > 0)
					{
						pDay = (StockDay _huge *)GlobalAllocPtr(GMEM_MOVEABLE, lFileLen);
						MyReadFile(pDay, 1, lFileLen, fp);
						lDaySize = lFileLen/sizeof(StockDay);						
						long lBegin = 0, lEnd = -1;
						
						for(long l = 0; l < lDaySize; l++)
						{
							tmNow = LongToDate(pDay[l].m_lDate);
							if(tmNow < tmBegin)
							{
								lBegin = l + 1;
							}
							if(tmNow <= tmEnd)
							{
								lEnd = l;
							}
						}             
						
						if((lBegin <= lEnd) && (fpTmp != NULL))
						{
							CodeInfo ciInfo;
							ciInfo.m_cCodeType = pciInfo[i].m_cCodeType;
							memset(ciInfo.m_cCode, 0x20, 6);
							char* p = strtok(find.name, ".");
							memcpy(ciInfo.m_cCode, p, strlen(p));
							fwrite(&ciInfo, sizeof(CodeInfo), 1, fpTmp);
							short nSize = lEnd - lBegin + 1;
							fwrite(&nSize, sizeof(short), 1, fpTmp);
							fwrite(&pDay[lBegin], sizeof(StockDay), nSize, fpTmp);
							nCode++;
							lTmpLen += (long)sizeof(CPHSingleDayData) + 
											(long)(nSize - 1) * sizeof(StockDay);
						}
						
						GlobalFreePtr(pDay);
						pDay = NULL;
					}
					fclose(fp);
				}	
				#if defined(_WIN32)
					bFind = _findnext(done,&find) == 0 ? TRUE : FALSE;
				#else	
					bFind = _dos_findnext(&find) == 0 ? TRUE : FALSE;
				#endif	
			}
			#if defined(_WIN32)
				_findclose(done);
			#endif				
		}
	}
	if(fpTmp == NULL)
	{
		return;
	}

	if(nCode != 0)
	{
		fseek(fpTmp, 0, SEEK_SET);
		fwrite(phHead, sizeof(CPanHouHead), 1,fpTmp);
		fwrite(&nCode, sizeof(short),1, fpTmp);
		fclose(fpTmp);
		fpArray.Add(strTemp);
	}
	else
	{
		fclose(fpTmp);
		remove(strTemp);
	}
}

static void MakeSingleTendData(CodeInfo* pciInfo, long lBeginDate, long lEndDate, CPanHouHead* phHead, CStringArray& fpArray)
{
	char strFileName[128];
	GetKDataPath(strFileName, pciInfo, PH_HISTEND);
	FILE* fp;
	char* pTemp = _tempnam(".\\","ph");
	FILE* fpTmp = _fsopen(pTemp, "w+b", _SH_DENYWR);
	fp = _fsopen(strFileName, "rb", _SH_DENYNO);
	long lTmpLen = 0;
	short nSize = 0;
	int nStep;
	short nCode = 1;
	if(fpTmp != NULL)
	{
		fwrite(phHead, sizeof(CPanHouHead), 1,fpTmp);
		fwrite(&nCode, sizeof(short), 1, fpTmp);
		fwrite(pciInfo, sizeof(CodeInfo), 1, fpTmp);
		fwrite(&nSize, sizeof(short), 1, fpTmp);
	}
	else
	{
		free(pTemp);
		if(fp != NULL)
		{
			fclose(fp);
		}
		return;
	}
	if(fp != NULL)
	{
		StockHistoryTendHead shHead;
		while(1)
		{
			if(fread(&shHead, sizeof(StockHistoryTendHead), 1, fp) != 1)
					break;
			nStep = sizeof(StockCompHistoryData) * shHead.m_nSize;
			if((shHead.m_lDate >= lBeginDate) && (shHead.m_lDate <= lEndDate) && (fpTmp != NULL))
			{
				char* pBuffer = new char[nStep];
				fwrite(&shHead, sizeof(StockHistoryTendHead), 1, fpTmp);
				fread(pBuffer, 1, nStep, fp);
				fwrite(pBuffer, 1, nStep, fpTmp);
				delete[] pBuffer;
				
				lTmpLen += nStep + sizeof(StockHistoryTendHead);
				nSize++;
			}
			else
			{ 
				fseek(fp, nStep, SEEK_CUR);
			}
		}
		fclose(fp);
	}
	if(fpTmp == NULL)
	{
		return;
	}
	if(nSize != 0)
	{
		fseek(fpTmp, 0, SEEK_SET);
		fwrite(phHead, sizeof(CPanHouHead), 1, fpTmp);
		fwrite(&nCode, sizeof(short), 1, fpTmp);
		fwrite(pciInfo, sizeof(CodeInfo), 1, fpTmp);
		fwrite(&nSize, sizeof(short), 1, fpTmp);
		fclose(fpTmp);
		fpArray.Add(pTemp);
		free(pTemp);
	}
	else
	{
		fclose(fpTmp);
		remove(pTemp);
		free(pTemp);
	}
}

static void MakePHTendData(CPHSingleRequest* pSingleData, CPanHouHead* phHead, CStringArray& fpArray)
{
	long lBeginDate   = pSingleData->m_lBeginDate;
	long lEndDate     = pSingleData->m_lEndDate;
	
	CodeInfo* pciInfo = pSingleData->m_ciStockCode;
	phHead->m_nType = pSingleData->m_nDataType | PH_REPLY;
	char strFileName[128];
	char strTendPath[128];
	char strFullPath[128];
	for(int i = 0; i < pSingleData->m_nCode; i++)
	{
		GetKDataPath(strFileName, &pciInfo[i], PH_HISTEND);
		_fullpath(strTendPath, strFileName, 127);
		char *p = strrchr(strTendPath, '\\');
		if(p != NULL)
		{
			*(p+1) = '\0';
		}
		if(pciInfo[i].m_cCode[0] == '\0')
		{
			CTime tmBegin  = LongToDate(lBeginDate);
			CTime tmEnd    = LongToDate(lEndDate);
			CTimeSpan tsOneDay(1,0,0,0);
			char strTendName[128];
			FILE* fp;
			long lFileLen;
			while(tmBegin <= tmEnd)
			{
				sprintf(strTendName, "%02d%02d%02d%02d.dat", tmBegin.GetYear()%100,
						tmBegin.GetMonth(), tmBegin.GetDay(), pciInfo[i].m_cCodeType);
				strcpy(strFullPath, strTendPath);
				strcat(strFullPath, strTendName);
				fp = _fsopen(strFullPath, "rb", _SH_DENYNO);
				if(fp != NULL)
				{
					lFileLen = _filelength(fileno(fp));
					if(lFileLen > 0)
					{
						char _huge* pBuffer = (char _huge*)GlobalAllocPtr(GMEM_MOVEABLE|GMEM_ZEROINIT, lFileLen);
						MyReadFile(pBuffer, 1, lFileLen, fp);
						memcpy(pBuffer, phHead, min(sizeof(CPanHouHead),(int)lFileLen));
						char* pTemp = _tempnam(".\\","ph");
						FILE* fpTemp = _fsopen(pTemp, "w+b", _SH_DENYWR);
						if(fpTemp != NULL)
						{
							MyWriteFile(pBuffer, 1, lFileLen, fpTemp);
							fclose(fpTemp);
							fpArray.Add(pTemp);
							free(pTemp);
						}
						//Send(pBuffer, lFileLen);
						GlobalFreePtr(pBuffer);
					}  
					fclose(fp);
				}
				tmBegin += tsOneDay;			
			}
		}
		else
		{
			CodeInfo  ciInfo;
			#if defined(_WIN32)
				struct _finddata_t find;
				long done = _findfirst(strFileName,&find);
			#else	
				struct _find_t find;
				long done = !_dos_findfirst(strFileName,_A_NORMAL, &find);
			#endif	
			BOOL bFind = done > 0 ? TRUE : FALSE;
			while(bFind)
			{
				ciInfo.m_cCodeType = pciInfo[i].m_cCodeType;
				memset(ciInfo.m_cCode, 0x20, 6);
				char* p = strtok(find.name, ".");
				memcpy(ciInfo.m_cCode, p, strlen(p));
				MakeSingleTendData(&ciInfo, lBeginDate, lEndDate, phHead, fpArray);
				
				#if defined(_WIN32)
					bFind = _findnext(done,&find) == 0 ? TRUE : FALSE;
				#else	
					bFind = _dos_findnext(&find) == 0 ? TRUE : FALSE;
				#endif	
			}
			#if defined(_WIN32)
				_findclose(done);
			#endif	
		}
	}	
}	


static void MakeSingleBaseData(CodeInfo* pciInfo, CPanHouHead* phHead, CStringArray& fpArray)
{	
 	char strFileName[128];
 	switch(pciInfo->m_cCodeType & 0xF0)
	{
		case SZBourse:
			strcpy(strFileName, SZFileDayPath);
			strcat(strFileName, "base\\");
			strncat(strFileName, pciInfo->m_cCode, GetCodeLen(pciInfo));
			strcat(strFileName,".txt");
			break;
		case SHBourse:
		default:
			strcpy(strFileName, SHFileDayPath);
			strcat(strFileName, "base\\");
			strncat(strFileName, pciInfo->m_cCode,6);
			strcat(strFileName,".txt");
			break;
	}
	FILE* fp = _fsopen(strFileName, "rb", _SH_DENYNO);
	if(fp == NULL)
		return;
	long lFileLen = 0;
	lFileLen = _filelength(fileno(fp));
	if(lFileLen <= 0)
	{
		fclose(fp);
		return;
	}   
	
	long lSize = (long)sizeof(CPHReplyTextData) - 1 + lFileLen;
	
	CPHReplyTextData _huge* pTextData = (CPHReplyTextData _huge*)GlobalAllocPtr(GMEM_MOVEABLE, lSize);
    memcpy(pTextData, phHead, sizeof(CPanHouHead));
    pTextData->m_nSize = 1;
    memset(pTextData->m_phTextData, 0, sizeof(CFormatTextData));
    memcpy(&pTextData->m_phTextData[0].m_ciStockCode, pciInfo, sizeof(CodeInfo));
    pTextData->m_phTextData[0].m_lSize = lFileLen;
    MyReadFile(pTextData->m_phTextData[0].m_cData, 1, lFileLen, fp);
    char* pTemp = _tempnam(".\\","ph");
	FILE* fpTemp = _fsopen(pTemp, "w+b", _SH_DENYWR);
	if(fpTemp != NULL)
	{
		MyWriteFile(pTextData, 1, lSize, fpTemp);
		fclose(fpTemp);
		fpArray.Add(pTemp);
	}
	free(pTemp);
    //Send(pTextData, lSize);
    GlobalFreePtr(pTextData);
    fclose(fp);
}

static void MakePHBaseData(CPHSingleRequest* pSingleData, CPanHouHead* phHead, CStringArray& fpArray)
{
	CodeInfo* pciInfo = pSingleData->m_ciStockCode;
	phHead->m_nType = pSingleData->m_nDataType | PH_REPLY;
	for(int i = 0; i < pSingleData->m_nCode; i++)
	{
		if(pciInfo[i].m_cCode[0] == '\0')
		{
			char strNowName[128];
			char strInfoName[128];
			switch(pciInfo[i].m_cCodeType & 0xF0)
			{
				case SZBourse:
				{
					strcpy(strNowName, SZFileNowName);
					strcpy(strInfoName, SZFileInfoName);
					break;
				}
				case SHBourse:
				default:
					strcpy(strNowName, SHFileNowName);
					strcpy(strInfoName, SHFileInfoName);
 					break;
			}
			FILE* fpNow = _fsopen(strNowName, "rb", _SH_DENYNO);
			if(fpNow == NULL)
				return;

			FILE* fpInfo = _fsopen(strInfoName, "rb", _SH_DENYNO);
			if(fpInfo == NULL)
			{
				fclose(fpNow);
				return;
			}
			long lSize = _filelength(fileno(fpNow));
			short nTolStock = (short)(lSize/sizeof(FileNowData));
			if((lSize <= 0) || (nTolStock <= 0))
			{
				fclose(fpNow);
				fclose(fpInfo);
				return;
			}
			FileNowData _huge* pfNowData = (FileNowData _huge*)GlobalAllocPtr(GMEM_MOVEABLE, lSize);
			MyReadFile(pfNowData, 1, lSize, fpNow);
			fclose(fpNow);
			BourseInfo	biInfo;
			fread(&biInfo, sizeof(BourseInfo), 1, fpInfo);
			fclose(fpInfo);
			ConvertBourseInfo(&biInfo);
			
			int nType = pciInfo[i].m_cCodeType & 0x0F;
			if((nType >= biInfo.m_cType) || (nType < 0))
				nType = 0;
			short nFirst = biInfo.m_stNewType[nType].m_nOffset;
			short nTotal = biInfo.m_stNewType[nType].m_nTotal;
			
			if((nFirst + nTotal) > nTolStock)
			{
				nTotal = nTolStock - nFirst;
			}
			FileNowData* pTemp = pfNowData;
			pTemp += nFirst;
			for(int j = 0; j < nTotal; j++)
			{
				MakeSingleBaseData(&pTemp[j].m_stStockInfo.m_ciStockCode, phHead, fpArray);
			}
			GlobalFreePtr(pfNowData);
		}
		else
		{
			char strFileName[128];
 			switch(pciInfo[i].m_cCodeType & 0xF0)
			{
				case SZBourse:
					strcpy(strFileName, SZFileDayPath);
					strcat(strFileName, "base\\");
					strncat(strFileName, pciInfo[i].m_cCode,GetCodeLen(pciInfo));
					strcat(strFileName,".txt");
					break;
				case SHBourse:
				default:
					strcpy(strFileName, SHFileDayPath);
					strcat(strFileName, "base\\");
					strncat(strFileName, pciInfo[i].m_cCode,6);
					strcat(strFileName,".txt");
					break;
			}
			CodeInfo  ciInfo;
			#if defined(_WIN32)
				struct _finddata_t find;
				long done = _findfirst(strFileName,&find);
			#else	
				struct _find_t find;
				long done = !_dos_findfirst(strFileName,_A_NORMAL, &find);
			#endif	
			BOOL bFind = done > 0 ? TRUE : FALSE;
			while(bFind)
			{
				ciInfo.m_cCodeType = pciInfo[i].m_cCodeType;
				memset(ciInfo.m_cCode, 0x20, 6);
				char* p = strtok(find.name, ".");
				memcpy(ciInfo.m_cCode, p, strlen(p));
				MakeSingleBaseData(&ciInfo, phHead, fpArray);
				
				#if defined(_WIN32)
					bFind = _findnext(done,&find) == 0 ? TRUE : FALSE;
				#else	
					bFind = _dos_findnext(&find) == 0 ? TRUE : FALSE;
				#endif	
			}
			#if defined(_WIN32)
				_findclose(done);
			#endif
		}
	}	
}	

static void MakePHTextData(CPHSingleRequest* pSingleData, CPanHouHead* phHead, CStringArray& fpArray)
{
	char strFileName[128];
	switch(pSingleData->m_nDataType)
	{
		case PH_SHATEXTDATA:	//上海证交所信息
			strcpy(strFileName,SHFileMsgName);
			break;
		case PH_SZNTEXTDATA:	//深圳证交所信息
			strcpy(strFileName,SZFileMsgName);
			break;
		case PH_CYTEXTDATA:	//创业板市场公告信息
			strcpy(strFileName,CYFileMsgName);
			break;
		case PH_QLTEXTDATA:   //乾隆信息
			{
				strcpy(strFileName,FileQsxxName);
				char* p = strrchr(strFileName,'.');
				if(p == NULL)
					return;
				strcpy(p,"2.txt");
				break;
 			}
		case PH_QSTEXTDATA:   //券商信息
			strcpy(strFileName,FileQsxxName);
			break;
		case PH_ZLTEXTDATA:   //上市公司资料信息
			{
 				MakePHBaseData(pSingleData, phHead, fpArray);
 				return;
 			}
		case PH_QTTEXTDATA:   //其他资料
		default:
			return;
	}
	FILE* fp = _fsopen(strFileName, "rb", _SH_DENYNO);
	if(fp == NULL)
		return;
	long lFileLen = 0;
	lFileLen = _filelength(fileno(fp));
	if(lFileLen <= 0)
	{
		fclose(fp);
		return;
	}   
	phHead->m_nType = pSingleData->m_nDataType | PH_REPLY;
	long lSize = (long)sizeof(CPHReplyTextData) - 1 + lFileLen;
	
	CPHReplyTextData _huge* pTextData = (CPHReplyTextData _huge*)GlobalAllocPtr(GMEM_MOVEABLE, lSize);
    memcpy(pTextData, phHead, sizeof(CPanHouHead));
    pTextData->m_nSize = 1;
    memset(pTextData->m_phTextData, 0, sizeof(CFormatTextData));
    pTextData->m_phTextData[0].m_lSize = lFileLen;
    MyReadFile(pTextData->m_phTextData[0].m_cData, 1, lFileLen, fp);
    //Send(pTextData, lSize);
    char* pTemp = _tempnam(".\\","ph");
	FILE* fpTemp = _fsopen(pTemp, "w+b", _SH_DENYWR);
	if(fpTemp != NULL)
	{
		MyWriteFile(pTextData, 1, lSize, fpTemp);
		fclose(fpTemp);
		fpArray.Add(pTemp);
	}
	free(pTemp);
	GlobalFreePtr(pTextData);
    fclose(fp);
}


static void MakePHNewProgram(CPHSingleRequest* pSingleData, CPanHouHead* phHead,CStringArray& fpArray)
{
}

void DoReceivedPanHouAsk(CPHRequest* pRequest, CStringArray& fpArray)
{
	MakeDataPath();
	CPHSingleRequest* pSingleData = NULL;
	char _huge* pData = (char _huge*)pRequest->m_phRequest;
	
	for(int i = 0; i < pRequest->m_nSize; i++)
	{
		pSingleData = (CPHSingleRequest*)pData;
		switch(pSingleData->m_nDataType & 0xFF00)
		{
			case PH_DAYDATA:		//日线数据
				MakePHDayData(pSingleData, &pRequest->m_phHead, fpArray);
				break;
			case PH_HISTEND://历史分时数据
				MakePHTendData(pSingleData, &pRequest->m_phHead, fpArray);
				break;
			case PH_TEXTDATA://个股基本资料
				MakePHTextData(pSingleData, &pRequest->m_phHead, fpArray);
				break;
			case PH_NEWPROGRAM://新程序
				MakePHNewProgram(pSingleData, &pRequest->m_phHead, fpArray);
				break;
		}
		pData += (long)sizeof(CPHSingleRequest) + (long)(pSingleData->m_nCode - 1)* sizeof(CodeInfo);
	}
}        

/*
//收盘作业
struct PanHouFileData
{
	char			m_cType;
	char			m_strName[16];
	FILE*			m_fp;
	CPHReplyDayData	m_rdData;
};

static void MakePanHouTendFile(PanHouFileData* pfData, const char* strFilePath, char* pBuffer, long lSize);
static void MakePanHouDayFile(PanHouFileData* pfData, const char* strFilePath, char* pBuffer, long lSize, short nPeriod);
static int MakeMinuteData(StockDay* pDay, StockTraceData* ptrData, int nSize, int nPeriod, long lDate, FileNowData* pNowData);
static int MakeMinuteData(StockDay* pDay, StockHistoryData* pHisData, int nSize, int nPeriod, long lDate, FileNowData* pNowData);
static int MakeMinuteFile(StockTraceData* ptrData, int nTra, int nHis, long lDate,FileNowData* pNowData, FILE* fpTempMin);
static int MakeMinuteFile(StockHistoryData* pHisData, int nHis, long lDate,FileNowData* pNowData, FILE* fpTempMin);
static int MakeTendFile(StockHistoryData* pHisData,const char* strFile,int nHis, long lDate, FileNowData* fnData, FILE* fpTempTend);
static int MakeDayFile(StockDay* pDay, CodeInfo* pciInfo, FILE* fpTempDay);

static BourseInfo biSHInfo, biSZInfo;

static long GetLongTime(unsigned char cStockType,short nOffset)
{
	BourseInfo* pbiInfo;
	switch(cStockType & 0xF0)
	{
	case SH_Bourse:
		pbiInfo = &biSHInfo;
		break;
	case SZ_Bourse:
		pbiInfo = &biSZInfo;
		break;
	default:
		return -1;
	}
	int nIndex = cStockType & 0x0F;
	if((nIndex < 0) || (nIndex >= pbiInfo->m_cType))
		nIndex = 0;
	short nMinute;
  	nMinute = pbiInfo->m_stNewType[nIndex].m_nAheadOpenTime + nOffset;
	if(nMinute > pbiInfo->m_stNewType[nIndex].m_nAheadCloseTime)
		nMinute = pbiInfo->m_stNewType[nIndex].m_nAfterOpenTime + 
		          nMinute - pbiInfo->m_stNewType[nIndex].m_nAheadCloseTime;
	CTime cDate = LongToDate(pbiInfo->m_lDate);
	cDate += CTimeSpan((long)nMinute*60L);
	char strTime[32];
	sprintf(strTime,"%02d%02d%02d%02d",
				cDate.GetMonth(),cDate.GetDay(),cDate.GetHour(),cDate.GetMinute());
	return atol(strTime);

 }


BOOL DoPanHou(unsigned char cBourse)
{
	MakeDataPath();
	CString strFileTend  = szDataPath;
	
	CString strPanHouFileTend  = szDataPath;
	CString strPanHouFileMin   = szDataPath;
	CString strPanHouFileDay   = szDataPath;	
	

        FILE* fpNow, *fpInfo, *fpNews = NULL;
#ifdef PAGE_FILE_ENABLE
        PAGEFILE *fpMinute;
        PAGEFILE *fpTrace;
#else
        FILE *fpMinute;
        FILE *fpTrace;
#endif
	BourseInfo  biInfo;
	
	switch(cBourse)
	{
		case SH_Bourse:
			strFileTend  += "shase\\tend\\";
 			
			strPanHouFileTend  += "shase\\panhou\\tend\\";
			strPanHouFileMin   += "shase\\panhou\\min\\";
			strPanHouFileDay   += "shase\\panhou\\day\\";
			
			//shinfo
			fpInfo = _fsopen(SHFileInfoName,"rb",_SH_DENYNO);
			if(fpInfo == NULL)
			{
				return FALSE;
			}
 			
			//shminute
#ifdef PAGE_FILE_ENABLE
            fpMinute = pgfOpen(SHFileHisName, _O_RDONLY | _O_BINARY, _SH_DENYNO);
#else
            fpMinute = _fsopen(SHFileHisName,"rb",_SH_DENYNO);
#endif
			if(fpMinute == NULL)
			{
				return FALSE;
			}
		
 			//shnews
			fpNews = _fsopen(SHFileMsgName,"rb",_SH_DENYNO);
 			//shnow
			fpNow = _fsopen(SHFileNowName,"rb",_SH_DENYNO);
			if(fpNow == NULL)
			{
				return FALSE;
			}
  		
 			//shtrace
#ifdef PAGE_FILE_ENABLE
            fpTrace = pgfOpen(SHFileTraName, _O_RDONLY | _O_BINARY, _SH_DENYNO);
#else	  
            fpTrace = _fsopen(SHFileTraName,"rb",_SH_DENYNO);
#endif
			if(fpNow == NULL)
			{
				return FALSE;
			}
  		
 			fread(&biSHInfo,sizeof(BourseInfo),1,fpInfo);
			ConvertBourseInfo(&biSHInfo);

			memcpy(&biInfo, &biSHInfo, sizeof(BourseInfo));
			
			break;
		case SZ_Bourse:
			strFileTend  += "sznse\\tend\\";
 			
			strPanHouFileTend  += "sznse\\panhou\\tend\\";
			strPanHouFileMin   += "sznse\\panhou\\min\\";
			strPanHouFileDay   += "sznse\\panhou\\day\\";
			
			//szinfo
			fpInfo = _fsopen(SZFileInfoName,"rb",_SH_DENYNO);
			if(fpInfo == NULL)
			{
				return FALSE;
			}
 			
			//szminute
#ifdef PAGE_FILE_ENABLE
			fpMinute = pgfOpen(SZFileHisName, _O_RDONLY | _O_BINARY, _SH_DENYNO);
#else
			fpMinute = _fsopen(SZFileHisName,"rb",_SH_DENYNO);
#endif
			if(fpMinute == NULL)
			{
				return FALSE;
			}
		
 			//sznews
			fpNews = _fsopen(SZFileMsgName,"rb",_SH_DENYNO);
 			//sznow
			fpNow = _fsopen(SZFileNowName,"rb",_SH_DENYNO);
			if(fpNow == NULL)
			{
				return FALSE;
			}
  		
 			//sztrace
#ifdef PAGE_FILE_ENABLE
			fpTrace = pgfOpen(SZFileTraName, _O_RDONLY | _O_BINARY, _SH_DENYNO);
#else
			fpTrace = _fsopen(SZFileTraName,"rb",_SH_DENYNO);
#endif
			if(fpTrace == NULL)
			{
				return FALSE;
			}
  		
 			fread(&biSZInfo,sizeof(BourseInfo),1,fpInfo);
			ConvertBourseInfo(&biSZInfo);
			memcpy(&biInfo, &biSZInfo, sizeof(BourseInfo));
			break;
	}
	
	int nMaxHis = 241;
	StockHistoryData* pHisData = new StockHistoryData[nMaxHis];
	StockTraceData* ptrData = new StockTraceData[3000];
	FileNowData fnData;
	int nHis;
	int nTra;
	int nType;
	int nMaxCode = filelength(fileno(fpNow))/(sizeof(FileNowData) + nVersionOffset);
	char stCode[7];
	CString strFile;
  	
  	StockDay sDay;
	sDay.m_lDate = biInfo.m_lDate;
	
	
	FILE* fpTempTend  = tmpfile();
	FILE* fpTempMin   = tmpfile();
	FILE* fpTempDay   = tmpfile();
	while(1)
	{
		//if(fread(&fnData,sizeof(FileNowData) + nVersionOffset,1,fpNow) != 1)
		//	break;
		if(fread(&fnData, sizeof(FileNowData), 1, fpNow) != 1)
		{
			break;
		}
		fseek(fpNow, nVersionOffset, SEEK_CUR);
		nType = fnData.m_stStockInfo.m_ciStockCode.m_cCodeType & 0x0F;
		nHis = biInfo.m_stNewType[nType].m_nTotalTime + 1;
		if(nHis > nMaxHis)
		{
			delete[] pHisData;
			pHisData = new StockHistoryData[nHis];
			nMaxHis = nHis;
		}
#ifdef PAGE_FILE_ENABLE
		pgfRead(pHisData,sizeof(StockHistoryData)*nHis,fpMinute);
#else
		fread(pHisData,sizeof(StockHistoryData),nHis,fpMinute);
#endif
		_strncpy(stCode,fnData.m_stStockInfo.m_ciStockCode.m_cCode,6);
		if(!strcmp(stCode, "900901"))
		{
			int i = 0;
		}

			
		strFile = strFileTend + stCode + ".ten";
 		MakeTendFile(pHisData,strFile,nHis, sDay.m_lDate, &fnData, fpTempTend);
		
 		if(nType == SC_Index)
		{
			MakeMinuteFile(pHisData, nHis, sDay.m_lDate, &fnData, fpTempMin);
		}
		else
		{
			StockTrace* stTrace[3];
			stTrace[0] = (StockTrace*)new BYTE[sizeof(StockTrace)];
			memset(stTrace[0], 0, sizeof(StockTrace));
#ifdef PAGE_FILE_ENABLE
			pgfRead(stTrace[0],sizeof(StockTrace),fpTrace);
			long lOldPos = pgfTell(fpTrace);
#else
            fread(stTrace[0],sizeof(StockTrace),1,fpTrace);
			long lOldPos = ftell(fpTrace);
#endif
			if((stTrace[0]->m_lNextPoint != -1) && (stTrace[0]->m_nTotal > 0))
			{
				stTrace[1] = (StockTrace*)new BYTE[sizeof(StockTrace)];
				memset(stTrace[1], 0, sizeof(StockTrace));
#ifdef PAGE_FILE_ENABLE
				pgfSeek(fpTrace,stTrace[0]->m_lNextPoint,SEEK_SET);
				pgfRead(stTrace[1],sizeof(StockTrace),fpTrace);
#else
				fseek(fpTrace,stTrace[0]->m_lNextPoint,SEEK_SET);
				fread(stTrace[1],sizeof(StockTrace),1,fpTrace);
#endif
				if((stTrace[1]->m_lNextPoint != -1) && (stTrace[1]->m_nTotal > 0))
				{
					stTrace[2] = (StockTrace*)new BYTE[sizeof(StockTrace)];
					memset(stTrace[2], 0, sizeof(StockTrace));
#ifdef PAGE_FILE_ENABLE
					pgfSeek(fpTrace,stTrace[1]->m_lNextPoint,SEEK_SET);
					pgfRead(stTrace[2],sizeof(StockTrace),fpTrace);
#else
					fseek(fpTrace,stTrace[1]->m_lNextPoint,SEEK_SET);
					fread(stTrace[2],sizeof(StockTrace),1,fpTrace);
#endif
				}
				else
				{
					stTrace[2] = NULL;
				}
			}
			else
			{
				stTrace[1] = NULL;
				stTrace[2] = NULL;
			}
			nTra = 0;
			for(int i = 0; i < 3; i++)
			{
				if((stTrace[i] != NULL) && (stTrace[i]->m_nTotal > 0))
				{
					memcpy(&ptrData[nTra], stTrace[i]->m_stData, stTrace[i]->m_nTotal * sizeof(StockTraceData));
					nTra += stTrace[i]->m_nTotal;
				}
				if(stTrace[i] != NULL)
				{
					delete[] (BYTE*)stTrace[i];
				}
			}
#ifdef PAGE_FILE_ENABLE
			pgfSeek(fpTrace, lOldPos, SEEK_SET);
#else
			fseek(fpTrace, lOldPos, SEEK_SET);
#endif
			MakeMinuteFile(ptrData, nTra, nHis, sDay.m_lDate, &fnData, fpTempMin);
		}
		
		sDay.m_lOpenPrice  = fnData.m_stStockData.m_lOpen;
		if(sDay.m_lOpenPrice <= 0)
		{
			sDay.m_lOpenPrice = fnData.m_stStockInfo.m_lPrevClose;
		}
		sDay.m_lMaxPrice   = fnData.m_stStockData.m_lMaxPrice;
		if(sDay.m_lMaxPrice <= 0)
		{
			sDay.m_lMaxPrice = sDay.m_lOpenPrice;
		}
		sDay.m_lMinPrice   = fnData.m_stStockData.m_lMinPrice;
		if(sDay.m_lMinPrice <= 0)
		{
			sDay.m_lMinPrice = sDay.m_lOpenPrice;
		}
		sDay.m_lClosePrice = fnData.m_stStockData.m_lNewPrice;
		if(sDay.m_lClosePrice <= 0)
		{
			sDay.m_lClosePrice = sDay.m_lOpenPrice;
		}
		sDay.m_lTotal      = fnData.m_stStockData.m_lTotal;
		if(nType != SC_Index)
			sDay.m_lTotal /= 100;
		
		MakeDayFile(&sDay, &fnData.m_stStockInfo.m_ciStockCode, fpTempDay);
		
	}
	
	fclose(fpInfo);
	fclose(fpNow);
#ifdef PAGE_FILE_ENABLE
	pgfClose(fpMinute);
	pgfClose(fpTrace);
#else
	fclose(fpMinute);
	fclose(fpTrace);
#endif
	if(fpNews != NULL)
	{
		fclose(fpNews);
	}
	
	PanHouFileData pfData[4];
	memset(pfData, 0, sizeof(PanHouFileData) * 4);
	CTime tmToday = LongToDate(biInfo.m_lDate);
	pfData[0].m_cType = cBourse | SC_Index;
	sprintf(pfData[0].m_strName, "%02d%02d%02d%02d.dat",
			tmToday.GetYear()%100, tmToday.GetMonth(), tmToday.GetDay(), cBourse | SC_Index);
	pfData[1].m_cType = cBourse | SC_StockA;
	sprintf(pfData[1].m_strName, "%02d%02d%02d%02d.dat",
			tmToday.GetYear()%100, tmToday.GetMonth(), tmToday.GetDay(), cBourse | SC_StockA);
	pfData[2].m_cType = cBourse | SC_StockB;
	sprintf(pfData[2].m_strName, "%02d%02d%02d%02d.dat",
			tmToday.GetYear()%100, tmToday.GetMonth(), tmToday.GetDay(), cBourse | SC_StockB);
	pfData[3].m_cType = cBourse | SC_Others;
	sprintf(pfData[3].m_strName, "%02d%02d%02d%02d.dat",
			tmToday.GetYear()%100, tmToday.GetMonth(), tmToday.GetDay(), cBourse | SC_Others);

	if(fpTempTend != NULL)
	{
		fflush(fpTempTend);
		long lFileLen = _filelength(fileno(fpTempTend));
		if(lFileLen > 0)
		{
			char* pBuffer = new char[lFileLen];
			fseek(fpTempTend, 0, SEEK_SET);
			fread(pBuffer, 1, lFileLen, fpTempTend);
			MakePanHouTendFile(pfData, strPanHouFileTend, pBuffer, lFileLen);
			delete[] pBuffer;
		}
		fclose(fpTempTend);
	}
	if(fpTempMin != NULL)
	{
		fflush(fpTempMin);
		long lFileLen = _filelength(fileno(fpTempMin));
		if(lFileLen > 0)
		{
			char* pBuffer = new char[lFileLen];
			fseek(fpTempMin, 0, SEEK_SET);
			fread(pBuffer, 1, lFileLen, fpTempMin);
			MakePanHouDayFile(pfData, strPanHouFileMin, pBuffer, lFileLen, PH_MINUTE5);
			delete[] pBuffer;
		}
		fclose(fpTempMin);
	}
	if(fpTempDay != NULL)
	{
		fflush(fpTempDay);
		long lFileLen = _filelength(fileno(fpTempDay));
		if(lFileLen > 0)
		{
			char* pBuffer = new char[lFileLen];
			fseek(fpTempDay, 0, SEEK_SET);
			fread(pBuffer, 1, lFileLen, fpTempDay);
			MakePanHouDayFile(pfData, strPanHouFileDay, pBuffer, lFileLen, PH_DAY);
			delete[] pBuffer;
		}
		fclose(fpTempDay);
	}
	
	delete[] pHisData;
	delete[] ptrData;
	return TRUE;
}

static int MakeDayFile(StockDay* pDay, CodeInfo* pciInfo, FILE* fpTempDay)
{
	fwrite(pciInfo, sizeof(CodeInfo), 1, fpTempDay);
	short nSize = 1;
	fwrite(&nSize, sizeof(short), 1, fpTempDay);
	fwrite(pDay,sizeof(StockDay),1,fpTempDay);
	return 0;
} 

static int MakeTendFile(StockHistoryData* pHisData,const char* strFile,int nHis, long lDate, FileNowData* fnData, FILE* fpTempTend)
{
	FILE* fp = _fsopen(strFile,"a+b",_SH_DENYRW);
	if(fp == NULL)
		return -1;
	ASSERT(nHis > 0);
	long lPrevClose = fnData->m_stStockInfo.m_lPrevClose;
	StockHistoryTendHead	shHead;	
	while(1)
	{
		if(fread(&shHead, sizeof(StockHistoryTendHead), 1, fp) != 1)
		{
			break;
		}
		if(shHead.m_lDate == lDate)
		{
			fclose(fp);
			return 0;
		}
		fseek(fp, sizeof(StockCompHistoryData) * shHead.m_nSize, SEEK_CUR);
	};
	
	fseek(fp, 0, SEEK_END);
	shHead.m_lDate = lDate;	
	shHead.m_lPrevClose = lPrevClose;
	shHead.m_nSize = nHis;
	//StockCompHistoryData* pshData = new StockCompHistoryData[nHis];
	StockCompHistoryData* pshData = (StockCompHistoryData*)GlobalAllocPtr(GHND, sizeof(StockCompHistoryData) * nHis);
	for(int i = 0; i < nHis; i++)
	{	
		pshData[i].m_lNewPrice  = pHisData[i].m_lNewPrice;
		pshData[i].m_lTotal     = pHisData[i].m_lTotal;		//成交量 //对于股票(单位:股)
		pshData[i].m_fAvgPrice  = pHisData[i].m_fAvgPrice;	//成交金额  //对于股票(单位:元)
		pshData[i].m_lBuyCount  = pHisData[i].m_lBuyCount;        //委买量
		pshData[i].m_lSellCount = pHisData[i].m_lSellCount;       //委卖量
	}
	fwrite(&shHead, sizeof(StockHistoryTendHead), 1, fp);
	fwrite(pshData, sizeof(StockCompHistoryData), nHis, fp);
	
	short nSize = 1;
	fwrite(&fnData->m_stStockInfo.m_ciStockCode, sizeof(CodeInfo), 1, fpTempTend);
	fwrite(&nSize, sizeof(short), 1, fpTempTend);
	fwrite(&shHead, sizeof(StockHistoryTendHead), 1, fpTempTend);
	fwrite(pshData, sizeof(StockCompHistoryData), nHis, fpTempTend);
	//delete[] pshData;
	GlobalFreePtr(pshData);
	fclose(fp);
	return 0;
}

static int MakeMinuteFile(StockHistoryData* pHisData, int nHis, long lDate,FileNowData* pNowData, FILE* fpTempMin)
{
	if(nHis <= 0)
		return -1;
	
	StockDay* psdDay = new StockDay[nHis];
	memset(psdDay,0,sizeof(StockDay)*nHis);
 	
	int nDay = MakeMinuteData(psdDay, pHisData, nHis, 5, lDate, pNowData);
	if(nDay >= nHis)
	{
		int nBreak = 1;
	}
	if(nDay > 0)
	{
		
		fwrite(&pNowData->m_stStockInfo.m_ciStockCode, sizeof(CodeInfo), 1, fpTempMin);
		fwrite(&nDay, sizeof(short), 1, fpTempMin);
		fwrite(psdDay,sizeof(StockDay), nDay,fpTempMin);
	}
	delete[] psdDay;
	return 0;
}

static int MakeMinuteFile(StockTraceData* ptrData, int nTra, int nHis, long lDate,FileNowData* pNowData, FILE* fpTempMin)
{
	if((nHis <= 0) || (nTra <= 0))
		return -1;
	StockDay* psdDay = new StockDay[nHis];
	memset(psdDay,0,sizeof(StockDay)*nHis);
 	
	int nDay = MakeMinuteData(psdDay, ptrData, nTra, 5, lDate, pNowData);
	if(nDay >= nHis)
	{
		int nBreak = 1;
	}
	if(nDay > 0)
	{
		fwrite(&pNowData->m_stStockInfo.m_ciStockCode, sizeof(CodeInfo), 1, fpTempMin);
		fwrite(&nDay, sizeof(short), 1, fpTempMin);
		fwrite(psdDay,sizeof(StockDay), nDay,fpTempMin);
	}
	delete[] psdDay;
	return 0;
}

static int MakeMinuteData(StockDay* pDay, StockHistoryData* pHisData, int nSize, int nPeriod, long lDate, FileNowData* pNowData)
{
	char cCodeType = pNowData->m_stStockInfo.m_ciStockCode.m_cCodeType;
	int n = -1;
	BOOL bOpen = FALSE;
 	pDay[0].m_lDate = lDate;
	int nHand = pNowData->m_stStockData.m_nHand;
	if((cCodeType & 0x0F) == SC_Index)
	{
		nHand = 1;
	}
	if(nHand <= 0)
		nHand = 100;
	long lClose = pNowData->m_stStockInfo.m_lPrevClose;
	for(int i=0; i < nSize; i++)
	{
 		if((pHisData[i].m_lTotal <= 0) && (i > 0))
		{
			pHisData[i].m_lTotal = pHisData[i-1].m_lTotal;
		}
		if((i == 0) || (( i != 1) && !((i-1)%nPeriod)))
		{
			n++;
			if(pHisData[i].m_lNewPrice != 0)
			{
				pDay[n].m_lOpenPrice = pHisData[i].m_lNewPrice;
				pDay[n].m_lClosePrice = pHisData[i].m_lNewPrice;
				pDay[n].m_lMaxPrice  = pHisData[i].m_lNewPrice;
				pDay[n].m_lMinPrice  = pHisData[i].m_lNewPrice;
				bOpen = TRUE;
			}
			else
			{
				if(n == 0)
				{
					pDay[n].m_lOpenPrice = lClose;
					pDay[n].m_lClosePrice = lClose;
					pDay[n].m_lMaxPrice  = lClose;
					pDay[n].m_lMinPrice  = lClose;
				}
				else
				{
					pDay[n].m_lOpenPrice = pDay[n-1].m_lClosePrice;
					pDay[n].m_lClosePrice = pDay[n-1].m_lClosePrice;
					pDay[n].m_lMaxPrice  = pDay[n-1].m_lClosePrice;
					pDay[n].m_lMinPrice  = pDay[n-1].m_lClosePrice;
				}
				bOpen = FALSE;
			}
 			if(i > 0)
			{
				pDay[n].m_lTotal = (pHisData[i].m_lTotal - pHisData[i-1].m_lTotal)/nHand;
			}
			else
			{
				pDay[n].m_lTotal = pHisData[i].m_lTotal/nHand;
			}

		}
		else
		{
 			if( i > 0)
			{
				pDay[n].m_lTotal += (pHisData[i].m_lTotal - pHisData[i-1].m_lTotal)/nHand;
			}
			else
			{
				pDay[n].m_lTotal += pHisData[i].m_lTotal / nHand;
			}
			if(bOpen) 
			{
				if(pHisData[i].m_lNewPrice != 0)
				{
					if(pDay[n].m_lMaxPrice < pHisData[i].m_lNewPrice)
						pDay[n].m_lMaxPrice = pHisData[i].m_lNewPrice;
					if(pDay[n].m_lMinPrice > pHisData[i].m_lNewPrice)
						pDay[n].m_lMinPrice = pHisData[i].m_lNewPrice;
					pDay[n].m_lClosePrice = pHisData[i].m_lNewPrice;
				}
			}
			else if(pHisData[i].m_lNewPrice != 0)
			{
				pDay[n].m_lOpenPrice = pHisData[i].m_lNewPrice;
				pDay[n].m_lClosePrice = pHisData[i].m_lNewPrice;
				pDay[n].m_lMaxPrice  = pHisData[i].m_lNewPrice;
				pDay[n].m_lMinPrice  = pHisData[i].m_lNewPrice;
				bOpen = TRUE;
			}
 		}
		if(nPeriod < 24*60)
			pDay[n].m_lDate = GetLongTime(cCodeType,i);
	}
	for(i = 0; i <= n; i++)
	{
		if(pDay[i].m_lOpenPrice != 0)
			break;
	}
	if(i == (n + 1))
		return 0;
	if(i != 0)
	{
		n = n - i;
		memcpy(pDay, &pDay[i], n + 1);
	}
	return n+1;
}

static int MakeMinuteData(StockDay* pDay, StockTraceData* ptrData, int nSize, int nPeriod, long lDate, FileNowData* pNowData)
{
	char cCodeType = pNowData->m_stStockInfo.m_ciStockCode.m_cCodeType;
	int n = -1;
	BOOL bOpen = FALSE;
 	pDay[0].m_lDate = lDate;
	int nHand = pNowData->m_stStockData.m_nHand;
	if(nHand <= 0)
		nHand = 100;
	long lClose = pNowData->m_stStockInfo.m_lPrevClose;
	int nTime;
	for(int i=0; i < nSize; i++)
	{
 		nTime = ptrData[i].m_nTime;
		if(nTime < 0)
			break;
		if((ptrData[i].m_lCurrent <= 0) && (i > 0))
		{
			ptrData[i].m_lCurrent = ptrData[i-1].m_lCurrent;
		}
		n = (nTime - 1) / nPeriod;
		if(n < 0)
			n = 0;
		if(pDay[n].m_lDate == 0)
		{
			if((ptrData[i].m_lCurrent != 0) && (ptrData[i].m_lNewPrice != 0))
			{
				pDay[n].m_lOpenPrice = ptrData[i].m_lNewPrice;
				pDay[n].m_lClosePrice = ptrData[i].m_lNewPrice;
				pDay[n].m_lMaxPrice  = ptrData[i].m_lNewPrice;
				pDay[n].m_lMinPrice  = ptrData[i].m_lNewPrice;
				bOpen = TRUE;
			}
			else
			{
				if(n == 0)
				{
					pDay[n].m_lOpenPrice = lClose;
					pDay[n].m_lClosePrice = lClose;
					pDay[n].m_lMaxPrice  = lClose;
					pDay[n].m_lMinPrice  = lClose;
				}
				else
				{
					pDay[n].m_lOpenPrice = pDay[n-1].m_lClosePrice;
					pDay[n].m_lClosePrice = pDay[n-1].m_lClosePrice;
					pDay[n].m_lMaxPrice  = pDay[n-1].m_lClosePrice;
					pDay[n].m_lMinPrice  = pDay[n-1].m_lClosePrice;
				}
				bOpen = FALSE;
			}
 			if(i > 0)
			{
				pDay[n].m_lTotal = (ptrData[i].m_lCurrent - ptrData[i-1].m_lCurrent)/nHand;
			}
			else
			{
				pDay[n].m_lTotal = ptrData[i].m_lCurrent/nHand;
			}

		}
		else
		{
 			if(i > 0)
			{
				pDay[n].m_lTotal += (ptrData[i].m_lCurrent - ptrData[i-1].m_lCurrent)/nHand;
			}
			else
			{
				pDay[n].m_lTotal += ptrData[i].m_lCurrent / nHand;
			}
			if(bOpen) 
			{
				if(ptrData[i].m_lNewPrice != 0)
				{
					if(pDay[n].m_lMaxPrice < ptrData[i].m_lNewPrice)
						pDay[n].m_lMaxPrice = ptrData[i].m_lNewPrice;
					if(pDay[n].m_lMinPrice > ptrData[i].m_lNewPrice)
						pDay[n].m_lMinPrice = ptrData[i].m_lNewPrice;
					pDay[n].m_lClosePrice = ptrData[i].m_lNewPrice;
				}
			}
			else if((ptrData[i].m_lCurrent != 0) && (ptrData[i].m_lNewPrice != 0))
			{
				pDay[n].m_lOpenPrice = ptrData[i].m_lNewPrice;
				pDay[n].m_lClosePrice = ptrData[i].m_lNewPrice;
				pDay[n].m_lMaxPrice  = ptrData[i].m_lNewPrice;
				pDay[n].m_lMinPrice  = ptrData[i].m_lNewPrice;
				bOpen = TRUE;
			}
 		}
		pDay[n].m_lDate = GetLongTime(cCodeType, nTime);
	}
	for(i = 0; i <= n; i++)
	{
		if(pDay[i].m_lOpenPrice != 0)
			break;
	}
	if(i == (n + 1))
		return 0;
	for(int j = i + 1; j <= n; j++)
	{
		if(pDay[j].m_lOpenPrice == 0)
		{
			pDay[j].m_lDate = GetLongTime(cCodeType, (j + 1) * nPeriod);
			pDay[j].m_lOpenPrice = pDay[j-1].m_lClosePrice;
			pDay[j].m_lClosePrice = pDay[j-1].m_lClosePrice;
			pDay[j].m_lMaxPrice  = pDay[j-1].m_lClosePrice;
			pDay[j].m_lMinPrice  = pDay[j-1].m_lClosePrice;
			pDay[j].m_lTotal     = 0;
		}
	}
	if(i != 0)
	{
		memcpy(pDay, &pDay[i], sizeof(StockDay) * (n + 1));
		n = n - i;
	}
	
	return n+1;
}

static void MakePanHouDayFile(PanHouFileData* pfData, const char* strFilePath, char* pBuffer, long lSize, short nPeriod)
{
	char strFileName[128];
	for(int i = 0; i < 4; i++)
	{
		strcpy(strFileName, strFilePath);
		strcat(strFileName, pfData[i].m_strName);
		
		pfData[i].m_fp = _fsopen(strFileName, "w+b", _SH_DENYWR);
		
		if(pfData[i].m_fp == NULL)
			return;
		if(_filelength(fileno(pfData[i].m_fp)) >= sizeof(CPHReplyDayData))
		{
			fread(&pfData[i].m_rdData, sizeof(CPHReplyDayData), 1, pfData[i].m_fp);
			fseek(pfData[i].m_fp, 0, SEEK_END);
		}
		else
		{
			pfData[i].m_rdData.m_phHead.m_nFlag = PHCOMM_FLAG;
			pfData[i].m_rdData.m_phHead.m_nType = nPeriod | PH_REPLY;
			pfData[i].m_rdData.m_phHead.m_lId   = 0;
			pfData[i].m_rdData.m_nCode = 0;
			fwrite(&pfData[i].m_rdData.m_phHead, sizeof(CPanHouHead), 1, pfData[i].m_fp);
			fwrite(&pfData[i].m_rdData.m_nCode, sizeof(short), 1, pfData[i].m_fp);
		}
	}
	CPHSingleDayData* pDay;
	int j;
	while(lSize > 0)
	{
		pDay = (CPHSingleDayData*)pBuffer;
		for(j = 0; j < 4; j++)
		{
			if(pfData[j].m_cType == pDay->m_ciStockCode.m_cCodeType)
				break;
		}
		if(j < 4)
		{
			fwrite(&pDay->m_ciStockCode, sizeof(CodeInfo), 1, pfData[j].m_fp);
			fwrite(&pDay->m_nSize, sizeof(short), 1, pfData[j].m_fp);
			fwrite(pDay->m_sdData, sizeof(StockDay), pDay->m_nSize, pfData[j].m_fp);
			pfData[j].m_rdData.m_nCode++;
		}
		pBuffer += sizeof(CPHSingleDayData) + (pDay->m_nSize - 1) * sizeof(StockDay);
		lSize -= sizeof(CPHSingleDayData) + (pDay->m_nSize - 1) * sizeof(StockDay);
	}
	for(i = 0; i < 4; i++)
	{
		fseek(pfData[i].m_fp, 0, SEEK_SET);
		fwrite(&pfData[i].m_rdData.m_phHead, sizeof(CPanHouHead), 1, pfData[i].m_fp);
		fwrite(&pfData[i].m_rdData.m_nCode, sizeof(short), 1, pfData[i].m_fp);
		fclose(pfData[i].m_fp);
	}
}

static void MakePanHouTendFile(PanHouFileData* pfData, const char* strFilePath, char* pBuffer, long lSize)
{
	char strFileName[128];
	for(int i = 0; i < 4; i++)
	{
		strcpy(strFileName, strFilePath);
		strcat(strFileName, pfData[i].m_strName);
		if(_access(strFileName, 0) == 0)
		{
			pfData[i].m_fp = _fsopen(strFileName, "r+b", _SH_DENYWR);
		}
		else
		{
			pfData[i].m_fp = _fsopen(strFileName, "w+b", _SH_DENYWR);
		}
		if(pfData[i].m_fp == NULL)
			return;
		if(_filelength(fileno(pfData[i].m_fp)) >= sizeof(CPHReplyTendData))
		{
			fread(&pfData[i].m_rdData, sizeof(CPHReplyDayData), 1, pfData[i].m_fp);
			fseek(pfData[i].m_fp, 0, SEEK_END);
		}
		else
		{
			pfData[i].m_rdData.m_phHead.m_nFlag = PHCOMM_FLAG;
			pfData[i].m_rdData.m_phHead.m_nType = PH_HISTEND | PH_REPLY;
			pfData[i].m_rdData.m_phHead.m_lId   = 0;
			pfData[i].m_rdData.m_nCode = 0;
			fwrite(&pfData[i].m_rdData.m_phHead, sizeof(CPanHouHead), 1, pfData[i].m_fp);
			fwrite(&pfData[i].m_rdData.m_nCode, sizeof(short), 1, pfData[i].m_fp);
		}
	}
	CPHSingleTendData* pTend;
	int j;
	long lStep;
	while(lSize > 0)
	{
		pTend = (CPHSingleTendData*)pBuffer;
		for(j = 0; j < 4; j++)
		{
			if(pfData[j].m_cType == pTend->m_ciStockCode.m_cCodeType)
				break;
		}
		if(j >= 4)
			j = 0;
		fwrite(&pTend->m_ciStockCode, sizeof(CodeInfo), 1, pfData[j].m_fp);
		lStep = sizeof(CodeInfo);
		fwrite(&pTend->m_nSize, sizeof(short), 1, pfData[j].m_fp);
		lStep += sizeof(short);
		fwrite(&pTend->m_shData->m_shHead, sizeof(StockHistoryTendHead), 1, pfData[j].m_fp);
		lStep += sizeof(StockHistoryTendHead);
		fwrite(pTend->m_shData->m_shData, sizeof(StockCompHistoryData), 
								pTend->m_shData->m_shHead.m_nSize, pfData[j].m_fp);
		lStep += (long)sizeof(StockCompHistoryData) * pTend->m_shData->m_shHead.m_nSize;
		pfData[j].m_rdData.m_nCode++;

		pBuffer += lStep;
		lSize -= lStep;
	}
	for(i = 0; i < 4; i++)
	{
		fseek(pfData[i].m_fp, 0, SEEK_SET);
		fwrite(&pfData[i].m_rdData.m_phHead, sizeof(CPanHouHead), 1, pfData[i].m_fp);
		fwrite(&pfData[i].m_rdData.m_nCode, sizeof(short), 1, pfData[i].m_fp);
		fclose(pfData[i].m_fp);
	}
}
*/