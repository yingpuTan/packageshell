#include "stdafx.h"
#include <windowsx.h>
#include <share.h>
#include <io.h>
#include <direct.h>
#include <dos.h>
#include <sys\stat.h>
#include <afxmt.h>

#include "fileobj.h"
#include "version.h"
#include "hqmanage.h"
#include "tools.h"
#include "zmcomm3.h"
#include "phcomm3.h"
#include "ZipPack.h"
#include "message.h"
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

#define MAX_STEP			(int)(60 * 3)
#define MAXERRORCOUNT		10

/////////////////////////////////////////////////////////////////////////////

extern void WriteErrorData(const char* pszMessage, void* pData, int nLen, BOOL bTime = TRUE);
/////////////////////////////////////////////////////////////////////////////
//CStockCodeArray
IMPLEMENT_SERIAL(CStockCodeArray, CPtrArray, 0)
CStockCodeArray::CStockCodeArray() : CPtrArray()
{
	m_nType  = 0;
	m_nIndex = 0;
	m_fpDay  = new CStockDayFile;
}

CStockCodeArray::~CStockCodeArray()
{
	if(m_fpDay != NULL)
	{
		delete m_fpDay;
	}
	DeleteAll();
}

CodeInfo* CStockCodeArray::GetAt(int nIndex) const
{
	if(nIndex < 0 || nIndex >= m_nSize)
	{
		return NULL;
	}
	return (CodeInfo*)CPtrArray::GetAt(nIndex);
}

CodeInfo* CStockCodeArray::operator[](int nIndex) const
{
	return GetAt(nIndex);
}
void CStockCodeArray::DeleteAll()
{
	CodeInfo* pData;
	for(int i = 0; i < m_nSize; i++)
	{
		pData = (CodeInfo*)m_pData[i];
		if(pData != NULL)
		{
			delete[] pData;
		}
	}
	SetSize(0);      
}

int CStockCodeArray::Add(CodeInfo* pCode, int nSize)
{
	if(pCode == NULL || nSize <= 0)
	{
		return -1;
	}
	int nIndex = 0;
	for(int i = 0; i < nSize; i++)
	{
		if(FindCodeInfo(&pCode[i], nIndex) < 0 && nIndex >= 0)
		{
			CodeInfo* pNew = new CodeInfo;
			memcpy(pNew, &pCode[i], sizeof(CodeInfo));
			CPtrArray::InsertAt(nIndex, pNew);
		}
	}
	return 0;
}

int CStockCodeArray::Delete(CodeInfo* pCode, int nSize)
{
	if(pCode == NULL)
	{
		return -1;
	}
	int nIndex = 0;
	for(int i = 0; i < nSize; i++)
	{
		if(FindCodeInfo(&pCode[i], nIndex) == 0 && nIndex >= 0)
		{
			CodeInfo* pNew = GetAt(nIndex);
			CPtrArray::RemoveAt(nIndex);
			delete[] pNew;
		}
	}
	return 0;
}

int CStockCodeArray::CompCodeArray(CodeInfo* pCode, int nSize, CodeInfo* pSelected, int nMode)
{
	CStockCodeArray scArray;
	if(scArray.Add(pCode, nSize) <= 0 || pSelected == NULL)
	{
		return -1;
	}
	CStockCodeArray* pArray = NULL;
	int nRet = -1;
	if(nMode == -1)
	{
		pArray = &scArray;
	}
	else if(nMode == 0)
	{
		pArray = GetSize() < scArray.GetSize() ? this : &scArray;
		nRet = 0;
	}
	else
	{
		pArray = this;
	}
	int nIndex, nSel = 0;
	nSize = pArray->GetSize();
	CodeInfo* pData;
	for(int i = 0; i < nSize; i++)
	{
		pData = GetAt(i);
		if(pArray->FindCodeInfo(pData, nIndex) == nRet)
		{
			memcpy(&pSelected[nSel++], pData, sizeof(CodeInfo));
		}
	}
	return nSel;
}

BOOL CStockCodeArray::FindCodeInfo(CodeInfo* pCode)
{
	int nIndex;
	return FindCodeInfo(pCode, nIndex) == 0 ? TRUE : FALSE;
}

int CStockCodeArray::FindCodeInfo(CodeInfo* pCode, int& nIndex)
{
	int nHigh = GetSize() - 1;
	int nLow = 0, nMid;
	CodeInfo* pData;
	if(nHigh < 0)
	{
		nIndex = 0;
		return -1;
	}
	do
	{
		nMid = (nLow + nHigh) / 2;
		pData = GetAt(nMid);
//		int nRet = memcmp(pData, pCode, sizeof(CodeInfo));
		int nRet = CNowDataFile::cmpcode(pData, pCode);
		if(nRet == 0)
		{
			nIndex = nMid;
			return 0;
		}
		else if(nRet > 0)
		{
			nHigh = nMid - 1;
		}
		else
		{
			nLow  = nMid + 1;
		}
	}while (nLow <= nHigh);
	nIndex = nLow;
	return -1;
}

/////////////////////////////////////////////////////////////////////////////
//Lead
#define NOLEAD			12345
#define LD_PREV			1
#define LD_NEW			2
#define LD_RISE			3
#define LD_FALL			4
/////////////////////////////////////////////////////////////////////////////
extern BOOL CheckMessageQueue(CWnd* pMsgWnd = NULL);
extern void RegulatePathString(CString& strPath);
extern PF_UPDATEDATABASE g_pfUpdateDataBase;

static LRESULT SendSafeMessage(CWnd* pWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	if(pWnd != NULL && ::IsWindow(pWnd->m_hWnd))
	{
		return pWnd->SendMessage(message, wParam, lParam);
	}
	return 0;
}

static BOOL ConvertTime(CTime& tm, BOOL bBegin, short nPeriod)
{
	int nDay = 0;
	switch(nPeriod & 0xFF)
	{
		case WEEK:
		{
			nDay = tm.GetDayOfWeek();
			if(bBegin)
			{
				nDay = 2 - nDay;
				if(nDay > 0)
				{
					nDay = -6;
				}
			}
			else
			{
				nDay = 8 - nDay;
				if(nDay > 6)
				{
					nDay = 0;
				}
			}
			break;
		}
		case MONTH:
		{
			nDay = tm.GetDay();
			if(bBegin)
			{
				nDay = 1 - nDay;
			}
			else
			{
				if(nDay > 15)
				{
					nDay = 20;
				}
				else
				{
					nDay = 32;
				}
				tm += CTimeSpan(nDay, 0, 0, 0);
				if(!ConvertTime(tm, TRUE, MONTH))
				{
					return FALSE;
				}
				nDay = -1;
			}
			break;
		}
		default:
		{
			return FALSE;
		}
	}
	if(nDay > 0)
	{
		tm += CTimeSpan(nDay, 0, 0, 0);
	}
	else if(nDay < 0)
	{
		tm -= CTimeSpan(-nDay, 0, 0, 0);
	}
	return TRUE;
}
/////////////////////////////////////////////////////////////////////////////
//CWordVoice
CWordVoice::CWordVoice()
{
	m_pWordVoice = NULL;
	m_nTotalWord = 0;
}

CWordVoice::~CWordVoice()
{
	End();
}

BOOL CWordVoice::ReadVoiceLib(const char* fileName)
{
	FILE* fp;
	CString strFileName;
	if(fileName == NULL || fileName[0] == '\0')
	{
		strFileName = ".\\voice.lib";
	}
	else
	{
		strFileName = fileName;
	}
	fp = fopen(strFileName,"rb");
	if(fp == NULL)
	{
		m_strErrorMessage.Format(MSG_CANT_OPEN, strFileName);
		return FALSE;
	}
	fseek(fp,0,SEEK_END);
	int nTotalWord = (int)ftell(fp) / sizeof(WordVoice);
	if(nTotalWord <= 0)
	{
		fclose(fp);
		m_strErrorMessage.Format(MSG_ERROR_FILETYPE, strFileName);
		return FALSE;
	}
	WordVoice* pWordVoice = new WordVoice[nTotalWord];
	if(pWordVoice == NULL)
	{
		fclose(fp);
		m_strErrorMessage.LoadString(MSG_NOMEM_VOICE);
		return FALSE;
	}

	fseek(fp,0,SEEK_SET);
	fread(pWordVoice, sizeof(WordVoice), nTotalWord, fp);
	fclose(fp);
	End();
	m_pWordVoice = pWordVoice;
	m_nTotalWord = nTotalWord;
	return TRUE;
}

void CWordVoice::End()
{
	if(m_pWordVoice != NULL)
	{
		delete[] m_pWordVoice;
		m_pWordVoice = NULL;
		m_nTotalWord = 0;
	}
}

BOOL CWordVoice::WordToPYJC(const char* pcWord, char* pcVoice, int nSize)
{
	pcVoice[0] = '\0';
	if(m_pWordVoice == NULL || m_nTotalWord == 0)
	{
		m_strErrorMessage.LoadString(MSG_NO_VOICE_DATA);
		return FALSE;
	}
	char * s;
 	int pcNo;
	unsigned short InCode;
	
 	s = (char*)pcWord;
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
		pcNo = BinarySearch(InCode);
		if(( pcNo >= 0 ) && (pcNo < m_nTotalWord))
		{
 			pcVoice[j++] = m_pWordVoice[pcNo].cVoice[0]; 
			if(j >= 4)
			{
				return TRUE;
			}
		}
	} 
	return TRUE;
}

BOOL CWordVoice::WordToVoice(const char* pcWord,char* pcVoice)
{
	pcVoice[0] = '\0';
	if(m_pWordVoice == NULL || m_nTotalWord == 0)
	{
		m_strErrorMessage.LoadString(MSG_NO_VOICE_DATA);
		return FALSE;
	}
	char * s;
 	int pcNo;
	unsigned short InCode;
	
 	s = (char*)pcWord;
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
		pcNo = BinarySearch(InCode);
		if(( pcNo >= 0 ) && (pcNo < m_nTotalWord))
		{
 			strcat(pcVoice, m_pWordVoice[pcNo].cVoice);
			strcat(pcVoice,";");
		}
	}
	return TRUE;
}

int CWordVoice::BinarySearch(unsigned short searchVal)
{
	if(m_pWordVoice == NULL || m_nTotalWord == 0)
	{
		return -1;
	}
	int nMedian,nLow = 0;
 	int nHigh = m_nTotalWord - 1;
	do
	{
		nMedian = (nLow + nHigh) / 2;
		if(searchVal > m_pWordVoice[nMedian].uWord)
		{
			nLow = nMedian + 1;
		}
		else 
		{
			nHigh = nMedian - 1;
		}
	}while(! (searchVal == m_pWordVoice[nMedian].uWord || nLow > nHigh));

	return (searchVal == m_pWordVoice[nMedian].uWord) ? nMedian : -1;
}

/////////////////////////////////////////////////////////////////////////////
//CBourseData
CBourseData::CBourseData()
{
	m_phOldBuff = NULL;
	m_phNewBuff = NULL;

	m_phInfoBuff     = NULL;
	m_pNowChangeFlag = NULL;
	m_plCurrent      = NULL;
	m_pLead			 = NULL;

	m_nCode = 0;

	m_nStockInfoFlag = 0;
	m_nInitDataFlag  = 0;
	
	m_cBourseCode = 0;	
	m_nCodeLen    = 0;
	m_nOpenFileType   = PF_DISK_FILE;
	m_nPhOpenFileType = PF_DISK_FILE;

	m_pWordVoice = NULL;
	m_cBigMainIndex = 0;

	for(int i = 0; i < SC_MAX; i++)
	{
		m_fPriceRate[i] = 1;
	}
	memset(&m_icData, 0, sizeof(IndexCompuData) * SC_MAX);
	m_pDataMutex = new CMutex;

	m_nCacheHoldDay = 0;
	m_nSteps = 0;

	m_nMaxData = 20;
	m_nSortInterval = 20;

	m_nReceivedTotal = 0;
	m_nErrorCount    = 0;

	m_nMaxDownloadSize = 10;

	m_lLastReceived = 0;
	m_lLastSession  = 0;

	m_bLocalTime = TRUE;

	m_pDebtData = NULL;
	m_lDebtSize = 0;
	m_nDebtStructSize = 0;
	m_bCorrupt = FALSE;
}

CBourseData::~CBourseData()
{
	End();
	if(m_pDataMutex)
	{
		delete m_pDataMutex;
	}
}

short CBourseData::GetStockBegin(char cCodeType)
{
	int nBegin = m_biInfo.GetStockBegin(cCodeType);
	if(nBegin >= m_nCode)
	{
		nBegin = 0;
	}
	return nBegin;
}

short CBourseData::GetStockTotal(char cCodeType, short nLow)
{
	if(nLow < 0)
	{
		nLow = 0;
	}
	int nTotal = m_biInfo.GetStockTotal(cCodeType) + nLow;
	if(nTotal > m_nCode)
	{
		nTotal = m_nCode;
	}
	return nTotal;
}

BOOL CBourseData::Create(char cBourseCode, const char* szPath, const char* szVersion, 
						 CWordVoice* pWordVoice, int nOpenFileType, BOOL bInit)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	try
	{
		if(szPath == NULL || szPath[0] == '\0')
		{
			m_strErrorMessage.LoadString(MSG_NO_PATH);
			throw m_strErrorMessage;
		}
		CString strPath = szPath;
		RegulatePathString(strPath);
		if(szVersion == NULL || szVersion[0] == '\0')
		{
			m_strVersion = "GW2.00";
		}
		else
		{
			m_strVersion = _strupr((char*)szVersion);
		}
		m_strHqDataPath = strPath;
		m_strPhParentDataPath = strPath + "data\\";
		int nVersionOffset = 0;
		if(m_strVersion == "GW2.00")
		{
			m_strHqDataPath += "dat\\";
		}
		else
		{
			if(m_strVersion == "QL4.00")
			{
				m_strHqDataPath += "sysdata\\realtime\\";
			}
			else
			{
				m_strHqDataPath += "lond\\dat\\";
			}
			if((m_strVersion == "QL3.04") || (m_strVersion == "QL3.06"))
			{
				nVersionOffset = 4;
			}
			else if(m_strVersion == "QL3.08")
			{
				nVersionOffset = 8;
			}
			else if(m_strVersion == "QL4.00")
			{
				nVersionOffset = 34;
			}
		}
		if(!((nOpenFileType & PF_OPEN_ONLY) || (nOpenFileType & PF_READ_ONLY) || 
			 (nOpenFileType & OT_PART_CREAT)))
		{
			_smkdir(m_strHqDataPath);
		}
		switch(cBourseCode)
		{
			case SH_Bourse:
			{
				m_strPhPathName = "shase\\";
				m_strBourseName = "上海证券交易所";
				m_nCodeLen = 6;
				break;
			}
			case SZ_Bourse:
			{
				m_strPhPathName = "sznse\\";
				m_strBourseName = "深圳证券交易所";
				m_nCodeLen = 4;
				break;
			}
		}
		m_cBourseCode = cBourseCode;
		if(pWordVoice != NULL)
		{
			m_pWordVoice = pWordVoice;
		}
		m_nOpenFileType   = nOpenFileType;
		m_nPhOpenFileType = nOpenFileType;
		
		//m_strDiskCacheParentPath = GetPhParentDataPath();
		CString strFileName = GetDiskCachePath();
		if(!((nOpenFileType & PF_OPEN_ONLY) || (nOpenFileType & PF_READ_ONLY)))
		{
			_smkdir(strFileName);
		}

		strFileName = GetDiskCacheFileName();
		m_fCache.Open(strFileName, PF_MEM_FILE);

		strFileName = GetHqDataFile(MP_HQ_INFO);
		if(!m_fInfo.Open(strFileName, m_nOpenFileType))
		{
			m_strErrorMessage.Format(MSG_CANT_OPEN, strFileName);
			throw  m_strErrorMessage;
		}
		strFileName = GetHqDataFile(MP_HQ_NOW);
		if(!m_fNow.Open(strFileName, m_nOpenFileType, nVersionOffset))
		{
			m_strErrorMessage.Format(MSG_CANT_OPEN, strFileName);
			throw m_strErrorMessage;
		}
		strFileName = GetHqDataFile(MP_HQ_MINUTE);
		if(!m_fMinute.Open(strFileName, m_nOpenFileType))
		{
			m_strErrorMessage.Format(MSG_CANT_OPEN, strFileName);
			throw m_strErrorMessage;
		}
		strFileName = GetHqDataFile(MP_HQ_TRACE);
		if(!m_fTrace.Open(strFileName, m_nOpenFileType))
		{
			m_strErrorMessage.Format(MSG_CANT_OPEN, strFileName);
			throw m_strErrorMessage;
		}
		strFileName = GetHqDataFile(MP_HQ_HISMMP);
		if(!m_fHismmp.Open(strFileName, m_nOpenFileType))
		{
			m_strErrorMessage.Format(MSG_CANT_OPEN, strFileName);
			//throw m_strErrorMessage;
		}
	}
	catch(CString str)
	{
		lock.Unlock();
		return FALSE;
	}
	lock.Unlock();
	if(bInit && !InitData())
	{
		return FALSE;
	}
	return TRUE;
}

void CBourseData::SetPriceRate(double fRate, short nIndex)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(nIndex >= 0 && nIndex < SC_MAX)
	{
		m_fPriceRate[nIndex] = fRate;
	}
	lock.Unlock();
}

void CBourseData::SetOpenFileType(int nMode, int nOpenFileType)
{
	if(nMode == SV_PHDATA)
	{
		CSingleLock lock(m_pDataMutex);
		lock.Lock();
		m_nPhOpenFileType = nOpenFileType;
		lock.Unlock();
	}
}

int CBourseData::GetOpenFileType(int nMode)
{
	int nOpenFileType = 0;
	switch(nMode)
	{
		case SV_SSDATA:
		{
			nOpenFileType = m_nOpenFileType;
			break;
		}
		case SV_PHDATA:
		{
			nOpenFileType = m_nPhOpenFileType;
			break;
		}
	}
	return nOpenFileType;
}

extern BOOL ConverBourseInfo(BourseInfo* pBiInfo, char* pBuffer);

BOOL CBourseData::ReadBourseInfo(BourseInfo* pBiInfo)
{
	if(pBiInfo == NULL)
	{
		return FALSE;
	}
	m_fInfo.SeekToBegin();
	if(m_strVersion != "QL4.00")
	{
		if(m_fInfo.Read(pBiInfo, sizeof(BourseInfo)) == sizeof(BourseInfo))
		{
			return TRUE;
		}
	}
	else
	{
		long lLength = m_fInfo.GetLength();
		if(lLength > 0)
		{
			char* pBuffer = new char[lLength];
			lLength = m_fInfo.Read(pBuffer, lLength);
			BOOL bRet = ConverBourseInfo(pBiInfo, pBuffer);
			delete[] pBuffer;
			return bRet;
		}
	}
	return FALSE;
}

BOOL CBourseData::InitData()
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	BOOL bRet = FALSE;
	try
	{
 		BourseInfo biInfo;
		CString strFileName;
		if(!ReadBourseInfo(&biInfo))
		{
			strFileName = m_fInfo.GetFilePath();
			m_strErrorMessage.Format(MSG_ERROR_FILETYPE, strFileName);
			throw  m_strErrorMessage;
		}
		
		int nCode = (int)m_fNow.GetCodeAmount();
		if(nCode <= 0)
		{
			strFileName = m_fNow.GetFilePath();
			m_strErrorMessage.Format(MSG_ERROR_FILETYPE, strFileName);
			throw  m_strErrorMessage;
		}
		FileNowData* pData = (FileNowData*)GlobalAllocPtr(GHND, nCode * sizeof(FileNowData));
 		if(m_fNow.ReadAllNowData(pData, nCode) != nCode)
		{
			m_strErrorMessage.Format(MSG_ERROR_DATATYPE, strFileName);
			GlobalFreePtr(pData);
			throw  m_strErrorMessage;
		}
		if(pData->m_stStockInfo.m_cVersion >= 0)
		{
			for(int i = 0; i < nCode; i++)
			{
				if(CNowDataFile::ClassVolumn(&pData[i], NULL))
				{
					pData[i].m_stStockData.m_lOutside = pData[i].m_stStockData.m_lTotal;
				}
			}
		}
		bRet = InitData(&biInfo, pData, nCode);
		GlobalFreePtr(pData);
		if(bRet)
		{
			DeleteDiskCache();
		}
	}
	catch(CString str)
	{
		bRet = FALSE;
	}
	lock.Unlock();
	return bRet;
}

int CBourseData::DeleteDiskCache()
{
	CString strPath = GetDiskCachePath();
	CString strCacheName = GetDiskCacheFileName();
	int nRet = m_fCache.DeleteCacheIndex(strPath, strCacheName, m_nCacheHoldDay);
	m_fCache.WriteToDisk(strCacheName);
	/*
	char szLog[256];
	sprintf(szLog, "Delete disk cache : %d", nRet);
	WriteErrorData(szLog, NULL, 0);
	*/
	return nRet;
}

