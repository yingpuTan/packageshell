#include "stdafx.h"
#include <windowsx.h>
#include <share.h>
#include <io.h>
#include <direct.h>
#include <dos.h>
#include <sys\stat.h>

#include "readhq2.h"
#include "fileobj.h"
#include "..\comm\version.h"

/////////////////////////////////////////////////////////////////////////////
//Gloable variable
CSupperFileObj m_fNowSH;
CSupperFileObj m_fNowSZ;
CSupperFileObj m_fSZInfo;
CSupperFileObj m_fSHInfo;

HANDLE m_hOldSH = NULL,m_hNewSH = NULL;
HANDLE m_hOldSZ = NULL,m_hNewSZ = NULL;

HANDLE m_hTempBuffer = NULL;

unsigned char  _huge * m_phOldBuffSH  = NULL;
unsigned char  _huge * m_phNewBuffSH  = NULL;
unsigned char  _huge * m_phOldBuffSZ  = NULL;
unsigned char  _huge * m_phNewBuffSZ  = NULL;
unsigned char  _huge * m_phTempBuffer = NULL;

long m_lSHFileLen = 0;
long m_lSZFileLen = 0;

int m_nSHCode = 0;
int m_nSZCode = 0;


HANDLE m_hInfoSH = NULL, m_hInfoSZ = NULL;
unsigned char  * m_phInfoBuffSH = NULL;
unsigned char  * m_phInfoBuffSZ = NULL;

HANDLE m_hOtherSH = NULL, m_hOtherSZ = NULL;
unsigned char  * m_phOtherBuffSH = NULL;
unsigned char  * m_phOtherBuffSZ = NULL;

BourseInfo  biSZInfo, biSHInfo;

unsigned char*  m_pNowChangeFlagSZ = NULL;
unsigned char*  m_pNowChangeFlagSH = NULL;

BOOL   bStockInfoFlag = FALSE;
BOOL   bInitDataEnd = FALSE;

unsigned char* szNoticeText = NULL;
int	nNewNoticeTextLen = 0;
int	nOldNoticeTextLen = 0;
BOOL bSendNoticeText = FALSE;

int nVersionOffset = 0;
ServerInfoData	yyySInfoData;

BOOL g_bInitOK = FALSE;

/////////////////////////////////////////////////////////////////////////////
//版本管理
CStringArray	g_arrayDispVersion;
static char g_szDownload[128];

CString GetNewVersionName(VersionInfo* pvInfo)
{
	int nSize = g_arrayDispVersion.GetSize();
	CString strVersion;
	VersionInfo vInfo;
	for(int i = 0; i < nSize; i++)
	{
		strVersion = g_arrayDispVersion[i];
		int nPos = strVersion.Find('\t');
		if(nPos >= 0)
		{
			memcpy(&vInfo, strVersion.Mid(nPos+1), sizeof(vInfo));
			if(!memcmp(vInfo.m_szSerial, pvInfo->m_szSerial, sizeof(vInfo.m_szSerial)))
			{
				if(memcmp(vInfo.m_szVersion, pvInfo->m_szVersion, sizeof(vInfo.m_szVersion)) > 0)
				{
					return strVersion.Left(nPos);				
				}
			}
		}
	}
	return CString("");
}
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
static char FileQsxxName1[128];
static char FileQsxxName2[128];

static char SZFileCdpName[128];
static char SHFileCdpName[128];

static char SZFilePYJCName[128];
static char SHFilePYJCName[128];

static char SZFileDayPath[128];
static char SHFileDayPath[128];

static char szGAOTextPath[128];

///////////////////////////////////////////////////////////
//
static FILE* ssfsopen(const char* filename, const char* mode, int shflag)
{
        if(filename == NULL || filename[0] == '\0' || mode == NULL || mode[0] == '\0')
        {
                return NULL;
        }
        FILE* fp = _fsopen(filename,mode,shflag);
        if(fp == NULL)
                return NULL;
        filelength(fileno(fp));
        return fp;
}

///////////////////////////////////////////////////////////
//
BOOL MakeQianLongPath()
{
	CWinApp *pApp = AfxGetApp();
	
	CString QianLongVersion = pApp->GetProfileString("System", "QianLongVersion", "");
	if(QianLongVersion == "QL3.04")
		nVersionOffset = 4;
	
	CString strPath = pApp->GetProfileString("System", "QianLongPath", "");
	if (strPath.IsEmpty())
	{
		return FALSE;
	}

	strcpy(QLPath, strPath);
	for (int i = strlen(QLPath) - 1; QLPath[i] == ' '; i--);
	if (QLPath[i] != '\\')
	{
		strcat(QLPath, "\\");
	}
	strcpy(SZFileNowName, QLPath);
	strcpy(SHFileNowName, QLPath);
	strcpy(SZFileTraName, QLPath);
	strcpy(SHFileTraName, QLPath);
	strcpy(SZFileInfoName, QLPath);
	strcpy(SHFileInfoName, QLPath);
	strcpy(SZFileHisName, QLPath);
	strcpy(SHFileHisName, QLPath);
	strcpy(SZFileCdpName, QLPath);
	strcpy(SHFileCdpName, QLPath);
	strcpy(SZFileMsgName, QLPath);
	strcpy(SHFileMsgName, QLPath);
	strcpy(FileQsxxName, QLPath);
	strcpy(FileQsxxName1, QLPath);
	strcpy(FileQsxxName2, QLPath);
	strcpy(SZFileDayPath, QLPath);
	strcpy(SHFileDayPath, QLPath);
	strcpy(SHFilePYJCName, QLPath);
	strcpy(SZFilePYJCName, QLPath);
	
	char szDir[128];

	if(QianLongVersion.IsEmpty() || (QianLongVersion == "GW2.00"))
	{
		sprintf(szDir, "%sdat", QLPath);
		if (_access(szDir, 0) != 0)
		{
			_mkdir(szDir);
		}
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
		strcat(SHFilePYJCName, "dat\\shpyjc.dat");
		strcat(SZFilePYJCName, "dat\\szpyjc.dat");

		
		sprintf(szDir, "%sdata", QLPath);
		if (_access(szDir, 0) != 0)
		{
			_mkdir(szDir);
		}
		strcat(FileQsxxName,   "data\\qsinfo\\");
		sprintf(szDir, "%sdata\\qsinfo", QLPath);
		if (_access(szDir, 0) != 0)
		{
			_mkdir(szDir);
		}
		strcat(FileQsxxName1,   "data\\qsinfo\\qsxx.txt");
		strcat(FileQsxxName2,   "data\\qsinfo\\qsxx2.txt");
		
		sprintf(szDir, "%sdata\\sznse", QLPath);
		if (_access(szDir, 0) != 0)
		{
			_mkdir(szDir);
		}
		sprintf(szDir, "%sdata\\sznse\\base", QLPath);
		if (_access(szDir, 0) != 0)
		{
			_mkdir(szDir);
		}
		sprintf(szDir, "%sdata\\sznse\\tend", QLPath);
		if (_access(szDir, 0) != 0)
		{
			_mkdir(szDir);
		}
		sprintf(szDir, "%sdata\\sznse\\min", QLPath);
		if (_access(szDir, 0) != 0)
		{
			_mkdir(szDir);
		}
		sprintf(szDir, "%sdata\\sznse\\day", QLPath);
		if (_access(szDir, 0) != 0)
		{
			_mkdir(szDir);
		}
		sprintf(szDir, "%sdata\\sznse\\month", QLPath);
		if (_access(szDir, 0) != 0)
		{
			_mkdir(szDir);
		}
		sprintf(szDir, "%sdata\\shase", QLPath);
		if (_access(szDir, 0) != 0)
		{
			_mkdir(szDir);
		}
		sprintf(szDir, "%sdata\\shase\\base", QLPath);
		if (_access(szDir, 0) != 0)
		{
			_mkdir(szDir);
		}
		sprintf(szDir, "%sdata\\shase\\tend", QLPath);
		if (_access(szDir, 0) != 0)
		{
			_mkdir(szDir);
		}
		sprintf(szDir, "%sdata\\shase\\min", QLPath);
		if (_access(szDir, 0) != 0)
		{
			_mkdir(szDir);
		}
		sprintf(szDir, "%sdata\\shase\\day", QLPath);
		if (_access(szDir, 0) != 0)
		{
			_mkdir(szDir);
		}
		sprintf(szDir, "%sdata\\shase\\month", QLPath);
		if (_access(szDir, 0) != 0)
		{
			_mkdir(szDir);
		}
		strcat(SZFileDayPath,  "data\\sznse\\");
		strcat(SHFileDayPath,  "data\\shase\\");
		strcat(SZFileCdpName,  "data\\sznse\\szncdp.dat");
		strcat(SHFileCdpName,  "data\\shase\\shacdp.dat");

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
		strcat(SHFilePYJCName, "lond\\dat\\shpyjc.dat");
		strcat(SZFilePYJCName, "lond\\dat\\szpyjc.dat");
		
		strcat(FileQsxxName,   "data\\mlinfo\\");
		strPath = pApp->GetProfileString("System", "QsxxFile1", "");
		if(strPath.IsEmpty())
		{
			strcat(FileQsxxName1,   "data\\mlinfo\\qsxx.txt");
		}
		else
		{
			strcpy(FileQsxxName1, strPath);
		}
		strPath = pApp->GetProfileString("System", "QsxxFile2", "");
		if(strPath.IsEmpty())
		{
 			strcat(FileQsxxName2,"data\\mlinfo\\date.lst");
            FILE* fp = ssfsopen(FileQsxxName2,"rb",_SH_DENYNO);
			if(fp != NULL)
			{
				char* p = strrchr(FileQsxxName2,'\\');
				p++;
			    fread(p,sizeof(char),6,fp);
			    fclose(fp);
			    p += 6;
			    strcpy(p,".txt");
			}
		}
		else
		{
			strcpy(FileQsxxName2, strPath);
		}
		strcat(SZFileDayPath,  "data\\sznse\\");
		strcat(SHFileDayPath,  "data\\shase\\");
		strcat(SZFileCdpName,  "data\\sznse\\loncdp.szn");
		strcat(SHFileCdpName,  "data\\shase\\loncdp.sha");
	}
	strPath = pApp->GetProfileString("System", "GAOTEXT", "");
	strcpy(szGAOTextPath, strPath);
	if (szGAOTextPath[0] == '\0')
	{
		sprintf(szGAOTextPath, "%sdata\\zlinfo\\", QLPath);
	}
	else
	{
		for (int i = strlen(szGAOTextPath) - 1; szGAOTextPath[i] == ' '; i--);
		if (szGAOTextPath[i] != '\\')
		{
			strcat(szGAOTextPath, "\\");
		}
	}
	
	strPath = pApp->GetProfileString("System", "下载路径", "");	
	g_arrayDispVersion.RemoveAll();
	if(!strPath.IsEmpty())
	{
		if(strPath.GetAt(strlen(strPath)-1) != '\\')
		{
			strPath += '\\';
		}
		CString strFileName = strPath + "*.exe";
		GetVersionInfo(strFileName, g_arrayDispVersion, VI_DISPLAY);
		strFileName = strPath + "*.dll";
		GetVersionInfo(strFileName, g_arrayDispVersion, VI_DISPLAY);
	}
	strPath = pApp->GetProfileString("System", "下载网址", "");	
	if(strPath.IsEmpty())
	{
		g_szDownload[0] = '\0';
	}
	else
	{
		strcpy(g_szDownload, strPath);
	}
	
//	memset(&yyySInfoData, 0, sizeof(ServerInfoData));
  	return TRUE;
}

/////////////////Speak Number and Code/////////////////////////
struct WordVoice
{
	unsigned short  uWord;
	char			cVoice[8];
};
int nTotalWord = 0;
HANDLE m_hWordVoice = NULL;
char* pWordVoice = NULL;
void ReadVoiceLib()
{
	FILE* fp = fopen(".\\voice.lib","rb");
	if(fp == NULL)
		return;
	fseek(fp,0,SEEK_END);
	int nFileLen = (int)ftell(fp);
	if(nFileLen <=0 )
	{
		fclose(fp);
		return;
	}
	nTotalWord = nFileLen/sizeof(WordVoice);
	if(m_hWordVoice != NULL)
	{
		GlobalUnlock(m_hWordVoice);
		GlobalFree(m_hWordVoice);
	}
	m_hWordVoice = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT,nFileLen);
	pWordVoice   = (char*)GlobalLock(m_hWordVoice);
	
	fseek(fp,0,SEEK_SET);
	fread(pWordVoice,sizeof(char),nFileLen,fp);
	fclose(fp);
}

int BinarySearch(unsigned short searchVal,WordVoice* wrdArr,int nHigh)
{
	int nMedian,nLow = 0;

 	nHigh--;
	do
	{
		nMedian = (nLow+nHigh)/2;
		if(searchVal > wrdArr[nMedian].uWord)
			nLow = nMedian + 1;
		else 
			nHigh = nMedian - 1;
	}while(! (searchVal == wrdArr[nMedian].uWord || nLow > nHigh));
	return (searchVal == wrdArr[nMedian].uWord) ? nMedian:-1;
}

void WordToPYJC(const char* pcWord,char* pcVoice, int nSize)
{
	if(pWordVoice == NULL)
		return;
	char * s;
 	int pcNo;
	unsigned short InCode;
	WordVoice *WdVoice = (WordVoice *)pWordVoice;
	
 	s = (char*)pcWord;
	pcVoice[0] = '\0';
	int i = 0;
	int j = 0;
	while( *s ) 
	{
		if(i >= nSize)
			break;
		if( ( *s & 0x80)&&( *(s+1) & 0x80) )
		{
			InCode = * (unsigned short*)s;
			s += 2;
			i += 2;
		}
		else
		{
			InCode = (unsigned short)*s;
 			s++;
			i++;
		}
		pcNo = BinarySearch(InCode,WdVoice,nTotalWord);
		if(( pcNo >= 0 ) && (pcNo < nTotalWord))
		{
 			pcVoice[j++] = WdVoice[pcNo].cVoice[0]; 
			if(j >= 4)
				return;
		}
	} 
}

void WINAPI WordToVoice(const char* pcWord,char* pcVoice)
{
	if(pWordVoice == NULL)
		return;
	char * s;
 	int pcNo;
	unsigned short InCode;
	WordVoice *WdVoice = (WordVoice *)pWordVoice;
	
 	s = (char*)pcWord;
	pcVoice[0] = '\0';
	while( *s ) 
	{
		if( ( *s & 0x80)&&( *(s+1) & 0x80) )
		{
			InCode = * (unsigned short*)s;
			s += 2;
		}
		else
		{
			InCode = (unsigned short)*s;
 			s++;
		}
		pcNo = BinarySearch(InCode,WdVoice,nTotalWord);
		if(( pcNo >= 0 ) && (pcNo < nTotalWord))
		{
 			strcat(pcVoice,WdVoice[pcNo].cVoice);
			strcat(pcVoice,";");
		}
	} 
}

#if defined(_WIN32)
static size_t MyReadFile(void *pBuffer, size_t nSize, size_t lCount, FILE *fp)
{
	return fread(pBuffer, nSize, lCount, fp);
}
void _hmemcpy(void* dest, const void* src, size_t count)
{
	memcpy(dest, src, count);
}
#else
long MyReadFile(void _huge *pBuffer, size_t nSize, long lCount, FILE *fp)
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
		if (fread(pBuffer, nSize, nWrite, fp) != (size_t)nWrite)
		{
			break;
		}
		pBuffer = (void _huge *)((char _huge *)pBuffer + nWrite * nSize);
		lLeft -= nWrite;
		lTotal += nWrite;
	}
	return lTotal;
}

void _hmemcpy(void _huge* dest, const void _huge* src, long count)
{
	hmemcpy(dest, src, count);
}

#endif

void ReadNowDataFromFile(char cBourse, unsigned char _huge* pData)
{
	CSupperFileObj* fp;
	long lFileLen;
	int nCode;
	switch(cBourse)
	{
		case SHBourse:
			fp = &m_fNowSH;
			lFileLen = m_lSHFileLen;
			nCode = m_nSHCode;
			break;
		case SZBourse:
			fp = &m_fNowSZ;
			lFileLen = m_lSZFileLen;
			nCode = m_nSZCode;
			break;
	}	
	fp->Seek(0, FILE_BEGIN);
	if(nVersionOffset == 0)
	{
		fp->Read(pData, lFileLen);
	}
	else
	{
		fp->Read(m_phTempBuffer, lFileLen);
		unsigned char _huge* pBuffer = m_phTempBuffer;
		FileNowData _huge*  pNowData = (FileNowData _huge*)pData;
		for(int i = 0 ; i < nCode; i++)
		{
			_hmemcpy(pNowData, pBuffer, sizeof(FileNowData));
			pNowData++;
			pBuffer += sizeof(FileNowData) + nVersionOffset;
		}
	}
}

/////////////////////////////////////////////////////////////////////////////
//functions
BOOL InitData();
char* GetHQPath();
void End();
void ReadNow();
void ReadNow(UINT nPosition);
int  FindIndex();
int  WINAPI GetTime();
int  WINAPI GetTime(char cCodeType);
long  GetLongTime(char cCodeType, short nTime);
short GetBourseTotalTime(char cCodeType);
short GetBourseTime(char cCodeType, short nMinute);
CTime LongToDate(long lDate);
void GetKDataPath(char* strDayFile, CodeInfo* pciInfo, short nPeriod);

void ComputerRise(short nFirst,short nTotal, char cCodeType, long* plResult);
           //计算涨跌幅
void ComputerPrice(short nFirst,short nTotal, char cCodeType,long* plResult);
		  //成交价震幅排名
void ComputerVolBi(short nFirst,short nTotal, char cCodeType,long* plResult);
		//成交量变化(量比)排名
void ComputerVolume(short nFirst,short nTotal, char cCodeType,long* plResult);
		//成交量排名
void ComputerMoney(short nFirst,short nTotal, char cCodeType,long* plResult);
		//资金流向排名
void ComputerComm(short nFirst,short nTotal, char cCodeType,long* plResult);
			//计算委比

void QuickSortDescend(short iLow,short iHigh, short* pIndex, long* pData );
void QuickSortAscend(short iLow, short iHigh, short* pIndex,long* pData);
/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
char* GetHQPath()
{
	return QLPath;
}

int nNowTime = 0;
long GetLongTime(char cCodeType, short nTime)
{
	BourseInfo* pInfo;
	switch(cCodeType & 0xF0)
	{
		case SH_Bourse:
			pInfo = &biSHInfo;
			break;
		case SZ_Bourse:
		default:
			pInfo = &biSZInfo;
			break;
	}
	short nIndex = cCodeType & 0x0F;
	if((nIndex < 0) || (nIndex >= SC_TOTAL))
		nIndex = 0;
	short nMinute = pInfo->m_stType[nIndex].m_nAheadOpenTime + nTime;
	if(nMinute > pInfo->m_stType[nIndex].m_nAheadCloseTime)
	{
		nMinute -= pInfo->m_stType[nIndex].m_nAheadCloseTime;
		nMinute += pInfo->m_stType[nIndex].m_nAfterOpenTime;
		if(nMinute > pInfo->m_stType[nIndex].m_nAfterCloseTime)
		{
			nMinute = pInfo->m_stType[nIndex].m_nAfterCloseTime;
		}
	}
	CTime cDate = LongToDate(pInfo->m_lDate);
	cDate += CTimeSpan((long)nMinute*60L);
	char strTime[32];
	sprintf(strTime,"%02d%02d%02d%02d",
				cDate.GetMonth(),cDate.GetDay(),cDate.GetHour(),cDate.GetMinute());
	return atol(strTime);
}

short GetBourseTime(char cCodeType, short nMinute)
{
	BourseInfo* pInfo;
	switch(cCodeType & 0xF0)
	{
		case SH_Bourse:
			pInfo = &biSHInfo;
			break;
		case SZ_Bourse:
		default:
			pInfo = &biSZInfo;
			break;
	}
	short nIndex = cCodeType & 0x0F;
	if((nIndex < 0) || (nIndex >= SC_TOTAL))
		nIndex = 0;
	if(nMinute <= pInfo->m_stType[nIndex].m_nAheadOpenTime)
		return 0;
	else if(nMinute <= pInfo->m_stType[nIndex].m_nAheadCloseTime)
		return nMinute - pInfo->m_stType[nIndex].m_nAheadOpenTime;
	else if(nMinute <= pInfo->m_stType[nIndex].m_nAfterOpenTime)
		return pInfo->m_stType[nIndex].m_nAheadCloseTime - pInfo->m_stType[nIndex].m_nAheadOpenTime;
	else if(nMinute <= pInfo->m_stType[nIndex].m_nAfterCloseTime)
		return nMinute - pInfo->m_stType[nIndex].m_nAfterOpenTime + 
					pInfo->m_stType[nIndex].m_nAheadCloseTime - pInfo->m_stType[nIndex].m_nAheadOpenTime;
	else
		return pInfo->m_stType[nIndex].m_nTotalTime;
}

void GetKDataPath(char* strDayFile, CodeInfo* pciInfo, short nPeriod)
{
	int nBourse = pciInfo->m_cCodeType & 0xF0;
	int nCodeLen;
	switch(nBourse)
	{
		case SZBourse:
 			strcpy(strDayFile,SZFileDayPath);
			nCodeLen = 4;
   			break;
		case SHBourse:
 			strcpy(strDayFile,SHFileDayPath);
			nCodeLen = 6;
  			break;
		default:
			strDayFile[0] = '\0';
			return;
	}
	char strSuffix[8];
	switch(nPeriod)
	{
		case MINUTE5:
		case MINUTE15:
		case MINUTE30:
		case MINUTE60:
		case MINUTE120:
			strcat(strDayFile, "min\\");
			strcpy(strSuffix, ".nmn");
			break;
		case DAY:
		case HISDAY:
			strcat(strDayFile, "day\\");
			strcpy(strSuffix, ".day");
			break;
		case WEEK:
			strcat(strDayFile, "week\\");
			strcpy(strSuffix, ".wek");
			break;
		case MONTH:
			strcat(strDayFile, "month\\");
			strcpy(strSuffix, ".mnt");
			break;
		case HISTEND:
			strcat(strDayFile, "tend\\");
			strcpy(strSuffix, ".ten");
			break;
		default:
			strDayFile[0] = '\0';
			return;
	}
	strncat(strDayFile,pciInfo->m_cCode, nCodeLen);
	strcat(strDayFile,strSuffix);
}