BOOL CBourseData::InitData(BourseInfo* pbInfo, FileNowData* pData, int nCode)
{
	if(m_nInitDataFlag & HQ_INITDATAOK)
	{
		End();
	}

	try
	{
		m_strErrorMessage.Empty();
		m_biInfo.BuildData(pbInfo, nCode);
		m_fInfo.SeekToBegin();
		m_fInfo.Write(&m_biInfo, sizeof(CBourseInfo));

		m_nCode = m_biInfo.GetStockTotal(SC_MAX);
		m_pNowChangeFlag = (unsigned char*)GlobalAllocPtr(GHND, m_nCode);
		m_plCurrent      = (long*)GlobalAllocPtr(GHND, m_nCode * sizeof(long));
		m_pLead          = (CalcLeadData*)GlobalAllocPtr(GHND, m_nCode * sizeof(CalcLeadData));

		long lSize = (long)m_nCode * sizeof(FileNowData);
		m_phOldBuff = (FileNowData*)GlobalAllocPtr(GHND, lSize);
		m_phNewBuff = (FileNowData*)GlobalAllocPtr(GHND, lSize);
		if(!m_pNowChangeFlag || !m_phOldBuff || !m_phNewBuff)
		{
			m_strErrorMessage.LoadString(MSG_NOMEM_HQ);
			throw  m_strErrorMessage;
		}

 		memcpy(m_phNewBuff, pData, lSize);
 		memcpy(m_phOldBuff, pData, lSize);

		lSize = (long)m_nCode*(long)sizeof(StockInitInfo);
		m_phInfoBuff = (StockInitInfo*)GlobalAllocPtr(GHND, lSize);
		if(m_phInfoBuff == NULL)
		{
			m_strErrorMessage.LoadString(MSG_NOMEM_HQ);
			throw m_strErrorMessage;
		}

		FileNowData* phNew    = m_phNewBuff;
		StockInitInfo* phInfo = m_phInfoBuff;

		m_nCodeLen = 6;

		InitDebtData();

		CSupperFileObj cdpFile;
		CString strFileName = GetCdpFile();
		StockCdp* pCdp = NULL;
		lSize = 0;
		if(cdpFile.Open(strFileName, m_nOpenFileType))
		{
			lSize = cdpFile.GetLength();
			if(lSize > 0)
			{
				pCdp = (StockCdp*)GlobalAllocPtr(GHND, lSize);     
				cdpFile.Read(pCdp, lSize);
			}
			cdpFile.Close();
		}
		int j = 0;
		int nTotalCdp = (int)lSize / sizeof(StockCdp);
		memset(&m_icData, 0, sizeof(IndexCompuData) * SC_MAX);
		char cCodeType;
		for(int i = 0; i < m_nCode; i++)
		{
			memcpy(phInfo, phNew, sizeof(StockInfoBase));
			for(j = 0; j < nTotalCdp; j++)
			{
				if(memcmp(phInfo->m_ciStockCode.m_cCode, pCdp[j].m_cCode, m_nCodeLen) == 0)
				{
					phInfo->m_l5DayVol = pCdp[j].m_l5DayVol;
					break;
				}
			}
			if(phNew->m_stStockInfo.m_cPYJC[0] != '\0')
			{
				memcpy(phInfo->m_cPyjc, phNew->m_stStockInfo.m_cPYJC, sizeof(phInfo->m_cPyjc));
			}
			else if(m_pWordVoice != NULL)
			{
				m_pWordVoice->WordToPYJC(phInfo->m_cStockName, phInfo->m_cPyjc, 8);
				memcpy(phNew->m_stStockInfo.m_cPYJC, phInfo->m_cPyjc, sizeof(phInfo->m_cPyjc));
			}	
		
			cCodeType = phNew->m_stStockInfo.m_ciStockCode.m_cCodeType;
			if((cCodeType & 0x0F) != SC_Index)
			{
 				int nIndex = cCodeType & 0x0F;
				if(nIndex < SC_MAX)
				{
					m_icData[nIndex].m_lTotal     +=  phNew->m_stStockData.m_lTotal;
					m_icData[nIndex].m_lOutside   +=  phNew->m_stStockData.m_lOutside;
					m_icData[nIndex].m_fAvgPrice  +=  phNew->m_stStockData.m_fAvgPrice;
					m_icData[nIndex].m_lBuyCount  +=  phNew->m_stStockData.m_lBuyCount1+
													  phNew->m_stStockData.m_lBuyCount2+
													  phNew->m_stStockData.m_lBuyCount3+
													  phNew->m_stStockData.m_lBuyCount4+
													  phNew->m_stStockData.m_lBuyCount5;
					m_icData[nIndex].m_lSellCount +=  phNew->m_stStockData.m_lSellCount1+
													  phNew->m_stStockData.m_lSellCount2+
												      phNew->m_stStockData.m_lSellCount3+
												      phNew->m_stStockData.m_lSellCount4+
												      phNew->m_stStockData.m_lSellCount5;
				}
				else
				{
					TRACE("Error = CBourseData::InitData(BourseInfo*, FileNowData*, int) SC_Index < 0 \n");
				}
				if(phNew->m_stStockData.m_lNewPrice != 0)
				{
					m_pNowChangeFlag[i] &= 0xF0;
					m_pNowChangeFlag[i] = (phNew->m_stStockData.m_lNewPrice == phNew->m_stStockInfo.m_lPrevClose) ? SN_Level :
								(phNew->m_stStockData.m_lNewPrice > phNew->m_stStockInfo.m_lPrevClose) ? SN_Rise : SN_Fall;
				}
				m_plCurrent[i] = phNew->m_stStockData.m_lTotal;
			}
			else
			{
				int nType = phNew->m_stIndexData.m_nType;
				if(nType < 0)
				{
					phNew->m_stIndexData.m_nTotalStock1 = 0;
					phNew->m_stIndexData.m_nTotalStock2 = 0;
				}
				else if(nType == 0)
				{
					phNew->m_stIndexData.m_nTotalStock1 = GetStockTotal(SC_MAX) - 
														  GetStockTotal(SC_Index);
					phNew->m_stIndexData.m_nTotalStock2 = GetStockTotal(SC_StockA) + 
														  GetStockTotal(SC_StockB);
					if(m_biInfo.IsHasType(SC_002))
					{
						phNew->m_stIndexData.m_nTotalStock2 += GetStockTotal(SC_002);
					}
				}
				else if(nType < SC_MAX)
				{
					phNew->m_stIndexData.m_nTotalStock1 = GetStockTotal(nType);
					phNew->m_stIndexData.m_nTotalStock2 = 0;
				}
			}
			phInfo++;
			phNew++;
		}

		if(pCdp != NULL)
		{
			GlobalFreePtr(pCdp);
		}
		if(g_pfUpdateDataBase != NULL)
		{
			(*g_pfUpdateDataBase)(pData, m_nCode);
		}
		m_nInitDataFlag = HQ_INITDATAOK;
	}
	catch(CString str)
	{
		End();
		return FALSE;
	}
	return TRUE;
}

void CBourseData::End()
{
	if(m_phOldBuff != NULL)
	{
		GlobalFreePtr(m_phOldBuff);
		m_phOldBuff = NULL;
	}
	if(m_phNewBuff != NULL)
	{
		GlobalFreePtr(m_phNewBuff);
		m_phNewBuff = NULL;
	}

	if(m_phInfoBuff != NULL)
	{
		GlobalFreePtr(m_phInfoBuff);
		m_phInfoBuff = NULL;
	}
	if(m_pNowChangeFlag != NULL)
	{
		GlobalFreePtr(m_pNowChangeFlag);
		m_pNowChangeFlag = NULL;
	}
	if(m_plCurrent != NULL)
	{
		GlobalFreePtr(m_plCurrent);
		m_plCurrent = NULL;
	}
	if(m_pLead != NULL)
	{
		GlobalFreePtr(m_pLead);
		m_pLead = NULL;
	}
	EmptyDebtData();
	DeleteAllSortData();
	m_nInitDataFlag = 0;
}

void CBourseData::SetTime(long lCurTime/* = -1*/, char cType/* = -1*/)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(!IsInitDataOK())
	{
		lock.Unlock();
		return;
	}
	if(lCurTime <= 0)
	{
		m_bLocalTime = TRUE;
		if(lCurTime == 0)
		{
			lock.Unlock();
			return;
		}
	}
	else
	{
		if(g_pfUpdateDataBase != NULL)
		{
			FileNowData nowData;
			memset(&nowData, 0, sizeof(nowData));
			nowData.m_stStockInfo.m_ciStockCode.m_cCodeType = m_cBourseCode;
			nowData.m_stStockData.m_lMaxPrice = lCurTime;
			nowData.m_stStockData.m_lMinPrice = m_biInfo.GetDate();
			(*g_pfUpdateDataBase)(&nowData, 1);
		}
		m_bLocalTime = FALSE;	
	}

	m_biInfo.SetTime(lCurTime, cType);
	
	m_fInfo.SeekToBegin();
	m_fInfo.Write(&m_biInfo, sizeof(CBourseInfo));
	
	lock.Unlock();
}

void CBourseData::OnTimer(CWnd* pMessageWnd/*= NULL */, CMessageGroup* pMessage/* = NULL*/, long lMode)
{
	if(m_bLocalTime)
	{
		SetTime();	
	}
	if(!(m_nSteps++ % MAX_STEP))
	{
		CSingleLock lock(m_pDataMutex);
		lock.Lock();
		if(m_nStockInfoFlag & HQ_DOPANHOUSTOP)
		{
			m_nStockInfoFlag &= ~HQ_DOPANHOUSTOP;
		}
		lock.Unlock();
		if(lMode & HQ_DOPANHOU)
		{
			DoPanHou(pMessageWnd, FALSE, pMessage, (lMode & HQ_SUNDAYDOPH));
		}
	}
	if(!(m_nSteps % 10) && !m_biInfo.IsPanhouOK())
	{
		short nLow = GetStockBegin(SC_Index);
		short nUp  = GetStockTotal(SC_Index, nLow);
		if(nLow >= 0 && nUp >= 0)
		{
			FileNowData nowData;
			for(int i = nLow; i < nUp; i++)
			{
				if(GetNowData(nowData, i))
				{
					WritePriceData(&nowData, i, 0, TRUE);
				}
			}
		}
	}
}

BOOL CBourseData::InitData2()
{
	if(InitData())
	{
		CSingleLock lock(m_pDataMutex);
		lock.Lock();
		m_nStockInfoFlag |= HQ_INITDATACHANGED;
		m_nStockInfoFlag &= ~(HQ_DOPANHOUOK | HQ_DOINGPANHOU | HQ_INITINGDATA);
		lock.Unlock();
		return TRUE;
	}
	return FALSE;
}

int CBourseData::BeforeSendData(BOOL bReadNow/* = FALSE*/)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(!IsInitDataOK())
	{
		lock.Unlock();
		InitData2();
		return 0;
	}
	m_nStockInfoFlag &= ~HQ_INITDATANEEDSEND;
 	if(m_nStockInfoFlag & HQ_INITDATACHANGED)
	{
		m_nStockInfoFlag &= ~HQ_INITDATACHANGED;
		m_nStockInfoFlag |= HQ_INITDATANEEDSEND;
	}
	if(bReadNow)
	{
		BourseInfo biInfo;
		memset(&biInfo, 0, sizeof(biInfo));
		if(ReadBourseInfo(&biInfo))
		{
			m_biInfo.BuildData(&biInfo, m_nCode);
		}
		else
		{
			m_fInfo.ReOpen();
			return 0;
		}

		FileNowData* pNew = m_phNewBuff;
		FileNowData* pOld = m_phOldBuff;

		long lCurrent;
	
	 	if(m_fNow.ReadAllNowData(m_phNewBuff, m_nCode) < 10)
		{
			m_fNow.ReOpen();
			return 0;
		}
		for(int i = 0; i < m_nCode; i++)
		{
			if(memcmp(&pNew->m_stStockInfo,&pOld->m_stStockInfo, sizeof(StockInfoBase)) != 0)
			{
				if(++m_nErrorCount < MAXERRORCOUNT)
				{
					return 0;
				}
				m_nInitDataFlag |= HQ_INITINGDATA;
				lock.Unlock();
				return m_nInitDataFlag;
			}
			if(memcmp(&pNew->m_stStockData,&pOld->m_stStockData, sizeof(StockNowData)) != 0)
			{
				m_pNowChangeFlag[i] |= SN_Changed;
				lCurrent = pNew->m_stStockData.m_lTotal - pOld->m_stStockData.m_lTotal;
				if(lCurrent != 0)
				{
					m_plCurrent[i] = lCurrent;
					if(pNew->m_stStockInfo.m_cVersion >= 0)
					{
						if(CNowDataFile::ClassVolumn(pNew, pOld))
						{
							pNew->m_stStockData.m_lOutside += lCurrent;
						}
					}
				}
				memcpy(pOld, pNew, sizeof(FileNowData));
			}
			else
			{
				m_pNowChangeFlag[i] &= ~SN_Changed;
			}
			pNew++;
			pOld++;
		}
	}
	else
	{
		for(int i = 0; i < m_nCode; i++)
		{
			m_pNowChangeFlag[i] &= ~SN_Changed;
			if(m_pNowChangeFlag[i] & SN_DChanged)
			{
				m_pNowChangeFlag[i] &= ~SN_DChanged;
				m_pNowChangeFlag[i] |= SN_Changed;
			}
		}
	}
	m_nErrorCount = 0;
	lock.Unlock();
	return 0;
}

int CBourseData::GetMinuteData(StockHistoryData* pData, int nTotal, const CodeInfo* pCode)  //读取分钟数据
{
	int nIndex = FindStockIndex(pCode);
	return GetMinuteData(pData, nTotal, nIndex);
}

int CBourseData::GetMinuteData(StockHistoryData* pData, int nTotal, short nIndex)  //读取分钟数据
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(!IsInitDataOK() || pData == NULL || nTotal < 0 || nIndex < 0)
	{
		m_strErrorMessage.LoadString(MSG_HQ_NOT_INIT);
		lock.Unlock();
		return 0;
	}
	long lOffset = m_biInfo.GetStockOffsetInHistory(nIndex) * sizeof(StockHistoryData);
	m_fMinute.Seek(lOffset, FILE_BEGIN);
	long lRead = m_fMinute.Read(pData, (long)nTotal * sizeof(StockHistoryData));
	lock.Unlock();
	nTotal = (int)(lRead / sizeof(StockHistoryData));
	for(int i = 1; i < nTotal; i++)
	{
		//if(pData[i].m_lNewPrice <= 0 || pData[i].m_lTotal <= 0)
		if(pData[i].m_lNewPrice <= 0)
		{
			memcpy(&pData[i], &pData[i - 1], sizeof(StockHistoryData));
		}
	}
	return nTotal;
}

int CBourseData::GetAllMinuteData(StockHistoryData* pData, int nTotal, short nTime)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(!IsInitDataOK() || pData == NULL || nTotal <= 0 || nTime <= 0)
	{
		m_strErrorMessage.LoadString(MSG_HQ_NOT_INIT);
		lock.Unlock();
		return 0;
	}

	StockHistoryData* pHisData = new StockHistoryData[nTime + 1];
	int nCode = 0;
	for(int i = 0; i < nTotal; i++)
	{
		nCode = GetMinuteData(pHisData, nTime + 1, i);
		if(nCode > 0)
		{
			memcpy(&pData[i], &pHisData[nCode - 1], sizeof(StockHistoryData));
		}
	}
	lock.Unlock();
	
	delete[] pHisData;
	return i;
}

void CBourseData::GetBourseInfo(CBourseInfo& biInfo)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	memset(&biInfo, 0, sizeof(CBourseInfo));
	memcpy(&biInfo, &m_biInfo, sizeof(CBourseInfo));
	lock.Unlock();
}

short CBourseData::GetBourseStockTypeCount()
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	short nCount = m_biInfo.GetTypeCount();
	lock.Unlock();
	return nCount;
}

BOOL CBourseData::GetNowData(FileNowData& nowData, const CodeInfo* pCode) //读取实时数据
{
	int nIndex = FindStockIndex(pCode);
	return GetNowData(nowData, nIndex);
}

BOOL CBourseData::GetNowData(FileNowData& nowData, int nIndex)	//读取实时数据
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	memset(&nowData, 0, sizeof(FileNowData));
	if(!IsInitDataOK() || nIndex < 0 || nIndex >= m_nCode)
	{
		m_strErrorMessage.LoadString(MSG_HQ_NOT_INIT);
		lock.Unlock();
		return FALSE;
	}
	memcpy(&nowData, &m_phNewBuff[nIndex], sizeof(FileNowData));
	if((nowData.m_stStockInfo.m_ciStockCode.m_cCodeType & 0x0F) != SC_Index)
	{
		nowData.m_stStockData.m_nVolClass = 0;
	}
	lock.Unlock();
	return TRUE;
}

long CBourseData::GetCurrentVolumn(const CodeInfo* pCode)  //读取股票当前成交量
{
	int nIndex = FindStockIndex(pCode);
	return GetCurrentVolumn(nIndex);
}

long CBourseData::GetCurrentVolumn(int nIndex)  //读取股票当前成交量
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(!IsInitDataOK() || nIndex < 0 || nIndex >= m_nCode)
	{
		m_strErrorMessage.LoadString(MSG_HQ_NOT_INIT);
		lock.Unlock();
		return 0;
	}
	long lCurrent = m_plCurrent[nIndex];
	lock.Unlock();
	return lCurrent;
}

int CBourseData::GetStockInitInfo(StockInitInfo* psiInfo, int nCode, CStockCodeArray* payCode/* = NULL*/)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(!IsInitDataOK() || psiInfo == NULL || nCode <= 0)
	{
		m_strErrorMessage.LoadString(MSG_HQ_NOT_INIT_OR_INPUT);
		lock.Unlock();
		return 0;
	}
	if(payCode == NULL)
	{
		nCode = min(nCode, m_nCode);
		memcpy(psiInfo, m_phInfoBuff, sizeof(StockInitInfo) * nCode);
	}
	else
	{
		for(int i = 0, j = 0; i < m_nCode && j < nCode; i++)
		{
			if(payCode->FindCodeInfo(&m_phInfoBuff[i].m_ciStockCode))
			{
				memcpy(&psiInfo[j++], &m_phInfoBuff[i], sizeof(StockInitInfo));
			}
		}	
		nCode = j;
	}
	lock.Unlock();
	return nCode;
}

int CBourseData::GetTraceData(StockTraceData* pData, int nTotal, const CodeInfo* pCode)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	int nIndex = FindStockIndex(pCode) - GetStockTotal(SC_Index);
	if(nIndex < 0)
	{
		m_strErrorMessage.LoadString(MSG_HQ_NOT_INIT_OR_NOCODE);
		lock.Unlock();
		return 0;
	}
	int nRet = m_fTrace.ReadTraceData(pData, nTotal, nIndex);
	lock.Unlock();
	return nRet;
}

int CBourseData::GetHisBuySellData(StockHisBuySellData* pData, int nTotal, const CodeInfo* pCode)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	int nIndex = FindStockIndex(pCode) - GetStockTotal(SC_Index);
	if(nIndex < 0)
	{
		m_strErrorMessage.LoadString(MSG_HQ_NOT_INIT_OR_NOCODE);
		lock.Unlock();
		return 0;
	}
	int nRet = m_fHismmp.ReadHisBuySellData(pData, nTotal, nIndex);
	lock.Unlock();
	return nRet;
}

int CBourseData::GetCurrentTraceData(StockTraceData* pData, int nTotal, const CodeInfo* pCode) //读取最近nTotal笔成交明细
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	int nIndex = FindStockIndex(pCode) - GetStockTotal(SC_Index);
	if(nIndex < 0)
	{
		m_strErrorMessage.LoadString(MSG_HQ_NOT_INIT_OR_NOCODE);
		lock.Unlock();
		return 0;
	}
	int nRet = m_fTrace.ReadCurTraceData(pData, nTotal, nIndex);
	lock.Unlock();
	return nRet;
}

int CBourseData::FindStockIndex(const CodeInfo* pCode)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(!IsInitDataOK() || (pCode == NULL) || !(pCode->m_cCodeType & m_cBourseCode))
	{
		lock.Unlock();
		return -1;
	}
	short nLow = GetStockBegin(pCode->m_cCodeType);
	short nUp  = GetStockTotal(pCode->m_cCodeType, nLow);
	if(nLow < 0 || nUp < 0)
	{
		lock.Unlock();
		return -1;
	}
	for(int i = nLow; i < nUp; i++)
	{
 		if(!memcmp(m_phInfoBuff[i].m_ciStockCode.m_cCode, pCode->m_cCode, m_nCodeLen))
    	{
			lock.Unlock();
			return i;
		}
	}
	lock.Unlock();
	return -1;
}

int CBourseData::FindChangedStockIndex(const CodeInfo* pCode)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	int nIndex = FindStockIndex(pCode);
	if((nIndex >= 0) && !(m_pNowChangeFlag[nIndex] & SN_Changed))
	{
		nIndex = -1;
	}
	lock.Unlock();
	return nIndex;
}

BOOL CBourseData::IsNeedInitData()
{ 
	BOOL bRet;
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	bRet = m_nStockInfoFlag & HQ_INITDATANEEDSEND; 
	lock.Unlock();
	return bRet;
}

BOOL CBourseData::IsInitDataOK() 
{ 
	BOOL bRet;
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	bRet = (m_nInitDataFlag == HQ_INITDATAOK); 
	lock.Unlock();
	return bRet;
}

BOOL CBourseData::IsBigDataChanged()
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(!IsInitDataOK())
	{
		lock.Unlock();
		return FALSE;
	}
	short nLow = GetStockBegin(SC_Index);
	short nUp  = GetStockTotal(SC_Index, nLow);
	if(nLow >= 0 && nUp >= 0)
	{
		for(int i = nLow; i < nUp; i++)
		{
 			if(m_pNowChangeFlag[i] & SN_Changed)
    		{
				lock.Unlock();
				return TRUE;
			}
		}
	}
	lock.Unlock();
	return FALSE;
}

extern long TimeToYMD(time_t t);
BOOL CBourseData::IsTradeTime()
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	
	BOOL bRet = FALSE;
	StockType* pType = m_biInfo.GetStockType(0);
	if(pType != NULL)
	{
		CTime cur = CTime::GetCurrentTime();
		long lDate = TimeToYMD(cur.GetTime());
		if(lDate == m_biInfo.GetDate())
		{
			int nMinute = cur.GetMinute() + cur.GetHour() * 60;

			if((nMinute >= pType->m_nAheadOpenTime && 
				nMinute <= pType->m_nAheadCloseTime) ||
			   (nMinute >= pType->m_nAfterOpenTime && 
				nMinute <= pType->m_nAfterCloseTime))
			{
				bRet = TRUE;
			}
		}
	}
	lock.Unlock();
	return bRet;
}

BOOL CBourseData::IsMarketDataNormal(long lDate, int nMinute, int nInitLimit, int nBreakLimit)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	
	StockType* pType = m_biInfo.GetStockType(0);
	if(pType == NULL)
	{
		return FALSE;
	}
	
	if(nInitLimit < 0)
	{
		nInitLimit = 0;
	}
	if(nMinute > (pType->m_nAheadOpenTime - nInitLimit))
	{
		if(!IsInitDataOK() || lDate != m_biInfo.GetDate())
		{
			lock.Unlock();
			return FALSE;
		}
		if((nMinute > pType->m_nAheadOpenTime && 
			nMinute < pType->m_nAheadCloseTime) ||
		   (nMinute > pType->m_nAfterOpenTime && 
			nMinute < pType->m_nAfterCloseTime))
		{
			if(nBreakLimit > 0 && (time(NULL) - m_lLastReceived) > nBreakLimit)
			{
				lock.Unlock();
				return FALSE;
			}
		}
	}
	lock.Unlock();
	return TRUE;
}

CString CBourseData::GetHqDataFile(int nMode)
{
	CString strFileName;
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(m_strHqDataPath.IsEmpty())
	{
		lock.Unlock();
		return strFileName;
	}
	strFileName = m_strHqDataPath;
	lock.Unlock();
	
	switch(m_cBourseCode)
	{
		case SH_Bourse:
		{
			switch(nMode)
			{
				case MP_HQ_INFO:
				{
					if(m_strVersion == "GW2.00")
					{
						strFileName += "shinfo.dat";
					}
					else
					{
						if(m_strVersion == "QL4.00")
						{
							strFileName += "shase\\";
						}
						strFileName += "loninfo.sha";
					}
					break;
				}
				case MP_HQ_NOW:
				{
					if(m_strVersion == "GW2.00")
					{
						strFileName += "shnow.dat";
					}
					else
					{
						if(m_strVersion == "QL4.00")
						{
							strFileName += "shase\\";
						}
						strFileName += "lonnow.sha";
					}
					break;
				}
				case MP_HQ_MINUTE:
				{
					if(m_strVersion == "GW2.00")
					{
						strFileName += "shminute.dat";
					}
					else
					{
						if(m_strVersion == "QL4.00")
						{
							strFileName += "shase\\";
						}
						strFileName += "lonhis.sha";
					}
					break;
				}
				case MP_HQ_TRACE:
				{
					if(m_strVersion == "GW2.00")
					{
						strFileName += "shtrace.dat";
					}
					else
					{
						if(m_strVersion == "QL4.00")
						{
							strFileName += "shase\\";
						}
						strFileName += "lontra.sha";
					}
					break;
				}
				case MP_HQ_NEWS:
				{
					if(m_strVersion == "GW2.00")
					{
						strFileName = GetPhDataPath() + "news\\shnews";
					}
					else
					{
						strFileName += "shasmsg";
					}
					break;
				}
				case MP_HQ_PYJC:
				{
					strFileName += "shpyjc.dat";
					break;
				}
				case MP_HQ_HISMMP:
				{
					strFileName += "shmmp.dat";
					break;
				}
				default:
				{
					strFileName = "";
					break;
				}
			}
			break;
		}
		case SZ_Bourse:
		{
			switch(nMode)
			{
				case MP_HQ_INFO:
				{
					if(m_strVersion == "GW2.00")
					{
						strFileName += "szinfo.dat";
					}
					else
					{
						if(m_strVersion == "QL4.00")
						{
							strFileName += "sznse\\";
						}
						strFileName += "loninfo.szn";
					}
					break;
				}
				case MP_HQ_NOW:
				{
					if(m_strVersion == "GW2.00")
					{
						strFileName += "sznow.dat";
					}
					else
					{
						if(m_strVersion == "QL4.00")
						{
							strFileName += "sznse\\";
						}
						strFileName += "lonnow.szn";
					}
					break;
				}
				case MP_HQ_MINUTE:
				{
					if(m_strVersion == "GW2.00")
					{
						strFileName += "szminute.dat";
					}
					else
					{
						if(m_strVersion == "QL4.00")
						{
							strFileName += "sznse\\";
						}
						strFileName += "lonhis.szn";
					}
					break;
				}
				case MP_HQ_TRACE:
				{
					if(m_strVersion == "GW2.00")
					{
						strFileName += "sztrace.dat";
					}
					else
					{
						if(m_strVersion == "QL4.00")
						{
							strFileName += "sznse\\";
						}
						strFileName += "lontra.szn";
					}
					break;
				}
				case MP_HQ_NEWS:
				{
					if(m_strVersion == "GW2.00")
					{
						strFileName = GetPhDataPath() + "news\\sznews";
					}
					else
					{
						strFileName += "sznsmsg";
					}
					break;
				}
				case MP_HQ_PYJC:
				{
					strFileName += "szpyjc.dat";
					break;
				}
				case MP_HQ_HISMMP:
				{
					strFileName += "szmmp.dat";
					break;
				}
				default:
				{
					strFileName = "";
					break;
				}
			}
			break;
		}
		default:
		{
			strFileName = "";
		}
	}
	return strFileName;
}

CString CBourseData::GetPhDataFile(short nPeriod, CodeInfo* pciInfo)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	CString strDayFile = GetPhDataPath();
	if(strDayFile.IsEmpty())
	{
		lock.Unlock();
		return strDayFile;
	}
	lock.Unlock();
	
	char strSuffix[8];
	switch(nPeriod & 0xFF00)
	{
		case SDF_DAYFILE:
		case PH_DAYDATA:
		case DAYDATA:
		{
			switch(nPeriod & 0xF0)
			{
				case MINUTE5:
				case MINUTE15:
				case MINUTE30:
				case MINUTE60:
				case MINUTE120:
					strDayFile += "min\\";
					strcpy(strSuffix, ".nmn");
					break;
				case DAY:
				case HISDAY:
					strDayFile += "day\\";
					strcpy(strSuffix, ".day");
					break;
				case WEEK:
					strDayFile += "week\\";
					strcpy(strSuffix, ".wek");
					break;
				case MONTH:
					strDayFile += "month\\";
					strcpy(strSuffix, ".mnt");
					break;
				default:
					strDayFile = "";
					return strDayFile;
			}
			break;
		}
		case PH_HISTEND:
		case HISTEND:
		{
			strDayFile += "tend\\";
			strcpy(strSuffix, ".ten");
			break;
		}
		case SDF_VOLUMEFILE:
		case PH_VOLUMEDATA:
		case VOLUMEDATA:
		{
			switch(nPeriod & 0xFF)
			{
				case DAY:
				case HISDAY:
					strDayFile += "volume\\day\\";
					strcpy(strSuffix, ".dvl");
					break;
				case WEEK:
					strDayFile += "volume\\week\\";
					strcpy(strSuffix, ".wvl");
					break;
				case MONTH:
					strDayFile += "volume\\month\\";
					strcpy(strSuffix, ".mvl");
					break;
				default:
					strDayFile = "";
					return strDayFile;
			}
			break;
		}
		case SDF_TRACEFILE:
		case PH_HISTRACE:
		case HISTRACE:
		{
			switch(nPeriod & 0xFF)
			{
				case DAY:
				case HISDAY:
					strDayFile += "trace\\day\\";
					strcpy(strSuffix, ".dtr");
					break;
				case WEEK:
					strDayFile += "trace\\week\\";
					strcpy(strSuffix, ".wtr");
					break;
				case MONTH:
					strDayFile += "trace\\month\\";
					strcpy(strSuffix, ".mtr");
					break;
				default:
					strDayFile = "";
					return strDayFile;
			}
			break;
		}
	}
	if(!((m_nPhOpenFileType & PF_OPEN_ONLY) || (m_nPhOpenFileType & PF_READ_ONLY)))
	{
		_smkdir(strDayFile);
	}
	if(pciInfo != NULL)
	{
		CString strTemp(pciInfo->m_cCode, m_nCodeLen);
		strDayFile += strTemp;
		strDayFile += strSuffix;
	}
	return strDayFile;
}

short CBourseData::CommPeriodToData(short nPeriod)
{
	short nDataPeriod = 0;
	switch(nPeriod & 0xFF00)
	{
		case SDF_DAYFILE:
		case PH_DAYDATA:
		case DAYDATA:
		{
			nDataPeriod = SDF_DAYFILE;
			break;
		}
		case PH_HISTEND:
		case HISTEND:
		{
			break;
		}
		case SDF_VOLUMEFILE:
		case VOLUMEDATA:
		{
			nDataPeriod = SDF_VOLUMEFILE;
			break;
		}
		case SDF_TRACEFILE:
		case HISTRACE:
		{
			nDataPeriod = SDF_TRACEFILE;
			break;
		}
	}
	switch(nPeriod & 0xF0)
	{
		case MINUTE5:
		{
			nDataPeriod |= SDF_MINUTE;
			break;
		}
		case MINUTE15:
		{
			nDataPeriod |= SDF_MINUTE | 15;
			break;
		}
		case MINUTE30:
		{
			nDataPeriod |= SDF_MINUTE | 30;
			break;
		}
		case MINUTE60:
		{
			nDataPeriod |= SDF_MINUTE | 60;
			break;
		}
		case MINUTE120:
		{
			nDataPeriod |= SDF_MINUTE | 120;
			break;
		}
		case DAY:
		case HISDAY:
		{
			nDataPeriod |= SDF_DAY;
			break;
		}
		case WEEK:
		{
			nDataPeriod |= SDF_WEEK;
			break;
		}
		case MONTH:
		{
			nDataPeriod |= SDF_MONTH;
			break;
		}
	}
	return nDataPeriod;
}

void CBourseData::SetPhParentDataPath(const char* pszPath)
{
	if(pszPath == NULL || pszPath[0] == '\0')
	{
		return;
	}
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	CString strTemp = pszPath;
	RegulatePathString(strTemp);
	if(m_strPhParentDataPath != strTemp)
	{
		if(GetDiskCacheParentPath() == GetPhParentDataPath())
		{
			SetDiskCacheParentPath(strTemp);
		}
		m_strPhParentDataPath = strTemp;
	}
	lock.Unlock();
}

CString CBourseData::GetCdpFile()
{
	if(m_strVersion == "GW2.00")
	{
		return GetPhDataPath() + "hxcdp.dat";
	}
	else
	{
		if((m_cBourseCode & 0xF0) == SH_Bourse)
		{
			return GetPhDataPath() + "loncdp.sha";
		}
		else
		{
			return GetPhDataPath() + "loncdp.szn";
		}
	}
}

//国债净价交易
CString CBourseData::GetDebtFile()
{
	if(m_strVersion == "GW2.00")
	{
		//return m_strDiskCacheParentPath + "hxdebt.dat";
		CString strPath = GetPhDataPath();
		_smkdir(strPath);
		return strPath + "hxdebt.dat";
	}
	return "";
}

void CBourseData::EmptyDebtData()
{
	if(m_pDebtData != NULL)
	{
		GlobalFreePtr(m_pDebtData);
	}
	m_pDebtData = NULL;
	m_lDebtSize = 0;
	m_nDebtStructSize = 0;
}

void CBourseData::InitDebtData()
{
	CString strFileName = GetDebtFile();
	if(strFileName.IsEmpty())
	{
		return;
	}
	TRACE("InitDebtData::\n");

	// 2002/4 王辰 将文件打开方式使用内存方式
	CSupperFileObj cdpFile;
	if(!cdpFile.Open(strFileName, PF_DISK_FILE))
	{
		TRACE("InitDebtData:: Open Failed\n");
		return;
	}
	
	long lSize = cdpFile.GetLength();
	
	long lHead = sizeof(m_nDebtStructSize) + sizeof(m_lDebtSize);
	if(lSize < lHead)
	{
		cdpFile.Close();
		TRACE("InitDebtData: Size error \n");
		return;
	}

	EmptyDebtData();

	cdpFile.Read(&m_nDebtStructSize, sizeof(m_nDebtStructSize));
	cdpFile.Read(&m_lDebtSize, sizeof(m_lDebtSize));

	if(m_nDebtStructSize > 0 && m_lDebtSize > 0)
	{
		m_lDebtSize = min(m_lDebtSize, (lSize - lHead) / m_nDebtStructSize);
		if(m_lDebtSize > 0)
		{
			m_pDebtData = (StockDebt*)GlobalAllocPtr(GHND, m_lDebtSize * m_nDebtStructSize);
			cdpFile.Read(m_pDebtData, m_nDebtStructSize * m_lDebtSize);
		}
	}
	cdpFile.Close();
	TRACE("InitDebtData:: OK\n");
}

void CBourseData::WriteDebtData(StockDebt* pDebt, long lSize, short nDebtSize)
{
	TRACE("WriteDebtData:: begin\n");
	if(pDebt == NULL || lSize <= 0 || nDebtSize <= 0)
	{
		TRACE("WriteDebtData:: data Failed\n");
		return;
	}
	EmptyDebtData();


	m_nDebtStructSize = nDebtSize;
	m_lDebtSize       = lSize;
	m_pDebtData = (StockDebt*)GlobalAllocPtr(GHND, m_lDebtSize * m_nDebtStructSize);
	memcpy(m_pDebtData, pDebt, lSize * nDebtSize);
	TRACE("WriteDebtData:: %p write %ld\n",  this, lSize * nDebtSize );
	
	CString strFileName = GetDebtFile();
	if(strFileName.IsEmpty())
	{
		return;
	}

	CSupperFileObj cdpFile;
	if(!cdpFile.Open(strFileName, PF_DISK_FILE))
	{
		TRACE("WriteDebtData:: open Failed\n");
		return;
	}

	cdpFile.Write(&m_nDebtStructSize, sizeof(m_nDebtStructSize));
	cdpFile.Write(&m_lDebtSize,  sizeof(m_lDebtSize));
	cdpFile.Write(m_pDebtData, m_nDebtStructSize * m_lDebtSize);

	cdpFile.GetLength();
	cdpFile.Close();


}

StockDebt* CBourseData::GetAllDebtData(long& lSize, short& nDebtSize)
{
	lSize     = m_lDebtSize;
	nDebtSize = m_nDebtStructSize;
	return m_pDebtData;
}

StockDebt* CBourseData::GetDebtData(const CodeInfo* pCode)
{
	if(m_pDebtData == NULL || m_lDebtSize <= 0 || m_nDebtStructSize <= 0)
	{
		TRACE("GetDebtData: no (%p) \n", this);
		return NULL;
	}
 

	TRACE("GetDebtData:: %p \n",  this);

	StockDebt* pDebt = m_pDebtData;
	for(int i = 0; i < m_lDebtSize; i++)
	{
 		if(!memcmp(&pDebt->m_ciInfo, pCode, m_nCodeLen + 1))
		{
			TRACE("GetDebtData:FIND %6.6s ok\n", pCode->m_cCode);
			return pDebt;
		}
		pDebt = (StockDebt*)((char*)pDebt + m_nDebtStructSize);
	}
	TRACE("GetDebtData: no find (%6.6s) \n", pCode->m_cCode);
	return NULL;
}

//写数据
BOOL CBourseData::WriteInitData(BourseInfo* pbInfo, FileNowData* pData, 
								BOOL bManual, CWnd* pMessageWnd, int nTotalCode)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(pbInfo == NULL || pData == NULL)
	{
		m_strErrorMessage.LoadString(MSG_HQ_INVALID_INITDATA);
		lock.Unlock();
		return FALSE;
	}
	CBourseInfo cbInfo(pbInfo, nTotalCode);
	if(IsInitDataOK() && !bManual)
	{
		if(m_biInfo.IsToDay(pbInfo->m_lDate))
		{
			m_strErrorMessage.LoadString(MSG_HQ_INIT_ALREADY);
			lock.Unlock();
			return TRUE;
		}
		if(m_nCode == cbInfo.GetStockTotal(SC_MAX))
		{
			int nIndex;
			BOOL bSame = TRUE;
			for(int i = 0; i < m_nCode; i++)
			{
				nIndex = FindStockIndex(&pData[i].m_stStockInfo.m_ciStockCode);
				if(nIndex >= 0)
				{
					if(m_phInfoBuff[nIndex].m_lPrevClose != pData[i].m_stStockInfo.m_lPrevClose)
					{
						bSame = FALSE;
						break;
					}
				}
				else
				{
					bSame = FALSE;
					break;
				}
			}
			if(bSame)
			{
				CTime tm = CTime::GetCurrentTime();
				int nWeek = tm.GetDayOfWeek();
				if(nWeek != 2)
				{				
					m_strErrorMessage.LoadString(MSG_HQ_LASTDAY_INITDATA);
					lock.Unlock();
					return FALSE;
				}
			}	
		}
	}
	int nCode = cbInfo.GetStockTotal(SC_MAX);

	for(int i = 0; i < nCode; i++)
	{
		if(CNowDataFile::ClassVolumn(&pData[i], NULL))
		{
			pData[i].m_stStockData.m_lOutside = pData[i].m_stStockData.m_lTotal;
		}
	}
	if(!InitData(pbInfo, pData))
	{
		lock.Unlock();
		return FALSE;
	}
	
	try
	{
		CString strTitle;
		strTitle.LoadString(MSG_HQ_INITDATA);
		SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_HQRECEIVE | PM_INIT, (LPARAM)strTitle.GetBuffer(0));
		strTitle.ReleaseBuffer();
		long lTotal = m_nCode * 5;
		long lDone  = 0;
		SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_HQRECEIVE | PM_START, (LPARAM)lTotal);
		strTitle.LoadString(MSG_BUILD_NOW_FILE);
		SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_HQRECEIVE | PM_MESSAGE, (LPARAM)strTitle.GetBuffer(0));
		strTitle.ReleaseBuffer();
		if(!m_fNow.BuildEmptyFile(m_nCode))
		{
			throw FALSE;
		}
		lDone += m_nCode;
		SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_HQRECEIVE | PM_DOING, (LPARAM)lDone);
		if(!(m_nOpenFileType & OT_PART_CREAT))
		{
			strTitle.LoadString(MSG_BUILD_MINUTE_FILE);
			SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_HQRECEIVE | PM_MESSAGE, (LPARAM)strTitle.GetBuffer(0));
			strTitle.ReleaseBuffer();
			if(!m_fMinute.BuildEmptyFile(&m_biInfo))
			{
				throw FALSE;
			}
		}
		lDone += m_nCode;
		SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_HQRECEIVE | PM_DOING, (LPARAM)lDone);
		if(!(m_nOpenFileType & OT_PART_CREAT))
		{
			strTitle.LoadString(MSG_BUILD_TRACE_FILE);
			SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_HQRECEIVE | PM_MESSAGE, (LPARAM)strTitle.GetBuffer(0));
			strTitle.ReleaseBuffer();
			if(!m_fTrace.BuildEmptyFile(m_nCode))
			{
				throw FALSE;
			}
		}
		lDone += m_nCode;
		SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_HQRECEIVE | PM_DOING, (LPARAM)lDone);
		if(!(m_nOpenFileType & OT_PART_CREAT))
		{
			strTitle.LoadString(MSG_BUILD_MMP_FILE);
			SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_HQRECEIVE | PM_MESSAGE, (LPARAM)strTitle.GetBuffer(0));
			strTitle.ReleaseBuffer();
			if(!m_fHismmp.BuildEmptyFile(m_nCode))
			{
				throw FALSE;
			}
		}
		lDone += m_nCode;
		SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_HQRECEIVE | PM_DOING, (LPARAM)lDone);
		strTitle.LoadString(MSG_WRITE_FILE);
		SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_HQRECEIVE | PM_MESSAGE, (LPARAM)strTitle.GetBuffer(0));
		strTitle.ReleaseBuffer();
		for(i = 0; i < m_nCode; i++)
		{
			if(!WritePriceData(&m_phNewBuff[i], i, m_phNewBuff[i].m_stStockData.m_lTotal))
			{
				throw FALSE;
			}
			lDone++;
			SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_HQRECEIVE | PM_DOING, (LPARAM)lDone);
		}
		SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_HQRECEIVE | PM_END, (LPARAM)0);
	}
	catch(BOOL b)
	{
		lock.Unlock();
		m_strErrorMessage.LoadString(MSG_FAIL_BUILD_HQ_FILE);
		SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_HQRECEIVE | PM_MESSAGE, (LPARAM)m_strErrorMessage.GetBuffer(0));
		m_strErrorMessage.ReleaseBuffer();
		End();
		SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_HQRECEIVE | PM_END, (LPARAM)0);
		return b;
	}
	if(m_nCode != nTotalCode)
	{
		m_strErrorMessage.LoadString(MSG_HQ_INIT_OK2);
	}
	else
	{
		m_strErrorMessage.LoadString(MSG_HQ_INIT_OK);
	}

	m_nStockInfoFlag |= HQ_INITDATACHANGED;
	m_nStockInfoFlag &= ~(HQ_DOPANHOUOK | HQ_DOINGPANHOU);
	lock.Unlock();
	return TRUE;
}