short GetBourseTotalTime(char cCodeType)
{
	BourseInfo* pInfo;
	switch(cCodeType & 0xF0)
	{
		case SH_Bourse:
			pInfo = &biSHInfo;
			break;
		case SZ_Bourse:
		default:
			pInfo = &biSZInfo;
			break;
	}
	short nIndex = cCodeType & 0x0F;
	if((nIndex < 0) || (nIndex >= SC_TOTAL))
		nIndex = 0;
	return pInfo->m_stType[nIndex].m_nTotalTime;
}

int  WINAPI GetTime()
{
	return GetTime(0);
}
int  WINAPI GetTime(char cCodeType)
{
	BourseInfo* pInfo;
	CSupperFileObj* fpInfo = NULL;
	switch(cCodeType & 0xF0)
	{
		case SH_Bourse:
			pInfo  = &biSHInfo;
			fpInfo = &m_fSHInfo;
			break;
		case SZ_Bourse:
		default:
			pInfo  = &biSZInfo;
			fpInfo = &m_fSZInfo;
			break;
	}
	short nIndex = cCodeType & 0x0F;
	if((nIndex < 0) || (nIndex >= SC_TOTAL))
		nIndex = 0;
	if(fpInfo == NULL)
	{
		if(nNowTime >= pInfo->m_stType[nIndex].m_nTotalTime)
			return pInfo->m_stType[nIndex].m_nTotalTime;
		time_t ct = time(NULL);
		struct tm* ptm = localtime(&ct);
		int minutes = ptm->tm_hour*60 + ptm->tm_min;

		if(minutes <= pInfo->m_stType[nIndex].m_nAheadOpenTime)
			return 0;
		else if(minutes <= pInfo->m_stType[nIndex].m_nAheadCloseTime)
			return minutes - pInfo->m_stType[nIndex].m_nAheadOpenTime;
		else if(minutes <= pInfo->m_stType[nIndex].m_nAfterOpenTime)
			return pInfo->m_stType[nIndex].m_nAheadCloseTime - pInfo->m_stType[nIndex].m_nAheadOpenTime;
		else if(minutes <= pInfo->m_stType[nIndex].m_nAfterCloseTime)
			return minutes - pInfo->m_stType[nIndex].m_nAfterOpenTime + 
					pInfo->m_stType[nIndex].m_nAheadCloseTime - pInfo->m_stType[nIndex].m_nAheadOpenTime;
		else
		{
			nNowTime = pInfo->m_stType[nIndex].m_nTotalTime;
			return pInfo->m_stType[nIndex].m_nTotalTime;
		}
	}
	else
	{
		return pInfo->m_stType[nIndex].m_nCurTime;
	}
}

BOOL InitData()
{
	if (!MakeQianLongPath())
	{
		return FALSE;
	}
	
	ReadVoiceLib();
	
	FILE* fp;
	if(!m_fSZInfo.Open(SZFileInfoName, PF_PAGE_FILE))
	{
		return FALSE;
	}
	m_fSZInfo.Read(&biSZInfo,sizeof(BourseInfo));
 
	if(!m_fNowSZ.Open(SZFileNowName, PF_PAGE_FILE))
	{
		return FALSE;
	}

    m_lSZFileLen = m_fNowSZ.GetLength();
	if(!m_fNowSH.Open(SHFileNowName, PF_PAGE_FILE))
	{
		return FALSE;
	}
    m_lSHFileLen = m_fNowSH.GetLength();
    
	long lMaxLen = max(m_lSHFileLen, m_lSZFileLen);
	m_hTempBuffer = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT,lMaxLen);
	m_phTempBuffer = (unsigned char _huge*)GlobalLock(m_hTempBuffer);

    m_nSZCode = (int)(m_lSZFileLen/(sizeof(FileNowData) + nVersionOffset));
    biSZInfo.m_stType[3].m_nTotal = m_nSZCode - biSZInfo.m_stType[3].m_nOffset;
	if(biSZInfo.m_stType[3].m_nTotal < 0)
	{
		biSZInfo.m_stType[3].m_nTotal = 0;
    	biSZInfo.m_stType[2].m_nTotal = m_nSZCode - biSZInfo.m_stType[2].m_nOffset;
    	if(biSZInfo.m_stType[2].m_nTotal < 0)
    	{
    		return FALSE;
    	}
	}
	m_fSZInfo.Write(&biSZInfo,sizeof(BourseInfo));
	
	m_pNowChangeFlagSZ = new unsigned char[m_nSZCode];
    memset(m_pNowChangeFlagSZ,0,m_nSZCode);

	m_hOldSZ = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT,m_lSZFileLen);
	m_phOldBuffSZ = (unsigned char _huge*)GlobalLock(m_hOldSZ);
	m_hNewSZ = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT,m_lSZFileLen);
	m_phNewBuffSZ = (unsigned char _huge*)GlobalLock(m_hNewSZ);
    if (!m_phOldBuffSZ || !m_phNewBuffSZ)
	   return FALSE;

 	ReadNowDataFromFile(SZBourse, m_phOldBuffSZ);
 	_hmemcpy(m_phNewBuffSZ,m_phOldBuffSZ,m_lSZFileLen);

	long lLen = (long)m_nSZCode*(long)sizeof(StockInitInfo);
	m_hInfoSZ = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT,lLen);
	m_phInfoBuffSZ = (unsigned char*)GlobalLock(m_hInfoSZ);
	
	FileNowData _huge* phNew = (FileNowData _huge*)m_phNewBuffSZ;
	StockInitInfo* phInfo = (StockInitInfo*)m_phInfoBuffSZ;
	
     fp = ssfsopen(SZFileCdpName,"rb",_SH_DENYNO);
     StockCdp _huge * pCdp = NULL;
     if(fp)
     {
		lLen =  _filelength(_fileno(fp));
		if(lLen > 0)
		{
			pCdp = (StockCdp _huge *)GlobalAllocPtr(GMEM_MOVEABLE|GMEM_ZEROINIT, lLen);     
			MyReadFile(pCdp,1,lLen,fp);
		}
	}
	else
	{
		lLen = 0;
	}
	int j = 0;
	int nTotalCdp = (int)lLen/sizeof(StockCdp);
    FILE *fpPYJC = ssfsopen(SZFilePYJCName,"rb",_SH_DENYNO);
	char *pszPYJC = NULL;
    if (fpPYJC != NULL)
    {
		int nMyLen = (int)_filelength(_fileno(fpPYJC));
		if(nMyLen > 0)
		{
			pszPYJC = new char[nMyLen];
			fread(pszPYJC, 1, nMyLen, fpPYJC);
		}	
	}	
	
	char *pszPYJC2 = pszPYJC;
	for(int i=0; i < m_nSZCode; i++)
	{
		_hmemcpy(phInfo,phNew,sizeof(StockInfo));
		for(j=0; j < nTotalCdp; j++)
		{
			if(memcmp(phInfo->m_ciStockCode.m_cCode,pCdp[j].m_cCode,4) == 0)
			{
				phInfo->m_l5DayVol = pCdp[j].m_l5DayVol;
				break;
			}
		}
		if(pszPYJC != NULL)
		{
			_hmemcpy(phInfo->m_cPyjc, pszPYJC2, 4);//sizeof(phInfo->m_cPyjc));
			pszPYJC2 += 4;
		}
		else
		{
			WordToPYJC(phInfo->m_cStockName, phInfo->m_cPyjc, 8);
		}	
		phInfo++;
		phNew++;
	}
	if(fp)
	{
		fclose(fp);
		fp = NULL;
	}
	if(pCdp != NULL)
	{
		GlobalFreePtr(pCdp);
		pCdp = NULL;
	}
	if(fpPYJC != NULL)
	{
		fclose(fpPYJC);
		delete [] pszPYJC;
	}	
	
	lLen = (long)m_nSZCode*(long)sizeof(StockOtherData);
	m_hOtherSZ = GlobalAlloc(GMEM_MOVEABLE|GMEM_ZEROINIT,lLen);
	m_phOtherBuffSZ = (unsigned char*)GlobalLock(m_hOtherSZ);

     //for SH

	if(!m_fSHInfo.Open(SHFileInfoName, PF_PAGE_FILE))
	{
		return FALSE;
	}
	m_fSHInfo.Read(&biSHInfo,sizeof(BourseInfo));

    m_nSHCode = (int)(m_lSHFileLen/(sizeof(FileNowData) + nVersionOffset));
    biSHInfo.m_stType[3].m_nTotal = m_nSHCode - biSHInfo.m_stType[3].m_nOffset;
	if(biSHInfo.m_stType[3].m_nTotal < 0)
	{
		biSHInfo.m_stType[3].m_nTotal = 0;
    	biSHInfo.m_stType[2].m_nTotal = m_nSHCode - biSHInfo.m_stType[2].m_nOffset;
    	if(biSHInfo.m_stType[2].m_nTotal < 0)
    	{
    		return FALSE;
    	}
	}
	m_fSHInfo.Write(&biSHInfo,sizeof(BourseInfo));
    
    m_pNowChangeFlagSH = new unsigned char[m_nSHCode];
    memset(m_pNowChangeFlagSH,0,m_nSHCode);

	m_hOldSH = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT,m_lSHFileLen);
	m_phOldBuffSH = (unsigned char _huge*)GlobalLock(m_hOldSH);
	m_hNewSH = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT,m_lSHFileLen);
	m_phNewBuffSH = (unsigned char _huge*)GlobalLock(m_hNewSH);
    if (!m_phOldBuffSH || !m_phNewBuffSH)
	   return FALSE;

 	ReadNowDataFromFile(SHBourse, m_phOldBuffSH);
 	_hmemcpy(m_phNewBuffSH,m_phOldBuffSH,m_lSHFileLen);

	lLen = (long)m_nSHCode*(long)sizeof(StockInitInfo);
	m_hInfoSH = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT,lLen);
	m_phInfoBuffSH = (unsigned char*)GlobalLock(m_hInfoSH);
	
	phNew = (FileNowData _huge*)m_phNewBuffSH;
	phInfo = (StockInitInfo*)m_phInfoBuffSH;
	
	fp = ssfsopen(SHFileCdpName,"rb",_SH_DENYNO);
	if(fp)
	{
		lLen =  _filelength(_fileno(fp));
		if(lLen > 0)
		{
			pCdp = (StockCdp _huge *)GlobalAllocPtr(GMEM_MOVEABLE|GMEM_ZEROINIT, lLen);
			MyReadFile(pCdp,1,lLen,fp);
		}
	}
	else
	{
		lLen = 0;
		pCdp = NULL;
	}
	nTotalCdp = (int)lLen/sizeof(StockCdp);
    fpPYJC = ssfsopen(SHFilePYJCName,"rb",_SH_DENYNO);
	pszPYJC = NULL;
    if (fpPYJC != NULL)
    {
		int nMyLen = (int)_filelength(_fileno(fpPYJC));
		if(nMyLen > 0)
		{
			pszPYJC = new char[nMyLen];
			fread(pszPYJC, 1, nMyLen, fpPYJC);
		}	
	}	
	pszPYJC2 = pszPYJC;
	for(i=0; i < m_nSHCode; i++)
	{
		_hmemcpy(phInfo,phNew,sizeof(StockInfo));
		for(j=0; j < nTotalCdp; j++)
		{
			if(memcmp(phInfo->m_ciStockCode.m_cCode,pCdp[j].m_cCode,6) == 0)
			{
				phInfo->m_l5DayVol = pCdp[j].m_l5DayVol;
				break;
			}
		}
		if(pszPYJC != NULL)
		{
			_hmemcpy(phInfo->m_cPyjc, pszPYJC2, 4);//sizeof(phInfo->m_cPyjc));
			pszPYJC2 += 4;
		}
		else
		{
			WordToPYJC(phInfo->m_cStockName, phInfo->m_cPyjc, 8);
		}	
		phInfo++;
		phNew++;
	}
	if(fp)
	{
		fclose(fp);
	}
	if(pCdp != NULL)
	{
		GlobalFreePtr(pCdp);
	}
	if(fpPYJC != NULL)
	{
		fclose(fpPYJC);
		delete [] pszPYJC;
	}	
	 	
	lLen = (long)m_nSHCode*(long)sizeof(StockOtherData);
	m_hOtherSH = GlobalAlloc(GMEM_MOVEABLE|GMEM_ZEROINIT,lLen);
	m_phOtherBuffSH = (unsigned char*)GlobalLock(m_hOtherSH);

	CTime cTm = CTime::GetCurrentTime();
	char strDate[9];
	sprintf(strDate,"%d%02d%02d",cTm.GetYear(),
	                 cTm.GetMonth(),cTm.GetDay());
    long lDate = atol(strDate);
	if(biSHInfo.m_lDate < lDate)
	  nNowTime = GetBourseTotalTime(0);
	else
	  nNowTime = 0;

	bStockInfoFlag = FALSE;
	bInitDataEnd = TRUE;
	
	g_bInitOK = TRUE;

	return TRUE;
}

void ReadNow()
{
	ReadNow(RH_SERVER);
}

void ReadNow(UINT nPosition)
{
	m_fSHInfo.Seek(0, FILE_BEGIN);
	m_fSHInfo.Read(&biSHInfo, sizeof(BourseInfo));
	m_fSZInfo.Seek(0, FILE_BEGIN);
	m_fSZInfo.Read(&biSZInfo, sizeof(BourseInfo));

	bSendNoticeText = FALSE;
	if(nOldNoticeTextLen != nNewNoticeTextLen)
	{
		bSendNoticeText = TRUE;
		nOldNoticeTextLen = nNewNoticeTextLen;
	}
	FileNowData _huge* pNew = (FileNowData _huge*)m_phNewBuffSZ;
	FileNowData _huge* pOld = (FileNowData _huge*)m_phOldBuffSZ;
	StockOtherData* pOtherSZ = (StockOtherData*)m_phOtherBuffSZ;
	StockOtherData* pOtherSH = (StockOtherData*)m_phOtherBuffSH;

	int nTime = GetTime(SZ_Bourse);
	if((nTime != 120) && (nTime != 240))
		nTime++;
	long lCurrent;
	
    memset(m_pNowChangeFlagSZ,0,m_nSZCode);
    memset(m_pNowChangeFlagSH,0,m_nSHCode);
	bStockInfoFlag = FALSE;
	//for SZBourse
 	ReadNowDataFromFile(SZBourse, m_phNewBuffSZ);
	for(int i=0 ; i < m_nSZCode; i++)
	{
		
		if(memcmp(&pNew->m_stStockInfo,&pOld->m_stStockInfo,
			           sizeof(StockInfo)) != 0)
		  {
		      bInitDataEnd = FALSE;
			  #ifdef _WIN32
				if(nPosition == RH_SERVER)
				{
			  		Sleep(30000L);
				}
			  #endif	
			  End();
		      InitData();
			  bStockInfoFlag = TRUE;
		      return;
		  }
		
		 pOtherSZ[i].m_nTime = nTime;
		if(memcmp(&pNew->m_stStockData,&pOld->m_stStockData,
			           sizeof(StockNowData)) != 0)
		{
			m_pNowChangeFlagSZ[i] = 1;
			lCurrent = pNew->m_stStockData.m_lTotal - pOld->m_stStockData.m_lTotal;
			if(lCurrent != 0)
			{
				pOtherSZ[i].m_lCurrent = lCurrent;
				if(pNew->m_stStockData.m_lNewPrice >= 
					  pNew->m_stStockData.m_lSellPrice1)
					pOtherSZ[i].m_lOutside += lCurrent;
				 else
					pOtherSZ[i].m_lInside += lCurrent;
			}
			memcpy(pOld,pNew,sizeof(FileNowData));
		}		      
		pNew++;
		pOld++;
	}
	//for SHBourse
	nTime = GetTime(SH_Bourse);
	if((nTime != 120) && (nTime != 240))
		nTime++;

	pNew = (FileNowData _huge*)m_phNewBuffSH;
	pOld = (FileNowData _huge*)m_phOldBuffSH;

 	ReadNowDataFromFile(SHBourse, m_phNewBuffSH);
	for(i=0 ; i < m_nSHCode; i++)
	{
		
		if(memcmp(&pNew->m_stStockInfo,&pOld->m_stStockInfo,
			          sizeof(StockInfo)) != 0)
		  {
		      bInitDataEnd = FALSE;
			  #ifdef _WIN32
				if(nPosition == RH_SERVER)
				{
			  		Sleep(30000L);
				}
			  #endif	
			  End();
		      InitData();
			  bStockInfoFlag = TRUE;
		      return;
		  }
	
		pOtherSH[i].m_nTime = nTime;
		if(memcmp(&pNew->m_stStockData,&pOld->m_stStockData,
			          sizeof(StockNowData)) != 0)
		{
			m_pNowChangeFlagSH[i] = 1;
			lCurrent = pNew->m_stStockData.m_lTotal - pOld->m_stStockData.m_lTotal;
			if(lCurrent != 0)
			{
				pOtherSH[i].m_lCurrent = lCurrent;
				if(pNew->m_stStockData.m_lNewPrice >= 
					  pNew->m_stStockData.m_lSellPrice1)
					pOtherSH[i].m_lOutside += lCurrent;
				 else
					pOtherSH[i].m_lInside += lCurrent;
			}
			memcpy(pOld,pNew,sizeof(FileNowData));
		}		      
		pNew++;
		pOld++;
	}
}

void End()
{
	m_fNowSZ.Close();
	if(m_hOldSZ != NULL)
	{
		GlobalUnlock(m_hOldSZ);
		GlobalFree(m_hOldSZ);
		m_hOldSZ = NULL;
	}
	if(m_hNewSZ != NULL)
	{
		GlobalUnlock(m_hNewSZ);
		GlobalFree(m_hNewSZ);
		m_hNewSZ = NULL;
	}
	if(m_hInfoSZ != NULL)
	{
		GlobalUnlock(m_hInfoSZ);
		GlobalFree(m_hInfoSZ);
		m_hInfoSZ = NULL;
	}
	if(m_hOtherSZ != NULL)
	{
		GlobalUnlock(m_hOtherSZ);
		GlobalFree(m_hOtherSZ);
		m_hOtherSZ = NULL;
	}

	m_fNowSH.Close();
	if(m_hOldSH != NULL)
	{
		GlobalUnlock(m_hOldSH);
		GlobalFree(m_hOldSH);
		m_hOldSH = NULL;
	}
	if(m_hNewSH != NULL)
	{
		GlobalUnlock(m_hNewSH);
		GlobalFree(m_hNewSH);
		m_hNewSH = NULL;
	}
	if(m_hInfoSH != NULL)
	{
		GlobalUnlock(m_hInfoSH);
		GlobalFree(m_hInfoSH);
		m_hInfoSH = NULL;
	}
	if(m_hOtherSH != NULL)
	{
		GlobalUnlock(m_hOtherSH);
		GlobalFree(m_hOtherSH);
		m_hOtherSH = NULL;
	}

	if(m_hTempBuffer != NULL)
	{
		GlobalUnlock(m_hTempBuffer);
		GlobalFree(m_hTempBuffer);
		m_hTempBuffer = NULL;
	}
	
	if(m_hWordVoice != NULL)
	{
		GlobalUnlock(m_hWordVoice);
		GlobalFree(m_hWordVoice);
		m_hWordVoice = NULL;
	}	
	
	m_fSHInfo.Close();
	m_fSZInfo.Close();

	if(m_pNowChangeFlagSZ != NULL)
	{
		delete[] m_pNowChangeFlagSZ;
		m_pNowChangeFlagSZ = NULL;
	}
	if(m_pNowChangeFlagSH != NULL)
	{
		delete[] m_pNowChangeFlagSH;
		m_pNowChangeFlagSH = NULL;
	}
	if(szNoticeText != NULL)
	{
		delete[] szNoticeText;
		szNoticeText = NULL;
	}
	
	g_bInitOK = FALSE;
}

int FindIndex(const CodeInfo * code)
{
	unsigned char* phInfoBuff;
	BourseInfo*		biInfo;
	
	int nBourse = code->m_cCodeType & 0xF0;
	int ncmpLen = sizeof(CodeInfo);
	switch(nBourse)
	{
		case SZBourse:
				phInfoBuff = m_phInfoBuffSZ;
				biInfo = &biSZInfo;
				ncmpLen -= 2;
				break;
		case SHBourse:
				phInfoBuff = m_phInfoBuffSH;
				biInfo = &biSHInfo;
				break;
		default:
			return -1;
	}
	int nType = code->m_cCodeType & 0x0F;

    if((nType < 0) || (nType >= SC_TOTAL)) 
		return -1;
	short low,up,mid;
  	low = biInfo->m_stType[nType].m_nOffset;
 	up  = low + biInfo->m_stType[nType].m_nTotal;
	
	StockInitInfo  * pInfo = (StockInitInfo  *)phInfoBuff;
	int nRet;
	if (up < low)    
		return -1;
/*
	do
   	{
		mid = (low + up) / 2;
 		nRet = memcmp((const void*)(&pInfo[mid].m_ciStockCode),
 			            (const void*)code,ncmpLen);
    	if (nRet == 0)
    	{
			return mid;
		}
		if(nRet > 0)
			up = mid - 1;
		else
			low = mid + 1;
	} while (low <= up);
*/
	for(int i = low; i < up; i++)
	{
 		nRet = memcmp((const void*)(&pInfo[i].m_ciStockCode),
 			            (const void*)code,ncmpLen);
    	if (nRet == 0)
    	{
			return i;
		}
	}
	return -1;
}

void QuickSortAscend(short iLow, short iHigh, short* pIndex,long* pData)
{
    short iUp, iDown;

    short iTemp;
	long  lTemp;
	if( iLow < iHigh )
    {
        // Only two elements in this subdivision; swap them if they are
        // out of order, then end recursive calls.
        //
        if( (iHigh - iLow) == 1 )
        {
            if(pData[iLow] > pData[iHigh])
            {
				iTemp         = pIndex[iHigh];
				pIndex[iHigh] = pIndex[iLow];
				pIndex[iLow]  = iTemp;
				
				lTemp         = pData[iHigh];
				pData[iHigh]  = pData[iLow];
				pData[iLow]   = lTemp;
			}
        }
        else
        {
            do
            {
                // Move in from both sides towards the pivot element.
                iUp = iLow;
                iDown = iHigh;
                while(iUp < iDown)
                {
					if(pData[iUp] > pData[iHigh])
                      break;
					iUp++;
                }  
                while(iDown > iUp)
                {
					if(pData[iDown] < pData[iHigh])
                      break;
					iDown--;
                }
                // If we haven't reached the pivot, it means that two
                // elements on either side are out of order, so swap them.
                //
                if( iUp < iDown )
                {
					iTemp         = pIndex[iDown];
					pIndex[iDown] = pIndex[iUp];
					pIndex[iUp]   = iTemp;

					lTemp         = pData[iDown];
					pData[iDown]  = pData[iUp];
					pData[iUp]    = lTemp;
                }
            } while ( iUp < iDown );

            // Move pivot element back to its proper place in the array.
			iTemp         = pIndex[iHigh];
			pIndex[iHigh] = pIndex[iUp];
			pIndex[iUp]  = iTemp;
			
			lTemp         = pData[iHigh];
			pData[iHigh]  = pData[iUp];
			pData[iUp]    = lTemp;

            if( (iUp - iLow) < (iHigh - iUp) )
            {
                QuickSortAscend( iLow, iUp - 1, pIndex, pData );
                QuickSortAscend( iUp + 1, iHigh, pIndex, pData );
            }
            else
            {
                QuickSortAscend( iUp + 1, iHigh, pIndex, pData );
                QuickSortAscend( iLow, iUp - 1, pIndex, pData );
            }
        }
    }
}

void QuickSortDescend(short iLow,short iHigh, short* pIndex, long* pData )
{
    short iUp, iDown;

	short iTemp;
	long  lTemp;
    if( iLow < iHigh )
    {
        // Only two elements in this subdivision; swap them if they are
        // out of order, then end recursive calls.
        //
        if( (iHigh - iLow) == 1 )
        {
            
            if(pData[iLow] < pData[iHigh])
            {
				iTemp         = pIndex[iHigh];
				pIndex[iHigh] = pIndex[iLow];
				pIndex[iLow]  = iTemp;
				
				lTemp         = pData[iHigh];
				pData[iHigh]  = pData[iLow];
				pData[iLow]   = lTemp;
			}
        }
        else
        {
            do
            {
                // Move in from both sides towards the pivot element.
                iUp = iLow;
                iDown = iHigh;
                while(iUp < iDown)
                {
					if(pData[iUp] < pData[iHigh])
                      break;
					iUp++;
                }  
                while(iDown > iUp)
                {
 					if(pData[iDown] > pData[iHigh])
                      break;
					iDown--;
                }
                // If we haven't reached the pivot, it means that two
                // elements on either side are out of order, so swap them.
                //
                if( iUp < iDown )
                {
					iTemp         = pIndex[iDown];
					pIndex[iDown] = pIndex[iUp];
					pIndex[iUp]   = iTemp;

					lTemp         = pData[iDown];
					pData[iDown]  = pData[iUp];
					pData[iUp]    = lTemp;
                }
            } while ( iUp < iDown );

            // Move pivot element back to its proper place in the array.
			iTemp         = pIndex[iHigh];
			pIndex[iHigh] = pIndex[iUp];
			pIndex[iUp]  = iTemp;

			lTemp         = pData[iHigh];
			pData[iHigh]  = pData[iUp];
			pData[iUp]    = lTemp;
            // Recursively call the QuickSort procedure (pass the smaller
            // subdivision first to use less stack space).
            //
            if( (iUp - iLow) < (iHigh - iUp) )
            {
                QuickSortDescend( iLow, iUp - 1, pIndex, pData );
                QuickSortDescend( iUp + 1, iHigh, pIndex, pData );
            }
            else
            {
                QuickSortDescend( iUp + 1, iHigh, pIndex, pData );
                QuickSortDescend( iLow, iUp - 1, pIndex, pData );
            }
        }
    }
}

void ComputerRise(short nFirst,short nTotal, char cCodeType,long* plResult)
{
	FileNowData _huge* pfNowData;
	switch(cCodeType & 0xF0)
	{
		case SZBourse:
			pfNowData = (FileNowData  _huge*)m_phNewBuffSZ;
 			break;
		case SHBourse:
		default:
			pfNowData = (FileNowData  _huge*)m_phNewBuffSH;
 			break;
	}
	pfNowData += nFirst;
	for(int i=0; i < nTotal; i++)
	{
		if((pfNowData->m_stStockInfo.m_lPrevClose != 0) &&
			(pfNowData->m_stStockData.m_lNewPrice))
		{
			plResult[i] = 10000L*(pfNowData->m_stStockData.m_lNewPrice - 
			   pfNowData->m_stStockInfo.m_lPrevClose)/
				pfNowData->m_stStockInfo.m_lPrevClose;
		}
		else
		{
			plResult[i] = 0x80000000;
		}
 		pfNowData++;
	}
}

void ComputerMinuteRise(short nFirst,short nTotal, char cCodeType,long* plResult, int nMinute)
{
	FileNowData _huge* pfNowData;
	char* phisFile;
	switch(cCodeType & 0xF0)
	{
		case SZBourse:
			pfNowData = (FileNowData  _huge*)m_phNewBuffSZ;
 			phisFile = SZFileHisName;
 			break;
		case SHBourse:
		default:
			pfNowData = (FileNowData  _huge*)m_phNewBuffSH;
 			phisFile = SHFileHisName;
 			break;
	}
	pfNowData += nFirst;
	CSupperFileObj hisFile;
	StockHistoryData _huge* shTotalHis = NULL;
	int nTotalTime;
	int nTime = GetTime(cCodeType) + 1 - nMinute;
	long lHisSize;
	if(nTime > 0)
	{
		if(!hisFile.Open(phisFile, PF_PAGE_FILE))
		{
      		return;
		}
		nTotalTime = GetBourseTotalTime(cCodeType) + 1;
		hisFile.Seek((long)nTotalTime*nFirst*(long)sizeof(StockHistoryData), FILE_BEGIN);
		lHisSize = (long)sizeof(StockHistoryData) * nTotalTime * nTotal;
		shTotalHis = (StockHistoryData*)GlobalAllocPtr(GMEM_MOVEABLE|GMEM_ZEROINIT, lHisSize);
		hisFile.Read(shTotalHis, lHisSize);
		hisFile.Close();
	}
	long lClose;
	nTime--;
	StockHistoryData _huge* stHis = shTotalHis;
	for(int i=0; i < nTotal; i++)
	{
		if((nTime >= 0) && (stHis != NULL))
		{
			lClose = stHis[nTime].m_lNewPrice;
			stHis += nTotalTime;
		}
		else
		{
			lClose = pfNowData->m_stStockInfo.m_lPrevClose;
		}	
		if((lClose > 0) && (pfNowData->m_stStockData.m_lNewPrice > 0))
		{
			plResult[i] = 10000L*(pfNowData->m_stStockData.m_lNewPrice - lClose)/lClose;
 		}
		else
		{
			plResult[i] = 0x80000000;
		}
 		pfNowData++;
	}
	if(shTotalHis != NULL)
	{
		GlobalFreePtr(shTotalHis);
	}	
}

void ComputerComm(short nFirst,short nTotal, char cCodeType,long* plResult)
{
	FileNowData _huge* pfNowData;
	switch(cCodeType & 0xF0)
	{
		case SZBourse:
			pfNowData = (FileNowData _huge *)m_phNewBuffSZ;
 			break;
		case SHBourse:
		default:
			pfNowData = (FileNowData _huge *)m_phNewBuffSH;
 			break;
	}
	pfNowData += nFirst;
	long A,B;
	double dTemp;
	for(int i=0; i < nTotal; i++)
	{
		A = pfNowData->m_stStockData.m_lBuyCount1 + 
			pfNowData->m_stStockData.m_lBuyCount2 + 
			pfNowData->m_stStockData.m_lBuyCount3; 
		B = pfNowData->m_stStockData.m_lSellCount1 + 
			pfNowData->m_stStockData.m_lSellCount2 + 
			pfNowData->m_stStockData.m_lSellCount3; 
 		if(((A + B) > 0) && (pfNowData->m_stStockData.m_lNewPrice > 0))
		{
			dTemp = (double)(A - B)/(double)(A +B);
			plResult[i] = (long)(10000.00*dTemp);
		}
		else
		{
			plResult[i] = 0x80000000;
		}
 		pfNowData++;
	}
	
}

void ComputerPrice(short nFirst,short nTotal, char cCodeType,long* plResult)
{
	FileNowData _huge* pfNowData;
	switch(cCodeType & 0xF0)
	{
		case SZBourse:
			pfNowData = (FileNowData _huge *)m_phNewBuffSZ;
 			break;
		case SHBourse:
		default:
			pfNowData = (FileNowData _huge *)m_phNewBuffSH;
 			break;
	}
	pfNowData += nFirst;
	long A,B;
	for(int i=0; i < nTotal; i++)
	{
		A = pfNowData->m_stStockData.m_lMaxPrice - 
			pfNowData->m_stStockData.m_lMinPrice; 
 		B = pfNowData->m_stStockInfo.m_lPrevClose;
		if((B > 0) && (pfNowData->m_stStockData.m_lNewPrice > 0))
		{
			plResult[i] = 10000L*A/B;
		}
		else
		{
			plResult[i] = 0x80000000;
		}

 		pfNowData++;
	}
	
}

void ComputerVolBi(short nFirst,short nTotal, char cCodeType,long* plResult)
{
	int nTime = GetTime(cCodeType);
	if( nTime == 0)
		return;
	FileNowData _huge* pfNowData;
	StockInitInfo* pstInfo;
	switch(cCodeType & 0xF0)
	{
		case SZBourse:
			pfNowData = (FileNowData _huge *)m_phNewBuffSZ;
 			pstInfo   = (StockInitInfo *)m_phInfoBuffSZ;
			break;
		case SHBourse:
		default:
			pfNowData = (FileNowData _huge *)m_phNewBuffSH;
 			pstInfo   = (StockInitInfo *)m_phInfoBuffSH;
 			break;
	}
	pfNowData += nFirst;
	pstInfo += nFirst;
	double A;
 	for(int i=0; i < nTotal; i++)
	{
		A = (double)pstInfo->m_l5DayVol*(double)nTime/(double)24000.0;
 		if((A != 0) && (pfNowData->m_stStockData.m_lNewPrice > 0))
		{
			plResult[i] = (long)((double)(pfNowData->m_stStockData.m_lTotal)/A);
		}
		else
		{
			plResult[i] = 0x80000000;
		}
 		pfNowData++;
		pstInfo++;
	}
	
}

void ComputerVolume(short nFirst,short nTotal, char cCodeType,long* plResult)
{
	FileNowData _huge* pfNowData;
	switch(cCodeType & 0xF0)
	{
		case SZBourse:
			pfNowData = (FileNowData _huge *)m_phNewBuffSZ;
			break;
		case SHBourse:
		default:
			pfNowData = (FileNowData _huge *)m_phNewBuffSH;
 			break;
	}
	pfNowData += nFirst;
 	for(int i=0; i < nTotal; i++)
	{
		if(pfNowData->m_stStockData.m_lNewPrice > 0)
		{
			plResult[i] = pfNowData->m_stStockData.m_lTotal;
		}
		else
		{
			plResult[i] = 0x80000000;
		}
 		pfNowData++;
	}
}

void ComputerMoney(short nFirst,short nTotal, char cCodeType,long* plResult)
{
	FileNowData _huge* pfNowData;
	switch(cCodeType & 0xF0)
	{
		case SZBourse:
			pfNowData = (FileNowData _huge *)m_phNewBuffSZ;
 			break;
		case SHBourse:
		default:
			pfNowData = (FileNowData _huge *)m_phNewBuffSH;
  			break;
	}
	pfNowData += nFirst;
  	for(int i=0; i < nTotal; i++)
	{
		if(pfNowData->m_stStockData.m_lNewPrice > 0)
		{
 			plResult[i] = (long)pfNowData->m_stStockData.m_fAvgPrice;
		}
		else
		{
			plResult[i] = 0x80000000;
		}
 		pfNowData++;
 	}
}

/////////////////////////////////////////////////////////////////////////////
//CReadHqData Functions
void CReadHqData::MakeHeadData(DataHead  * dhHead, AskData* pAsk)
{
	if(pAsk != NULL)
	{
		dhHead->m_nType  = pAsk->m_nType;
		dhHead->m_nIndex = pAsk->m_nIndex;
	}

	FileNowData _huge * pData = (FileNowData _huge *)m_phNewBuffSZ;
 	if(m_nVerNo != ENVIROMENT)
	{
		pData += m_nSZIndex;
	}
 	dhHead->m_lSZNewPrice = pData->m_stStockData.m_lNewPrice;
	dhHead->m_lSZTotal    = pData->m_stStockData.m_lTotal;
	dhHead->m_fSZAvgPrice = pData->m_stStockData.m_fAvgPrice;
	
	pData = (FileNowData _huge *)m_phNewBuffSH;	//上证走势之成交量及成交额
 	if(m_nVerNo != ENVIROMENT)
	{
		pData += m_nSHIndex;
	}
	dhHead->m_lSHTotal    = pData->m_stStockData.m_lTotal;
	dhHead->m_fSHAvgPrice = pData->m_stStockData.m_fAvgPrice;
 	if(m_nVerNo == ENVIROMENT)
	{
 		pData += 8;								//上证30之成交价
	}
	dhHead->m_lSHNewPrice = pData->m_stStockData.m_lNewPrice;
}

void CReadHqData::MakeInitData(AskData* pAsk)
{
	m_nSZIndex = 0;
	m_nSHIndex = 0;
	long lDate = *(long*)pAsk->m_pCode;
	if((pAsk->m_nType & RECONNECT) || (lDate == biSZInfo.m_lDate) || (lDate == biSHInfo.m_lDate))
	{
		if(pAsk->m_nType == ENVIROMENT)
		{
			m_nVerNo = ENVIROMENT;
		}
		else
		{
			m_nVerNo = NEWENVIROMENT;
		}
		SendServerInfoData();
		return;
	}
	HANDLE hInitData;
	unsigned char* phBuff;
	long lLen = (long)(sizeof(InitialData) - sizeof(StockInitInfo));
	lLen += (m_nSZCode + m_nSHCode)*sizeof(StockInitInfo);
	hInitData = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT,lLen);
	phBuff = (unsigned char*)GlobalLock(hInitData);
	
	InitialData* pData = (InitialData*)phBuff;
	MakeHeadData(&pData->m_dhHead, pAsk);
	pData->m_lNowTime = time(NULL);
	_hmemcpy((void*)(&pData->m_biSZInfo),
	        (const void *)&biSZInfo,sizeof(BourseInfo));
	_hmemcpy((void*)(&pData->m_biSHInfo),
	        (const void*)&biSHInfo,sizeof(BourseInfo));
	StockInitInfo* pInfo = (StockInitInfo*)pData->m_pstInfo;
	_hmemcpy((void*)pInfo,(const void*)m_phInfoBuffSZ,
	         m_nSZCode*sizeof(StockInitInfo));
	pInfo += m_nSZCode;
	_hmemcpy((void*)pInfo,(const void*)m_phInfoBuffSH,
	         m_nSHCode*sizeof(StockInitInfo));
	if(pAsk->m_nType == ENVIROMENT)
	{
		StockInitInfo* pNew = (StockInitInfo*)pData->m_pstInfo;
		StockOldInitInfo* pOld = (StockOldInitInfo*)pData->m_pstInfo;
		int nDiffSize = sizeof(StockInitInfo) - sizeof(StockOldInitInfo);
		for(int i = 0; i < (m_nSHCode + m_nSZCode); i++)
		{
			_hmemcpy(pOld, pNew, sizeof(StockOldInitInfo));
			lLen -= nDiffSize;
			pOld++;
			pNew++;
		}
		m_nVerNo = ENVIROMENT;
	}
	else
	{
		pData->m_dhHead.m_nType = BAKCENVIROMENT;
		m_nVerNo = NEWENVIROMENT;
	}
	Send(phBuff,lLen);
	GlobalUnlock(hInitData);
	GlobalFree(hInitData);
	
	SendServerInfoData();
}

void CReadHqData::SendServerInfoData()
{
	if(IsNewNoticeText())
	{
		yyySInfoData.m_lOtherInfo |= SI_JJTEXT;
	}
	else
	{
		yyySInfoData.m_lOtherInfo &= ~SI_JJTEXT;
	}
	MakeHeadData(&yyySInfoData.m_dhHead, NULL);
	yyySInfoData.m_dhHead.m_nType = SERVERINFO;
	yyySInfoData.m_dhHead.m_nIndex = 0;
	Send(&yyySInfoData, sizeof(yyySInfoData));
	if((g_arrayDispVersion.GetSize() > 0) && (m_padAsk != NULL) && (m_nPosition == RH_SERVER))
	{
		AskData* pAsk = (AskData*)m_padAsk;
		if(pAsk->m_nType != NEWENVIROMENT)
		{
			return;
		}
		CString strText;
		if(pAsk->m_nSize > 0)
		{
 			int nSize = pAsk->m_nSize - 1;
			VersionInfo* pvInfo = (VersionInfo*)&pAsk->m_pCode[1];
			strText += "您的下列程序版本太低，需要升级：\r\n";
			CString strNewName;
			BOOL bNew = FALSE;
			for(int i = 0; i < nSize; i++)
			{
				strNewName = GetNewVersionName(pvInfo);
				if(!strNewName.IsEmpty())
				{
					strText += strNewName;
					strText += "\r\n";
					bNew = TRUE;
				}
				pvInfo++;
			}
			if(!bNew)
			{
				return;
			}
		}
		else
		{
			strText += "您的用户端程序版本太低，需要升级！\r\n";
		}
		if(g_szDownload[0] == '\0')
		{
			strText += "请到相关网站下载新程序。\r\n";
		}
		else
		{
			strText += "请到下列网址下载新程序：\r\n";
			strText += g_szDownload;
			strText += "\r\n";
		}
		SendPrompData(strText);
	}
}

BOOL CReadHqData::IsNewNoticeText()
{
	CString strNoticeName = FileQsxxName;
	int nPos = strNoticeName.ReverseFind('\\');
	BOOL bNew = FALSE;
	if(nPos > 0)
	{
		strNoticeName = strNoticeName.Left(nPos + 1);
		strNoticeName += "notice.txt";
		if(_access(strNoticeName, 0) == 0)
		{
			struct _stat stBuff;
			if(_stat(strNoticeName, &stBuff) == 0)
			{
				CTime tmNow = CTime::GetCurrentTime();
				CTime tmFile(stBuff.st_ctime);
				int nNowDay = tmNow.GetDay();
				int nFileDay = tmFile.GetDay();
				if(nNowDay != nFileDay)
				{
					remove(strNoticeName);
				}
				else
				{
					bNew = TRUE;
				}
			}
		}
	}
	return bNew;
}
void CReadHqData::MakeTraceData(AskData* pAsk)
{
	if(pAsk == NULL)
		return;
	switch(pAsk->m_nType)
	{
	  case STKTRACEDATA:
	  		MakeStkTraceData(pAsk);
	  		break;
	  case BIGTRACEDATA:      
	  		MakeBigTraceData(pAsk);
	  		break;
	}
}

void CReadHqData::MakeStkTraceData(AskData* pAsk)
{
	HANDLE hTraceData;
	unsigned char* phBuff;
	long lLen = (long)(sizeof(TraceData) - sizeof(StockTraceData));

	if(pAsk == NULL)
		return;
	int nIndex = FindIndex((CodeInfo*)pAsk->m_pCode);
	if(nIndex == -1)
		return;
	
	int nBourse = pAsk->m_pCode[0].m_cCodeType & 0xF0;
	char* ptraFile;
	switch(nBourse)
	{
		case SZBourse:
				nIndex -= biSZInfo.m_stType[0].m_nTotal;
				ptraFile = SZFileTraName;
				break;
		case SHBourse:
				nIndex -= biSHInfo.m_stType[0].m_nTotal;
				ptraFile = SHFileTraName;
				break;
	}
	if(nIndex < 0) 
		return;

	CSupperFileObj traFile;
	if(!traFile.Open(ptraFile, PF_PAGE_FILE))
	{
		return;
	}

	traFile.Seek((long)nIndex * (long)sizeof(StockTrace), FILE_BEGIN);
	StockTrace* stTrace[2];
	stTrace[0] = (StockTrace*)new BYTE[sizeof(StockTrace)];
	traFile.Read(stTrace[0],sizeof(StockTrace));
	short nTra = stTrace[0]->m_nTotal;
	if(stTrace[0]->m_lNextPoint != -1)
	{
	  stTrace[1] = (StockTrace*)new BYTE[sizeof(StockTrace)];
	  traFile.Seek(stTrace[0]->m_lNextPoint, FILE_BEGIN);
	  traFile.Read(stTrace[1],sizeof(StockTrace));
	  if(stTrace[1]->m_nTotal > 0)
	  {
		nTra += stTrace[1]->m_nTotal;
	  }
	}
	else
	  stTrace[1] = NULL;
	traFile.Close();
	long lTra = (long)nTra * (long)sizeof(StockTraceData);
	                 
	hTraceData = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT,lLen+lTra);
	phBuff = (unsigned char*)GlobalLock(hTraceData);
	
	TraceData  _huge * pData = (TraceData _huge *)phBuff;
	MakeHeadData(&pData->m_dhHead, pAsk);
	pData->m_nSize = nTra;
	_hmemcpy(pData->m_traData,(const void _huge*)stTrace[0]->m_stData,
	        stTrace[0]->m_nTotal*sizeof(StockTraceData));
	delete[] (BYTE*)stTrace[0];
	if(stTrace[1] != NULL)
	{
	  if(stTrace[1]->m_nTotal > 0)
	  {
		 _hmemcpy(&pData->m_traData[1000],(const void _huge*)stTrace[1]->m_stData,
	         stTrace[1]->m_nTotal*sizeof(StockTraceData));
	  }
	  delete[] (BYTE*)stTrace[1];
 	}
	Send(phBuff,lLen+lTra);
	GlobalUnlock(hTraceData);
	GlobalFree(hTraceData);
}