BOOL CBourseData::WriteTotalInitData(MarketTotalData* pData)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	try
	{
		if(pData == NULL)
		{
			m_strErrorMessage.LoadString(MSG_HQ_INVALID_INITDATA);
			throw FALSE;
		}
		End();
		m_biInfo.BuildData(&pData->m_biInfo);
		m_fInfo.SeekToBegin();
		m_fInfo.Write(&m_biInfo, sizeof(CBourseInfo));
		m_nCode = m_biInfo.GetStockTotal(SC_MAX);
		if(!m_fNow.BuildEmptyFile(m_nCode) || !m_fMinute.BuildEmptyFile(&m_biInfo) ||
			!m_fTrace.BuildEmptyFile(m_nCode) || !m_fHismmp.BuildEmptyFile(m_nCode))
		{
			m_strErrorMessage.LoadString(MSG_FAIL_BUILD_HQ_FILE);
			throw FALSE;
		}

		StockTotalData*	pstkData;
		char* pBuffer = (char*)pData->m_stkData;
		StockTraceData* pTrace = new StockTraceData[4800];
		StockHisBuySellData* pHisbs = new StockHisBuySellData[1000];
		char cCodeType;
		long lOffset;
		short nTotalTime;
		for(int i = 0; i < m_nCode; i++)
		{
			pstkData = (StockTotalData*)pBuffer;
			cCodeType = pstkData->m_nowData.m_stStockInfo.m_ciStockCode.m_cCodeType;
			m_fNow.WriteData(&pstkData->m_nowData, i);
			lOffset = m_biInfo.GetStockOffsetInHistory(i);
			pBuffer += sizeof(FileNowData) + sizeof(short);
			if((cCodeType & 0x0F) == SC_Index)
			{
				m_fMinute.WriteData(pstkData->m_hisData, lOffset, pstkData->m_nSize);
				pBuffer += sizeof(StockHistoryData) * pstkData->m_nSize;
			}
			else
			{
				nTotalTime = m_biInfo.GetBourseTotalTime(cCodeType) + 1;
				short nIndex = i - GetStockTotal(SC_Index);
				short nBuySell = 0;
				short nTrace = 0;
				for(int j = 0; j < pstkData->m_nSize; j++)
				{
					if(pstkData->m_traData[j].m_lNewPrice == 9999999)
					{
						if(nBuySell < 1000)
						{
							pHisbs[nBuySell].m_nTime   = pstkData->m_traData[j].m_nTime;
							pHisbs[nBuySell].m_lPrice  = pstkData->m_traData[j].m_lPrice;
							pHisbs[nBuySell].m_lVolume = pstkData->m_traData[j].m_lVolume;
							nBuySell++;
						}
					}
					else
					{
						memcpy(&pTrace[nTrace++], &pstkData->m_traData[j], sizeof(StockTraceData));
					}
				}
				m_fMinute.WriteData(&pstkData->m_traData[nBuySell], lOffset, 
												nTrace, nTotalTime);
				m_fTrace.WriteData(pTrace, nTrace, nIndex);
				//m_fHismmp.WriteData(pHisbs, nBuySell, nIndex);
				pBuffer += sizeof(StockExTraceData) * pstkData->m_nSize;
			}
		}
		delete[] pTrace;
		delete[] pHisbs;
		if(!InitData())
		{
			throw FALSE;
		}
	}
	catch(BOOL b)
	{
		lock.Unlock();
		return b;
	}
	m_strErrorMessage.LoadString(MSG_HQ_INIT_OK);
	m_nStockInfoFlag |= HQ_INITDATACHANGED;
	m_nStockInfoFlag &= ~(HQ_DOPANHOUOK | HQ_DOINGPANHOU);
	lock.Unlock();
	return TRUE;
}

int CBourseData::WritePriceData(FileNowData* pNowData, BOOL bCalc)
{
	CSingleLock lock(m_pDataMutex);
	if(!lock.Lock(1000))
	{
		return -1;	
	}
	if(pNowData == NULL)
	{
		m_strErrorMessage.LoadString(MSG_HQ_INVALID_HQDATA);
		lock.Unlock();
		return -1;
	}
	int nStock = FindStockIndex(&pNowData->m_stStockInfo.m_ciStockCode);
	if(nStock < 0)
	{
		m_strErrorMessage.LoadString(MSG_HQ_NOT_INIT_OR_NOCODE);
		lock.Unlock();
		return -1;
	}
		
	long ldelTotal = pNowData->m_stStockData.m_lTotal - m_phNewBuff[nStock].m_stStockData.m_lTotal;
	if(ldelTotal > 0)
	{
		m_lLastReceived = time(NULL);
	}

	long ldelAvgPrice = pNowData->m_stStockData.m_fAvgPrice - m_phNewBuff[nStock].m_stStockData.m_fAvgPrice;
 	unsigned char cCodeType = pNowData->m_stStockInfo.m_ciStockCode.m_cCodeType;
	if((( cCodeType & 0x0F) != SC_Index) && bCalc)
	{
		int i = m_biInfo.GetTypeIndex(cCodeType);
		
		pNowData->m_stStockData.m_lOutside = m_phNewBuff[nStock].m_stStockData.m_lOutside;
		if(CNowDataFile::ClassVolumn(pNowData, &m_phNewBuff[nStock]))
		{
			pNowData->m_stStockData.m_lOutside += ldelTotal;
			m_icData[i].m_lOutside += ldelTotal;
		}
		m_icData[i].m_lBuyCount  += pNowData->m_stStockData.m_lBuyCount1 +
					 				pNowData->m_stStockData.m_lBuyCount2 +
									pNowData->m_stStockData.m_lBuyCount3 +
									pNowData->m_stStockData.m_lBuyCount4 +
									pNowData->m_stStockData.m_lBuyCount5 -
									m_phNewBuff[nStock].m_stStockData.m_lBuyCount1 -
									m_phNewBuff[nStock].m_stStockData.m_lBuyCount2 -
									m_phNewBuff[nStock].m_stStockData.m_lBuyCount3 -
									m_phNewBuff[nStock].m_stStockData.m_lBuyCount4 -
									m_phNewBuff[nStock].m_stStockData.m_lBuyCount5;
		m_icData[i].m_lSellCount += pNowData->m_stStockData.m_lSellCount1 +
									pNowData->m_stStockData.m_lSellCount2 +
									pNowData->m_stStockData.m_lSellCount3 +
									pNowData->m_stStockData.m_lSellCount4 +
									pNowData->m_stStockData.m_lSellCount5 -
									m_phNewBuff[nStock].m_stStockData.m_lSellCount1 -
									m_phNewBuff[nStock].m_stStockData.m_lSellCount2 -
									m_phNewBuff[nStock].m_stStockData.m_lSellCount3 -
									m_phNewBuff[nStock].m_stStockData.m_lSellCount4 -
									m_phNewBuff[nStock].m_stStockData.m_lSellCount5;
		if(pNowData->m_stStockInfo.m_lPrevClose != 0)
		{
			if(pNowData->m_stStockData.m_lNewPrice != 0)
			{
				m_pNowChangeFlag[nStock] &= 0xF0;
				m_pNowChangeFlag[nStock] |= (pNowData->m_stStockData.m_lNewPrice == pNowData->m_stStockInfo.m_lPrevClose) ? SN_Level :
							(pNowData->m_stStockData.m_lNewPrice > pNowData->m_stStockInfo.m_lPrevClose) ? SN_Rise : SN_Fall;
			}
			m_icData[i].m_lTotal += ldelTotal;
			m_icData[i].m_fAvgPrice += ldelAvgPrice;
			if(m_pLead != NULL &&
			   m_phNewBuff[nStock].m_stStockData.m_lNewPrice != pNowData->m_stStockData.m_lNewPrice)
			{
				short nTime = m_biInfo.GetMinuteFromOpen(cCodeType);
				if(nTime != m_pLead[nStock].m_nOldTime)
				{
					m_pLead[nStock].m_lOldPrice = m_phNewBuff[nStock].m_stStockData.m_lNewPrice;
					m_pLead[nStock].m_nOldTime  = nTime;
				}
			}
		}
	}
	memcpy(&m_phNewBuff[nStock].m_stStockData, &pNowData->m_stStockData, sizeof(StockNowData));
	lock.Unlock();
	
	BOOL bRet = WritePriceData(&m_phNewBuff[nStock], nStock, ldelTotal, bCalc);
	if(bRet)
	{
		return nStock;
	}
	return -1;
}

int CBourseData::WritePriceData(CodeInfo* pciInfo, unsigned long lChanged, unsigned long* plData)
{
	CSingleLock lock(m_pDataMutex);
	if(!lock.Lock(1000))
	{
		return -1;
	}
	if(!IsInitDataOK() || pciInfo == NULL)
	{
		m_strErrorMessage.LoadString(MSG_HQ_NOT_INIT_OR_NOCODE);
		lock.Unlock();
		return -1;
	}
	if(m_biInfo.IsPanhouOK() && pciInfo->m_cCode[0] != '4')
	{
		lock.Unlock();
		return -1;
	}

	int nStock = FindStockIndex(pciInfo);
	if(nStock < 0)
	{
		m_strErrorMessage.LoadString(MSG_HQ_NOT_INIT_OR_NOCODE);
		lock.Unlock();
		return -1;
	}
	
	FileNowData* pNowData = &m_phNewBuff[nStock];
	FileNowData* pOldData = &m_phOldBuff[nStock];
	//FileNowData fnOldData;
	//memcpy(&fnOldData, pNowData, sizeof(fnOldData));
	
	int nIndex = 0;	
	long ldelTotal = 0;
 	long ldelBuyCount = 0;
	long ldelSellCount = 0;
	long ldelAvgPrice = 0;
	long lOld = 0;
	long lMin = 0, lMax = (long)1e9;
	unsigned char cCodeType = pNowData->m_stStockInfo.m_ciStockCode.m_cCodeType;
	if(pNowData->m_stStockInfo.m_lPrevClose > 0)
	{
		lMin = pNowData->m_stStockInfo.m_lPrevClose / 100;
		lMax = pNowData->m_stStockInfo.m_lPrevClose * 100;
	}
	if(lChanged & ZD_PrevClose)
	{
		lOld = plData[nIndex++];
		if((lOld > lMin) && (lOld < lMax) && (lOld != pNowData->m_stStockInfo.m_lPrevClose))
		{
			//pNowData->m_stStockInfo.m_lPrevClose = lOld;
		}
	}
	if(lChanged & ZD_Open)
	{
		lOld = plData[nIndex++];
		if((lOld > lMin) && (lOld < lMax) && (lOld != pNowData->m_stStockData.m_lOpen))
		{
			pNowData->m_stStockData.m_lOpen = lOld;
		}
	}
	if(lChanged & ZD_MaxPrice)
	{
		lOld = plData[nIndex++];
		if((lOld > lMin) && (lOld < lMax) && (lOld != pNowData->m_stStockData.m_lMaxPrice))
		{
			pNowData->m_stStockData.m_lMaxPrice = lOld;
		}
	}
 	if(lChanged & ZD_MinPrice)
	{
		lOld = plData[nIndex++];
		if((lOld > lMin) && (lOld < lMax) && (lOld != pNowData->m_stStockData.m_lMinPrice))
		{
			pNowData->m_stStockData.m_lMinPrice = lOld;
		}
	}
 	if(lChanged & ZD_NewPrice)
	{
		lOld = plData[nIndex++];
		if((lOld > lMin) && (lOld < lMax) && (lOld != pNowData->m_stStockData.m_lNewPrice))
		{
			if(m_pLead != NULL)
			{
				short nTime = m_biInfo.GetMinuteFromOpen(cCodeType);
				if(nTime != m_pLead[nStock].m_nOldTime)
				{
					m_pLead[nStock].m_lOldPrice = pNowData->m_stStockData.m_lNewPrice;
					m_pLead[nStock].m_nOldTime  = nTime;
				}
			}
			pNowData->m_stStockData.m_lNewPrice = lOld;
		}
	}
	
 	BOOL bChanged = FALSE;
	if(lChanged & ZD_Total)
	{
		ldelTotal = plData[nIndex++] - pNowData->m_stStockData.m_lTotal;
		if(!(ldelTotal & 0x80000000L))
		{
			pNowData->m_stStockData.m_lTotal += ldelTotal;
			m_lLastReceived = time(NULL);
			bChanged = TRUE;
		}
		else
			ldelTotal = 0;
		
		if(ldelTotal > 0)
		{
			if(pNowData->m_stStockData.m_lNewPrice > 0)
			{
				if(pNowData->m_stStockData.m_lOpen <= 0 && 
									   pNowData->m_stStockData.m_lTotal > 10000)
				{
					pNowData->m_stStockData.m_lOpen = pNowData->m_stStockInfo.m_lPrevClose;
				}
				if(pNowData->m_stStockData.m_lMaxPrice == 0)
					pNowData->m_stStockData.m_lMaxPrice = pNowData->m_stStockData.m_lNewPrice;
				if(pNowData->m_stStockData.m_lMinPrice == 0)
					pNowData->m_stStockData.m_lMinPrice = pNowData->m_stStockData.m_lNewPrice;
				if(pNowData->m_stStockData.m_lMaxPrice < pNowData->m_stStockData.m_lNewPrice)
					pNowData->m_stStockData.m_lMaxPrice = pNowData->m_stStockData.m_lNewPrice;
				if(pNowData->m_stStockData.m_lMinPrice > pNowData->m_stStockData.m_lNewPrice)
					pNowData->m_stStockData.m_lMinPrice = pNowData->m_stStockData.m_lNewPrice;
			}
			else
			{
				pNowData->m_stStockData.m_lNewPrice = pNowData->m_stStockInfo.m_lPrevClose;
			}
		}
	}
 	if(lChanged & ZD_AvgPrice)
	{
		ldelAvgPrice = plData[nIndex++] - pNowData->m_stStockData.m_fAvgPrice;
		if(!(ldelAvgPrice & 0x80000000L))
		{
			pNowData->m_stStockData.m_fAvgPrice += ldelAvgPrice;
		}
		else
			ldelAvgPrice = 0;
	}
	if(( cCodeType & 0x0F) != SC_Index)
	{
		int i = m_biInfo.GetTypeIndex(cCodeType);
		
		if(lChanged & ZD_BuyPrice1)
			pNowData->m_stStockData.m_lBuyPrice1 = plData[nIndex++];
 		if(lChanged & ZD_BuyCount1)
		{
			lOld = pNowData->m_stStockData.m_lBuyCount1;
			pNowData->m_stStockData.m_lBuyCount1 = plData[nIndex++];
			ldelBuyCount += ((long)pNowData->m_stStockData.m_lBuyCount1 - lOld);
		}
 		if(lChanged & ZD_BuyPrice2)
			pNowData->m_stStockData.m_lBuyPrice2 = plData[nIndex++];
 		if(lChanged & ZD_BuyCount2)
		{
			lOld = pNowData->m_stStockData.m_lBuyCount2;
			pNowData->m_stStockData.m_lBuyCount2 = plData[nIndex++];
			ldelBuyCount += ((long)pNowData->m_stStockData.m_lBuyCount2 - lOld);
		}
 		if(lChanged & ZD_BuyPrice3)
			pNowData->m_stStockData.m_lBuyPrice3 = plData[nIndex++];
 		if(lChanged & ZD_BuyCount3)
		{
			lOld = pNowData->m_stStockData.m_lBuyCount3;
			pNowData->m_stStockData.m_lBuyCount3 = plData[nIndex++];
			ldelBuyCount += ((long)pNowData->m_stStockData.m_lBuyCount3 - lOld);
		}
 		if(lChanged & ZD_SellPrice1)
			pNowData->m_stStockData.m_lSellPrice1 = plData[nIndex++];
 		if(lChanged & ZD_SellCount1)
		{
			lOld = pNowData->m_stStockData.m_lSellCount1;
			pNowData->m_stStockData.m_lSellCount1 = plData[nIndex++];
			ldelSellCount += ((long)pNowData->m_stStockData.m_lSellCount1 - lOld);
		}
 		if(lChanged & ZD_SellPrice2)
			pNowData->m_stStockData.m_lSellPrice2 = plData[nIndex++];
 		if(lChanged & ZD_SellCount2)
		{
			lOld = pNowData->m_stStockData.m_lSellCount2;
			pNowData->m_stStockData.m_lSellCount2 = plData[nIndex++];
			ldelSellCount += ((long)pNowData->m_stStockData.m_lSellCount2 - lOld);
		}
 		if(lChanged & ZD_SellPrice3)
			pNowData->m_stStockData.m_lSellPrice3 = plData[nIndex++];
 		if(lChanged & ZD_SellCount3)
		{
			lOld = pNowData->m_stStockData.m_lSellCount3;
			pNowData->m_stStockData.m_lSellCount3 = plData[nIndex++];
			ldelSellCount += ((long)pNowData->m_stStockData.m_lSellCount3 - lOld);
		}

 		if(lChanged & ZD_BuyPrice4)
			pNowData->m_stStockData.m_lBuyPrice4 = plData[nIndex++];
 		if(lChanged & ZD_BuyCount4)
		{
			lOld = pNowData->m_stStockData.m_lBuyCount4;
			pNowData->m_stStockData.m_lBuyCount4 = plData[nIndex++];
			ldelBuyCount += ((long)pNowData->m_stStockData.m_lBuyCount4 - lOld);
		}
 		if(lChanged & ZD_BuyPrice5)
			pNowData->m_stStockData.m_lBuyPrice5 = plData[nIndex++];
 		if(lChanged & ZD_BuyCount5)
		{
			lOld = pNowData->m_stStockData.m_lBuyCount5;
			pNowData->m_stStockData.m_lBuyCount5 = plData[nIndex++];
			ldelBuyCount += ((long)pNowData->m_stStockData.m_lBuyCount5 - lOld);
		}
 		if(lChanged & ZD_SellPrice4)
			pNowData->m_stStockData.m_lSellPrice4 = plData[nIndex++];
 		if(lChanged & ZD_SellCount4)
		{
			lOld = pNowData->m_stStockData.m_lSellCount4;
			pNowData->m_stStockData.m_lSellCount4 = plData[nIndex++];
			ldelSellCount += ((long)pNowData->m_stStockData.m_lSellCount4 - lOld);
		}
 		if(lChanged & ZD_SellPrice5)
			pNowData->m_stStockData.m_lSellPrice5 = plData[nIndex++];
 		if(lChanged & ZD_SellCount5)
		{
			lOld = pNowData->m_stStockData.m_lSellCount5;
			pNowData->m_stStockData.m_lSellCount5 = plData[nIndex++];
			ldelSellCount += ((long)pNowData->m_stStockData.m_lSellCount5 - lOld);
		}
		
		m_icData[i].m_lBuyCount  += ldelBuyCount;
		m_icData[i].m_lSellCount += ldelSellCount;

		if(pNowData->m_stStockInfo.m_lPrevClose != 0)
		{
			if(pNowData->m_stStockData.m_lNewPrice != 0)
			{
				m_pNowChangeFlag[nStock] &= 0xF0;
				m_pNowChangeFlag[nStock] |= (pNowData->m_stStockData.m_lNewPrice == pNowData->m_stStockInfo.m_lPrevClose) ? SN_Level :
								(pNowData->m_stStockData.m_lNewPrice > pNowData->m_stStockInfo.m_lPrevClose) ? SN_Rise : SN_Fall;
			}
			m_icData[i].m_lTotal += ldelTotal;
			m_icData[i].m_fAvgPrice += ldelAvgPrice;
		}
		if(ldelTotal > 0)
		{
			if(CNowDataFile::ClassVolumn(pNowData, pOldData))
			{
				pNowData->m_stStockData.m_lOutside += ldelTotal;
				m_icData[i].m_lOutside += ldelTotal;
			}
			memcpy(pOldData, pNowData, sizeof(FileNowData));
		}
	}
	else
	{
		//大盘处理NOW
 		if(lChanged & ZD_BuyCount1)
		{
  			pNowData->m_stIndexData.m_nLead = (short)plData[nIndex++];
			pNowData->m_stIndexData.m_nNo2[0] = NOLEAD;
		}
		else
		{
			pNowData->m_stIndexData.m_nNo2[0] = 0;
		}
 		if(lChanged & ZD_BuyCount2)
		{
  			pNowData->m_stIndexData.m_nRiseTrend = (short)plData[nIndex++];
			pNowData->m_stIndexData.m_nNo2[0] = NOLEAD;
		}
		else
		{
			pNowData->m_stIndexData.m_nNo2[0] = 0;
		}
 		if(lChanged & ZD_BuyCount3)
		{
  			pNowData->m_stIndexData.m_nFallTrend = (short)plData[nIndex++];
			pNowData->m_stIndexData.m_nNo2[0] = NOLEAD;
		}
		else
		{
			pNowData->m_stIndexData.m_nNo2[0] = 0;
		}
	}
	lock.Unlock();
	BOOL bRet = WritePriceData(pNowData, nStock, ldelTotal);
	if(bRet)
	{
		return MAKELONG(nStock, bChanged);
	}
	return -1;
}