void CReadHqData::MakeBigTraceData(	AskData* pAsk)
{
	HANDLE hBTData;
	unsigned char* phBuff;
	long lLen = (long)(sizeof(BigTraceData) - sizeof(StockNewTolRiseData));

	if(pAsk == NULL)
		return;
	int nIndex = FindIndex((CodeInfo*)pAsk->m_pCode);
	if(nIndex == -1)
		return;
	
	int nBourse = pAsk->m_pCode[0].m_cCodeType & 0xF0;
	char* phisFile;
	switch(nBourse)
	{
		case SZBourse:
 				phisFile = SZFileHisName;
				break;
		case SHBourse:
 				phisFile = SHFileHisName;
				break;
	}

	CSupperFileObj hisFile;
	if(!hisFile.Open(phisFile, PF_PAGE_FILE))
	{
		return;
	}
	long lTotal = (long)GetBourseTotalTime(pAsk->m_pCode[0].m_cCodeType) + 1;
	hisFile.Seek(lTotal*(long)nIndex*(long)sizeof(StockHistoryData), FILE_BEGIN);
	StockHistoryData* stHis;
	int nTime = GetTime(pAsk->m_pCode[0].m_cCodeType) + 1;
	stHis = new StockHistoryData[nTime];
	hisFile.Read(stHis,sizeof(StockHistoryData)*nTime);
	hisFile.Close();
	long lHis = (long)nTime * (long)sizeof(StockNewTolRiseData);
	hBTData = GlobalAlloc(GMEM_MOVEABLE,lLen+lHis);
	phBuff = (unsigned char*)GlobalLock(hBTData);
	
	BigTraceData  * pData = (BigTraceData  *)phBuff;
	MakeHeadData(&pData->m_dhHead, pAsk);
	pData->m_nSize = nTime;
	StockNewTolRiseData* psnData = (StockNewTolRiseData*)pData->m_ntrData;
 	for(int i=0; i < nTime; i++)
	{
		psnData[i].m_lNewPrice  = stHis[i].m_lNewPrice;
		psnData[i].m_lTotal     = stHis[i].m_lTotal;
		psnData[i].m_fAvgPrice  = stHis[i].m_fAvgPrice;
		psnData[i].m_nRiseCount = stHis[i].m_nRiseCount;
		psnData[i].m_nFallCount = stHis[i].m_nFallCount;
	}

	Send(phBuff,lLen+lHis);
	delete[] stHis;
	GlobalUnlock(hBTData);
	GlobalFree(hBTData);
}

void CReadHqData::MakeNowData(AskData* pAsk)
{
	HANDLE hNowData;
	unsigned char  * phBuff;
	long lLen = (long)(sizeof(NowData) - sizeof(SendNowData));

	if(pAsk == NULL)
		return;

	if(pAsk->m_nSize <= 0)
		return;
	long lNow = (long)pAsk->m_nSize * (long)sizeof(SendNowData);
	hNowData = GlobalAlloc(GMEM_MOVEABLE,lLen+lNow);
	phBuff = (unsigned char   *)GlobalLock(hNowData);
	
	NowData  * pData = (NowData  *)phBuff;
	MakeHeadData(&pData->m_dhHead, pAsk);
    pData->m_nSize = pAsk->m_nSize;

	CodeInfo* pciInfo = (CodeInfo*)pAsk->m_pCode;
	FileNowData _huge *     pfNowData;
	StockOtherData  *  pOthers;
	SendNowData  *	   psNowData = pData->m_pnowData;
		
	int nOldBourse = 0,nNewBourse;
	int nIndex;
	for(int i=0; i < pAsk->m_nSize; i++)
	{
	 	nNewBourse = pciInfo->m_cCodeType & 0xF0;
		if(nOldBourse != nNewBourse)
		{
			nOldBourse = nNewBourse;
			switch(nOldBourse)
			{
				case SZBourse:
					pfNowData = (FileNowData _huge *)m_phNewBuffSZ;
					pOthers   = (StockOtherData  *)m_phOtherBuffSZ;
					break;
				case SHBourse:
					pfNowData = (FileNowData _huge *)m_phNewBuffSH;
					pOthers   = (StockOtherData  *)m_phOtherBuffSH;
					break;
			}
		}
		nIndex = FindIndex(pciInfo);
		if(nIndex == -1)
			return;
		psNowData->m_nIndex = i;
		psNowData->m_lCurrent = pOthers[nIndex].m_lCurrent;
		_hmemcpy(&psNowData->m_nowData, &pfNowData[nIndex].m_stStockData,
				sizeof(StockNowData));
		pciInfo++;
		psNowData++;		
	}
	
	Send(phBuff,lLen+lNow);
	GlobalUnlock(hNowData);
	GlobalFree(hNowData);

}

void CReadHqData::MakeHisTraNowData(AskData* pAsk)
{
	if(pAsk == NULL)
		return;
 	switch(pAsk->m_nType)
	{
		case HISDATA:
			MakeNewTolData(pAsk);
			break;
		case BUYSELLDATA:
			MakeBuySellData(pAsk);
			break;
		case HISBUYSELLDATA:
			MakeNewBuySellData(pAsk);
			break;
	}
}
void CReadHqData::MakeNewTolData(AskData* pAsk)
{
	HANDLE hHTNData;
	unsigned char  * phBuff;
	long lLen = (long)(sizeof(HisTraNowData) - sizeof(StockNewTolData));

	if(pAsk == NULL)
		return;
 	int nHisIndex = FindIndex((CodeInfo*)pAsk->m_pCode);
	if(nHisIndex == -1)
		return;
	
	int nBourse = pAsk->m_pCode[0].m_cCodeType & 0xF0;
	char* ptraFile;
	char* phisFile;
	FileNowData  *     pfNowData;
	StockOtherData  *  pOthers;
	int nTraIndex;
	switch(nBourse)
	{
		case SZBourse:
				nTraIndex = nHisIndex - biSZInfo.m_stType[0].m_nTotal;
				ptraFile = SZFileTraName;
				phisFile = SZFileHisName;
				pfNowData = (FileNowData  *)m_phNewBuffSZ;
				pOthers   = (StockOtherData  *)m_phOtherBuffSZ;
				break;
		case SHBourse:
				nTraIndex = nHisIndex - biSHInfo.m_stType[0].m_nTotal;
				ptraFile = SHFileTraName;
				phisFile = SHFileHisName;
				pfNowData = (FileNowData  *)m_phNewBuffSH;
				pOthers   = (StockOtherData  *)m_phOtherBuffSH;
				break;
	}
	if(nTraIndex < 0)
		return;
	ASSERT(nTraIndex >= 0);
	pfNowData += nHisIndex;
	pOthers   += nHisIndex;

	StockTraceData stTraceData[11];
	if(ReadTraceData11(ptraFile, nTraIndex, stTraceData) < 0)
		return;
	
	int nHis = GetTime(pAsk->m_pCode[0].m_cCodeType) + 1;
	long lHis = (long)nHis*(long)sizeof(StockNewTolData);
		
	hHTNData = GlobalAlloc(GMEM_MOVEABLE,lLen+lHis);
	phBuff = (unsigned char*)GlobalLock(hHTNData);
	
	HisTraNowData* pData = (HisTraNowData*)phBuff;
	MakeHeadData(&pData->m_dhHead, pAsk);
    pData->m_nHisLen = nHis;
    _hmemcpy(pData->m_traData, stTraceData,sizeof(StockTraceData)*11);
    _hmemcpy(&pData->m_othData, pOthers,sizeof(StockOtherData));
    _hmemcpy(&pData->m_nowData, &pfNowData->m_stStockData, sizeof(StockNowData));
	
	if(nHis != 0)
	{
		CSupperFileObj hisFile;
		if(!hisFile.Open(phisFile, PF_PAGE_FILE))
		{
			return;
		}
		StockHistoryData*  pHisData = (StockHistoryData*)new BYTE[nHis*sizeof(StockHistoryData)];

		long lTotal = GetBourseTotalTime(pAsk->m_pCode[0].m_cCodeType) + 1;
		hisFile.Seek(lTotal*(long)nHisIndex*(long)sizeof(StockHistoryData), FILE_BEGIN);
		hisFile.Read(pHisData,sizeof(StockHistoryData)*nHis);
		hisFile.Close();
		StockNewTolData* pNewTol = (StockNewTolData*)pData->m_pHisData;
		for(int i=0; i < nHis; i++)
		{
			pNewTol[i].m_lNewPrice = pHisData[i].m_lNewPrice;	
			pNewTol[i].m_lTotal    = pHisData[i].m_lTotal;	
		}
		delete[] (BYTE*)pHisData;
	}
	
	Send(phBuff,lLen+lHis);
	GlobalUnlock(hHTNData);
	GlobalFree(hHTNData);
}

void CReadHqData::MakeBuySellData(AskData* pAsk)
{
	HANDLE hHTNData;
	unsigned char  * phBuff;
	long lLen = (long)(sizeof(BuySellData) - sizeof(StockBuySellData));

	if(pAsk == NULL)
		return;

 	int nHisIndex = FindIndex((CodeInfo*)pAsk->m_pCode);
	if(nHisIndex == -1)
		return;
	
	int nBourse = pAsk->m_pCode[0].m_cCodeType & 0xF0;
 	char* phisFile;
	switch(nBourse)
	{
		case SZBourse:
				phisFile = SZFileHisName;
 				break;
		case SHBourse:
 				phisFile = SHFileHisName;
 				break;
	}
 
	int nHis = GetTime(pAsk->m_pCode[0].m_cCodeType) + 1;
	long lHis = (long)nHis*(long)sizeof(StockBuySellData);
		
	hHTNData = GlobalAlloc(GMEM_MOVEABLE,lLen+lHis);
	phBuff = (unsigned char*)GlobalLock(hHTNData);
	
	BuySellData* pData = (BuySellData*)phBuff;
	MakeHeadData(&pData->m_dhHead, pAsk);
    pData->m_nHisLen = nHis;
 	if(nHis != 0)
	{
		CSupperFileObj hisFile;
		if(!hisFile.Open(phisFile, PF_PAGE_FILE))
		{
			return;
		}
		StockHistoryData*  pHisData = (StockHistoryData*)new BYTE[nHis*sizeof(StockHistoryData)];

		long lTotal = GetBourseTotalTime(pAsk->m_pCode[0].m_cCodeType) + 1;
		hisFile.Seek(lTotal*(long)nHisIndex*(long)sizeof(StockHistoryData), FILE_BEGIN);
		hisFile.Read(pHisData,sizeof(StockHistoryData)*nHis);
		hisFile.Close();
		StockBuySellData* pBuySell = (StockBuySellData*)pData->m_pHisData;
		for(int i=0; i < nHis; i++)
		{
			pBuySell[i].m_lBuyCount  = pHisData[i].m_lBuyCount;	
			pBuySell[i].m_lSellCount = pHisData[i].m_lSellCount;	
		}
		delete[] (BYTE*)pHisData;
	}
	
	Send(phBuff,lLen+lHis);
	GlobalUnlock(hHTNData);
	GlobalFree(hHTNData);
}

void CReadHqData::MakeNewBuySellData(AskData* pAsk)
{
	HANDLE hHTNData;
	unsigned char  * phBuff;
	long lLen = (long)(sizeof(NewBuySellData) - sizeof(StockNewBuySellData));

	if(pAsk == NULL)
		return;
 
 	int nHisIndex = FindIndex((CodeInfo*)pAsk->m_pCode);
	if(nHisIndex == -1)
		return;
	
	int nBourse = pAsk->m_pCode[0].m_cCodeType & 0xF0;
	char* ptraFile;
	char* phisFile;
	FileNowData  *     pfNowData;
	StockOtherData  *  pOthers;
	int nTraIndex;
	switch(nBourse)
	{
		case SZBourse:
				nTraIndex = nHisIndex - biSZInfo.m_stType[0].m_nTotal;
				ptraFile = SZFileTraName;
				phisFile = SZFileHisName;
				pfNowData = (FileNowData  *)m_phNewBuffSZ;
				pOthers   = (StockOtherData  *)m_phOtherBuffSZ;
				break;
		case SHBourse:
				nTraIndex = nHisIndex - biSHInfo.m_stType[0].m_nTotal;
				ptraFile = SHFileTraName;
				phisFile = SHFileHisName;
				pfNowData = (FileNowData  *)m_phNewBuffSH;
				pOthers   = (StockOtherData  *)m_phOtherBuffSH;
				break;
	}
	if(nTraIndex < 0)
		return;
	ASSERT(nTraIndex >= 0);
	pfNowData += nHisIndex;
	pOthers   += nHisIndex;

	StockTraceData stTraceData[11];
	if(ReadTraceData11(ptraFile, nTraIndex, stTraceData) < 0)
		return;
	
	int nHis = GetTime(pAsk->m_pCode[0].m_cCodeType) + 1;
	long lHis = (long)nHis*(long)sizeof(StockHistoryData);
		
	hHTNData = GlobalAlloc(GMEM_MOVEABLE,lLen+lHis);
	phBuff = (unsigned char*)GlobalLock(hHTNData);
	
	HisTraNowData* pData = (HisTraNowData*)phBuff;
	MakeHeadData(&pData->m_dhHead, pAsk);
    pData->m_nHisLen = nHis;
    _hmemcpy(pData->m_traData, stTraceData,sizeof(StockTraceData)*11);
    _hmemcpy(&pData->m_othData, pOthers,sizeof(StockOtherData));
    _hmemcpy(&pData->m_nowData, &pfNowData->m_stStockData, sizeof(StockNowData));
	
 	if(nHis != 0)
	{
		CSupperFileObj hisFile;
		if(!hisFile.Open(phisFile, PF_PAGE_FILE))
		{
			return;
		}

		StockHistoryData*  pHisData = (StockHistoryData*)new BYTE[nHis*sizeof(StockHistoryData)];
		long lTotal = GetBourseTotalTime(pAsk->m_pCode[0].m_cCodeType) + 1;
		hisFile.Seek(lTotal*(long)nHisIndex*(long)sizeof(StockHistoryData),FILE_BEGIN);
		hisFile.Read(pHisData,sizeof(StockHistoryData)*nHis);
		hisFile.Close();
		StockNewBuySellData* pNewBuySell = (StockNewBuySellData*)pData->m_pHisData;
		for(int i=0; i < nHis; i++)
		{
			pNewBuySell[i].m_lNewPrice  = pHisData[i].m_lNewPrice;	
			pNewBuySell[i].m_lTotal     = pHisData[i].m_lTotal;	
			pNewBuySell[i].m_lBuyCount  = pHisData[i].m_lBuyCount;	
			pNewBuySell[i].m_lSellCount = pHisData[i].m_lSellCount;	
		}
		delete[] (BYTE*)pHisData;
	}
	
	Send(phBuff,lLen+lHis);
	GlobalUnlock(hHTNData);
	GlobalFree(hHTNData);
}

void CReadHqData::MakeMultiStockHisData(AskData* pAsk)
{
	HANDLE hHTNData;
	unsigned char  * phBuff;
	long lLen = (long)(sizeof(MultiStockHisData) - sizeof(StockNewTolData));

	if(pAsk == NULL)
		return;
	if(pAsk->m_nSize <= 0)
		return;

	char* phisFile;
	FileNowData  *     pfNowData;
	StockOtherData  *  pOthers;
	int nHisIndex;
	int nBourse;
	
	CSupperFileObj hisFile;
	for(int i = 0; i < pAsk->m_nSize; i++)
	{
		nBourse = pAsk->m_pCode[i].m_cCodeType & 0xF0;
 		nHisIndex = FindIndex((CodeInfo*)&pAsk->m_pCode[i]);
		if(nHisIndex == -1)
			continue;
		switch(nBourse)
		{
			case SZBourse:
				phisFile = SZFileHisName;
				pfNowData = (FileNowData  *)m_phNewBuffSZ;
				pOthers   = (StockOtherData  *)m_phOtherBuffSZ;
				break;
			case SHBourse:
				phisFile = SHFileHisName;
				pfNowData = (FileNowData  *)m_phNewBuffSH;
				pOthers   = (StockOtherData  *)m_phOtherBuffSH;
				break;
		}
		pfNowData += nHisIndex;
		pOthers   += nHisIndex;

		int nHis = GetTime(pAsk->m_pCode[0].m_cCodeType) + 1;
		long lHis = (long)nHis*(long)sizeof(StockNewTolData);
		
		hHTNData = GlobalAlloc(GMEM_MOVEABLE,lLen+lHis);
		phBuff = (unsigned char*)GlobalLock(hHTNData);
	
		MultiStockHisData* pData = (MultiStockHisData*)phBuff;
		MakeHeadData(&pData->m_dhHead, pAsk);
		pData->m_nHisLen = nHis;
		pData->m_nIndex  = i;
		_hmemcpy(&pData->m_othData, pOthers,sizeof(StockOtherData));
		_hmemcpy(&pData->m_nowData, &pfNowData->m_stStockData, sizeof(StockNowData));
	
		if(nHis != 0)
		{
			if(!hisFile.Open(phisFile, PF_PAGE_FILE))
			{
				GlobalUnlock(hHTNData);
				GlobalFree(hHTNData);
				continue;
			}
			StockHistoryData*  pHisData = (StockHistoryData*)new BYTE[nHis*sizeof(StockHistoryData)];

			long lTotal = GetBourseTotalTime(pAsk->m_pCode[0].m_cCodeType) + 1;
			hisFile.Seek(lTotal*(long)nHisIndex*(long)sizeof(StockHistoryData), FILE_BEGIN);
			hisFile.Read(pHisData,sizeof(StockHistoryData)*nHis);
			hisFile.Close();
			StockNewTolData* pNewTol = (StockNewTolData*)pData->m_pHisData;
			for(int j=0; j < nHis; j++)
			{
				pNewTol[j].m_lNewPrice = pHisData[j].m_lNewPrice;	
				pNewTol[j].m_lTotal    = pHisData[j].m_lTotal;	
			}
			delete[] (BYTE*)pHisData;
		}
	
		Send(phBuff,lLen+lHis);
		GlobalUnlock(hHTNData);
		GlobalFree(hHTNData);
	}
}

void CReadHqData::MakeEverytimeData()
{
/*
	if (m_bGetReplyData)
	{
		return;
	}
*/
#ifdef _WIN32	
	CSingleLock lock(&m_AccessDataMutex);
	lock.Lock();
#endif	
	if(bStockInfoFlag)
	{
		if(m_padAsk != NULL)
			delete[] m_padAsk;
		m_padAsk = new unsigned char[sizeof(AskData)];
 		AskData* pAsk = (AskData*)m_padAsk;
		pAsk->m_nType = NEWENVIROMENT;
		pAsk->m_nIndex = -1;
		pAsk->m_nSize = 0;
		//bStockInfoFlag = FALSE;
		MakeInitData(pAsk);
	
		#ifdef _WIN32
			lock.Unlock();
		#endif	
		return;
	}
	if(m_padAsk == NULL)
	{
		#ifdef _WIN32
			lock.Unlock();
		#endif	
		return;
	}
	HANDLE hEveryData;
	unsigned char  * phBuff;

	if(bSendNoticeText && (szNoticeText != NULL))
	{
		SendPrompData((const char*)szNoticeText);
		#ifdef _WIN32
			lock.Unlock();
		#endif	
		return;
	}
	
	AskData* pAsk = (AskData*)m_padAsk;
 	int nSize = 1;
	if(pAsk->m_nSize >= 0)
		nSize = pAsk->m_nSize;
	
	CodeInfo* pciInfo = (CodeInfo*)pAsk->m_pCode;
	int* pChanged = NULL;
	if(nSize != 0)
	{
		pChanged = new int[nSize];
		memset(pChanged,0,sizeof(int)*nSize);
	} 

	int nTotal = 0;
	for(int i=0; i < nSize; i++)
	{
		pChanged[i] = FindIndex(pciInfo);
		if(pChanged[i] != -1)
		{
			switch(pciInfo->m_cCodeType & 0xF0)
			{
			case SZBourse:
				if(!m_pNowChangeFlagSZ[pChanged[i]])
					pChanged[i] = -1;
				else
				{
					nTotal++;
					//m_pNowChangeFlagSZ[pChanged[i]] = 0;
				}
				break;
			case SHBourse:
				if(!m_pNowChangeFlagSH[pChanged[i]])
					pChanged[i] = -1;
				else
				{
					nTotal++;
					//m_pNowChangeFlagSH[pChanged[i]] = 0;
				}
				break;
			}
		}
		pciInfo++;
	}
	if(nTotal == 0 &&
		m_pNowChangeFlagSZ[0] == 0 && m_pNowChangeFlagSH[0] == 0 &&
		m_pNowChangeFlagSZ[m_nSZIndex] == 0 && m_pNowChangeFlagSH[m_nSHIndex] == 0 &&
	    m_pNowChangeFlagSH[8] == 0)
	{
 		if(pChanged != NULL)
			delete[] pChanged;
		
		#ifdef _WIN32
			lock.Unlock();
		#endif	
		return;
	}
	
	long lLen = (long)(sizeof(EverytimeData) - sizeof(StockData));
	long lEvery = (long)sizeof(StockData)*(long)nTotal;
	hEveryData = GlobalAlloc(GMEM_MOVEABLE,lLen+lEvery);
	phBuff = (unsigned char*)GlobalLock(hEveryData);
	
	EverytimeData* pData = (EverytimeData*)phBuff;
	MakeHeadData(&pData->m_dhHead, pAsk);
	pData->m_dhHead.m_nType  = EVERYTIMEDATA;
	//pData->m_dhHead.m_nIndex = -1;
	pData->m_nSize = nTotal;

 	if(nTotal != 0)
	{
		pciInfo = (CodeInfo*)pAsk->m_pCode;
		StockData* psdData = (StockData*)pData->m_pstData;
		
		StockOtherData*	pothData;
		FileNowData*	pnowData;
		int nNewBourse, nOldBourse = 0;
		for(int i=0; i < nSize; i++)
		{
			if(pChanged[i] == -1)
			{
				pciInfo++;
				continue;
			}	
			nNewBourse = pciInfo->m_cCodeType & 0xF0;
			if(nOldBourse != nNewBourse)
			{
				nOldBourse = nNewBourse;
				switch(nOldBourse)
				{
					case SZBourse:
						pnowData = (FileNowData*)m_phNewBuffSZ;
						pothData = (StockOtherData*)m_phOtherBuffSZ;
						break;
					case SHBourse:
						pnowData = (FileNowData*)m_phNewBuffSH;
						pothData = (StockOtherData*)m_phOtherBuffSH;
 						break;
				}
			}
			psdData->m_nIndex = i;
			_hmemcpy(&psdData->m_othData,&pothData[pChanged[i]],
				   sizeof(StockOtherData));
			_hmemcpy(&psdData->m_nowData,&pnowData[pChanged[i]].m_stStockData,
				   sizeof(StockNowData));
			pciInfo++;
			psdData++;
		}
	}
	Send(phBuff,lLen+lEvery);

	if(pChanged != NULL)
		delete[] pChanged;
	GlobalUnlock(hEveryData);
	GlobalFree(hEveryData);

#ifdef _WIN32
	lock.Unlock();
#endif	
	
}