int CBourseData::CheckPriceData(CodeInfo* pciInfo, unsigned long lChanged, unsigned long* plData)
{
	CSingleLock lock(m_pDataMutex);
	if(!lock.Lock(1000))
	{
		return -1;
	}
	if(!IsInitDataOK() || pciInfo == NULL)
	{
		lock.Unlock();
		return -1;
	}

	int nStock = FindStockIndex(pciInfo);
	if(nStock < 0)
	{
		lock.Unlock();
		return -1;
	}
	
	FileNowData* pNowData = &m_phNewBuff[nStock];
	
	int nIndex = 0;	
	if(lChanged & ZD_PrevClose)
	{
		nIndex++;
	}
	if(lChanged & ZD_Open)
	{
		nIndex++;
	}
	if(lChanged & ZD_MaxPrice)
	{
		nIndex++;
	}
 	if(lChanged & ZD_MinPrice)
	{
		nIndex++;
	}
 	if(lChanged & ZD_NewPrice)
	{
		nIndex++;
	}
	
 	if(lChanged & ZD_Total)
	{
		long ldelTotal = plData[nIndex++] - pNowData->m_stStockData.m_lTotal;
		if(!(ldelTotal & 0x80000000L))
		{
			return 1;
		}
	}
	return -1;
}

BOOL CBourseData::WritePriceData(FileNowData* pNowData, short nStock, long ldelTotal, BOOL bCalc)
{
	CSingleLock lock(m_pDataMutex);
	if(!lock.Lock(1000))
	{
		return FALSE;
	}
	
	unsigned char cCodeType = pNowData->m_stStockInfo.m_ciStockCode.m_cCodeType;
	short nTime = m_biInfo.GetMinuteFromOpen(cCodeType);
	if((( cCodeType & 0x0F) == SC_Index) && bCalc)
	{
		long lOld = 0;
		int nType = pNowData->m_stIndexData.m_nType;
		if(nType <= 0)
		{
 			long lOldADL = pNowData->m_stIndexData.m_nRiseCount - pNowData->m_stIndexData.m_nFallCount;
  			
			pNowData->m_stIndexData.m_nRiseCount = (short)GetIndexRiseFallCount(SN_Rise);
			pNowData->m_stIndexData.m_nFallCount = (short)GetIndexRiseFallCount(SN_Fall);
  			pNowData->m_stIndexData.m_lBuyCount  = GetIndexBuyCount();
			pNowData->m_stIndexData.m_lSellCount = GetIndexSellCount();
 			
			if(nType == 0)
			{
				pNowData->m_stIndexData.m_lOutside = GetIndexOutside();
				lOld = pNowData->m_stIndexData.m_lTotal;
				pNowData->m_stIndexData.m_lTotal = GetIndexTotal();
				ldelTotal = pNowData->m_stIndexData.m_lTotal - lOld;
				pNowData->m_stIndexData.m_fAvgPrice = GetIndexAvgPrice();
				pNowData->m_stIndexData.m_lADL += pNowData->m_stIndexData.m_nRiseCount - pNowData->m_stIndexData.m_nFallCount - lOldADL;
			}
		}
		else if(nType < SC_MAX)
		{
 			pNowData->m_stIndexData.m_lOutside = (long)(m_icData[nType].m_lOutside/100);
			lOld = pNowData->m_stIndexData.m_lTotal;
 			pNowData->m_stIndexData.m_lTotal = (long)(m_icData[nType].m_lTotal/100);
			ldelTotal = pNowData->m_stIndexData.m_lTotal - lOld;
			pNowData->m_stIndexData.m_fAvgPrice = (long)(m_icData[nType].m_fAvgPrice * m_fPriceRate[nType]/100);
 			long lOldADL = pNowData->m_stIndexData.m_nRiseCount - pNowData->m_stIndexData.m_nFallCount;
 			pNowData->m_stIndexData.m_nRiseCount = GetStockStatus(nType, SN_Rise);
			pNowData->m_stIndexData.m_nFallCount = GetStockStatus(nType, SN_Fall);
			pNowData->m_stIndexData.m_lBuyCount  = (long)(m_icData[nType].m_lBuyCount/100);
			pNowData->m_stIndexData.m_lSellCount = (long)(m_icData[nType].m_lSellCount/100);
			pNowData->m_stIndexData.m_lADL += pNowData->m_stIndexData.m_nRiseCount - pNowData->m_stIndexData.m_nFallCount - lOldADL;
		}
		if(pNowData->m_stIndexData.m_nNo2[0] != NOLEAD)
		{
			double fPrev = GetLeadPrice(LD_PREV, nTime);
			double fNew  = GetLeadPrice(LD_NEW, nTime);
			double fRise = GetLeadPrice(LD_RISE, nTime);
			double fFall = GetLeadPrice(LD_FALL, nTime);
			if(fPrev != NULL)
			{
				pNowData->m_stIndexData.m_nLead = (short)((fNew - fPrev) * 10000 / fPrev);
			}
			if(fNew != NULL)
			{
				pNowData->m_stIndexData.m_nRiseTrend = (short)(fRise * 100 / fNew);
				pNowData->m_stIndexData.m_nFallTrend = (short)(fFall * 100 / fNew);
			}
		}
 	}
	m_pNowChangeFlag[nStock] |= SN_DChanged;
	
	m_fNow.WriteData(pNowData, nStock);
	lock.Unlock();
	if(g_pfUpdateDataBase != NULL)
	{
		(*g_pfUpdateDataBase)(pNowData, 1);
	}

	if(!(m_nOpenFileType & OT_PART_CREAT))
	{
		lock.Lock();
		long lOffset = m_biInfo.GetStockOffsetInHistory(nStock);
		short nRealStock = nStock - GetStockTotal(SC_Index);

		m_fMinute.WriteData(pNowData, lOffset, nTime);
		if(nRealStock >= 0)
		{
			//m_fHismmp.WriteData(pNowData, nRealStock, nTime);
		}
		if(ldelTotal > 0)
		{
			m_plCurrent[nStock] = ldelTotal;

			if(nRealStock >= 0)
			{
				m_fTrace.WriteData(pNowData, nRealStock, nTime);
				m_nReceivedTotal++;
			}
		}
		lock.Unlock();
	}
	return TRUE;
}

static int g_IndexType[] = {SC_StockA, SC_StockB, SC_002 };
static int g_TypeTotal = 3;
long CBourseData::GetIndexRiseFallCount(int nStatus)
{
	long lRet = 0;
	for(int i = 0; i < g_TypeTotal; i++)
	{
		if(m_biInfo.IsHasType(g_IndexType[i]))
		{
			lRet += GetStockStatus(g_IndexType[i], nStatus);
		}
	}
	return lRet;
}

long CBourseData::GetIndexBuyCount()
{
	double long lRet = 0;
	for(int i = 0; i < g_TypeTotal; i++)
	{
		lRet += m_icData[g_IndexType[i]].m_lBuyCount;
	}
	return (long)(lRet / 100);
}

long CBourseData::GetIndexSellCount()
{
	double long lRet = 0;
	for(int i = 0; i < g_TypeTotal; i++)
	{
		lRet += m_icData[g_IndexType[i]].m_lSellCount;
	}
	return (long)(lRet / 100);
}

long CBourseData::GetIndexOutside()
{
	double long lRet = 0;
	for(int i = 0; i < g_TypeTotal; i++)
	{
		lRet += m_icData[g_IndexType[i]].m_lOutside;
	}
	return (long)(lRet / 100);
}

long CBourseData::GetIndexTotal()
{
	double long lRet = 0;
	for(int i = 0; i < g_TypeTotal; i++)
	{
		lRet += m_icData[g_IndexType[i]].m_lTotal;
	}
	return (long)(lRet / 100);
}

long CBourseData::GetIndexAvgPrice()
{
	double long lRet = m_icData[SC_StockA].m_fAvgPrice + m_icData[SC_002].m_fAvgPrice;
	lRet += m_icData[SC_StockB].m_fAvgPrice * m_fPriceRate[SC_StockB];
	return (long)(lRet / 100);
}

double CBourseData::GetLeadPrice(int nMode, short nCurTime)
{
	if(m_pLead == NULL)
	{
		return 0;
	}
	double fPrice = 0;
	double fNewPrice;
	unsigned char cCodeType;
	for(int i = 0; i < m_nCode; i++)
	{
		fNewPrice = 0;
		cCodeType = m_phNewBuff[i].m_stStockInfo.m_ciStockCode.m_cCodeType & 0x0F;
		if((cCodeType == SC_StockA && 
			m_phNewBuff[i].m_stStockInfo.m_ciStockCode.m_cCode[0] != '9') ||
		    cCodeType == SC_StockB || cCodeType == SC_002)
		{
			switch(nMode)
			{
				case LD_PREV:
				{
					if(m_phNewBuff[i].m_stStockData.m_lNewPrice != 0)
					{
						fNewPrice = m_phNewBuff[i].m_stStockInfo.m_lPrevClose;
					}
					break;
				}
				case LD_NEW:
				{
					fNewPrice = m_phNewBuff[i].m_stStockData.m_lNewPrice;
					break;
				}
				case LD_RISE:
				{
					if(m_pLead[i].m_lOldPrice > 0 && nCurTime == m_pLead[i].m_nOldTime)
					{
						if(m_phNewBuff[i].m_stStockData.m_lNewPrice > m_pLead[i].m_lOldPrice)
						{
							fNewPrice = m_phNewBuff[i].m_stStockData.m_lNewPrice;
						}
					}
					break;
				}
				case LD_FALL:
				{
					if(m_pLead[i].m_lOldPrice > 0 && nCurTime == m_pLead[i].m_nOldTime)
					{
						if(m_phNewBuff[i].m_stStockData.m_lNewPrice < m_pLead[i].m_lOldPrice)
						{
							fNewPrice = m_phNewBuff[i].m_stStockData.m_lNewPrice;
						}
					}
					break;
				}
			}
		}
		if(cCodeType == SC_StockB)
		{
			fNewPrice *= m_fPriceRate[SC_StockB];
		}
		fPrice += fNewPrice;
	}
	return fPrice;
}

static short nDefaultIndexType[] = {0,1,2,-1,-1,-1,-1,-1,-1,0,1,2,-1};

CString CBourseData::BuildTotalData()
{
	CString strFileName = GetTotalDataFileName();
	if(!IsInitDataOK() || strFileName.IsEmpty())
	{
		return _T("");
	}
	CSupperFileObj sFile;
	if(!sFile.Open(strFileName, PF_DISK_FILE))
	{
		return _T("");
	}
	
	CString strZipFileName = strFileName + ".zip";
	CBourseInfo biInfo;
	if(sFile.Read(&biInfo, sizeof(CBourseInfo)) == sizeof(CBourseInfo))
	{
		if(!memcmp(&biInfo, &m_biInfo, sizeof(CBourseInfo)))
		{
			sFile.Close();
			return strZipFileName;
		}
	}
	sFile.SetLength(0);
	sFile.Write(&m_biInfo, sizeof(CBourseInfo));
	CodeInfo* pCode;
	StockHistoryData hisData[300];
	StockTraceData* pTrace = new StockTraceData[4800];
	StockExTraceData* pExTrace = new StockExTraceData[5800];
	
	StockHisBuySellData* pHisbs = new StockHisBuySellData[1000];
	short nTotal;
	short nTime;
	
	int nMaxIndexCount = sizeof(nDefaultIndexType) / sizeof(short);
	
	for(int i = 0; i < m_nCode; i++)
	{
		pCode = &m_phNewBuff[i].m_stStockInfo.m_ciStockCode;
		BOOL bIndex = FALSE;
		if((pCode->m_cCodeType & 0x0F) == SC_Index)
		{
			bIndex = TRUE;
		}
		
		if(m_strVersion.Find("QL") == 0 && bIndex)
		{
			if(i < nMaxIndexCount)
			{
				m_phNewBuff[i].m_stIndexData.m_nType = nDefaultIndexType[i];
			}
		}
		sFile.Write(&m_phNewBuff[i], sizeof(FileNowData));
		nTime = m_biInfo.GetMinuteFromOpen(pCode->m_cCodeType) + 1;
		nTime = (short)GetMinuteData(hisData, nTime, pCode);
		if(nTime < 0)
		{
			nTime = 0;
		}
		
		if(bIndex)
		{
			sFile.Write(&nTime, sizeof(short));
			if(nTime > 0)
			{
				sFile.Write(hisData, sizeof(StockHistoryData) * nTime);
			}
		}
		else
		{
			short nBuySell = (short)GetHisBuySellData(pHisbs, 1000, pCode);
			short nTrace   = (short)GetTraceData(pTrace, 4800, pCode);
			nTotal = nBuySell + nTrace;
			if(nTotal < 0)
			{
				nTotal = 0;
			}
			sFile.Write(&nTotal, sizeof(short));
			if(nTotal > 0)
			{
				for(int i = 0; i < nBuySell; i++)
				{
					memset(&pExTrace[i], 0, sizeof(StockExTraceData));
					pExTrace[i].m_lNewPrice = 9999999;
					
					pExTrace[i].m_nTime   = pHisbs[i].m_nTime;
					pExTrace[i].m_lPrice  = pHisbs[i].m_lPrice;
					pExTrace[i].m_lVolume = pHisbs[i].m_lVolume;
				}
				for(int j = 0; j < nTrace; j++,i++)
				{
					memset(&pExTrace[i], 0, sizeof(StockExTraceData));
					memcpy(&pExTrace[i], &pTrace[j], sizeof(StockTraceData));
					if(pExTrace[i].m_nTime >= 0 && pExTrace[i].m_nTime < nTime)
					{
						pExTrace[i].m_lBuyCount  = hisData[pExTrace[i].m_nTime].m_lBuyCount;
						pExTrace[i].m_lSellCount = hisData[pExTrace[i].m_nTime].m_lSellCount;
					}
					else
					{
						pExTrace[i].m_lBuyCount  = 0;
						pExTrace[i].m_lSellCount = 0;
					}
				}
				sFile.Write(pExTrace, sizeof(StockExTraceData) * nTotal);
			}
		}
		CheckMessageQueue();
	}
	delete[] pTrace;
	delete[] pExTrace;
	delete[] pHisbs;
	sFile.Close();
	if(!ZipupFile(strFileName, strZipFileName))
	{
		return _T("");
	}
	return strZipFileName;
}

BOOL CBourseData::WriteMinuteData(const CodeInfo* pCode, StockHistoryData* pData, int nTotal, short* pTime)
{
	if(pCode == NULL)
	{
		return FALSE;
	}
	
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	int nIndex = FindStockIndex(pCode);
	if(nIndex < 0)
	{
		return FALSE;
	}
	long lOffset = m_biInfo.GetStockOffsetInHistory(nIndex) * sizeof(StockHistoryData);
	short nTotalTime = m_biInfo.GetBourseTotalTime(pCode->m_cCodeType) + 1;
	if(nTotalTime <= 1)
	{
		return FALSE;
	}
	
	StockHistoryData* pOldData = new StockHistoryData[nTotalTime];
	if(pOldData == NULL)
	{
		return FALSE;
	}
	memset(pOldData, 0, sizeof(StockHistoryData) * nTotalTime);
	int nSize = GetMinuteData(pOldData, nTotalTime, nIndex);
	if(nSize <= 0)
	{
		delete[] pOldData;
		return FALSE;
	}
	if(pTime == NULL)
	{
		nSize = min(nSize, nTotal);
		for(int i = 0; i < nSize; i++)
		{
			CopyMinuteData(&pData[i], &pOldData[i], pCode->m_cCodeType);
		}
	}
	else
	{
		for(int i = 0; i < nTotal; i++)
		{
			short nTime = m_biInfo.ChangeMMinuteToOMinute(pCode->m_cCodeType, pTime[i]);
			if(nTime >= 0 && nTime < nTotalTime)
			{
				CopyMinuteData(&pData[i], &pOldData[nTime], pCode->m_cCodeType);
			}
		}
	}
	m_fMinute.Seek(lOffset, FILE_BEGIN);
	m_fMinute.Write(pOldData, (long)nSize * sizeof(StockHistoryData));
	delete[] pOldData;
	lock.Unlock();
	return TRUE;
}

void CBourseData::CopyMinuteData(StockHistoryData* pNewData, StockHistoryData* pOldData, char cCodeType)
{
	if(pNewData->m_lNewPrice > 0)
	{
		pOldData->m_lNewPrice = pNewData->m_lNewPrice;
	}
	if(pNewData->m_lTotal > 0)
	{
		pOldData->m_lTotal = pNewData->m_lTotal;
	}
	if(pNewData->m_fAvgPrice > 0)
	{
		pOldData->m_fAvgPrice = pNewData->m_fAvgPrice;
	}
	if(pNewData->m_lBuyCount > 0)
	{
		pOldData->m_lBuyCount = pNewData->m_lBuyCount;
	}
	if(pNewData->m_lSellCount > 0)
	{
		pOldData->m_lSellCount = pNewData->m_lSellCount;
	}
	if((cCodeType & 0x0F)  == SC_Index)
	{
		if(pNewData->m_dmIndex.m_nRiseCount > 0)
		{
			pOldData->m_dmIndex.m_nRiseCount = pNewData->m_dmIndex.m_nRiseCount;
		}
		if(pNewData->m_dmIndex.m_nFallCount > 0)
		{
			pOldData->m_dmIndex.m_nFallCount = pNewData->m_dmIndex.m_nFallCount;
		}
		if(pNewData->m_dmIndex.m_nLead > 0)
		{
			pOldData->m_dmIndex.m_nLead = pNewData->m_dmIndex.m_nLead;
		}
		if(pNewData->m_dmIndex.m_nRiseTrend > 0)
		{
			pOldData->m_dmIndex.m_nRiseTrend = pNewData->m_dmIndex.m_nRiseTrend;
		}
		if(pNewData->m_dmIndex.m_nFallTrend > 0)
		{
			pOldData->m_dmIndex.m_nFallTrend = pNewData->m_dmIndex.m_nFallTrend;
		}
		if(pNewData->m_dmIndex.m_lADL > 0)
		{
			pOldData->m_dmIndex.m_lADL = pNewData->m_dmIndex.m_lADL;
		}
	}
	else
	{
		if(pNewData->m_dmStock.m_lOutside > 0)
		{
			pOldData->m_dmStock.m_lOutside = pNewData->m_dmStock.m_lOutside;
		}
	}
}

BOOL CBourseData::WriteTraceData(const CodeInfo* pCode, StockTraceData* pData, int nTotal)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	int nIndex = FindStockIndex(pCode) - GetStockTotal(SC_Index);
	if(nIndex < 0)
	{
		m_strErrorMessage.LoadString(MSG_HQ_NOT_INIT_OR_NOCODE);
		lock.Unlock();
		return FALSE;
	}
	BOOL bRet = m_fTrace.WriteData(pData, nTotal, nIndex);
	lock.Unlock();
	return bRet;
}

BOOL CBourseData::WriteHisBuySellData(const CodeInfo* pCode, StockHisBuySellData* pData, int nTotal)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	int nIndex = FindStockIndex(pCode) - GetStockTotal(SC_Index);
	if(nIndex < 0)
	{
		m_strErrorMessage.LoadString(MSG_HQ_NOT_INIT_OR_NOCODE);
		lock.Unlock();
		return FALSE;
	}
	BOOL bRet = TRUE;//m_fHismmp.WriteData(pData, nTotal, nIndex);
	lock.Unlock();
	return bRet;
}

BOOL CBourseData::WriteDayData(void* pData, long lSize, short nPeriod, CodeInfo* pciInfo, BOOL bOther)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	CString strDayFile = GetPhDataFile(nPeriod, pciInfo);
	if(strDayFile.IsEmpty())
	{
		m_strErrorMessage.LoadString(MSG_HQ_NOT_INIT_OR_NOCODE);
		lock.Unlock();
		return FALSE;
	}
	lock.Unlock();
	CStockDayFile stFile;
	short nDataPeriod = CommPeriodToData(nPeriod);
	if(nDataPeriod == 0 || (nDataPeriod & 0xFF) != 0)
	{
		m_strErrorMessage.Format(MSG_INVALID_DATATYPE, nDataPeriod);
		return FALSE;
	}
	if(!stFile.Open(strDayFile, m_nPhOpenFileType, nDataPeriod))
	{
		m_strErrorMessage.Format(MSG_CANT_OPEN, strDayFile);
		return FALSE;
	}
	if(!stFile.WriteData(pData, lSize, nDataPeriod))
	{
		stFile.Close();
		m_strErrorMessage.Format(MSG_ERROR_FILE_WRITE, strDayFile);
		return FALSE;
	}
	if(!bOther || (nDataPeriod & 0x0F00) != SDF_DAY)
	{
		stFile.Close();
		return TRUE;
	}
	long lRecord = stFile.GetRecordSize();
	CTime tmBegin = CDataFile::LongToTime(*(long*)pData);
	CTime tmEnd   = CDataFile::LongToTime(*(long*)((char*)pData + lRecord * (lSize-1)));
	CTime wkBegin, wkEnd;
	int nWeek = tmBegin.GetDayOfWeek();
	
	wkBegin = tmBegin - CTimeSpan(nWeek - 1, 0, 0, 0);
	
	nWeek = tmEnd.GetDayOfWeek();
	wkEnd = tmEnd + CTimeSpan(7 - nWeek, 0, 0, 0);
	
	CStockDayFile stTempFile;
	char* pTempDay = NULL;
	long lTempSize = 0;
	short nDay = stFile.HandleData(NULL, lTempSize, wkBegin, wkEnd);
	if(nDay > 0)
	{
		pTempDay = (char*)GlobalAllocPtr(GHND, lTempSize);
		if(pTempDay != NULL)
		{
			nDay = stFile.HandleData(pTempDay, lTempSize, wkBegin, wkEnd);
			if(nDay > 0)
			{
				short nWeekPeriod = (nDataPeriod & 0xF000) | SDF_WEEK;
				if(stTempFile.Open("", PF_MEM_FILE, nWeekPeriod))
				{
					stTempFile.WriteData(pTempDay, nDay, nDataPeriod);
					void* pDayBuffer = stTempFile.GetDataBuffer();
					long lDaySize = stTempFile.GetDaySize();
					strDayFile = GetPhDataFile((nPeriod & 0xFF00) | WEEK, pciInfo);
					if(pDayBuffer != NULL && lDaySize > 0 && !strDayFile.IsEmpty())
					{
						CStockDayFile wkFile;
						if(wkFile.Open(strDayFile, m_nPhOpenFileType, nWeekPeriod))
						{
							wkFile.WriteData(pDayBuffer, lDaySize, nWeekPeriod);
							wkFile.Close();
						}
					}
					stTempFile.Close();
				}
			}
			GlobalFreePtr(pTempDay);
		}
	}

	CTime mhBegin(tmBegin.GetYear(), tmBegin.GetMonth(), 1, 0, 0, 0);
	if(tmEnd.GetMonth() == 1 && tmEnd.GetDay() > 20)
	{
		tmEnd += CTimeSpan(20, 0, 0, 0);
	}
	else
	{
		tmEnd += CTimeSpan(31, 0, 0, 0);
	}
	CTime mhEnd(tmEnd.GetYear(), tmEnd.GetMonth(), 1, 0, 0, 0);
	mhEnd -= CTimeSpan(1, 0, 0, 0);
	
	pTempDay = NULL;
	lTempSize = 0;
	nDay = stFile.HandleData(NULL, lTempSize, mhBegin, mhEnd);
	if(nDay > 0)
	{
		pTempDay = (char*)GlobalAllocPtr(GHND, lTempSize);
		if(pTempDay != NULL)
		{
			nDay = stFile.HandleData(pTempDay, lTempSize, mhBegin, mhEnd);
			if(nDay > 0)
			{
				short nMonthPeriod = (nDataPeriod & 0xF000) | SDF_MONTH;
				if(stTempFile.Open("", PF_MEM_FILE, nMonthPeriod))
				{
					stTempFile.WriteData(pTempDay, nDay, nDataPeriod);
					void* pDayBuffer = stTempFile.GetDataBuffer();
					long lDaySize = stTempFile.GetDaySize();
					strDayFile = GetPhDataFile((nPeriod & 0xFF00) | MONTH, pciInfo);
					if(pDayBuffer != NULL && lDaySize > 0 && !strDayFile.IsEmpty())
					{
						CStockDayFile wkFile;
						if(wkFile.Open(strDayFile, m_nPhOpenFileType, nMonthPeriod))
						{
							wkFile.WriteData(pDayBuffer, lDaySize, nMonthPeriod);
							wkFile.Close();
						}
					}
					stTempFile.Close();
				}
			}
			GlobalFreePtr(pTempDay);
		}
	}
	stFile.Close();
	return TRUE;
}

BOOL CBourseData::WriteTendData(StockHistoryTend* pData, long lSize, CodeInfo* pciInfo)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	CString strDayFile = GetPhDataFile(HISTEND, pciInfo);
	if(strDayFile.IsEmpty())
	{
		m_strErrorMessage.LoadString(MSG_HQ_NOT_INIT_OR_NOCODE);
		lock.Unlock();
		return FALSE;
	}
	lock.Unlock();
	CStockTrendFile stFile;
	if(!stFile.Open(strDayFile, m_nPhOpenFileType))
	{
		m_strErrorMessage.Format(MSG_CANT_OPEN, strDayFile);
		return FALSE;
	}
	char* p = (char*)pData;
	long lData = 0;
	StockHistoryTend* pTend;
	for(long l = 0; l < lSize; l++)
	{
		pTend = (StockHistoryTend*)p;
		if(!stFile.WriteData(pTend))
		{
			stFile.Close();
			m_strErrorMessage.Format(MSG_ERROR_FILE_WRITE, strDayFile);
			return FALSE;
		}
		lData = sizeof(StockHistoryTend) + 
							(pTend->m_shHead.m_nSize - 1) * sizeof(StockCompHistoryData);
		p += lData;
	}
	stFile.Close();
	return TRUE;
}

short CBourseData::GetStockStatus(unsigned char cCodeType, int nStatus)
{
	short nBegin = GetStockBegin(cCodeType);
	short nTotal = GetStockTotal(cCodeType, nBegin);
	short nRet = 0;
	if(nBegin >= 0 && nTotal >= 0)
	{
		for(int i = nBegin; i < nTotal; i++)
		{
			if((m_pNowChangeFlag[i] & 0x0F) == nStatus)
			{
				nRet++;
			}
		}
	}
	return nRet;
}

//收盘作业
int CBourseData::CanDoPanHou()
{
	int nRet = 0;
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	m_strErrorMessage.Empty();
	if(IsInitDataOK())
	{
		if((m_nStockInfoFlag & HQ_DOPANHOUOK) || m_biInfo.IsPanhouOK())
		{
			nRet = PH_ERROR_DONE;
			m_strErrorMessage.LoadString(MSG_PANHOU_ALREADY);
		}
		else if(m_nStockInfoFlag & HQ_DOINGPANHOU)
		{
			nRet = PH_ERROR_DOING;
			m_strErrorMessage.LoadString(MSG_DOING_PANHOU);
		}
		else if(m_nStockInfoFlag & HQ_DOPANHOUSTOP)
		{
			nRet = PH_ERROR_STOP;
			m_strErrorMessage.LoadString(MSG_STOP_BY_USER);
		}
		else
		{
			CTime ctm = CTime::GetCurrentTime();
			short nMinute = ctm.GetMinute() + ctm.GetHour() * 60;
			if(!m_biInfo.CanDoPanhou(nMinute))
			{
				nRet = PH_ERROR_DEALTIME;
				m_strErrorMessage.LoadString(MSG_IN_DEAL_TIME);
			}
		}
	}
	else
	{
		nRet = PH_ERROR_NODATA;
		m_strErrorMessage.LoadString(MSG_HQ_NOT_INIT);
	}
	lock.Unlock();
	return nRet;
}

int CBourseData::DoPanHou(CWnd* pMessageWnd, BOOL bForce, CMessageGroup* pMessage, BOOL bSunDayDo)
{
	int nRet = CanDoPanHou();
	if((nRet < 0) || (!bForce && nRet != 0))
	{
		return nRet;
	}
	CString strTitle;
	strTitle.LoadString(MSG_PANHOU);
	SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_INIT, (LPARAM)strTitle.GetBuffer(0));
	strTitle.ReleaseBuffer();
	if(!bSunDayDo && !bForce)
	{
		CTime tm = CTime::GetCurrentTime();
		int nWeek = tm.GetDayOfWeek();
		if(nWeek == 1 || nWeek == 7)
		{
			m_strErrorMessage.LoadString(MSG_DONT_DO_PANHOU);
			SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE, PM_DOPANHOU | PM_MESSAGE, 
									(LPARAM)m_strErrorMessage.GetBuffer(0));
			m_strErrorMessage.ReleaseBuffer();
			m_strErrorMessage.Empty();
			
			CSingleLock lock(m_pDataMutex);
			lock.Lock();
			m_nStockInfoFlag &= ~HQ_DOPANHOUSTOP;
			m_nStockInfoFlag |= HQ_DOPANHOUOK;
			m_biInfo.SetPanhouOK();
			m_fInfo.SeekToBegin();
			m_fInfo.Write(&m_biInfo, sizeof(CBourseInfo));
			lock.Unlock();
			return 0;
		}
	}
	
	CString strDrive = m_strPhParentDataPath;
	strDrive = strDrive.Left(3);
	DWORD dwSectorsPerCluster, dwBytesPerSector, dwFree, dwTotalNumberOfClusters;
	GetDiskFreeSpace(strDrive,&dwSectorsPerCluster, &dwBytesPerSector,
					&dwFree, &dwTotalNumberOfClusters);
	double long dlFree = (double long)dwFree * dwSectorsPerCluster * dwBytesPerSector;
	if(dlFree < 56L * 1024 * 1024)
	{
		m_strErrorMessage.LoadString(MSG_NO_FREE_SPACE);
		SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE, PM_DOPANHOU | PM_MESSAGE, 
			                    (LPARAM)m_strErrorMessage.GetBuffer(0));
		m_strErrorMessage.ReleaseBuffer();
		m_strErrorMessage.Empty();
	}

	int nCode = 0;
	FileNowData* pTempNow;
	CBourseInfo biInfo;
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	nCode = m_nCode;
	long lSize = (long)m_nCode * sizeof(FileNowData);
	pTempNow = (FileNowData*)GlobalAllocPtr(GHND, lSize);
	if(pTempNow == NULL)
	{
		m_strErrorMessage.LoadString(MSG_NOMEM_HQ);
		SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				                     (LPARAM)m_strErrorMessage.GetBuffer(0));
		m_strErrorMessage.ReleaseBuffer();
		lock.Unlock();
		SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_END, (LPARAM)0);
		return FALSE;
	}
	memcpy(pTempNow, m_phNewBuff, lSize);
	GetBourseInfo(biInfo);

	m_nStockInfoFlag |= HQ_DOINGPANHOU;
	SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_START, (LPARAM)nCode);
	m_strErrorMessage.Format(MSG_DOING_PANHOU_WAITING, m_strBourseName);
	SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
			                     (LPARAM)m_strErrorMessage.GetBuffer(0));
	m_strErrorMessage.ReleaseBuffer();
	m_strErrorMessage.Empty();
	lock.Unlock();
	
	CString strFileName;
	CodeInfo* pCode;
	StockHistoryData hisData[300];
	StockTraceData* pTrace = new StockTraceData[4800];
	StockCdp* psCdp = new StockCdp[nCode];
	memset(psCdp, 0, nCode * sizeof(StockCdp));
	
	short* pMessageMask = new short[nCode];
	memset(pMessageMask, 0, sizeof(short) * nCode);
	BuildMessageMask(pMessageMask, nCode, pMessage);

	CStockDayFile sdFile;
	CStockTrendFile stFile;
	short nTotal;
	short nTime;
	long lOpenVolumn = 0;
	long lZeroVolumn = 0;
	BOOL bSuccess = TRUE;
	char szCode[16];
	for(int i = 0; i < nCode; i++)
	{
		SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_DOING, (LPARAM)i);
		pCode = &pTempNow[i].m_stStockInfo.m_ciStockCode;
		memset(szCode, 0, sizeof(szCode));
		memcpy(szCode, pTempNow[i].m_stStockInfo.m_ciStockCode.m_cCode, 
			         sizeof(pTempNow[i].m_stStockInfo.m_ciStockCode.m_cCode));
		if(pTempNow[i].m_stStockData.m_lOpen <= 0)
		{
			//m_strErrorMessage.Format(MSG_ERROR_PH_OPEN, szCode);
			//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
			//	                     (LPARAM)(const TCHAR*)m_strErrorMessage);
			if(pCode->m_cCodeType != (SZBourse | SC_Others) || memcmp(szCode, "16", 2) != 0)
			{
				continue;
			}
			else
			{
				pTempNow[i].m_stStockData.m_lOpen     = pTempNow[i].m_stStockInfo.m_lPrevClose;
				pTempNow[i].m_stStockData.m_lNewPrice = pTempNow[i].m_stStockInfo.m_lPrevClose;
				pTempNow[i].m_stStockData.m_lMaxPrice = pTempNow[i].m_stStockInfo.m_lPrevClose;
				pTempNow[i].m_stStockData.m_lMinPrice = pTempNow[i].m_stStockInfo.m_lPrevClose;
			}
		}
		nTime = biInfo.GetBourseTotalTime(pCode->m_cCodeType) + 1;
		GetMinuteData(hisData, nTime, pCode);
		strFileName = GetPhDataFile(HISTEND, pCode);
		if(!strFileName.IsEmpty())
		{
			if(stFile.Open(strFileName, m_nPhOpenFileType))
			{
				StockHistoryTendHead shtHead;
				shtHead.m_lDate      = biInfo.GetDate();
				shtHead.m_lPrevClose = pTempNow[i].m_stStockInfo.m_lPrevClose;
				shtHead.m_nSize      = nTime;
				if(!stFile.WriteData(hisData, &shtHead))
				{
					//m_strErrorMessage.Format(MSG_ERROR_FILE_WRITE, strFileName);
					//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				      //               (LPARAM)(const TCHAR*)m_strErrorMessage);
				}
				stFile.Close();
			}
			else
			{
				//m_strErrorMessage.Format(MSG_CANT_OPEN, strFileName);
				//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				  //                   (LPARAM)(const TCHAR*)m_strErrorMessage);
			}
		}
		else
		{
			//m_strErrorMessage.Format(MSG_ERROR_NOFILE, "HISTEND", szCode);
			//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
			//	                     (LPARAM)(const TCHAR*)m_strErrorMessage);
		}
		nTotal = 0;
		lOpenVolumn = 0;
		lZeroVolumn = 0;
		strFileName = GetPhDataFile(MINUTE5, pCode);
		if(!strFileName.IsEmpty())
		{
			if(sdFile.Open(strFileName, m_nPhOpenFileType, SDF_MINUTE))
			{
				sdFile.SetStockCodeInfo(pCode->m_cCodeType, &biInfo);
				if((pCode->m_cCodeType & 0x0F) == SC_Index)
				{
					if(!sdFile.WriteData(hisData, nTime, pTempNow[i].m_stIndexData.m_nHand))
					{
						//m_strErrorMessage.Format(MSG_ERROR_FILE_WRITE, strFileName);
						//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				          //           (LPARAM)(const TCHAR*)m_strErrorMessage);
					}
					lOpenVolumn = hisData[0].m_lTotal;
				}
				else
				{
					nTotal = GetTraceData(pTrace, 4800, pCode);
					if(!sdFile.WriteData(pTrace, nTotal, pTempNow[i].m_stIndexData.m_nHand))
					{
						//m_strErrorMessage.Format(MSG_ERROR_FILE_WRITE, strFileName);
						//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				          //           (LPARAM)(const TCHAR*)m_strErrorMessage);
					}
					if(nTotal > 0)
					{
						lOpenVolumn = pTrace[0].m_lCurrent;
						for(int i = 0; i < nTotal; i++)
						{
							if(pTrace[i].m_nVolClass == STD_VOLUME0)
							{
								if(i > 0)
								{
									lZeroVolumn += pTrace[i].m_lCurrent - pTrace[i-1].m_lCurrent;
								}
								else
								{
									lZeroVolumn = pTrace[i].m_lCurrent;
								}
							}
						}
					}
				}
				sdFile.Close();
			}
			else
			{
				//m_strErrorMessage.Format(MSG_CANT_OPEN, strFileName);
				//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				  //                   (LPARAM)(const TCHAR*)m_strErrorMessage);
			}
		}
		else
		{
			//m_strErrorMessage.Format(MSG_ERROR_NOFILE, "MINUTE5", szCode);
			//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
			//	                     (LPARAM)(const TCHAR*)m_strErrorMessage);
		}
		if(nTotal > 0)
		{
			strFileName = GetPhDataFile(SDF_VOLUMEFILE | DAY, pCode);
			if(!strFileName.IsEmpty())
			{
				if(sdFile.Open(strFileName, m_nPhOpenFileType, SDF_VOLUMEFILE | SDF_DAY))
				{
					sdFile.SetStockCodeInfo(pCode->m_cCodeType, &biInfo);
					if(!sdFile.WriteData(pTrace, nTotal, pTempNow[i].m_stIndexData.m_nHand))
					{
						//m_strErrorMessage.Format(MSG_ERROR_FILE_WRITE, strFileName);
						//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				          //           (LPARAM)(const TCHAR*)m_strErrorMessage);
					}
					sdFile.Close();
				}
				else
				{
					//m_strErrorMessage.Format(MSG_CANT_OPEN, strFileName);
					//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				      //               (LPARAM)(const TCHAR*)m_strErrorMessage);
				}
			}
			else
			{
				//m_strErrorMessage.Format(MSG_ERROR_NOFILE, "SDF_VOLUMEFILE | DAY", szCode);
				//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				  //                   (LPARAM)(const TCHAR*)m_strErrorMessage);
			}
			strFileName = GetPhDataFile(SDF_VOLUMEFILE | WEEK, pCode);
			if(!strFileName.IsEmpty())
			{
				if(sdFile.Open(strFileName, m_nPhOpenFileType, SDF_VOLUMEFILE | SDF_WEEK))
				{
					sdFile.SetStockCodeInfo(pCode->m_cCodeType, &biInfo);
					if(!sdFile.WriteData(pTrace, nTotal, pTempNow[i].m_stIndexData.m_nHand))
					{
						//m_strErrorMessage.Format(MSG_ERROR_FILE_WRITE, strFileName);
						//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				          //           (LPARAM)(const TCHAR*)m_strErrorMessage);
					}
					sdFile.Close();
				}
				else
				{
					//m_strErrorMessage.Format(MSG_CANT_OPEN, strFileName);
					//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				      //               (LPARAM)(const TCHAR*)m_strErrorMessage);
				}
			}
			else
			{
				//m_strErrorMessage.Format(MSG_ERROR_NOFILE, "SDF_VOLUMEFILE | WEEK", szCode);
				//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				  //                   (LPARAM)(const TCHAR*)m_strErrorMessage);
			}
			strFileName = GetPhDataFile(SDF_VOLUMEFILE | MONTH, pCode);
			if(!strFileName.IsEmpty())
			{
				if(sdFile.Open(strFileName, m_nPhOpenFileType, SDF_VOLUMEFILE | SDF_MONTH))
				{
					sdFile.SetStockCodeInfo(pCode->m_cCodeType, &biInfo);
					if(!sdFile.WriteData(pTrace, nTotal, pTempNow[i].m_stIndexData.m_nHand))
					{
						//m_strErrorMessage.Format(MSG_ERROR_FILE_WRITE, strFileName);
						//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				          //           (LPARAM)(const TCHAR*)m_strErrorMessage);
					}
					sdFile.Close();
				}
				else
				{
					//m_strErrorMessage.Format(MSG_CANT_OPEN, strFileName);
					//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				      //               (LPARAM)(const TCHAR*)m_strErrorMessage);
				}
			}
			else
			{
				//m_strErrorMessage.Format(MSG_ERROR_NOFILE, "SDF_VOLUMEFILE | MONTH", szCode);
				//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				  //                   (LPARAM)(const TCHAR*)m_strErrorMessage);
			}
			strFileName = GetPhDataFile(SDF_TRACEFILE | DAY, pCode);
			if(!strFileName.IsEmpty())
			{
				if(sdFile.Open(strFileName, m_nPhOpenFileType, SDF_TRACEFILE | SDF_DAY))
				{
					sdFile.SetStockCodeInfo(pCode->m_cCodeType, &biInfo);
					if(!sdFile.WriteData(pTrace, nTotal, pTempNow[i].m_stIndexData.m_nHand))
					{
						//m_strErrorMessage.Format(MSG_ERROR_FILE_WRITE, strFileName);
						//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				          //           (LPARAM)(const TCHAR*)m_strErrorMessage);
					}
					sdFile.Close();
				}
				else
				{
					//m_strErrorMessage.Format(MSG_CANT_OPEN, strFileName);
					//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				      //               (LPARAM)(const TCHAR*)m_strErrorMessage);
				}
			}
			else
			{
				//m_strErrorMessage.Format(MSG_ERROR_NOFILE, "SDF_TRACEFILE | DAY", szCode);
				//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				  //                   (LPARAM)(const TCHAR*)m_strErrorMessage);
			}
			strFileName = GetPhDataFile(SDF_TRACEFILE | WEEK, pCode);
			if(!strFileName.IsEmpty())
			{
				if(sdFile.Open(strFileName, m_nPhOpenFileType, SDF_TRACEFILE | SDF_WEEK))
				{
					sdFile.SetStockCodeInfo(pCode->m_cCodeType, &biInfo);
					if(!sdFile.WriteData(pTrace, nTotal, pTempNow[i].m_stIndexData.m_nHand))
					{
						//m_strErrorMessage.Format(MSG_ERROR_FILE_WRITE, strFileName);
						//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				          //           (LPARAM)(const TCHAR*)m_strErrorMessage);
					}
					sdFile.Close();
				}
				else
				{
					//m_strErrorMessage.Format(MSG_CANT_OPEN, strFileName);
					//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				      //               (LPARAM)(const TCHAR*)m_strErrorMessage);
				}
			}
			else
			{
				//m_strErrorMessage.Format(MSG_ERROR_NOFILE, "SDF_TRACEFILE | WEEK", szCode);
				//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				  //                   (LPARAM)(const TCHAR*)m_strErrorMessage);
			}
			strFileName = GetPhDataFile(SDF_TRACEFILE | MONTH, pCode);
			if(!strFileName.IsEmpty())
			{
				if(sdFile.Open(strFileName, m_nPhOpenFileType, SDF_TRACEFILE | SDF_MONTH))
				{
					sdFile.SetStockCodeInfo(pCode->m_cCodeType, &biInfo);
					if(!sdFile.WriteData(pTrace, nTotal, pTempNow[i].m_stIndexData.m_nHand))
					{
						//m_strErrorMessage.Format(MSG_ERROR_FILE_WRITE, strFileName);
						//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				          //           (LPARAM)(const TCHAR*)m_strErrorMessage);
					}
					sdFile.Close();
				}
				else
				{
					//m_strErrorMessage.Format(MSG_CANT_OPEN, strFileName);
					//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				      //               (LPARAM)(const TCHAR*)m_strErrorMessage);
				}
			}
			else
			{
				//m_strErrorMessage.Format(MSG_ERROR_NOFILE, "SDF_TRACEFILE | MONTH", szCode);
				//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				  //                   (LPARAM)(const TCHAR*)m_strErrorMessage);
			}
		}
		strFileName = GetPhDataFile(DAY, pCode);
		if(!strFileName.IsEmpty())
		{
			if(sdFile.Open(strFileName, m_nPhOpenFileType, SDF_DAY))
			{
				sdFile.SetStockCodeInfo(pCode->m_cCodeType, &biInfo);
				if(!sdFile.WriteData(&pTempNow[i], pMessageMask[i], nTotal, lOpenVolumn, lZeroVolumn))
				{
					//m_strErrorMessage.Format(MSG_ERROR_FILE_WRITE, strFileName);
					//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				      //               (LPARAM)(const TCHAR*)m_strErrorMessage);
				}
				memcpy(psCdp[i].m_cCode, pCode->m_cCode, m_nCodeLen);
				StockDay sDay[5];
				memset(sDay, 0, sizeof(StockDay) * 5);
				sdFile.SeekToEnd();
				int nSize = (int)sdFile.ReadData(sDay, -5);
				if(nSize > 0)
				{
					for(int j = 0; j < nSize; j++)
					{
						psCdp[i].m_l5DayVol += sDay[j].m_lTotal;
					}
					psCdp[i].m_l5DayVol /= nSize;
					psCdp[i].m_l5DayVol *= pTempNow[i].m_stStockData.m_nHand;
				}
				sdFile.Close();
			}
			else
			{
				//m_strErrorMessage.Format(MSG_CANT_OPEN, strFileName);
				//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				  //                   (LPARAM)(const TCHAR*)m_strErrorMessage);
			}
		}
		else
		{
			//m_strErrorMessage.Format(MSG_ERROR_NOFILE, "DAY", szCode);
			//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
			//	                     (LPARAM)(const TCHAR*)m_strErrorMessage);
		}
		strFileName = GetPhDataFile(WEEK, pCode);
		if(!strFileName.IsEmpty())
		{
			if(sdFile.Open(strFileName, m_nPhOpenFileType, SDF_WEEK))
			{
				sdFile.SetStockCodeInfo(pCode->m_cCodeType, &biInfo);
				if(!sdFile.WriteData(&pTempNow[i], pMessageMask[i], nTotal, 
					           lOpenVolumn, lZeroVolumn))
				{
					//m_strErrorMessage.Format(MSG_ERROR_FILE_WRITE, strFileName);
					//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				      //               (LPARAM)(const TCHAR*)m_strErrorMessage);
				}
				sdFile.Close();
			}
			else
			{
				//m_strErrorMessage.Format(MSG_CANT_OPEN, strFileName);
				//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				  //                   (LPARAM)(const TCHAR*)m_strErrorMessage);
			}
		}
		else
		{
			//m_strErrorMessage.Format(MSG_ERROR_NOFILE, "WEEK", szCode);
			//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
			//	                     (LPARAM)(const TCHAR*)m_strErrorMessage);
		}
		strFileName = GetPhDataFile(MONTH, pCode);
		if(!strFileName.IsEmpty())
		{
			if(sdFile.Open(strFileName, m_nPhOpenFileType, SDF_MONTH))
			{
				sdFile.SetStockCodeInfo(pCode->m_cCodeType, &biInfo);
				if(!sdFile.WriteData(&pTempNow[i], pMessageMask[i], nTotal, 
					         lOpenVolumn, lZeroVolumn))
				{
					//m_strErrorMessage.Format(MSG_ERROR_FILE_WRITE, strFileName);
					//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				      //               (LPARAM)(const TCHAR*)m_strErrorMessage);
				}
				sdFile.Close();
			}
			else
			{
				//m_strErrorMessage.Format(MSG_CANT_OPEN, strFileName);
				//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
				  //                   (LPARAM)(const TCHAR*)m_strErrorMessage);
			}
		}
		else
		{
			//m_strErrorMessage.Format(MSG_ERROR_NOFILE, "MONTH", szCode);
			//SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_MESSAGE, 
			//	                     (LPARAM)(const TCHAR*)m_strErrorMessage);
		}
		if(!CheckMessageQueue(pMessageWnd))
		{
			bSuccess = FALSE;
			break;
		}
	}
	if(bSuccess)
	{
		WriteCdpFile(psCdp, nCode);
	}
	
	GlobalFreePtr(pTempNow);
	delete[] pTrace;
	delete[] psCdp;
	delete[] pMessageMask;
	
	lock.Lock();
	m_nStockInfoFlag &= ~HQ_DOINGPANHOU;
	m_strErrorMessage.Empty();
	if(!bSuccess)
	{
		m_strErrorMessage.Format(MSG_STOP_PANHOU_CONTINUE, m_strBourseName);
		if(AfxMessageBox(m_strErrorMessage, MB_YESNO | MB_ICONQUESTION) != IDYES)
		{
			m_strErrorMessage.Empty();
		}
	}
	if(bSuccess || m_strErrorMessage.IsEmpty())
	{
		m_nStockInfoFlag &= ~HQ_DOPANHOUSTOP;
		m_nStockInfoFlag |= HQ_DOPANHOUOK;
		if(bSuccess)
		{
			m_biInfo.SetPanhouOK();
			m_fInfo.SeekToBegin();
			m_fInfo.Write(&m_biInfo, sizeof(CBourseInfo));
		}
	}
	else
	{
		m_nStockInfoFlag &= ~HQ_DOPANHOUOK;
		m_nStockInfoFlag |= HQ_DOPANHOUSTOP;
	}
	SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_DOING, (LPARAM)nCode);
	if(bSuccess || m_strErrorMessage.IsEmpty())
	{
		m_strErrorMessage.Format(MSG_PANHOU_FINISH, m_strBourseName);
	}
	else
	{
		m_strErrorMessage.Format(MSG_STOP_PANHOU_USER, m_strBourseName);
	}
	SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE, PM_DOPANHOU | PM_MESSAGE, 
			                     (LPARAM)m_strErrorMessage.GetBuffer(0));
	m_strErrorMessage.ReleaseBuffer();
	m_strErrorMessage.Empty();
	SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DOPANHOU | PM_END, (LPARAM)0);
	lock.Unlock();
	return 0;
}