void CReadHqData::MakeNowDataChanged(FileNowData* pNowData, StockOtherData* pOther)
{
#ifdef _WIN32	
	CSingleLock lock(&m_AccessDataMutex);
	lock.Lock();
#endif	
	if(m_padAsk == NULL)
	{
		#ifdef _WIN32
			lock.Unlock();
		#endif	
		return;
	}
	HANDLE hEveryData;
	unsigned char  * phBuff;

	AskData* pAsk = (AskData*)m_padAsk;
 	int nSize = 1;
	if(pAsk->m_nSize >= 0)
		nSize = pAsk->m_nSize;
	
	CodeInfo* pciInfo = (CodeInfo*)pAsk->m_pCode;
	for(int i=0; i < nSize; i++)
	{
		if(memcmp(&pciInfo[i], &pNowData->m_stStockInfo.m_ciStockCode, sizeof(CodeInfo)) == 0)
		{
			break;
		}
	}
	if((i >= nSize) && 
		((pNowData->m_stStockInfo.m_ciStockCode.m_cCodeType & 0xF0) != SC_Index))
	{
		#ifdef _WIN32
			lock.Unlock();
		#endif	
		return;
	}
	
	int nTotal = 0;
	if(i < nSize)
	{
		nTotal = 1;
	}
	long lLen = (long)(sizeof(EverytimeData) - sizeof(StockData));
	long lEvery = (long)sizeof(StockData)*(long)nTotal;
	hEveryData = GlobalAlloc(GMEM_MOVEABLE,lLen+lEvery);
	phBuff = (unsigned char*)GlobalLock(hEveryData);
	
	EverytimeData* pData = (EverytimeData*)phBuff;
	MakeHeadData(&pData->m_dhHead, pAsk);
	pData->m_dhHead.m_nType  = EVERYTIMEDATA;
//	pData->m_dhHead.m_nIndex = 0;
	pData->m_nSize = nTotal;

 	if(nTotal != 0)
	{
		StockData* psdData = (StockData*)pData->m_pstData;
		psdData->m_nIndex = i;
		_hmemcpy(&psdData->m_othData, pOther, sizeof(StockOtherData));
		_hmemcpy(&psdData->m_nowData, &pNowData->m_stStockData, sizeof(StockNowData));
	}
	Send(phBuff,lLen+lEvery);

	GlobalUnlock(hEveryData);
	GlobalFree(hEveryData);

#ifdef _WIN32
	lock.Unlock();
#endif	
	
}