void CBourseData::WriteCdpFile(StockCdp* psCdp, short nCode)
{
	CString strFileName = GetCdpFile();
	if(!strFileName.IsEmpty())
	{
		CSupperFileObj cdpFile;
		if(cdpFile.Open(strFileName, m_nOpenFileType | PF_OPEN_TRUN))
		{
			for(int i = 0; i < nCode; i++)
			{
				if(psCdp[i].m_cCode[0] != '\0')
				{
					cdpFile.Write(&psCdp[i], sizeof(StockCdp));
				}
			}
			cdpFile.Close();
		}
	}
}

void CBourseData::BuildMessageMask(short* pMessageMask, int nCode, CMessageGroup* pMessage)
{
	if(pMessageMask == NULL || nCode <= 0)
	{
		return;
	}
	memset(pMessageMask, 0, sizeof(short) * nCode);
	if(pMessage == NULL)
	{
		return;
	}
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	long lDate = m_biInfo.GetDate();
	lock.Unlock();
		
	int nCount = pMessage->GetMessageInfoCount();
	CMessageInfo* pMessageInfo = pMessage->GetMessageInfoBuffer();
	if(nCount <= 0 || pMessageInfo == NULL)
	{
		return;
	}
	CString strFileName;
	CodeInfo ciInfo;
	long lTemp;
	short nMessageCode = 0;
	ciInfo.m_cCodeType = m_cBourseCode | SC_MAX;
	char* pszCode = new char[m_nCodeLen + 1];
	memset(pszCode, 0, m_nCodeLen + 1);
	for(int i = 0; i < m_nCodeLen; i++)
	{
		pszCode[i] = '?';
	}
	for(i = 0; i < nCount; i++)
	{
		nMessageCode = pMessageInfo[i].GetMessageInfoCode();
		if(!(nMessageCode & MS_CAPTION))
		{
			continue;
		}
		strFileName  = pMessageInfo->GetMessageParentPath();
		strFileName += CMessageNews::BuildFileName(0, pszCode, lDate);
		WIN32_FIND_DATA fd;
		HANDLE fh = FindFirstFile(strFileName, &fd );
		if ( fh == INVALID_HANDLE_VALUE )
		{
			continue;
		}
		do
		{
			if ( fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY == 0 
					&& (fd.dwFileAttributes & FILE_ATTRIBUTE_HIDDEN) == 0 )
			{
				strFileName = CMessageNews::SplitFileNameToData(fd.cFileName, 
					                         nMessageCode, lTemp);
				if(!strFileName.IsEmpty() && isdigit(strFileName[0]) && strFileName.GetLength() == m_nCodeLen)
				{
					strcpyn(ciInfo.m_cCode, sizeof(ciInfo.m_cCode), strFileName);
					int nIndex = FindStockIndex(&ciInfo);
					if(nIndex >= 0 && nIndex < nCode)
					{
						pMessageMask[nIndex] |= nMessageCode;	
					}
				}
			}
		}while ( FindNextFile( fh, &fd ) );
		FindClose(fh);
	}
	delete[] pszCode;
}

static short gPeriod[] = { MINUTE5, DAY, WEEK, MONTH, 
                           SDF_VOLUMEFILE | MINUTE5, SDF_VOLUMEFILE | DAY, SDF_VOLUMEFILE | WEEK, SDF_VOLUMEFILE | MONTH,
                           SDF_TRACEFILE| MINUTE5, SDF_TRACEFILE| DAY, SDF_TRACEFILE| WEEK, SDF_TRACEFILE| MONTH  };
BOOL CBourseData::DeletePanhouData(CodeInfo* pciInfo, CTime cBegin, CTime cEnd, CWnd* pMessageWnd/* = NULL*/)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(!IsInitDataOK() || pciInfo == NULL)
	{
		lock.Unlock();
		return FALSE;
	}	
	lock.Unlock();

	CStockDayFile dayFile;
	CStockTrendFile	trendFile;
	CString strFileName;
	long lSize = 0;
	short nDataPeriod;
	int nCount = sizeof(gPeriod) / sizeof(short);
	
	CodeInfo* pInfo = new CodeInfo[m_nCode];
	memset(pInfo, 0, sizeof(CodeInfo) * m_nCode);
	memcpy(pInfo, pciInfo, sizeof(CodeInfo));
	long nTotal = GetCodeInfo(pInfo, m_nCode);
	CTime cmBeginOld = cBegin;
	CTime cmEndOld   = cEnd;
	
	CString strTitle;
	strTitle.Format(MSG_DELETE_DATA, m_strBourseName);
	
	SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DELETEPH | PM_INIT, (LPARAM)strTitle.GetBuffer(0));
	SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DELETEPH | PM_START, (LPARAM)nTotal);
	strTitle.ReleaseBuffer();
	for(long i = 0; i < nTotal; i++)
	{
		SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DELETEPH | PM_DOING, (LPARAM)i);
		for(int j = 0; j < nCount; j++)
		{
			strFileName = GetPhDataFile(gPeriod[j], &pInfo[i]);
			nDataPeriod = CommPeriodToData(gPeriod[j]);
			if(dayFile.Open(strFileName, m_nPhOpenFileType | PF_OPEN_ONLY, nDataPeriod))
			{
				lSize = -1;
				cBegin = cmBeginOld;
				cEnd   = cmEndOld;
				dayFile.HandleData(NULL, lSize, cBegin, cEnd);
				dayFile.Close();
			}
		}
		strFileName = GetPhDataFile(HISTEND, &pInfo[i]);
		if(trendFile.Open(strFileName, m_nPhOpenFileType | PF_OPEN_ONLY))
		{
			lSize = -1;
			cBegin = cmBeginOld;
			cEnd   = cmEndOld;
			trendFile.HandleData(NULL, lSize, cBegin, cEnd);
			trendFile.Close();
		}
		if(!CheckMessageQueue(pMessageWnd))
		{
			break;
		}
	}
	SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_DELETEPH | PM_END, (LPARAM)0);
	delete[] pInfo;
	return TRUE;
}

BOOL CBourseData::ClearupPanhouData(CodeInfo* pciInfo, CWnd* pMessageWnd/* = NULL*/)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(!IsInitDataOK() || pciInfo == NULL)
	{
		lock.Unlock();
		return FALSE;
	}
	lock.Unlock();
	CStockDayFile dayFile;
	CString strFileName;
	short nDataPeriod;
	int nCount = sizeof(gPeriod) / sizeof(short);
	
	CodeInfo* pInfo = new CodeInfo[m_nCode];
	memset(pInfo, 0, sizeof(CodeInfo) * m_nCode);
	memcpy(pInfo, pciInfo, sizeof(CodeInfo));
	long nTotal = GetCodeInfo(pInfo, m_nCode);
	
	CString strTitle;
	strTitle.Format(IDS_CLEARUP_DATA, m_strBourseName);
	
	SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE, PM_INIT, (LPARAM)strTitle.GetBuffer(0));
	SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE, PM_START, (LPARAM)nTotal);
	strTitle.ReleaseBuffer();
	for(long i = 0; i < nTotal; i++)
	{
		SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE, PM_DOING, (LPARAM)i);
		for(int j = 0; j < nCount; j++)
		{
			strFileName = GetPhDataFile(gPeriod[j], &pInfo[i]);
			nDataPeriod = CommPeriodToData(gPeriod[j]);
			if(dayFile.Open(strFileName, m_nPhOpenFileType | PF_OPEN_ONLY, nDataPeriod))
			{
				int nRet = dayFile.ClearupData();
				if(nRet > 0)
				{
					strTitle.Format(IDS_CLEARUP_MESSAGE, strFileName, nRet);
					SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE, 
							PM_MESSAGE, (LPARAM)strTitle.GetBuffer(0));
					strTitle.ReleaseBuffer();
				}
				dayFile.Close();
			}
		}
		if(!CheckMessageQueue(pMessageWnd))
		{
			break;
		}
	}
	SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE, PM_END, (LPARAM)0);
	delete[] pInfo;
	return TRUE;
}

BOOL CBourseData::ConvertDayData(CodeInfo* pciInfo, short nPeriod, CTime cBegin, CTime cEnd, CWnd* pMessageWnd/* = NULL*/)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(!IsInitDataOK() || pciInfo == NULL)
	{
		lock.Unlock();
		return FALSE;
	}
	lock.Unlock();
	CStockDayFile memFile;
	CStockDayFile dayFile;
	CStockDayFile otherFile;
	StockDay* pDay = NULL;
	long lSize = 0, lDay = 0;
	short nDay;
	short nDataPeriod = CommPeriodToData(nPeriod);
	short nFileType = nDataPeriod & 0xF000;
	if(!memFile.Open("", PF_MEM_FILE, nDataPeriod))
	{
		return FALSE;
	}
	
	ConvertTime(cBegin, TRUE, nPeriod);
	ConvertTime(cEnd,  FALSE, nPeriod);
	
	CodeInfo* pInfo = new CodeInfo[m_nCode];
	memset(pInfo, 0, sizeof(CodeInfo) * m_nCode);
	memcpy(pInfo, pciInfo, sizeof(CodeInfo));
	
	long nTotal = GetCodeInfo(pInfo, m_nCode);
	
	CString strTitle;
	strTitle.Format(MSG_CONVERT_DATA, m_strBourseName);
	
	SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_CONVERTPH | PM_INIT, (LPARAM)strTitle.GetBuffer(0));
	SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_CONVERTPH | PM_START, (LPARAM)nTotal);
	strTitle.ReleaseBuffer();
	
	CTime cmBeginOld = cBegin;
	CTime cmEndOld   = cEnd;
	for(long i = 0; i < nTotal; i++)
	{
		SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE,  PM_CONVERTPH | PM_DOING, (LPARAM)i);
		cBegin = cmBeginOld;
		cEnd   = cmEndOld;
		dayFile.Close();
		otherFile.Close();
		memFile.SetLength(0);
		if(pDay != NULL)
		{
			GlobalFreePtr(pDay);
			pDay = NULL;
		}
		CString strFileName = GetPhDataFile(nFileType | DAY, &pInfo[i]);
		if(!dayFile.Open(strFileName, m_nPhOpenFileType | PF_OPEN_ONLY, nFileType | SDF_DAY))
		{
			continue;	
		}
		lSize = 0;
		if((nDay = dayFile.HandleData(NULL, lSize, cBegin, cEnd)) <= 0)
		{
			continue;
		}
		strFileName = GetPhDataFile(nPeriod, &pInfo[i]);
		//if(!otherFile.Open(strFileName, m_nPhOpenFileType | PF_OPEN_ONLY, nDataPeriod))
		if(!otherFile.Open(strFileName, m_nPhOpenFileType, nDataPeriod))
		{
			continue;	
		}
		if((pDay = (StockDay*)GlobalAllocPtr(GHND, lSize)) == NULL)
		{
			continue;
		}
		if((nDay = dayFile.HandleData(pDay, lSize, cBegin, cEnd)) <= 0)
		{
			continue;
		}
		memFile.WriteData(pDay, nDay, nFileType | SDF_DAY);
		if((lDay = memFile.GetDaySize()) > 0)
		{
			StockDay* pTemp = (StockDay*)memFile.GetDataBuffer();
			if(pTemp != NULL)
			{
				otherFile.WriteData(pTemp, lDay, nDataPeriod);
			}
		}
	}
	if(pDay != NULL)
	{
		GlobalFreePtr(pDay);
	}
	SendSafeMessage(pMessageWnd, WM_PROMPT_MESSAGE, PM_CONVERTPH | PM_END, (LPARAM)0);
	delete[] pInfo;
	return TRUE;
}

CString CBourseData::WriteXiazaiDataFile(unsigned short& nDataType, short& nStatus, long lBegin, long lEnd, CodeInfo* pciInfo)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(!IsInitDataOK() || pciInfo == NULL)
	{
		lock.Unlock();
		nStatus |= PHX_ERROR_MSG;
		m_strErrorMessage.LoadString(MSG_HQ_NOT_INIT_OR_NOCODE);
		return m_strErrorMessage;
	}
	short nPeriod = nDataType & 0x0FFF;
	short nOpenPeriod = CommPeriodToData(nPeriod);
	int	  nPhOpenFileType = m_nPhOpenFileType & 0xF000;
	if(nPhOpenFileType == PF_DISK_FILE)
	{
		nPhOpenFileType = PF_MEM_FILE;
	}
	CDataFile* pdFile = NULL;
	switch(nDataType & 0x0F00)
	{
		case PH_VOLUMEDATA:
		case PH_HISTRACE:
		case PH_DAYDATA:
		{
			pdFile = new CStockDayFile;
			break;
		}
		case PH_HISTEND:
		{
			pdFile = new CStockTrendFile;
			break;
		}
	}
	CString strFileName = GetPhDataFile(nPeriod, &m_phNewBuff->m_stStockInfo.m_ciStockCode);
	if(nPeriod == 0 || pdFile == NULL || strFileName.IsEmpty())
	{
		lock.Unlock();
		if(pdFile != NULL)
		{
			delete pdFile;
		}
		nStatus |= PHX_ERROR_MSG;
		m_strErrorMessage.Format(MSG_INVALID_DATATYPE, nPeriod);
		return m_strErrorMessage;
	}
	lock.Unlock();
	if(!pdFile->Open(strFileName, nPhOpenFileType | PF_OPEN_ONLY, nOpenPeriod))
	{
		delete pdFile;
		nStatus |= PHX_ERROR_MSG;
		m_strErrorMessage.Format(MSG_CANT_OPEN, strFileName);
		return m_strErrorMessage;
	}
	CTime cBegin = pdFile->LongToTime(lBegin);
	CTime cEnd   = pdFile->LongToTime(lEnd);
	if(cEnd.GetHour() <= 1)
	{
		cEnd += CTimeSpan(0, 22, 0, 0);
	}

	if((nDataType & 0x0F00) == PH_HISTEND)		//历史分时数据控制下载时间
	{
		CTime cTemp = cEnd - CTimeSpan(30, 0, 0, 0);
		if(cBegin < cTemp)
		{
			cBegin = cTemp;
		}
	}

	long lSize = 0;
	short nSize = pdFile->HandleData(NULL, lSize, cBegin, cEnd);
	pdFile->Close();
	if(lSize <= 0)
	{
		delete pdFile;
		nStatus |= PHX_ERROR_MSG;
		m_strErrorMessage.LoadString(MSG_NO_PANHOU_DATA);
		return m_strErrorMessage;
	}
	
	CDiskCacheIndex dciData(nPeriod, cBegin.GetTime(), cEnd.GetTime(), pciInfo);

	long lIndex = 0;
	BOOL bZip = nDataType & PH_ZIP;
	lock.Lock();
	strFileName.Empty();
	CString strDiskCachePath = GetDiskCachePath();
	BOOL bCache = !strDiskCachePath.IsEmpty();
	if(!bCache)
	{
		strDiskCachePath = _T(".\\");
		nStatus |= PHX_DELETE_FILE;
	}
	
	BOOL bFind = FALSE;
	if(bCache)
	{
		bFind = m_fCache.FindCacheIndex(&dciData, lIndex, strFileName, bZip);
	}
	if(!strFileName.IsEmpty() && bCache)
	{
		strFileName = strDiskCachePath + strFileName;
		struct _stat st;
		//char szLog[256];
		if(!_stat(strFileName, &st) && (st.st_size > sizeof(short)))
		{
			dciData.SetLastTime(-1);
			m_fCache.UpdateCacheIndex(&dciData, lIndex, DC_LASTTIME);
			CString strCacheName = GetDiskCacheFileName();
			m_fCache.WriteToDisk(strCacheName);
			if(bZip)
			{
				nDataType |= PH_ZIP;
			}
			else
			{
				nDataType &= ~PH_ZIP;
			}
			lock.Unlock();
			delete pdFile;
			/*
			sprintf(szLog, "Find cache file : %s", strFileName);
			WriteErrorData(szLog, &dciData, sizeof(dciData));
			*/
			return strFileName;
		}
		/*
		sprintf(szLog, "Find cache file : %s, but can't use it.", strFileName);
		WriteErrorData(szLog, &dciData, sizeof(dciData));
		*/
	}
	char* pTempFile = _tempfname(strDiskCachePath, "ch", "dat");
	pTempFile = strrchr(pTempFile, '\\');
	if(pTempFile == NULL)
	{
		lock.Unlock();
		delete pdFile;
		nStatus |= PHX_ERROR_MSG;
		m_strErrorMessage.LoadString(MSG_CANNT_CREATE_TMPFILE);
		return m_strErrorMessage;
	}
	pTempFile++;
	strFileName = strDiskCachePath + pTempFile;
	CSupperFileObj tempFile;
	if(!tempFile.Open(strFileName, m_nPhOpenFileType | PF_OPEN_TRUN))
	{
		if(bFind)
		{
			dciData.SetLastTime(0);
			m_fCache.UpdateCacheIndex(&dciData, lIndex, DC_LASTTIME);
			CString strCacheName = GetDiskCacheFileName();
			m_fCache.WriteToDisk(strCacheName);
		}
		lock.Unlock();
		delete pdFile;
		
		nStatus |= PHX_ERROR_MSG;
		m_strErrorMessage.Format(MSG_CANT_OPEN, strFileName);
		return m_strErrorMessage;
	}
	lock.Unlock();
	
	char* pData = (char*)GlobalAllocPtr(GHND, lSize);
	short nCode = 0;
	long lRead = lSize;
	tempFile.Write(&nCode, sizeof(short));
	CodeInfo* pInfo = new CodeInfo[m_nCode];
	memset(pInfo, 0, sizeof(CodeInfo) * m_nCode);
	memcpy(pInfo, pciInfo, sizeof(CodeInfo));
	int nTotal = GetCodeInfo(pInfo, m_nCode);
	long lMaxDownloadSize = m_nMaxDownloadSize * 1024 * 1024 * 2;
	long lTotalWrite = 0;
	for(int i = 0; i < nTotal; i++)
	{
		strFileName = GetPhDataFile(nPeriod, &pInfo[i]);
		if(pdFile->Open(strFileName, nPhOpenFileType | PF_OPEN_ONLY, nOpenPeriod))
		{
			lRead = lSize;
			nSize = pdFile->HandleData(pData, lRead, cBegin, cEnd);
			if(nSize > 0)
			{
				tempFile.Write(&pInfo[i], sizeof(CodeInfo));
				tempFile.Write(&nSize, sizeof(short));
				tempFile.Write(pData, lRead);
				nCode++;
				lTotalWrite += lRead;
			}
			pdFile->Close();
		}
		if(lMaxDownloadSize > 0 && lTotalWrite > lMaxDownloadSize)
		{
			break;
		}
	}
	delete[] pInfo;
	delete pdFile;
	GlobalFreePtr(pData);
	strFileName = tempFile.GetFilePath();
	long lLength = tempFile.GetLength() / 1024 / 1024;
	if(nCode > 0 && (m_nMaxDownloadSize <= 0 || lLength <= (m_nMaxDownloadSize * 4)))
	{
		tempFile.SeekToBegin();
		tempFile.Write(&nCode, sizeof(short));
		tempFile.Close();
		if(m_nMaxDownloadSize > 0 && lLength >= m_nMaxDownloadSize)
		{
			dciData.SetLastTime(-2);
			if(lLength >= (m_nMaxDownloadSize * 2))
			{
				nStatus |= PHX_DELETE_FILE;
			}
		}
		
		bZip = nDataType & PH_ZIP;
		int nMode = 0;
		if(nStatus & PHX_DELETE_FILE)
		{
			if(bZip)
			{
				nMode = DC_NOT_CREATE_UNZIP;
			}
			else
			{
				nMode = DC_NOT_CREATE_ZIP;
			}
		}
		dciData.SetFileName(strFileName, nMode);
		strFileName = dciData.GetFileName(bZip);
		if(bZip)
		{
			nDataType |= PH_ZIP;
		}
		else
		{
			nDataType &= ~PH_ZIP;
		}
	}
	else
	{
		tempFile.Close();
		remove(strFileName);
		strFileName = "";

		nStatus |= PHX_ERROR_MSG;
		m_strErrorMessage.Format(MSG_MAX_SIZE, m_nMaxDownloadSize);
	}

	if(bCache)
	{
		lock.Lock();
		if(!bFind && !strFileName.IsEmpty())
		{
			m_fCache.InsertCacheIndex(&dciData, lIndex);
		}
		else if(bFind)
		{
			dciData.SetLastTime(-1);
			m_fCache.UpdateCacheIndex(&dciData, lIndex, DC_LASTTIME | DC_FILENAME | DC_DATATYPE);
		}
		CString strCacheName = GetDiskCacheFileName();
		m_fCache.WriteToDisk(strCacheName);
		lock.Unlock();
	}
	if(strFileName.IsEmpty())
	{
		return m_strErrorMessage;
	}
	return strDiskCachePath + strFileName;
}

int CBourseData::GetCodeInfo(CodeInfo* pciInfo, CString& strCode)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(!IsInitDataOK() || pciInfo == NULL)
	{
		lock.Unlock();
		return 0;
	}
	CodeInfo cInfo;
	memcpy(&cInfo, pciInfo, sizeof(CodeInfo));
	cInfo.m_cCodeType &= 0x0F;

	if(cInfo.m_cCodeType == 0)
	{
		cInfo.m_cCodeType = SC_MAX;
	}
	for(int k = 0; k < sizeof(cInfo.m_cCode); k++)
	{
		if(!__iscsym(cInfo.m_cCode[k]))
		{
			cInfo.m_cCode[k] = '\0';
			break;
		}
	}
	if(k > m_nCodeLen)
	{
		return 0;
	}
	if(cInfo.m_cCode[0] == '\0')
	{
		cInfo.m_cCode[0] = '*';
	}
	int nCode = GetStockTotal(cInfo.m_cCodeType);
	if(nCode <= 0)
	{
		lock.Unlock();
		return 0;
	}
	
	int nOffset = GetStockBegin(cInfo.m_cCodeType);
	if(nOffset < 0)
	{
		nOffset = 0;
	}
	int nLast = min(nOffset + nCode, m_nCode);

	CodeInfo* pInfo;
	strCode.Empty();
	for(int i = nOffset, j = 0; i < nLast; i++)
	{
		pInfo = &m_phNewBuff[i].m_stStockInfo.m_ciStockCode;
		if(!_wcmemcmp(pInfo->m_cCode, cInfo.m_cCode, m_nCodeLen, m_nCodeLen))
		{
			for(int k = 0; k < m_nCodeLen; k++)
			{
				strCode += pInfo->m_cCode[k];
			}
			strCode += ";";
			j++;
		}
	}
	lock.Unlock();
	return j;
}

int CBourseData::GetCodeInfo(CodeInfo* pciInfo, int nSize)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(!IsInitDataOK() || pciInfo == NULL || nSize <= 0)
	{
		lock.Unlock();
		return 0;
	}
	CodeInfo cInfo;
	memcpy(&cInfo, pciInfo, sizeof(CodeInfo));

	if(cInfo.m_cCodeType == 0)
	{
		cInfo.m_cCodeType = SC_MAX;
	}
	for(int k = 0; k < sizeof(cInfo.m_cCode); k++)
	{
		if(!__iscsym(cInfo.m_cCode[k]))
		{
			cInfo.m_cCode[k] = '\0';
			break;
		}
	}
	if(k > m_nCodeLen)
	{
		return 0;
	}
	if(cInfo.m_cCode[0] == '\0')
	{
		cInfo.m_cCode[0] = '*';
	}

	int nCode = GetStockTotal(cInfo.m_cCodeType);
	if(nCode <= 0)
	{
		lock.Unlock();
		return 0;
	}
	
	int nOffset = GetStockBegin(cInfo.m_cCodeType);
	if(nOffset < 0)
	{
		nOffset = 0;
	}
	//nCode = min(nCode, nSize);
	int nLast = min(nOffset + nCode, m_nCode);
	CodeInfo* pInfo;
	for(int i = nOffset, j = 0; i < nLast && j < nSize; i++)
	{
		pInfo = &m_phNewBuff[i].m_stStockInfo.m_ciStockCode;
		if(!_wcmemcmp(pInfo->m_cCode, cInfo.m_cCode, m_nCodeLen, m_nCodeLen))
		{
			memcpy(&pciInfo[j], pInfo, sizeof(CodeInfo));
			j++;
		}
	}
	lock.Unlock();
	return j;
}

void CBourseData::SetDiskCacheParentPath(const char* pszPath)
{
	if(pszPath == NULL || pszPath[0] == '\0')
	{
		return;
	}
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	CString strFileName = pszPath;
	RegulatePathString(strFileName);
	
	if(m_strDiskCacheParentPath != strFileName)
	{
		m_strDiskCacheParentPath = strFileName;
		strFileName = GetDiskCachePath();
		_smkdir(strFileName);
		
		strFileName = GetDiskCacheFileName();
		m_fCache.ReadFromDisk(strFileName);
	}
	lock.Unlock();
}

CString CBourseData::GetDiskCachePath()
{
	if(m_strDiskCacheParentPath.IsEmpty())
	{
		TCHAR szTemp[256];
		memset(szTemp, 0, sizeof(szTemp));
		if(GetTempPath(sizeof(szTemp) / sizeof(TCHAR), szTemp) <= 0)
		{
			return _T("");
		}
		m_strDiskCacheParentPath = szTemp;
	}
	return m_strDiskCacheParentPath + m_strPhPathName + "cache\\";
}

CString CBourseData::GetDiskCacheFileName()
{
	CString strFileName = GetDiskCachePath();
	if(strFileName.IsEmpty())
	{
		return strFileName;
	}
	return strFileName + "cache.idx";
}

CString CBourseData::GetTotalDataFileName()
{
	CString strFileName = GetDiskCachePath();
	if(strFileName.IsEmpty())
	{
		return strFileName;
	}
	return strFileName + "hqtotal.dat";
}

////////////////////////////////////////////////////////////////////////////
// CBourseDataArray - base class 

IMPLEMENT_SERIAL(CBourseDataArray, CObArray, 0)

CBourseDataArray::~CBourseDataArray()
{
	DeleteAll();
}

void CBourseDataArray::DeleteAll()
{
	for(int i = 0; i < m_nSize; i++)
	{
		if(m_pData[i] != NULL)
		{
			delete m_pData[i];
		}
	}
	SetSize(0);      
}

CBourseData* CBourseDataArray::FindBourse(char cBourseCode)
{
	CBourseData* pBourse = NULL;
	cBourseCode &= 0xF0;
	for(int i = 0; i < m_nSize; i++)
	{
		if(m_pData[i] != NULL)
		{
			pBourse = (CBourseData*)m_pData[i];
			if(pBourse->GetBourseCode() == cBourseCode)
			{
				return pBourse;
			}
		}
	}
	return NULL;
}

BOOL CBourseData::ComputerRise(short nFirst,short nTotal, long* plResult)  //计算涨跌幅
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(!IsInitDataOK() || (nFirst+nTotal) > m_nCode || nFirst < 0)
	{
		m_strErrorMessage.LoadString(MSG_HQ_NOT_INIT);
		lock.Unlock();
		return FALSE;
	}
	
	for(int i = nFirst, j = 0; i < (nFirst + nTotal); i++, j++)
	{
		if((m_phNewBuff[i].m_stStockInfo.m_lPrevClose != 0) &&
		   (m_phNewBuff[i].m_stStockData.m_lNewPrice))
		{
			plResult[j] = 10000L*(m_phNewBuff[i].m_stStockData.m_lNewPrice - 
			   m_phNewBuff[i].m_stStockInfo.m_lPrevClose)/
			   m_phNewBuff[i].m_stStockInfo.m_lPrevClose;
		}
		else
		{
			plResult[j] = HQ_NOUSEVALUE;
		}
	}
	lock.Unlock();
	return TRUE;
}

BOOL CBourseData::ComputerMinuteRise(short nFirst,short nTotal, long* plResult, int nMinute)
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(!IsInitDataOK() || (nFirst+nTotal) > m_nCode || nFirst < 0)
	{
		m_strErrorMessage.LoadString(MSG_HQ_NOT_INIT);
		lock.Unlock();
		return FALSE;
	}
	StockHistoryData* shTotalHis = NULL;
	long lFirst = m_biInfo.GetStockOffsetInHistory(nFirst);
	long lLast  = m_biInfo.GetStockOffsetInHistory(nFirst + nTotal);
	int nSize = (int)(lLast - lFirst);
	if(nSize <= 0)
	{
		m_strErrorMessage.Format(MSG_ERROR_DATATYPE, m_fInfo.GetFilePath());
		lock.Unlock();
		return FALSE;
	}

	shTotalHis = new StockHistoryData[nSize];
	nSize = GetMinuteData(shTotalHis, nSize, nFirst);

	int nTotalTime;
	char cCodeType;
	long lClose;
	StockHistoryData* stHis = shTotalHis;
	int nTime;
	for(int i = nFirst, j = 0; i < (nFirst+nTotal); i++, j++)
	{
		cCodeType = m_phNewBuff[i].m_stStockInfo.m_ciStockCode.m_cCodeType;
		nTime = m_biInfo.GetMinuteFromOpen(cCodeType) - nMinute;
		if((nTime >= 0) && (nSize > 0))
		{
			lClose = stHis[nTime].m_lNewPrice;
			nTotalTime = m_biInfo.GetBourseTotalTime(cCodeType) + 1;
			stHis += nTotalTime;
			nSize -= nTotalTime;
		}
		else
		{
			lClose = m_phNewBuff[i].m_stStockInfo.m_lPrevClose;
		}	
		if((lClose > 0) && (m_phNewBuff[i].m_stStockData.m_lNewPrice > 0))
		{
			plResult[j] = 10000L*(m_phNewBuff[i].m_stStockData.m_lNewPrice - lClose)/lClose;
 		}
		else
		{
			plResult[j] = HQ_NOUSEVALUE;
		}
	}
	
	delete[] shTotalHis;
	lock.Unlock();
	return TRUE;
}

BOOL CBourseData::ComputerPrice(short nFirst,short nTotal,long* plResult)   //成交价震幅排名
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(!IsInitDataOK() || (nFirst+nTotal) > m_nCode || nFirst < 0)
	{
		m_strErrorMessage.LoadString(MSG_HQ_NOT_INIT);
		lock.Unlock();
		return FALSE;
	}
	long A,B;
	for(int i = nFirst, j = 0; i < (nFirst + nTotal); i++,j++)
	{
		A = m_phNewBuff[i].m_stStockData.m_lMaxPrice - 
			m_phNewBuff[i].m_stStockData.m_lMinPrice; 
 		B = m_phNewBuff[i].m_stStockInfo.m_lPrevClose;
		if((B > 0) && (m_phNewBuff[i].m_stStockData.m_lNewPrice > 0))
		{
			plResult[j] = 10000L*A/B;
		}
		else
		{
			plResult[j] = HQ_NOUSEVALUE;
		}
	}
	lock.Unlock();
	return TRUE;
}

BOOL CBourseData::ComputerVolBi(short nFirst,short nTotal,long* plResult)   //成交量变化(量比)排名
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(!IsInitDataOK() || (nFirst+nTotal) > m_nCode || nFirst < 0)
	{
		m_strErrorMessage.LoadString(MSG_HQ_NOT_INIT);
		lock.Unlock();
		return FALSE;
	}
	double A;
	int nTime;
	for(int i = nFirst, j = 0; i < (nFirst + nTotal); i++,j++)
	{
		nTime = m_biInfo.GetMinuteFromOpen(m_phNewBuff[i].m_stStockInfo.m_ciStockCode.m_cCodeType);
		A = (double)m_phInfoBuff[i].m_l5DayVol*(double)nTime/(double)24000.0;
 		if((A != 0) && (m_phNewBuff[i].m_stStockData.m_lNewPrice > 0))
		{
			plResult[j] = (long)((double)(m_phNewBuff[i].m_stStockData.m_lTotal)/A);
		}
		else
		{
			plResult[j] = HQ_NOUSEVALUE;
		}
	}
	lock.Unlock();
	return TRUE;
}

BOOL CBourseData::ComputerVolume(short nFirst,short nTotal,long* plResult) //成交量排名
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(!IsInitDataOK() || (nFirst+nTotal) > m_nCode || nFirst < 0)
	{
		m_strErrorMessage.LoadString(MSG_HQ_NOT_INIT);
		lock.Unlock();
		return FALSE;
	}
	for(int i = nFirst, j = 0; i < (nFirst + nTotal); i++,j++)
	{
		if(m_phNewBuff[i].m_stStockData.m_lNewPrice > 0)
		{
			plResult[j] = m_phNewBuff[i].m_stStockData.m_lTotal;
		}
		else
		{
			plResult[j] = HQ_NOUSEVALUE;
		}
	}
	lock.Unlock();
	return TRUE;
}

BOOL CBourseData::ComputerMoney(short nFirst,short nTotal,long* plResult)  //资金流向排名
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(!IsInitDataOK() || (nFirst+nTotal) > m_nCode || nFirst < 0)
	{
		m_strErrorMessage.LoadString(MSG_HQ_NOT_INIT);
		lock.Unlock();
		return FALSE;
	}
	for(int i = nFirst, j = 0; i < (nFirst + nTotal); i++,j++)
	{
		if(m_phNewBuff[i].m_stStockData.m_lNewPrice > 0)
		{
 			plResult[j] = (long)m_phNewBuff[i].m_stStockData.m_fAvgPrice;
		}
		else
		{
			plResult[j] = HQ_NOUSEVALUE;
		}
 	}
	lock.Unlock();
	return TRUE;
}

BOOL CBourseData::ComputerComm(short nFirst,short nTotal,long* plResult)    //计算委比
{
	CSingleLock lock(m_pDataMutex);
	lock.Lock();
	if(!IsInitDataOK() || (nFirst+nTotal) > m_nCode || nFirst < 0)
	{
		m_strErrorMessage.LoadString(MSG_HQ_NOT_INIT);
		lock.Unlock();
		return FALSE;
	}
	long A,B;
	double dTemp;
	for(int i = nFirst, j = 0; i < (nFirst + nTotal); i++,j++)
	{
		A = m_phNewBuff[i].m_stStockData.m_lBuyCount1 + 
			m_phNewBuff[i].m_stStockData.m_lBuyCount2 + 
			m_phNewBuff[i].m_stStockData.m_lBuyCount3 +
			m_phNewBuff[i].m_stStockData.m_lBuyCount4 +
			m_phNewBuff[i].m_stStockData.m_lBuyCount5; 
		B = m_phNewBuff[i].m_stStockData.m_lSellCount1 + 
			m_phNewBuff[i].m_stStockData.m_lSellCount2 + 
			m_phNewBuff[i].m_stStockData.m_lSellCount3 +
			m_phNewBuff[i].m_stStockData.m_lSellCount4 +
			m_phNewBuff[i].m_stStockData.m_lSellCount5; 
 		if(((A + B) > 0) && (m_phNewBuff[i].m_stStockData.m_lNewPrice > 0))
		{
			dTemp = (double)(A - B)/(double)(A +B);
			plResult[j] = (long)(10000.00*dTemp);
		}
		else
		{
			plResult[j] = HQ_NOUSEVALUE;
		}
	}
	lock.Unlock();
	return TRUE;
}

BOOL CBourseData::CanWritePriceData(long lSession)
{
	if(m_lLastSession == 0)
	{
		m_lLastSession = lSession;
	}
	return m_lLastSession == lSession;
}