void CReadHqData::MakeBigData(AskData* pAsk)
{
	if(pAsk == NULL)
		return;
	if(pAsk->m_nSize != 1)
		return;
	
	unsigned char* pcAsk = new unsigned char[sizeof(CodeInfo)*4+sizeof(short)*3];
 	_hmemcpy(pcAsk, pAsk,sizeof(AskData));
	if(m_padAsk != NULL)
		delete[] m_padAsk;
	m_padAsk = pcAsk;
	pAsk = (AskData*)m_padAsk;

	pAsk->m_nSize = 4;
	
	int nHisIndex = FindIndex((CodeInfo*)pAsk->m_pCode);
	//ASSERT(nHisIndex != -1);
	if(nHisIndex == -1)
	  return;
	
	int nBourse = pAsk->m_pCode[0].m_cCodeType & 0xF0;
	char* phisFile;
	FileNowData*   pfNowData;
 	int nNowIndex;
	switch(nBourse)
	{
		case SZBourse:
 				phisFile = SZFileHisName;
				pfNowData = (FileNowData*)m_phNewBuffSZ;
 				if(m_nVerNo == ENVIROMENT)
				{
					_hmemcpy(&pAsk->m_pCode[0],
						&pfNowData[0].m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
 					_hmemcpy(&pAsk->m_pCode[1],
						&pfNowData[1].m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
 					_hmemcpy(&pAsk->m_pCode[2],
						&pfNowData[2].m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
					nNowIndex = 0;
					pAsk->m_nSize = 3;
				}
				else
				{
 					_hmemcpy(&pAsk->m_pCode[1],
						&pfNowData[m_nSZIndex].m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
 					_hmemcpy(&pAsk->m_pCode[2],
						&pfNowData[1].m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
 					_hmemcpy(&pAsk->m_pCode[3],
						&pfNowData[2].m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
					nNowIndex = m_nSZIndex;
				}
				break;
		case SHBourse:
 				phisFile = SHFileHisName;
				pfNowData = (FileNowData  *)m_phNewBuffSH;
 				if(m_nVerNo == ENVIROMENT)
				{
					_hmemcpy(&pAsk->m_pCode[0],
						&pfNowData[0].m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
 	 				_hmemcpy(&pAsk->m_pCode[1],
						&pfNowData[1].m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
 					_hmemcpy(&pAsk->m_pCode[2],
						&pfNowData[2].m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
					_hmemcpy(&pAsk->m_pCode[3],
						&pfNowData[8].m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
 	 				pAsk->m_nSize = 4;
					nNowIndex = 8;
				}
				else
				{
					_hmemcpy(&pAsk->m_pCode[1],
						&pfNowData[m_nSHIndex].m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
 	 				_hmemcpy(&pAsk->m_pCode[2],
						&pfNowData[1].m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
 					_hmemcpy(&pAsk->m_pCode[3],
						&pfNowData[2].m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
					nNowIndex = m_nSHIndex;
				}
				break;
	}
 	int nHis = GetTime(pAsk->m_pCode[0].m_cCodeType) + 1;
	long lHis = (long)nHis*(long)sizeof(StockNewBuySellData);
		
	HANDLE hBigData;
	unsigned char  * phBuff;
	long lLen = (long)(sizeof(BigData) - sizeof(StockNewTolData));

	hBigData = GlobalAlloc(GMEM_MOVEABLE,lLen+lHis);
	phBuff = (unsigned char*)GlobalLock(hBigData);
	
	BigData* pData = (BigData*)phBuff;
	MakeHeadData(&pData->m_dhHead, pAsk);
    pData->m_lANewPrice = pfNowData[1].m_stStockData.m_lNewPrice;
    pData->m_lBNewPrice = pfNowData[2].m_stStockData.m_lNewPrice;
    _hmemcpy(&pData->m_indData,
           &pfNowData[nNowIndex].m_stStockData,sizeof(StockNowData));
	
	pData->m_nHisLen = nHis;
	
	if(nHis != 0)
	{
		CSupperFileObj hisFile;
		if(!hisFile.Open(phisFile, PF_PAGE_FILE))
		{
			return;
		}
		StockHistoryData*  pHisData = (StockHistoryData*)new BYTE[nHis*sizeof(StockHistoryData)];
		long lTotal = GetBourseTotalTime(pAsk->m_pCode[0].m_cCodeType) + 1;
		hisFile.Seek(lTotal*(long)nHisIndex*(long)sizeof(StockHistoryData),SEEK_SET);
		hisFile.Read(pHisData,sizeof(StockHistoryData)*nHis);
		hisFile.Close();
		switch(pAsk->m_nType)
		{
			case BIGDATA:
			{
				StockNewTolData* pNewTol = (StockNewTolData*)pData->m_pHisData;
				for(int i=0; i < nHis; i++)
				{
					pNewTol[i].m_lNewPrice = pHisData[i].m_lNewPrice;	
					pNewTol[i].m_lTotal    = pHisData[i].m_lTotal;	
				}
				lHis = (long)nHis*(long)sizeof(StockNewTolData);
				break;
			}
			case BIGDUOKONG:
			{

				StockLeadData* pNewTol = (StockLeadData*)pData->m_pHisData;
				for(int i=0; i < nHis; i++)
				{
					pNewTol[i].m_lNewPrice = pHisData[i].m_lNewPrice;	
					pNewTol[i].m_lTotal    = pHisData[i].m_lTotal;	
					pNewTol[i].m_nLead      = pHisData[i].m_nLead;	
					pNewTol[i].m_nRiseTrend      = pHisData[i].m_nRiseTrend;	
					pNewTol[i].m_nFallTrend      = pHisData[i].m_nFallTrend;	
				}
				lHis = (long)nHis*(long)sizeof(StockLeadData);
				break;
			}
			case BIGDATAADL:
			{
				StockNewTolADLData* pNewTol = (StockNewTolADLData*)pData->m_pHisData;
				for(int i=0; i < nHis; i++)
				{
					pNewTol[i].m_lNewPrice = pHisData[i].m_lNewPrice;	
					pNewTol[i].m_lTotal    = pHisData[i].m_lTotal;	
					pNewTol[i].m_lADL      = pHisData[i].m_lADL;	
				}
				lHis = (long)nHis*(long)sizeof(StockNewTolADLData);
				break;
			}
			case BIGBUYSELL:
			{
				StockNewBuySellData* pNewTol = (StockNewBuySellData*)pData->m_pHisData;
				for(int i=0; i < nHis; i++)
				{
					pNewTol[i].m_lNewPrice  = pHisData[i].m_lNewPrice;	
					pNewTol[i].m_lTotal     = pHisData[i].m_lTotal;	
					pNewTol[i].m_lBuyCount  = pHisData[i].m_lBuyCount;	
					pNewTol[i].m_lSellCount = pHisData[i].m_lSellCount;	
				}
				lHis = (long)nHis*(long)sizeof(StockNewBuySellData);
				break;
			}
			default:
			{
				delete[] (BYTE*)pHisData;
				GlobalUnlock(hBigData);
				GlobalFree(hBigData);
			}
		}
		delete[] (BYTE*)pHisData;
	}
	
	Send(phBuff,lLen+lHis);
	GlobalUnlock(hBigData);
	GlobalFree(hBigData);
}

void CReadHqData::MakeLeadData(AskData* pAsk)
{
	HANDLE hLeadData;
	unsigned char  * phBuff;
	long lLen = (long)(sizeof(LeadData) - sizeof(StockLeadData));

	if(pAsk == NULL)
	  return;
	if(pAsk->m_nSize != 1)
	  return;
	
 	int nHisIndex = FindIndex((CodeInfo*)pAsk->m_pCode);
	if(nHisIndex == -1)
		return;
	
	int nBourse = pAsk->m_pCode[0].m_cCodeType & 0xF0;
	char* phisFile;
	FileNowData*   pfNowData;
  	switch(nBourse)
	{
		case SZBourse:
 				phisFile = SZFileHisName;
				pfNowData = (FileNowData*)m_phNewBuffSZ;
  				break;
		case SHBourse:
 				phisFile = SHFileHisName;
				pfNowData = (FileNowData*)m_phNewBuffSH;
  				break;
	}

	int nHis = GetTime(pAsk->m_pCode[0].m_cCodeType) + 1;
	long lHis = (long)nHis*(long)sizeof(StockLeadData);
		
	hLeadData = GlobalAlloc(GMEM_MOVEABLE,lLen+lHis);
	phBuff = (unsigned char*)GlobalLock(hLeadData);
	
	LeadData* pData = (LeadData*)phBuff;
	MakeHeadData(&pData->m_dhHead, pAsk);
    _hmemcpy(&pData->m_indData,
           &pfNowData->m_stStockData,sizeof(StockNowData));
	
	pData->m_nHisLen = nHis;
	
	if(nHis != 0)
	{
		CSupperFileObj hisFile;
		if(!hisFile.Open(phisFile, PF_PAGE_FILE))
		{
			return;
		}
		StockHistoryData*  pHisData = (StockHistoryData*)new BYTE[nHis*sizeof(StockHistoryData)];
		long lTotal = GetBourseTotalTime(pAsk->m_pCode[0].m_cCodeType) + 1;
		hisFile.Seek(lTotal*(long)nHisIndex*(long)sizeof(StockHistoryData),SEEK_SET);
		hisFile.Read(pHisData,sizeof(StockHistoryData)*nHis);
		hisFile.Close();
		StockLeadData* pLead = (StockLeadData*)pData->m_pHisData;
		for(int i=0; i < nHis; i++)
		{
			pLead[i].m_lNewPrice	= pHisData[i].m_lNewPrice;	
			pLead[i].m_lTotal		= pHisData[i].m_lTotal;	
			pLead[i].m_nLead		= pHisData[i].m_nLead;	
			pLead[i].m_nRiseTrend	= pHisData[i].m_nRiseTrend;	
			pLead[i].m_nFallTrend	= pHisData[i].m_nFallTrend;	
		}
	
		delete[] (BYTE*)pHisData;
	}
	
	Send(phBuff,lLen+lHis);
	GlobalUnlock(hLeadData);
	GlobalFree(hLeadData);
}

void CReadHqData::MakeReportData(AskData* pCurAsk)
{
	HANDLE hRptData;
	unsigned char  * phBuff;
	long lLen = (long)(sizeof(ReportData) - sizeof(SendReportData));

	ResetCodeList(pCurAsk);
	if(m_padAsk == NULL)
	  return;
	AskData* pAsk = (AskData*)m_padAsk;
	if(pAsk->m_nType == REPORTTOTAL)
	{
		MakeReportTotalData(pAsk);
		return;
	}

	short* pRange = (short*)pAsk->m_pCode[0].m_cCode;
	if((pRange[0] < 0) || (pRange[1] <= 0))
	 {
	    pAsk->m_nSize = 0;
		return;
     }

	CodeInfo* pciInfo = (CodeInfo*)pAsk->m_pCode;
	FileNowData*     pfNowData;
	StockOtherData*  pOthers;
	BourseInfo*		 biInfo;
		
	int nBourse = pciInfo->m_cCodeType & 0xF0;
	switch(nBourse)
	{
		case SZBourse:
			pfNowData = (FileNowData  *)m_phNewBuffSZ;
			pOthers   = (StockOtherData  *)m_phOtherBuffSZ;
			biInfo	  = &biSZInfo;
			break;
		case SHBourse:
			pfNowData = (FileNowData  *)m_phNewBuffSH;
			pOthers   = (StockOtherData  *)m_phOtherBuffSH;
			biInfo	  = &biSHInfo;
			break;
	}
	int nType = pciInfo->m_cCodeType & 0x0F;
	short nFirst = biInfo->m_stType[nType].m_nOffset;
	short nTotal = biInfo->m_stType[nType].m_nTotal;

	short nBegin = pRange[0];
	short nEnd   = pRange[0] + pRange[1];
	if(nBegin >= nTotal)
	  {
	     pAsk->m_nSize = 0;
		 return;
	  }  
	if(nEnd > nTotal)
	   nEnd = nTotal;
	pAsk->m_nSize = nEnd - nBegin;
	long* plResult = new long[nTotal];
	memset(plResult,0,sizeof(long)*nTotal);
	
	int nLen = pAsk->m_nSize*sizeof(CodeInfo) + sizeof(short)*3;
	unsigned char* pcAsk = new unsigned char[nLen];
	memset(pcAsk,'\0',nLen);
	_hmemcpy(pcAsk,pAsk,sizeof(AskData));
	delete[] m_padAsk;
	m_padAsk = pcAsk;
	pAsk = (AskData*)m_padAsk;
	pciInfo = (CodeInfo*)pAsk->m_pCode;
	
	long lNow = (long)pAsk->m_nSize * (long)sizeof(SendReportData);
	hRptData = GlobalAlloc(GMEM_MOVEABLE,lLen+lNow);
	phBuff = (unsigned char*)GlobalLock(hRptData);
	
	ReportData* pData = (ReportData*)phBuff;
	SendReportData*	 psRptData = pData->m_prptData;
	MakeHeadData(&pData->m_dhHead, pAsk);
    pData->m_nSize = pAsk->m_nSize;
	pData->m_nTime = GetTime(pciInfo->m_cCodeType);

	switch(pAsk->m_nType)
	{
	case REPORTRISE:
			ComputerRise(nFirst,nTotal,pciInfo->m_cCodeType,plResult);
			break;
 	case REPORTCOMM:
			ComputerComm(nFirst,nTotal,pciInfo->m_cCodeType,plResult);
			break;
	case REPORTPRICE:  //成交价震幅排名
			ComputerPrice(nFirst,nTotal,pciInfo->m_cCodeType,plResult);
			break;
	case REPORTVOLBI:	//成交量变化(量比)排名
			ComputerVolBi(nFirst,nTotal,pciInfo->m_cCodeType,plResult);
			break;
	case REPORTVOLUME: //成交量排名
			ComputerVolume(nFirst,nTotal,pciInfo->m_cCodeType,plResult);
			break;
	case REPORTMONEY: //资金流向排名
			ComputerMoney(nFirst,nTotal,pciInfo->m_cCodeType,plResult);
			break;
	default:
			
			delete[] plResult;
			GlobalUnlock(hRptData);
			GlobalFree(hRptData);
			return;
	}
	short* pIndex = new short[nTotal];
	for(int i=0; i < nTotal; i++)
		pIndex[i] = nFirst + i;
	QuickSortDescend(0,nTotal-1, pIndex, plResult);
  	for(i = nTotal - 1; i >= 0 && plResult[i] == 0x80000000; i--);
	nTotal = i + 1;
	if(nEnd > nTotal)
	   nEnd = nTotal;
	pAsk->m_nSize = nEnd - nBegin;
	pData->m_nSize = nEnd - nBegin;
	short nIndex;
	for(i = nBegin; i < nEnd; i++)
	{
		nIndex = pIndex[i];
		_hmemcpy(pciInfo,&pfNowData[nIndex].m_stStockInfo.m_ciStockCode,
					sizeof(CodeInfo));

		_hmemcpy(&psRptData->m_ciStockCode,pciInfo,
					sizeof(CodeInfo));
		psRptData->m_lCurrent = pOthers[nIndex].m_lCurrent;
		_hmemcpy(&psRptData->m_nowData, &pfNowData[nIndex].m_stStockData,
					sizeof(StockNowData));
		pciInfo++;
		psRptData++;		
	}
	
	Send(phBuff,lLen+lNow);
	delete[] plResult;
	delete[] pIndex;
	GlobalUnlock(hRptData);
	GlobalFree(hRptData);
}

void CReadHqData::MakeReportTotalData(AskData* pCurAsk)
{
	HANDLE hRptData;
	unsigned char  * phBuff;
	long lLen = (long)(sizeof(ReportTotalData) - sizeof(SendReportTotalData));

	ResetCodeList(pCurAsk);
	if(m_padAsk == NULL)
	  return;
	AskData* pAsk = (AskData*)m_padAsk;
	if(pAsk->m_nType != REPORTTOTAL)
	{
	    pAsk->m_nSize = 0;
		return;
	}

	char cCodeType = pAsk->m_pCode[0].m_cCodeType;
	short nTotalType = -pAsk->m_nSize;
	short nNumber = *(short*)pAsk->m_pCode[0].m_cCode;
	long  lType   = *(long*)(pAsk->m_pCode[0].m_cCode + sizeof(short));
	lType = 0x1FF;
	if((nNumber <= 0) || (lType == 0) || (nTotalType <= 0))
	 {
	    pAsk->m_nSize = 0;
		return;
     } 

	FileNowData*     pfNowData;
	StockOtherData*  pOthers;
	BourseInfo*		 biInfo;
		
	int nBourse = cCodeType & 0xF0;
	switch(nBourse)
	{
		case SZBourse:
			pfNowData = (FileNowData  *)m_phNewBuffSZ;
			pOthers   = (StockOtherData  *)m_phOtherBuffSZ;
			biInfo	  = &biSZInfo;
			break;
		case SHBourse:
			pfNowData = (FileNowData  *)m_phNewBuffSH;
			pOthers   = (StockOtherData  *)m_phOtherBuffSH;
			biInfo	  = &biSHInfo;
			break;
	}
	int nType = cCodeType & 0x0F;
	short nFirst = biInfo->m_stType[nType].m_nOffset;
	short nTotal = biInfo->m_stType[nType].m_nTotal;

	
	long* plResult = new long[nTotal];
	memset(plResult,0,sizeof(long)*nTotal);
	
	int nLen = nNumber * nTotalType * sizeof(CodeInfo) + sizeof(short)*3;
	unsigned char* pcAsk = new unsigned char[nLen];
	memset(pcAsk,'\0',nLen);
	_hmemcpy(pcAsk,pAsk,sizeof(AskData));
	delete[] m_padAsk;
	m_padAsk = pcAsk;
	pAsk = (AskData*)m_padAsk;
	pAsk->m_nSize = nNumber * nTotalType;
	CodeInfo* pciInfo = (CodeInfo*)pAsk->m_pCode;

	if(nNumber > nTotal)
	   nNumber = nTotal;
	
	long lNow = (long)nNumber * (long)sizeof(SendReportTotalData);
	hRptData = GlobalAlloc(GMEM_MOVEABLE,lLen+lNow);
	phBuff = (unsigned char*)GlobalLock(hRptData);
	
	ReportTotalData* pData = (ReportTotalData*)phBuff;
	MakeHeadData(&pData->m_dhHead, pAsk);
    pData->m_nSize = nNumber;
	pData->m_nTime = GetTime(cCodeType);
	
	short* pIndex = new short[nTotal];

	MakeSingleReportData(lType & RT_RISE, lType & RT_FALL, 
						 pData, pciInfo, nNumber, pfNowData,
						 cCodeType, nFirst, nTotal, plResult, pIndex, lLen + lNow);
	MakeSingleReportData(lType & RT_5_RISE, lType & RT_5_FALL, 
						 pData, pciInfo, nNumber, pfNowData, 
						 cCodeType, nFirst, nTotal, plResult, pIndex, lLen + lNow);
	MakeSingleReportData(lType & RT_AHEAD_COMM, lType & RT_AFTER_COMM, 
						 pData, pciInfo, nNumber, pfNowData, 
						 cCodeType, nFirst, nTotal, plResult, pIndex, lLen + lNow);
	MakeSingleReportData(lType & RT_AHEAD_PRICE, lType & RT_AFTER_PRICE, 
						 pData, pciInfo, nNumber, pfNowData, 
						 cCodeType, nFirst, nTotal, plResult, pIndex, lLen + lNow);
	MakeSingleReportData(lType & RT_AHEAD_VOLBI, lType & RT_AFTER_VOLBI, 
						 pData, pciInfo, nNumber, pfNowData, 
						 cCodeType, nFirst, nTotal, plResult, pIndex, lLen + lNow);
	MakeSingleReportData(lType & RT_AHEAD_MONEY, lType & RT_AFTER_MONEY, 
						 pData, pciInfo, nNumber, pfNowData, 
						 cCodeType, nFirst, nTotal, plResult, pIndex, lLen + lNow);
	MakeSingleReportData(lType & RT_AHEAD_VOLUME, lType & RT_AFTER_VOLUME, 
						 pData, pciInfo, nNumber, pfNowData, 
						 cCodeType, nFirst, nTotal, plResult, pIndex, lLen + lNow);
	delete[] plResult;
	delete[] pIndex;
	GlobalUnlock(hRptData);
	GlobalFree(hRptData);
}


void CReadHqData::MakeDayData(AskData* pCurAsk)
{
	ResetCodeList(pCurAsk);
	if(m_padAsk == NULL)
	  return;
	AskData* pAsk = (AskData*)m_padAsk;

	short nMode   = pAsk->m_nType & 0x000F;
	short nPeriod = pAsk->m_nType & 0x00F0;
	if((pAsk->m_nType == HISDAYDATAFIRST) || (nMode == HISKDATAFIRST))
	{
		switch(nPeriod)
		{
		case MINUTE5:
			MakeHisDayData(5);
			break;
		case MINUTE15:
			MakeHisDayData(15);
			break;
		case MINUTE30:
			MakeHisDayData(30);
			break;
		case MINUTE60:
			MakeHisDayData(60);
			break;
		case MINUTE120:
			MakeHisDayData(120);
			break;
		case DAY:
		case HISDAY:
		case WEEK:
		case MONTH:
			MakeHisDayData(24*60);
			break;
		}
	}
	else
	{
		switch(nPeriod)
		{
		case MINUTE5:
			MakeOnlyDayData(5);
			break;
		case MINUTE15:
			MakeOnlyDayData(15);
			break;
		case MINUTE30:
			MakeOnlyDayData(30);
			break;
		case MINUTE60:
			MakeOnlyDayData(60);
			break;
		case MINUTE120:
			MakeOnlyDayData(120);
			break;
		case DAY:
		case HISDAY:
		case WEEK:
		case MONTH:
			MakeOnlyDayData(24*60);
			break;
		}
	}
}

int CReadHqData::MakeMinuteData(StockDay* pDay, int nSize, int nPeriod, char cCodeType)
{
	int n = 0;
	BOOL bOpen = FALSE;
	CTime tm;
	int nMinute;
	int nTime1, nTime2;
	pDay[n].m_lTotal = pDay[0].m_lTotal;
	pDay[n].m_lOpenPrice = pDay[0].m_lOpenPrice;
	pDay[n].m_lClosePrice = pDay[0].m_lClosePrice;
	pDay[n].m_lMaxPrice  = pDay[0].m_lMaxPrice;
	pDay[n].m_lMinPrice  = pDay[0].m_lMinPrice;
	pDay[n].m_lDate = pDay[0].m_lDate;
	
	tm = LongToDate(pDay[n].m_lDate);
	nMinute = tm.GetMinute() + tm.GetHour() * 60;
	nTime1 = (GetBourseTime(cCodeType, nMinute) + nPeriod - 1)/nPeriod;
	for(int i = 1; i < nSize; i++)
	{
		tm = LongToDate(pDay[i].m_lDate);
		nMinute = tm.GetMinute() + tm.GetHour() * 60;
		nTime2 = (GetBourseTime(cCodeType, nMinute) + nPeriod - 1)/nPeriod;
		if(nTime1 != nTime2)
		{
 			n++;
			pDay[n].m_lTotal = pDay[i].m_lTotal;
			pDay[n].m_lOpenPrice = pDay[i].m_lOpenPrice;
			pDay[n].m_lClosePrice = pDay[i].m_lClosePrice;
			pDay[n].m_lMaxPrice  = pDay[i].m_lMaxPrice;
			pDay[n].m_lMinPrice  = pDay[i].m_lMinPrice;
			pDay[n].m_lDate = pDay[i].m_lDate;
			
			tm = LongToDate(pDay[n].m_lDate);
			nMinute = tm.GetMinute() + tm.GetHour() * 60;
			nTime1 = (GetBourseTime(cCodeType, nMinute) + nPeriod - 1)/nPeriod;
		}
		else
		{
			pDay[n].m_lDate = pDay[i].m_lDate;
			pDay[n].m_lTotal += pDay[i].m_lTotal;
			if(pDay[n].m_lMaxPrice < pDay[i].m_lMaxPrice)
				pDay[n].m_lMaxPrice = pDay[i].m_lMaxPrice;
			if(pDay[n].m_lMinPrice > pDay[i].m_lMinPrice)
				pDay[n].m_lMinPrice = pDay[i].m_lMinPrice;
			pDay[n].m_lClosePrice = pDay[i].m_lClosePrice;
		}
	}
	return n+1;
}

int CReadHqData::MakeTodayData(StockCompDayData* pDay, int nPeriod, long lDate, char cCodeType, int nHisIndex)
{
	char* phisFile;
	char* ptraFile;
	FileNowData* pNowData;
	int nTraIndex;
	switch(cCodeType & 0xF0)
	{
 		case SZBourse:
			nTraIndex = nHisIndex - biSZInfo.m_stType[0].m_nTotal;
		 	phisFile = SZFileHisName;
			pNowData = (FileNowData*)m_phNewBuffSZ + nHisIndex;
			ptraFile = SZFileTraName;
			break;
        case SHBourse:
			nTraIndex = nHisIndex - biSHInfo.m_stType[0].m_nTotal;
		 	phisFile = SHFileHisName;
			pNowData = (FileNowData*)m_phNewBuffSH + nHisIndex;
			ptraFile = SHFileTraName;
			break;
    } 		
	int n = -1;
	BOOL bOpen = FALSE;
	int nHand = pNowData->m_stStockData.m_nHand;
	if((cCodeType & 0x0F) == SC_Index)
	{
		nHand = 1;
	}
	if(nHand <= 0)
		nHand = 100;
	long lClose = pNowData->m_stStockInfo.m_lPrevClose;
	if(nPeriod >= 24*60)
	{
 		pDay[0].m_lDate = lDate;
		if(pNowData->m_stStockData.m_lOpen != 0)
		{
			pDay[0].m_lOpenPrice = pNowData->m_stStockData.m_lOpen;
			pDay[0].m_lClosePrice = pNowData->m_stStockData.m_lNewPrice;
			pDay[0].m_lMaxPrice  = pNowData->m_stStockData.m_lMaxPrice;
			pDay[0].m_lMinPrice  = pNowData->m_stStockData.m_lMinPrice;
			pDay[0].m_lTotal     = pNowData->m_stStockData.m_lTotal / nHand;
		}
		else
		{
			pDay[0].m_lOpenPrice = lClose;
			pDay[0].m_lClosePrice = lClose;
			pDay[0].m_lMaxPrice  = lClose;
			pDay[0].m_lMinPrice  = lClose;
			pDay[0].m_lTotal     = 0;
		}
		return 1;
	}
	if((cCodeType & 0x0F) != SC_Index)
	{
		if(nTraIndex < 0)
			return 0;
		CSupperFileObj traFile;
		if(!traFile.Open(ptraFile, PF_PAGE_FILE))
		{
			return 0;
		}
		traFile.Seek((long)nTraIndex * (long)sizeof(StockTrace), FILE_BEGIN);
		StockTrace* stTrace[3];
		stTrace[0] = (StockTrace*)new BYTE[sizeof(StockTrace)];
		traFile.Read(stTrace[0],sizeof(StockTrace));
		if(stTrace[0]->m_lNextPoint != -1)
		{
			stTrace[1] = (StockTrace*)new BYTE[sizeof(StockTrace)];
			traFile.Seek(stTrace[0]->m_lNextPoint, FILE_BEGIN);
			traFile.Read(stTrace[1],sizeof(StockTrace));
			if(stTrace[1]->m_lNextPoint != -1)
			{
				stTrace[2] = (StockTrace*)new BYTE[sizeof(StockTrace)];
				traFile.Seek(stTrace[1]->m_lNextPoint, FILE_BEGIN);
				traFile.Read(stTrace[2],sizeof(StockTrace));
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
		StockTraceData* ptrData = new StockTraceData[3000];
		int nTra = 0;
		for(int i = 0; i < 3; i++)
		{
			if(stTrace[i] != NULL)
			{
				memcpy(&ptrData[nTra], stTrace[i]->m_stData, stTrace[i]->m_nTotal * sizeof(StockTraceData));
				nTra += stTrace[i]->m_nTotal;
				delete[] (BYTE*)stTrace[i];
			}
		}
		traFile.Close();
		int nTime;
		for( i=0; i < nTra; i++)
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
 				pDay[n].m_lTotal += (ptrData[i].m_lCurrent - ptrData[i-1].m_lCurrent)/nHand;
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
		delete[] ptrData;
	}
	else
	{
		int nHis = GetTime(cCodeType) + 1;
		if(nHis <= 0)
			return 0;
		CSupperFileObj hisFile;
		if(!hisFile.Open(phisFile, PF_PAGE_FILE))
		{
			return 0;
		}
		StockHistoryData*  pHisData = (StockHistoryData*)new BYTE[nHis*sizeof(StockHistoryData)];
		long lTotal = GetBourseTotalTime(cCodeType) + 1;
		hisFile.Seek(lTotal*(long)nHisIndex*(long)sizeof(StockHistoryData), FILE_BEGIN);
		hisFile.Read(pHisData,sizeof(StockHistoryData)*nHis);
		hisFile.Close();
		for(int i=0; i < nHis; i++)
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
 				pDay[n].m_lTotal += (pHisData[i].m_lTotal - pHisData[i-1].m_lTotal)/nHand;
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
			pDay[n].m_lDate = GetLongTime(cCodeType,i);
		}
		delete[] pHisData;
	}
	for(int i = 0; i <= n; i++)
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
		memcpy(pDay, &pDay[i], sizeof(StockCompDayData) * (n + 1));
		n = n - i;
	}
	
	return n+1;
}

void CReadHqData::MakeOnlyDayData(int nPeriod)
{
	if(m_padAsk == NULL)
	  return;
	AskData* pAsk = (AskData*)m_padAsk;
	int nOldSize = pAsk->m_nSize;
	if(nOldSize >= 0)
		return;

	if(nPeriod < 24*60)
	{
		nOldSize *= nPeriod/5;
	}
 	int nHisIndex = FindIndex((CodeInfo*)pAsk->m_pCode);
	if(nHisIndex == -1)
	   return;
	BOOL bFirst = FALSE;
	if((pAsk->m_nType == ONLYDAYDATAFIRST) || ((pAsk->m_nType & 0x000F) == ONLYKDATAFIRST))
	{
		char strDayFile[256];
		GetKDataPath(strDayFile, pAsk->m_pCode, pAsk->m_nType & 0x00F0);
		if(m_fpDay != NULL)
		{
			fclose(m_fpDay);
			m_fpDay = NULL;
		}
        m_fpDay = ssfsopen(strDayFile,"rb",_SH_DENYNO);
		if(m_fpDay != NULL)
		{
			filelength(fileno(m_fpDay));
			fseek(m_fpDay,0,SEEK_END);
		}
		bFirst = TRUE;
	}
   	int nType = pAsk->m_pCode[0].m_cCodeType & 0x0F;
	if(nType == SC_Index)
    {
	       unsigned char* pcAsk = new unsigned char[sizeof(CodeInfo)*4+sizeof(short)*3];
 	       memcpy(pcAsk,m_padAsk,sizeof(AskData));
	       delete[] m_padAsk;
	       m_padAsk = pcAsk;
	       pAsk = (AskData*)m_padAsk;
	       pAsk->m_nSize = 4;
		   FileNowData* pfNowData;
		   int nBourse = pAsk->m_pCode[0].m_cCodeType & 0xF0;
		   int nNowIndex;
		   switch(nBourse)
		   {
 			case SZBourse:
				pfNowData = (FileNowData*)m_phNewBuffSZ;
 				if(m_nVerNo == ENVIROMENT)
				{
					pAsk->m_nSize = 3;
				}
				else
				{
					nNowIndex = m_nSZIndex;
				}
				break;
            case SHBourse:
				pfNowData = (FileNowData*)m_phNewBuffSH;
 				if(m_nVerNo != ENVIROMENT)
				{
					nNowIndex = m_nSHIndex;
				}
				break;
           } 		
 		   if(m_nVerNo == ENVIROMENT)
		   {
 				memcpy(&pAsk->m_pCode[0],
						&pfNowData[0].m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
 				memcpy(&pAsk->m_pCode[1],
						&pfNowData[1].m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
 				memcpy(&pAsk->m_pCode[2],
						&pfNowData[2].m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
 			    if(pAsk->m_nSize == 4)		
					memcpy(&pAsk->m_pCode[3],
		   				&pfNowData[8].m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
		   }
		   else
			{
				memcpy(&pAsk->m_pCode[1],
					 &pfNowData[nNowIndex].m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
 				memcpy(&pAsk->m_pCode[2],
					 &pfNowData[1].m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
 				memcpy(&pAsk->m_pCode[3],
					 &pfNowData[2].m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
		   }
 	}
	else
	{
		pAsk->m_nSize = 1;
	}

	HANDLE hODayData;
	unsigned char  * phBuff;
	long lLen = (long)(sizeof(OnlyDayData) - sizeof(StockCompDayData));
	
	StockDay* pDay = NULL;
	short nSize = 0;
	if(m_fpDay != NULL)
	{
		long lCurPos = ftell(m_fpDay);
		long lSeek = (long)nOldSize*(long)sizeof(StockDay);
		//ASSERT(lSeek < 0);
		if(lSeek >= 0)
		  return;
		if(lCurPos < -lSeek)
		{
			_filelength(fileno(m_fpDay));
			fseek(m_fpDay,0,SEEK_SET);
			nSize = (short)(lCurPos/sizeof(StockDay));
		}
		else
		{
			_filelength(fileno(m_fpDay));
		    fseek(m_fpDay,lSeek,SEEK_CUR);
			nSize = -nOldSize;
        }
		if(nSize > 0)
		{
			pDay = new StockDay[nSize];
			fread(pDay,sizeof(StockDay),nSize,m_fpDay);
			_filelength(fileno(m_fpDay));
			fseek(m_fpDay,-(long)nSize*(long)(sizeof(StockDay)),SEEK_CUR);
		}
		else
			nSize = 0;
	}
	StockCompDayData* pTodayData = NULL;
	int nTodaySize = 0;
	if(bFirst)
	{
		BourseInfo* pInfo; 
		switch(pAsk->m_pCode[0].m_cCodeType & 0xF0)
		{
 			case SZBourse:
				pInfo = &biSZInfo;
				break;
            case SHBourse:
				pInfo = &biSHInfo;
				break;
       } 		
	   if(nSize > 0)
		{
			CTime tm1 = LongToDate(pDay[nSize-1].m_lDate);
			CTime tm2 = LongToDate(pInfo->m_lDate);
			if((tm1.GetDay() == tm2.GetDay()) && (tm1.GetMonth() == tm2.GetMonth()))
			{
				nTodaySize = -1;	
			}
		}
		if(nTodaySize != -1)
		{
			int nHis = GetTime(pAsk->m_pCode[0].m_cCodeType) + 1;
			pTodayData = new StockCompDayData[nHis];
			memset(pTodayData, 0, sizeof(StockCompDayData) * nHis);
			nTodaySize = MakeTodayData(pTodayData, nPeriod, pInfo->m_lDate,
									pAsk->m_pCode[0].m_cCodeType, nHisIndex);
			if(nTodaySize <= 0)
			{
				delete[] pDay;
				delete[] pTodayData;
				return;
			}
		}
	}
	if((nPeriod < 24*60) && (nSize > 0) && (nPeriod > 5))
	{
 		nSize = MakeMinuteData(pDay, nSize, nPeriod, pAsk->m_pCode[0].m_cCodeType);
	}
	if(nTodaySize < 0)
		nTodaySize = 0;
	if((nSize + nTodaySize) <= 0)
		return;
	long lDay = (long)(nSize + nTodaySize)*(long)sizeof(StockCompDayData);
 	hODayData = GlobalAlloc(GMEM_MOVEABLE,lLen+lDay);
	phBuff = (unsigned char*)GlobalLock(hODayData);
	OnlyDayData* pData = (OnlyDayData*)phBuff;
	MakeHeadData(&pData->m_dhHead, pAsk);
	StockCompDayData* pComp = pData->m_sdData;
	for(int i = 0; i < nSize; i++)
	{
		pComp[i].m_lDate	   = pDay[i].m_lDate;
		pComp[i].m_lOpenPrice  = pDay[i].m_lOpenPrice;
 		pComp[i].m_lMaxPrice   = pDay[i].m_lMaxPrice;
		pComp[i].m_lMinPrice   = pDay[i].m_lMinPrice;
		pComp[i].m_lClosePrice = pDay[i].m_lClosePrice;
 		pComp[i].m_lTotal	   = pDay[i].m_lTotal;
 	}
	if(pDay != NULL)
		delete[] pDay;
	if((pTodayData != NULL) && (nTodaySize > 0))
	{
		memcpy(&pComp[nSize], pTodayData, sizeof(StockCompDayData)*nTodaySize);
		delete[] pTodayData;
	}
    pData->m_nSize = nSize + nTodaySize;

	Send(phBuff,lLen+lDay);
 	GlobalUnlock(hODayData);
	GlobalFree(hODayData);
}

void CReadHqData::MakeHisDayData(int nPeriod)
{
	if(m_padAsk == NULL)
	  return;
	AskData* pAsk = (AskData*)m_padAsk;

	int nType = pAsk->m_pCode[0].m_cCodeType & 0x0F;
	if(nType == 0)
	{
		MakeIndHisDayData(nPeriod);
		return;
	}

	int nOldSize = pAsk->m_nSize;
	if(nOldSize >= 0)
		return;

	if(nPeriod < 24*60)
	{
		nOldSize *= nPeriod/5;
	}
	pAsk->m_nSize = 1;
	HANDLE hHDayData;
	unsigned char  * phBuff;
	long lLen = (long)(sizeof(HisDayData) - sizeof(StockNewTolData));

 	int nHisIndex = FindIndex((CodeInfo*)pAsk->m_pCode);
	if(nHisIndex == -1)
	   return;
	
	int nBourse = pAsk->m_pCode[0].m_cCodeType & 0xF0;
	
	char* phisFile;
	char* ptraFile;
	FileNowData  *     pfNowData;
	StockOtherData  *  pOthers;
	BourseInfo* pInfo; 
	int nTraIndex;
   	
	char strDayFile[256];
	GetKDataPath(strDayFile, pAsk->m_pCode, pAsk->m_nType & 0x00F0);
	
	switch(nBourse)
	{
		case SZBourse:
			    nTraIndex = nHisIndex - biSZInfo.m_stType[0].m_nTotal;
				ptraFile = SZFileTraName;
		 		phisFile = SZFileHisName;
				pfNowData = (FileNowData  *)m_phNewBuffSZ;
				pOthers   = (StockOtherData  *)m_phOtherBuffSZ;
				pInfo = &biSZInfo;
				break;
		case SHBourse:
			    nTraIndex = nHisIndex - biSHInfo.m_stType[0].m_nTotal;
				ptraFile = SHFileTraName;
		 		phisFile = SHFileHisName;
				pfNowData = (FileNowData  *)m_phNewBuffSH;
				pOthers   = (StockOtherData  *)m_phOtherBuffSH;
				pInfo = &biSHInfo;				
				break;
	}
 	if(nTraIndex < 0)
		return;
	pfNowData += nHisIndex;
	pOthers   += nHisIndex;

	StockTraceData stTraceData[11];
	if(ReadTraceData11(ptraFile, nTraIndex, stTraceData) < 0)
		return;
	if(m_fpDay != NULL)
	{
		fclose(m_fpDay);
		m_fpDay = NULL;
	}
	m_fpDay = ssfsopen(strDayFile,"rb",_SH_DENYNO);
	
	short nSize = 0;
	StockDay* pDay = NULL;
	if(m_fpDay != NULL)
	{
		filelength(fileno(m_fpDay));
		fseek(m_fpDay,0,SEEK_END);
	 	long lCurPos = ftell(m_fpDay);
		long lSeek = (long)nOldSize*(long)sizeof(StockDay);
		if(lSeek >= 0)
		{
		    fclose(m_fpDay);
			m_fpDay = NULL;
			return;
		}
		if(lCurPos < -lSeek)
		{
			_filelength(fileno(m_fpDay));
			fseek(m_fpDay,0,SEEK_SET);
			nSize = (short)(lCurPos/sizeof(StockDay));
		}
		else
		{
			_filelength(fileno(m_fpDay));
		    fseek(m_fpDay,lSeek,SEEK_CUR);
			nSize = -nOldSize;
        }
		if(nSize > 0)
		{
			pDay = new StockDay[nSize];
			fread(pDay,sizeof(StockDay),nSize,m_fpDay);
			fseek(m_fpDay,-(long)nSize*(long)(sizeof(StockDay)),SEEK_CUR);
			_filelength(fileno(m_fpDay));
		}
		else
			nSize = 0;
	}
	
	int nHis = GetTime(pAsk->m_pCode[0].m_cCodeType) + 1;
	long lHis = (long)nHis*(long)sizeof(StockNewTolData);
	StockHistoryData*  pHisData = NULL;
	if(nHis > 0)
	{
		CSupperFileObj hisFile;
		if(!hisFile.Open(phisFile, PF_PAGE_FILE))
		{
			if(pDay != NULL)
				delete[] pDay;
		    if(m_fpDay != NULL)
			{
				fclose(m_fpDay);
				m_fpDay = NULL;
			}
			return;
		}
		pHisData = (StockHistoryData*)new BYTE[nHis*sizeof(StockHistoryData)];
		long lTotal = GetBourseTotalTime(pAsk->m_pCode[0].m_cCodeType) + 1;
		hisFile.Seek(lTotal*(long)nHisIndex*(long)sizeof(StockHistoryData),FILE_BEGIN);
		hisFile.Read(pHisData,sizeof(StockHistoryData)*nHis);
		hisFile.Close();
	}
	StockCompDayData* pTodayData = NULL;
	int nTodaySize = 0;
	if(nSize > 0)
	{
		CTime tm1 = LongToDate(pDay[nSize-1].m_lDate);
		CTime tm2 = LongToDate(pInfo->m_lDate);
		if((tm1.GetDay() == tm2.GetDay()) && (tm1.GetMonth() == tm2.GetMonth()))
		{
			nTodaySize = -1;
		}
	}
	if(nTodaySize != -1)
	{
		pTodayData = new StockCompDayData[nHis];
		memset(pTodayData, 0, sizeof(StockCompDayData) * nHis);
		nTodaySize = MakeTodayData(pTodayData, nPeriod, pInfo->m_lDate,
									pAsk->m_pCode[0].m_cCodeType, nHisIndex);
	}
	else
		nTodaySize = 0;
	if((nPeriod < 24*60) && (nSize > 0) && (nPeriod > 5))
	{
 		nSize = MakeMinuteData(pDay, nSize, nPeriod, pAsk->m_pCode[0].m_cCodeType);
	}
	if((nSize + nTodaySize) <= 0)
	{
		if(pDay != NULL)
			delete[] pDay;
		if(pHisData != NULL)
			delete[] pHisData;
		if(pTodayData != NULL)
			delete[] pTodayData;
		if(m_fpDay != NULL)
		{
			fclose(m_fpDay);
			m_fpDay = NULL;
		}
		return;
	}
	
	long lDay = (long)(nSize + nTodaySize)*(long)sizeof(StockCompDayData);
	
	hHDayData = GlobalAlloc(GMEM_MOVEABLE,lLen+lHis+lDay);
	phBuff = (unsigned char*)GlobalLock(hHDayData);
	
	HisDayData* pData = (HisDayData*)phBuff;
	MakeHeadData(&pData->m_dhHead, pAsk);
    pData->m_nHisLen = nHis;
    pData->m_lCurrent = pOthers->m_lCurrent;
    memcpy((void  *)pData->m_traData,
            (const void  *)stTraceData,sizeof(StockTraceData)*11);
    memcpy((void  *)&pData->m_nowData,
            (const void  *)&pfNowData->m_stStockData,
             sizeof(StockNowData));
	
	if(nHis != 0)
	{
		StockNewTolData* pNewTol = (StockNewTolData*)pData->m_pHisData;
		for(int i=0; i < nHis; i++)
		{
			pNewTol[i].m_lNewPrice = pHisData[i].m_lNewPrice;	
			pNewTol[i].m_lTotal    = pHisData[i].m_lTotal;	
		}
		delete[] (BYTE*)pHisData;
	}
	
	StockCompDayData* pComp = (StockCompDayData*)&pData->m_pHisData[nHis];
	if(nSize != 0)
	{
		for(int i=0; i < nSize; i++)
		{
			pComp[i].m_lDate	   = pDay[i].m_lDate;
			pComp[i].m_lOpenPrice  = pDay[i].m_lOpenPrice;
 			pComp[i].m_lMaxPrice   = pDay[i].m_lMaxPrice;
			pComp[i].m_lMinPrice   = pDay[i].m_lMinPrice;
			pComp[i].m_lClosePrice = pDay[i].m_lClosePrice;
			pComp[i].m_lTotal	   = pDay[i].m_lTotal;
 		}
		delete[] pDay;
    }
	if((pTodayData != NULL) && (nTodaySize > 0))
	{
		memcpy(&pComp[nSize], pTodayData, sizeof(StockCompDayData)*nTodaySize);
	}
	if(pTodayData != NULL)
	{
		delete[] pTodayData;
	}
    pData->m_nDayLen = nSize + nTodaySize;
	Send(phBuff,lLen+lHis+lDay);
	GlobalUnlock(hHDayData);
	GlobalFree(hHDayData);
}

void CReadHqData::MakeIndHisDayData(int nPeriod)
{
	HANDLE hIHDData;
	unsigned char  * phBuff;
	long lLen = (long)(sizeof(IndHisDayData) - sizeof(StockCompDayData));

	if(m_padAsk == NULL)
	  return;
	AskData* pAsk = (AskData*)m_padAsk;
	if(pAsk->m_nSize >=0)
	  return;
	
	short nOldSize = pAsk->m_nSize;
	unsigned char* pcAsk = new unsigned char[sizeof(CodeInfo)*4+sizeof(short)*3];
 	memcpy(pcAsk,m_padAsk,sizeof(AskData));
	delete[] m_padAsk;
	m_padAsk = pcAsk;
	pAsk = (AskData*)m_padAsk;

	pAsk->m_nSize = 4;
	
	int nHisIndex = FindIndex((CodeInfo*)pAsk->m_pCode);
	if(nHisIndex == -1)
	  return;
	
	
	char strDayFile[256];
	GetKDataPath(strDayFile, pAsk->m_pCode, pAsk->m_nType & 0x00F0);
	
	char* phisFile;
	FileNowData*   pfNowData;
	BourseInfo* pInfo; 
 	int nNowIndex;
	int nBourse = pAsk->m_pCode[0].m_cCodeType & 0xF0;
	switch(nBourse)
	{
 			case SZBourse:
				pfNowData = (FileNowData*)m_phNewBuffSZ;
	 			if(m_nVerNo == ENVIROMENT)
				{
					pAsk->m_nSize = 3;
					nNowIndex = 0;
				}
				else
				{
					nNowIndex = m_nSZIndex;
				}
				pInfo = &biSZInfo;
		 		phisFile = SZFileHisName;
				break;
            case SHBourse:
				pfNowData = (FileNowData*)m_phNewBuffSH;
	 			if(m_nVerNo == ENVIROMENT)
				{
					nNowIndex = 8;
				}
				else
				{
					nNowIndex = m_nSHIndex;
				}
				pInfo = &biSHInfo;
		 		phisFile = SHFileHisName;
				break;
    } 		
	if(m_nVerNo == ENVIROMENT)
	{
 		memcpy(&pAsk->m_pCode[0],
				  &pfNowData[0].m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
 		memcpy(&pAsk->m_pCode[1],
				  &pfNowData[1].m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
 		memcpy(&pAsk->m_pCode[2],
				  &pfNowData[2].m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
 		if(pAsk->m_nSize == 4)
			memcpy(&pAsk->m_pCode[3],
				  &pfNowData[8].m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
	}
	else
	{
		memcpy(&pAsk->m_pCode[1],
				  &pfNowData[nNowIndex].m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
		memcpy(&pAsk->m_pCode[2],
				  &pfNowData[1].m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
 		memcpy(&pAsk->m_pCode[3],
				  &pfNowData[2].m_stStockInfo.m_ciStockCode,sizeof(CodeInfo));
	}
	if(m_fpDay != NULL)
	{
		fclose(m_fpDay);
		m_fpDay = NULL;
	}
	m_fpDay = ssfsopen(strDayFile,"rb",_SH_DENYNO);
	
	short nSize = 0;
	StockDay* pDay = NULL;
	if(m_fpDay != NULL)
	{
		filelength(fileno(m_fpDay));
		fseek(m_fpDay,0,SEEK_END);
	 	long lCurPos = ftell(m_fpDay);
		long lSeek = (long)nOldSize*(long)sizeof(StockDay);
		//ASSERT(lSeek < 0);
		if(lSeek >= 0)
		{
		    fclose(m_fpDay);
			m_fpDay = NULL;
			return;
		}
		if(lCurPos < -lSeek)
		{
			_filelength(fileno(m_fpDay));
			fseek(m_fpDay,0,SEEK_SET);
			nSize = (short)(lCurPos/sizeof(StockDay));
		}
		else
		{
			_filelength(fileno(m_fpDay));
		    fseek(m_fpDay,lSeek,SEEK_CUR);
			nSize = -nOldSize;
        }
		if(nSize > 0)
		{
			pDay = new StockDay[nSize];
			fread(pDay,sizeof(StockDay),nSize,m_fpDay);
			fseek(m_fpDay,-(long)nSize*(long)(sizeof(StockDay)),SEEK_CUR);
			_filelength(fileno(m_fpDay));
		}
		else
			nSize = 0;
	}
	StockCompDayData* pTodayData = NULL;
	int nTodaySize = 0;
	if(nSize > 0)
	{
		CTime tm1 = LongToDate(pDay[nSize-1].m_lDate);
		CTime tm2 = LongToDate(pInfo->m_lDate);
		if((tm1.GetDay() == tm2.GetDay()) && (tm1.GetMonth() == tm2.GetMonth()))
		{
			nTodaySize = -1;
		}
	}
	if(nTodaySize != -1)
	{
		int nHis = GetTime(pAsk->m_pCode[0].m_cCodeType) + 1;
		pTodayData = new StockCompDayData[nHis];
		memset(pTodayData, 0, sizeof(StockCompDayData) * nHis);
		nTodaySize = MakeTodayData(pTodayData, nPeriod, pInfo->m_lDate,
									pAsk->m_pCode[0].m_cCodeType, nHisIndex);
		if(nTodaySize <= 0)
		{
			if(pDay != NULL)
				delete[] pDay;
			if(pTodayData != NULL)
				delete[] pTodayData;
			if(m_fpDay != NULL)
			{
				fclose(m_fpDay);
				m_fpDay = NULL;
			}
			return;
		}
	}
	else
		nTodaySize = 0;
	if((nPeriod < 24*60) && (nSize > 0) && (nPeriod > 5))
	{
 		nSize = MakeMinuteData(pDay, nSize, nPeriod, pAsk->m_pCode[0].m_cCodeType);
	}
	if((nSize + nTodaySize) <= 0)
	{
		if(pDay != NULL)
			delete[] pDay;
		if(pTodayData != NULL)
			delete[] pTodayData;
		if(m_fpDay != NULL)
		{
			fclose(m_fpDay);
			m_fpDay = NULL;
		}
		return;
	}
	long lDay = (long)(nSize + nTodaySize)*(long)sizeof(StockCompDayData);
		
	hIHDData = GlobalAlloc(GMEM_MOVEABLE,lLen+lDay);
	phBuff = (unsigned char*)GlobalLock(hIHDData);
	
	IndHisDayData* pData = (IndHisDayData*)phBuff;
	MakeHeadData(&pData->m_dhHead, pAsk);
    pData->m_lANewPrice = pfNowData[1].m_stStockData.m_lNewPrice;
    pData->m_lBNewPrice = pfNowData[2].m_stStockData.m_lNewPrice;
    memcpy(&pData->m_indData,
           &pfNowData[nNowIndex].m_stStockData,sizeof(StockNowData));
	
	StockCompDayData* pComp = (StockCompDayData*)pData->m_sdData;
	for(int i=0; i < nSize; i++)
	{
			pComp[i].m_lDate	   = pDay[i].m_lDate;
			pComp[i].m_lOpenPrice  = pDay[i].m_lOpenPrice;
			pComp[i].m_lMaxPrice   = pDay[i].m_lMaxPrice;
			pComp[i].m_lMinPrice   = pDay[i].m_lMinPrice;
			pComp[i].m_lClosePrice = pDay[i].m_lClosePrice;
			pComp[i].m_lTotal	   = pDay[i].m_lTotal;
	}
	if(pDay != NULL)
		delete[] pDay;
	if(nTodaySize > 0)
	{
		memcpy(&pComp[nSize], pTodayData, sizeof(StockCompDayData)*nTodaySize);
		delete[] pTodayData;
	}
	
	pData->m_nDayLen = nSize + nTodaySize;
	
	Send(phBuff,lLen+lDay);
	GlobalUnlock(hIHDData);
	GlobalFree(hIHDData);
}

void CReadHqData::MakeTextData(AskData* pCurAsk)
{
	ResetCodeList(pCurAsk);
	if(m_padAsk == NULL)
	  return;
	AskData* pAsk = (AskData*)m_padAsk;
	pAsk->m_nSize = 0;

	char strFileName[128];
	strFileName[0] = '\0';
	FILE*  fp;
	int nIndex = 0;
	switch(pAsk->m_nType)
	{
		case SHATEXTDATA:	//上海证交所信息
			strcpy(strFileName,SHFileMsgName);
			break;
		case SZNTEXTDATA:	//深圳证交所信息
			strcpy(strFileName,SZFileMsgName);
			break;
		case QLTEXTDATA:   //乾隆信息
			{
				strcpy(strFileName,FileQsxxName2);
				break;
 			}
		case QSTEXTDATA:   //券商信息
			strcpy(strFileName,FileQsxxName1);
			break;
		case ZLTEXTDATA:   //上市公司资料信息
		{
		    int nBourse = pAsk->m_pCode[0].m_cCodeType & 0xF0;
 			strcpy(strFileName,QLPath);
 			nIndex = 1;
			switch(nBourse)
			{
			case SZBourse:
				strcat(strFileName,"data\\sznse\\base\\");
				strncat(strFileName,
					    pAsk->m_pCode[0].m_cCode,4);
				strcat(strFileName,".txt");
				break;
		   case SHBourse:
				strcat(strFileName,"data\\shase\\base\\");
				strncat(strFileName,
					    pAsk->m_pCode[0].m_cCode,6);
				strcat(strFileName,".txt");
				break;
			}
			break;
 		}
		case QTTEXTDATA:   //其他资料
		{
 			strcpy(strFileName,szGAOTextPath);
 			char* pFile = (char*)&pAsk->m_pCode[0];
			if(*pFile == '\0')
				strcat(strFileName,"help");
			else
				strcat(strFileName,pFile);
			break;
		}
		case JJTEXTDATA:   //其他资料
		{
			CString strNoticeName = FileQsxxName;
			int nPos = strNoticeName.ReverseFind('\\');
			if(nPos > 0)
			{
				strNoticeName = strNoticeName.Left(nPos + 1);
				strNoticeName += "notice.txt";
 				strcpy(strFileName, strNoticeName);
			}
			break;
		}

	}

	if(pAsk->m_pCode[nIndex].m_cCodeType == '@')
	{
		char* p = strrchr(strFileName,'\\');
		if(p)
		{
			p++;
			strcpy(p, pAsk->m_pCode[nIndex].m_cCode);
		}
	}
 	HANDLE hTextData;
	unsigned char  * phBuff;
	long lLen = (long)(sizeof(TextData) - sizeof(char));
	
	long lText;
	if((strchr(strFileName,'*') != NULL) || (strchr(strFileName,'?') != NULL))
	{
		CString strGroup;
	#if defined(_WIN32)
		struct _finddata_t find;
		long done = _findfirst(strFileName,&find);
	#else	
		struct _find_t find;
		long done = !_dos_findfirst(strFileName,_A_NORMAL, &find);
	#endif	
		if(!done)
		{
			strGroup = "无此文件";
		}
		else
		{
			int nLine = 70;
			strGroup = find.name;
			strGroup += "    ";
		#if defined(_WIN32)
			while(!_findnext(done,&find))
		#else	
			while(!_dos_findnext(&find))
		#endif	
			{
				if(strGroup.GetLength() > nLine)
				{
					strGroup += "\r\n";
					nLine += 70;
				}
				strGroup += find.name;
				strGroup += "    ";
 			}

		}
		lText = strGroup.GetLength()+1;
		hTextData = GlobalAlloc(GMEM_MOVEABLE,lLen+lText);
		phBuff = (unsigned char*)GlobalLock(hTextData);
	
		TextData* pData = (TextData*)phBuff;
		MakeHeadData(&pData->m_dhHead, pAsk);
		_hmemcpy(phBuff+lLen,strGroup,lText);
 		pData->m_nSize = lText;
 	}
	else
	{
		fp = ssfsopen(strFileName,"rb",_SH_DENYNO);
  		CString strMsg;
		if(fp == NULL)
		{
			strMsg = "无此文件";
			lText = strMsg.GetLength();
		}
		else
 			lText = _filelength(_fileno(fp));
 		hTextData = GlobalAlloc(GMEM_MOVEABLE,lLen+lText);
		phBuff = (unsigned char*)GlobalLock(hTextData);
 		TextData* pData = (TextData*)phBuff;
		MakeHeadData(&pData->m_dhHead, pAsk);
		if(fp != NULL)
		{
			MyReadFile(phBuff+lLen,sizeof(char),lText,fp);
			fclose(fp);
		}
		else
			_hmemcpy(phBuff+lLen,strMsg,lText);
  		pData->m_nSize = lText;
	}

	Send(phBuff,lLen+lText);
	GlobalUnlock(hTextData);
	GlobalFree(hTextData);
}

void CReadHqData::SendPrompData(const char* strText)
{
	 short nLen = strlen(strText) + 1;
	 TextData* pData = (TextData*)new char[sizeof(TextData)+nLen];
	 pData->m_dhHead.m_nType = PROMPTDATA;
     pData->m_dhHead.m_nIndex = 0;
	 pData->m_nSize = nLen;
	 memcpy(pData->m_cData,strText, nLen);
	 Send(pData,sizeof(TextData)+nLen);
	 delete[] (BYTE*)pData;
}

void CReadHqData::OnChangeBigInfo(AskData* pAsk)
{
 	CodeInfo* pciInfo = pAsk->m_pCode;
 	if((pciInfo->m_cCodeType & 0x0F) != SC_Index)
		return;
	int nIndex = FindIndex(pciInfo);
	if(nIndex == -1)
		return;
	
	int nBourse = pciInfo->m_cCodeType & 0xF0;
	switch(nBourse)
	{
		case SZBourse:
				m_nSZIndex = nIndex;
				break;
		case SHBourse:
				m_nSHIndex = nIndex;
				break;
		default:
			return;
	}
	ChangeBigInfo cbInfo;
	MakeHeadData(&cbInfo.m_dhHead, pAsk);
	cbInfo.m_dhHead.m_nType  = CHANGEBIGINFO;
	cbInfo.m_dhHead.m_nIndex = 0;
	_hmemcpy(&cbInfo.m_ciStockCode, pciInfo, sizeof(CodeInfo));
	Send(&cbInfo,sizeof(ChangeBigInfo));
}

void CReadHqData::MakeHistoryTendData(AskData* pAsk)
{
	if(pAsk == NULL)
	  return;
	long lDate = *(long*)&pAsk->m_pCode[1];
	char strDayFile[256];
	GetKDataPath(strDayFile, pAsk->m_pCode, pAsk->m_nType);
	FILE* fp = ssfsopen(strDayFile,"rb",_SH_DENYNO);
	
	BOOL bToDay = TRUE;
	StockHistoryTendHead	shHead;	
	if(fp != NULL)
	{
		filelength(fileno(fp));
	
		while(1)
		{
			if(fread(&shHead, sizeof(StockHistoryTendHead), 1, fp) != 1)
			{
				fclose(fp);
				break;
			}
			if(shHead.m_nSize <= 0)
			{
				fclose(fp);
				break;
			}
			if(shHead.m_lDate == lDate)
			{
				bToDay = FALSE;
				break;
			}	
			_filelength(fileno(fp));
			fseek(fp, (long)sizeof(StockCompHistoryData) * shHead.m_nSize, SEEK_CUR);
		};
	}

	if(bToDay)
	{
		if((lDate == biSHInfo.m_lDate) || (lDate == biSZInfo.m_lDate))
		{
			int nIndex = FindIndex((CodeInfo*)pAsk->m_pCode);
			if(nIndex == -1)
				return;
	
			int nBourse = pAsk->m_pCode[0].m_cCodeType & 0xF0;
			char* phisFile;
			FileNowData _huge* pfNowData;
			switch(nBourse)
			{
				case SZBourse:
 					phisFile = SZFileHisName;
					pfNowData = (FileNowData  _huge*)m_phNewBuffSZ;
					break;
				case SHBourse:
				default:
 					phisFile = SHFileHisName;
					pfNowData = (FileNowData  _huge*)m_phNewBuffSH;
					break;
			}

			CSupperFileObj hisFile;
			if(!hisFile.Open(phisFile, PF_PAGE_FILE))
			{
				return;
			}
			long lTotal = (long)GetBourseTotalTime(pAsk->m_pCode[0].m_cCodeType) + 1;
			hisFile.Seek(lTotal*(long)nIndex*(long)sizeof(StockHistoryData), FILE_BEGIN);
			StockHistoryData* stHis;
			int nTime = GetTime(pAsk->m_pCode[0].m_cCodeType) + 1;
			stHis = new StockHistoryData[nTime];
			hisFile.Read(stHis,sizeof(StockHistoryData)*nTime);
			hisFile.Close();
			HANDLE hHTendData;
			unsigned char  * phBuff;
			long lSize = (long)sizeof(StockHistoryTendHead) + 
					 (long)sizeof(StockCompHistoryData) * nTime +
					 (long)sizeof(DataHead);
			hHTendData = GlobalAlloc(GMEM_MOVEABLE,lSize);
			phBuff = (unsigned char*)GlobalLock(hHTendData);
	
			HistoryTendData* pData = (HistoryTendData*)phBuff;
			MakeHeadData(&pData->m_dhHead, pAsk);
			pData->m_dhHead.m_nType  = pAsk->m_nType;
			pData->m_dhHead.m_nIndex = pAsk->m_nIndex;
			pData->m_shTend.m_shHead.m_lDate      = lDate;
			pData->m_shTend.m_shHead.m_lPrevClose = pfNowData[nIndex].m_stStockInfo.m_lPrevClose;
			pData->m_shTend.m_shHead.m_nSize      = nTime;

			for(int i = 0; i < nTime; i++)
			{
				pData->m_shTend.m_shData[i].m_lNewPrice  = stHis[i].m_lNewPrice;
				pData->m_shTend.m_shData[i].m_lTotal     = stHis[i].m_lTotal;		//成交量 //对于股票(单位:股)
				pData->m_shTend.m_shData[i].m_fAvgPrice  = stHis[i].m_fAvgPrice;	//成交金额  //对于股票(单位:元)
				pData->m_shTend.m_shData[i].m_lBuyCount  = stHis[i].m_lBuyCount;        //委买量
				pData->m_shTend.m_shData[i].m_lSellCount = stHis[i].m_lSellCount;       //委卖量
			}
			delete[] stHis;
			Send(phBuff,lSize);
			GlobalUnlock(hHTendData);
			GlobalFree(hHTendData);
			return;
		}
		return;
	}
	
	HANDLE hHTendData;
	unsigned char  * phBuff;
	long lSize = (long)sizeof(StockHistoryTendHead) + 
				 (long)sizeof(StockCompHistoryData) * shHead.m_nSize +
				 (long)sizeof(DataHead);
	hHTendData = GlobalAlloc(GMEM_MOVEABLE,lSize);
	phBuff = (unsigned char*)GlobalLock(hHTendData);
	
	HistoryTendData* pData = (HistoryTendData*)phBuff;
	MakeHeadData(&pData->m_dhHead, pAsk);
	pData->m_dhHead.m_nType  = pAsk->m_nType;
	pData->m_dhHead.m_nIndex = pAsk->m_nIndex;

	memcpy(&pData->m_shTend.m_shHead, &shHead, sizeof(StockHistoryTendHead));
	fread(pData->m_shTend.m_shData, sizeof(StockCompHistoryData), shHead.m_nSize, fp);
	fclose(fp);
	Send(phBuff,lSize);
	GlobalUnlock(hHTendData);
	GlobalFree(hHTendData);
}

void CReadHqData::OnUserStateChange(AskData* pAsk)
{
//	m_bGetReplyData = TRUE;
#ifdef _WIN32
	CSingleLock lock2(&m_AccessDataMutex2);
	lock2.Lock();
	if (m_nReadThreadNum == 0)
	{
		m_AccessDataMutex.Lock();
	}
	m_nReadThreadNum++;
	lock2.Unlock();
#endif
	if((m_nPosition == RH_SERVER) && ((pAsk->m_nType & 0xFF00) == ENVIROMENT))
	{
		long lDate = *(long*)pAsk->m_pCode;
		BOOL (WINAPI *pfTwStartReceive)(HWND, long, long, long);
		FARPROC *pAddr = (FARPROC *)&pfTwStartReceive;
		*pAddr = GetProcAddress(m_hDllInstance, "TwStartReceive");
		if (pfTwStartReceive != NULL)
		{
			CWinApp *pApp = AfxGetApp();
			UINT nWaitTime = pApp->GetProfileInt("TuWen", "InitTime", 2);
			int nHour = pApp->GetProfileInt("TuWen", "KaiPanHour", 9);
			int nMinute = pApp->GetProfileInt("TuWen", "KaiPanMinute", 20);
			long nKaiPanTime = nHour * 60 + nMinute;
			(*pfTwStartReceive)(m_hMsgWnd, lDate, nWaitTime * 60000, nKaiPanTime);
		} 
	}	
	if(!bInitDataEnd)
	{
	   if(!(m_nPosition == RH_CLIENT))
	   {
	   	   	SendPrompData("主机正在初始化。请耐心等候两分钟再传输。");
	   }
       #ifdef _WIN32
			lock2.Lock();
			m_nReadThreadNum--;
			if (m_nReadThreadNum == 0)
			{
				m_AccessDataMutex.Unlock();
			}
			lock2.Unlock();
       #endif		
	   //m_bGetReplyData = FALSE;
	   return;
 	}
	if(m_nPosition == RH_CLIENT)
	{
		ReadNow(m_nPosition);
	}
	
 	if(pAsk->m_nType == PROMPTDATA)
 	{
 		OnReceivedNoticeText(pAsk);
       #ifdef _WIN32
			lock2.Lock();
			m_nReadThreadNum--;
			if (m_nReadThreadNum == 0)
			{
				m_AccessDataMutex.Unlock();
			}
			lock2.Unlock();
       #endif		
	   return;
 	}
 	short nType = pAsk->m_nIndex & 0xF000;
 	if((m_nVerNo != ENVIROMENT) && (nType) && (pAsk->m_nSize > 0))
 	{
		short nDir = pAsk->m_nIndex & 0x0F00;
		if(nType == AK_ADD)
		{
			AddCodeList(pAsk, nDir);
		}
		else if(nType == AK_UPDATE)
		{
			UpdateCodeList(pAsk, nDir);
		}
		else if(nType != AK_NOTCHANGE)
		{
 			ResetCodeList(pAsk);
		}
 	}
 	else
 	{
 		ResetCodeList(pAsk);
 	}

	switch(pAsk->m_nType & 0xFF00)
	{
	  case ENVIROMENT:
	  		MakeInitData(pAsk);
	  		break;
	  case TRACEDATA:      
	  		MakeTraceData(pAsk);
	  		break;
	  case NOWDATA: 
	  		MakeNowData(pAsk);
	  		break;
	  case HISTRANOWDATA:
	  		MakeHisTraNowData(pAsk);
	  		break;
	  case BIGDATA:
	  		MakeBigData(pAsk);
	  		break;
	  case LEADDATA:
	  		MakeLeadData(pAsk);
	  		break;
	  case DAYDATA:
	  		MakeDayData(pAsk);
	  		break;
	  case TEXTDATA:
	  		MakeTextData(pAsk);
	  		break;
	  case REPORTDATA:
	  		MakeReportData(pAsk);
	  		break;
	  case MULTISTOCKHISDATA:
		   MakeMultiStockHisData(pAsk);
		   break;
	  case CHANGEBIGINFO:
			OnChangeBigInfo(pAsk);
			break;
	  case HISTEND:
			MakeHistoryTendData(pAsk);			
			break;
	}
	
#ifdef _WIN32
	lock2.Lock();
	m_nReadThreadNum--;
	if (m_nReadThreadNum == 0)
	{
		m_AccessDataMutex.Unlock();
	}
	lock2.Unlock();
#endif	
	//m_bGetReplyData = FALSE;
}

int CReadHqData::ReadTraceData11(const char* ptraFile, int nTraIndex, StockTraceData* stTraceData)
{
	CSupperFileObj traFile;
	if(!traFile.Open(ptraFile, PF_PAGE_FILE))
	{
      return -1;
	}
	traFile.Seek((long)nTraIndex * (long)sizeof(StockTrace), FILE_BEGIN);
	short nTotal;
	traFile.Read(&nTotal,sizeof(short));
	long lNext;
	traFile.Read(&lNext,sizeof(long));
	memset(stTraceData,0,sizeof(StockTraceData)*11);
	if(nTotal > 11)
	 { 
 		traFile.Seek((long)(nTotal-11) * (long)sizeof(StockTraceData), FILE_CURRENT);
	    traFile.Read(stTraceData,sizeof(StockTraceData)*11);
 	    if(lNext != -1)
 	    {
	      traFile.Seek(lNext, FILE_BEGIN);
		  traFile.Read(&nTotal,sizeof(short));
		  traFile.Seek(sizeof(long), FILE_CURRENT);
		  if(nTotal > 11)
		   {
		     traFile.Seek((long)(nTotal-11) * (long)sizeof(StockTraceData), FILE_CURRENT);
	         traFile.Read(stTraceData,sizeof(StockTraceData)*11);
		   }
          else
		  {
		    _hmemcpy(stTraceData,&stTraceData[nTotal],11-nTotal);
 	        traFile.Read(&stTraceData[11-nTotal],sizeof(StockTraceData)*nTotal);
 		  }
	    }
 	 }
 	else 
 	   traFile.Read(stTraceData,sizeof(StockTraceData)*nTotal);
	traFile.Close();
	return nTotal > 11 ? 11 : nTotal;	
}

CReadHqData::CReadHqData()
{
	//m_bGetReplyData = FALSE;
	//
	m_padAsk = NULL;
	m_fpDay = NULL;
	m_nVerNo = ENVIROMENT;
	//
	m_hWnd = NULL;
	m_hMsgWnd = NULL;
	m_nPosition = RH_SERVER;
	
	m_nSZIndex = 0;
	m_nSHIndex = 0;
	m_nVerNo = NEWENVIROMENT;
#ifdef _WIN32
	m_nReadThreadNum = 0;
#endif
	m_hDllInstance = NULL;
}

CReadHqData::~CReadHqData()
{
	if (m_padAsk)
	{
		delete [] m_padAsk;
	}
	if (m_fpDay)
	{
		fclose(m_fpDay);
	}
	while (!m_lsSendData.IsEmpty())
	{
		CHqDataBuffer *pBuffer = (CHqDataBuffer *)m_lsSendData.RemoveHead();		
		delete pBuffer;
	}
}


void CReadHqData::Send(void _huge *lpszBuffer, long cbBuffer)
{
	if (cbBuffer <= 0)
	{
		return;
	}
	if (IsWindow(m_hMsgWnd))
	{
		CHqDataBuffer *pBuffer = new CHqDataBuffer;
		pBuffer->Alloc(cbBuffer);
		if (!pBuffer->m_lpszBuffer)
		{
			return;
		}
		_hmemcpy(pBuffer->m_lpszBuffer, lpszBuffer, cbBuffer);
		m_lsSendData.AddTail(pBuffer);
		PostMessage(m_hMsgWnd, WM_SEND_DATA, 0, (LPARAM)this);
	}
}

void CReadHqData::ResetCodeList(AskData* pAsk)
{
	if(m_padAsk == (unsigned char*)pAsk)
		return;
	int nLen;
	if(pAsk->m_nSize >= 0)
		nLen = pAsk->m_nSize*sizeof(CodeInfo) + sizeof(short)*3;
	else
		nLen = sizeof(AskData);
	
	unsigned char* pTemp = new unsigned char[nLen];
	memcpy(pTemp,pAsk,nLen);
	if(m_padAsk != NULL)
	   delete [] m_padAsk;	
	m_padAsk = pTemp;
}

void CReadHqData::AddCodeList(AskData* pAsk, short nDir)
{
	if(pAsk->m_nSize <= 0)
		return;
	AskData* pOldAsk = (AskData*)m_padAsk;
	int nOldSize = 0;
	if(pOldAsk != NULL)
	{
		nOldSize = pOldAsk->m_nSize;
	}
	if(nOldSize < 0)
		nOldSize = 0;
	int nNewSize = pAsk->m_nSize + nOldSize;
	int nLen = nNewSize*sizeof(CodeInfo) + sizeof(short)*3;
	unsigned char* szTemp = new unsigned char[nLen];
	memcpy(szTemp, pAsk, sizeof(short) * 3);
	AskData* pTemp = (AskData*)szTemp;
	switch(nDir)
	{
		case AK_HEAD:
			memcpy(pTemp->m_pCode, pAsk->m_pCode, sizeof(CodeInfo) * pAsk->m_nSize);
			if(nOldSize > 0)
			{
				memcpy(&pTemp->m_pCode[pAsk->m_nSize], pOldAsk->m_pCode, 
						sizeof(CodeInfo) * nOldSize);
			}
			break;		
			
		case AK_TAIL:
			if(nOldSize > 0)
			{
				memcpy(pTemp->m_pCode, pOldAsk->m_pCode, sizeof(CodeInfo) * nOldSize);
			}
			memcpy(&pTemp->m_pCode[nOldSize], pAsk->m_pCode, sizeof(CodeInfo) * pAsk->m_nSize);
			break;		
	}	
	pTemp->m_nSize = nNewSize;
	if(m_padAsk != NULL)
		delete[] m_padAsk;
	m_padAsk = szTemp;	
}

void CReadHqData::UpdateCodeList(AskData* pAsk, short nDir)
{
	if(pAsk->m_nSize <= 0)
		return;
	AskData* pOldAsk = (AskData*)m_padAsk;
	int nOldSize = 0;
	if(pOldAsk != NULL)
	{
		nOldSize = pOldAsk->m_nSize;
	}
	if(nOldSize < 0)
		nOldSize = 0;
	int nNewSize = max(pAsk->m_nSize, nOldSize);
	int nLen = nNewSize*sizeof(CodeInfo) + sizeof(short)*3;
	unsigned char* szTemp = new unsigned char[nLen];
	memcpy(szTemp, pAsk, sizeof(short) * 3);
	AskData* pTemp = (AskData*)szTemp;
	switch(nDir)
	{
		case AK_HEAD:
			memcpy(pTemp->m_pCode, pAsk->m_pCode, sizeof(CodeInfo) * pAsk->m_nSize);
			if(nNewSize > pAsk->m_nSize)
			{
				memcpy(&pTemp->m_pCode[pAsk->m_nSize], pOldAsk->m_pCode, 
						sizeof(CodeInfo) * (nNewSize - pAsk->m_nSize));
			}
			break;		
			
		case AK_TAIL:
			if(nNewSize > pAsk->m_nSize)
			{
				memcpy(pTemp->m_pCode, &pOldAsk->m_pCode[pAsk->m_nSize], 
								sizeof(CodeInfo) * (nNewSize - pAsk->m_nSize));
				memcpy(&pTemp->m_pCode[nNewSize - pAsk->m_nSize], pAsk->m_pCode, 
								sizeof(CodeInfo) * pAsk->m_nSize);
			}
			else
			{
				memcpy(pTemp->m_pCode, pAsk->m_pCode, sizeof(CodeInfo) * pAsk->m_nSize);
			}
			break;		
	}	
	pTemp->m_nSize = nNewSize;
	if(m_padAsk != NULL)
		delete[] m_padAsk;
	m_padAsk = szTemp;	
}

void CReadHqData::MakeSingleReportData(long lAheadType, long lAfterType, ReportTotalData* pData, 
					CodeInfo* &pciInfo, int nNumber, FileNowData* pfNowData, char cCodeType,
					int nFirst, int nTotal, long* plResult, short* pIndex, long lSize)
{
	long lType;
	if(lAheadType != 0)
	{
		lType = lAheadType;
	} 
	else if(lAfterType != 0)
	{
		lType = lAfterType;
	}
	else
	{
		return;
	}
	switch(lType)
	{
		case RT_RISE:					//涨幅排名
		case RT_FALL:					//跌幅排名
			ComputerRise(nFirst,nTotal,cCodeType,plResult);
			break;
		case RT_5_RISE:					//5分钟涨幅排名
		case RT_5_FALL:					//5分钟跌幅排名
			ComputerMinuteRise(nFirst,nTotal,cCodeType,plResult,5);
			break;
		case RT_AHEAD_PRICE:			//成交价震幅正序排名
		case RT_AFTER_PRICE:			//成交价震幅倒序排名
			ComputerPrice(nFirst,nTotal,cCodeType,plResult);
			break;
		case RT_AHEAD_VOLBI:			//成交量变化(量比)正序排名
		case RT_AFTER_VOLBI:			//成交量变化(量比)倒序排名
			ComputerVolBi(nFirst,nTotal,cCodeType,plResult);
			break;
		case RT_AHEAD_VOLUME:			//成交量正序排名
		case RT_AFTER_VOLUME:			//成交量倒序排名
			ComputerVolume(nFirst,nTotal,cCodeType,plResult);
			break;
		case RT_AHEAD_MONEY:			//资金流向正序排名
		case RT_AFTER_MONEY:			//资金流向倒序排名
			ComputerMoney(nFirst,nTotal,cCodeType,plResult);
			break;
		case RT_AHEAD_COMM:				//买卖量差(委比)正序排名
		case RT_AFTER_COMM:				//买卖量差(委比)倒序排名
			ComputerComm(nFirst,nTotal,cCodeType,plResult);
			break;
		default:
			return;	
	}			
	
	for(int i=0; i < nTotal; i++)
		pIndex[i] = nFirst + i;
	QuickSortDescend(0,nTotal-1, pIndex, plResult);
  	for(i = nTotal - 1; i >= 0 && plResult[i] == 0x80000000; i--);
	nTotal = i + 1;
	//if(nNumber > nTotal)
	//   nNumber = nTotal;
	int nIndex;
	if(lAheadType)
	{
		SendReportTotalData* psRptData = pData->m_prptData;
		pData->m_lType = lAheadType;
		for(i = 0; i < nNumber; i++)
		{
 			if(i >= nTotal)
			{
				memset(pciInfo, 0, sizeof(CodeInfo));
				memset(psRptData, 0, sizeof(SendReportTotalData));
				memset(&psRptData->m_ciStockCode, SHBourse, sizeof(CodeInfo));
			}
			else
			{
				nIndex = pIndex[i];
				_hmemcpy(pciInfo,&pfNowData[nIndex].m_stStockInfo.m_ciStockCode,
								sizeof(CodeInfo));

				_hmemcpy(&psRptData->m_ciStockCode,pciInfo,
								sizeof(CodeInfo));
				psRptData->m_lNewPrice = pfNowData[nIndex].m_stStockData.m_lNewPrice;
				psRptData->m_lValue    = plResult[i];
			}
			pciInfo++;
			psRptData++;		
		}
		Send(pData,lSize);
	}
	if(lAfterType)
	{
		SendReportTotalData* psRptData = pData->m_prptData;
		pData->m_lType = lAfterType;
		for(int j = 0; j < nNumber; j++)
		{
 			i = nTotal - j - 1;
 			if(i < 0)
			{
				memset(pciInfo, 0, sizeof(CodeInfo));
				memset(psRptData, 0, sizeof(SendReportTotalData));
				memset(&psRptData->m_ciStockCode, SHBourse, sizeof(CodeInfo));
			}
			else
			{
 				nIndex = pIndex[i];
				_hmemcpy(pciInfo,&pfNowData[nIndex].m_stStockInfo.m_ciStockCode,
								sizeof(CodeInfo));

				_hmemcpy(&psRptData->m_ciStockCode,pciInfo,
								sizeof(CodeInfo));
				psRptData->m_lNewPrice = pfNowData[nIndex].m_stStockData.m_lNewPrice;
				psRptData->m_lValue    = plResult[i];
			}
			pciInfo++;
			psRptData++;		
		}
		Send(pData,lSize);
	}
}	

void CReadHqData::OnReceivedNoticeText(AskData* pAsk)
{
	if(pAsk->m_nSize <= 0)
		return;
	if(szNoticeText != NULL)
		delete[] szNoticeText;
	
	nNewNoticeTextLen = pAsk->m_nSize + 1;
	szNoticeText = (unsigned char*)new char[nNewNoticeTextLen];
	memcpy(szNoticeText, pAsk->m_pCode, pAsk->m_nSize);
	szNoticeText[pAsk->m_nSize] = '\0';
	nOldNoticeTextLen = 0;			
	CString strFileName = FileQsxxName;
	int nPos = strFileName.ReverseFind('\\');
	if(nPos > 0)
	{
		strFileName = strFileName.Left(nPos + 1);
		strFileName += "notice.txt";
		IsNewNoticeText();
		FILE* fp = ssfsopen(strFileName, "ab", _SH_DENYNO);
		if(fp != NULL)
		{
			fprintf(fp, "%s\r\n", "==========================");
			CTime tmNow = CTime::GetCurrentTime();
			fprintf(fp, "%d-%02d-%02d  %02d:%02d:%02d\r\n",
						tmNow.GetYear(), tmNow.GetMonth(), tmNow.GetDay(),
						tmNow.GetHour(), tmNow.GetMinute(), tmNow.GetSecond());
			fwrite(pAsk->m_pCode, sizeof(char), pAsk->m_nSize, fp);
			fprintf(fp, "\r\n");
			fclose(fp);
		}
	}
}

//盘后数据处理
extern void DoReceivedPanHouAsk(CPHRequest* pRequest, CStringArray& fpArray);

void CReadHqData::OnReceivedPanHouAsk(void* pAsk)
{
	if(m_nPosition == RH_CLIENT)
		return;
	CPHRequest* pRequest = (CPHRequest*)pAsk;
	if((pRequest->m_phHead.m_nType != PH_ASK) && !bInitDataEnd)
		return;
	if(GetTime() < biSZInfo.m_stType[0].m_nTotalTime)
	{
		SendPrompData("交易时间内不能进行盘后数据下载！");
		return;
	}
	else
	{
		CTime tmNow = CTime::GetCurrentTime();
		short nMinute = tmNow.GetHour() * 60 + tmNow.GetMinute();
		short nDiff = nMinute - biSZInfo.m_stType[0].m_nAfterCloseTime;
		if(nDiff > 0 && nDiff < 30)
		{
			SendPrompData("主机正在进行盘后处理，请二十分钟后再进行盘后数据下载！");
			return;
		}
	}
	//biSHInfo
	CPanHouHead phHead;
	memcpy(&phHead, &pRequest->m_phHead, sizeof(CPanHouHead));
	phHead.m_nType = PH_START | PH_REPLY;
	Send(&phHead, sizeof(CPanHouHead));

	CStringArray fpArray;
	DoReceivedPanHouAsk(pRequest, fpArray);
	long lTotalSize = 0;
	struct _stat stBuff;
	for(int i = 0; i < fpArray.GetSize(); i++)
	{
		if(_stat(fpArray[i], &stBuff) == 0)
		{
			lTotalSize += stBuff.st_size;
		}
	}
	CPHLengthData lgData;
	memcpy(&lgData.m_phHead, &pRequest->m_phHead, sizeof(CPanHouHead));
	lgData.m_lTotalSize = lTotalSize;
	lgData.m_lTotalTime = 0;
	lgData.m_phHead.m_nType = PH_LENGTH | PH_REPLY;
	Send(&lgData, sizeof(CPHLengthData));
	
	char _huge* pBuffer;
	FILE* fp;

	for(i = 0; i < fpArray.GetSize(); i++)
	{
		fp = ssfsopen(fpArray[i], "rb", _SH_DENYNO);
		if(fp != NULL)
		{
			lTotalSize = _filelength(fileno(fp));
			if(lTotalSize > 0)
			{
				pBuffer = (char _huge*)GlobalAllocPtr(GMEM_MOVEABLE|GMEM_ZEROINIT, lTotalSize);
				MyReadFile(pBuffer, 1, lTotalSize, fp);
				Send(pBuffer, lTotalSize);
				GlobalFreePtr(pBuffer);
			}
			fclose(fp);
			remove(fpArray[i]);
		}
	}

	phHead.m_nType = PH_END | PH_REPLY;
	Send(&phHead, sizeof(CPanHouHead));
}

