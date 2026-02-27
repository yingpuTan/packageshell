// PySearch.cpp: implementation of the CPySearch class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
//#include "errormsg.h"
#include "PySearch.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

static char PYarray[23] = {'A','B','C','D','E','F','G','H',
							'J','K','L','M','N','O','P','Q',
							'R','S','T','W','X','Y','Z'};
static char cstr[] = {'0','1','2','3','4','5','6','7','8','9','a','b','c',
'd','e','f','g','h','i','j','k','l','m','n','o','p','q','r','s','t','u','v',
'w','x','y','z','A','B','C','D','E','F','G','H','I','J','K','L','M','N','O',
'P','Q','R','S','T','U','V','W','X','Y','Z','!','.','#','$','%','(',')','*',
'+','-',',','/','[','\\','|','^','~',
'`','@','{','}','_','\0',' '};

static TCHAR DBSTR[21] = "０１２３４５６７８９";
static TCHAR Limitarray[100] = "啊澳芭怖擦错搭堕蛾贰发咐噶过哈祸击骏喀阔垃络妈穆拿诺哦沤啪瀑期群然弱撒所塌唾挖误昔迅压孕匝座";

//static CPtrArray PYExcure[24];		//最后一个是二级字库

#define	EX_POS   23
#define	BIG5_TABLE	"#131"

CPySearch::CPySearch(LPCTSTR lpszPath)
{
	m_pVoice = NULL;
	
//	::LoadString(NULL, IDS_CHNUMBER, DBSTR, sizeof(DBSTR) / sizeof(TCHAR));
//	::LoadString(NULL, IDS_PYLIST, Limitarray, sizeof(Limitarray) / sizeof(TCHAR));
	
	m_nMulSize = 0;
	
	LoadCurrentGlossary(lpszPath);
	LoadMulPyList(lpszPath);
	
	HRSRC hRes;
	HANDLE hBIGTable;
	hRes=FindResource(NULL, BIG5_TABLE, RT_RCDATA);
	hBIGTable=LoadResource(0,hRes);
	pBIGTable=(BYTE *)LockResource(hBIGTable);

	UnlockResource(hBIGTable); 
	FreeResource(hBIGTable); 
}

CPySearch::~CPySearch()
{
	while(m_Glossary.GetSize() > 0)
	{
		GlossaryWordInfo* pDel = (GlossaryWordInfo*) m_Glossary.GetAt(0);
		m_Glossary.RemoveAt(0);
		delete pDel;
	}

	if (m_pVoice)
		delete [] m_pVoice;

	for (int i =0; i< 24; i++)
	{
		while(PYExcure[i].GetSize() > 0)
		{
			MulPyjc* pTemp = (MulPyjc*)PYExcure[i].GetAt(0);
			PYExcure[i].RemoveAt(0);
			delete pTemp;
		}
	}

//	if (m_pMulVoice)
//		delete [] m_pMulVoice;
}

int CPySearch::GetPyFirst(char* pBuffer)
{
	char szBuffer[2];
	char szComp[2];
	strncpy(szBuffer, pBuffer, 2);

	static int nVoiceSize = sizeof(Limitarray) / 4;
	strncpy(szComp, &Limitarray[0], 2);

	int nReturn = 0;

	if 	(memcmp(szBuffer, szComp, 2) >= 0)			
	{
		while(nReturn < nVoiceSize)
		{
			strncpy(szComp, &Limitarray[nReturn * 4 + 2], 2);
			if 	(memcmp(szBuffer, szComp, 2) <= 0)			
					return nReturn;
			nReturn++;
		}
	}

	return -1;
}

//匹配全角数字
int CPySearch::SearchBigValue(char* pBuffer)
{
	static int nDbStrLen = sizeof(DBSTR) / 2;
	
	for (int i =0; i < nDbStrLen; i++)
	{
		if (DBSTR[i * 2] == pBuffer[0] && DBSTR[i * 2 + 1] == pBuffer[1])
			return i;
	}
	return -1;
}

int CPySearch::SearchSpWord(char* pBuffer)
{
	char szBuffer[2];
	char szComp[2];
	strncpy(szBuffer, pBuffer, 2);

	for (int i =0 ;i < m_Glossary.GetSize(); i++)
	{
		GlossaryWordInfo* pInfo = (GlossaryWordInfo*) m_Glossary.GetAt(i);
		char* pTemp = pInfo->szBuffer;
		for (int j =0 ;j < pInfo->nWordSize; j++)
		{
			strncpy(szComp, pTemp, 2);
			if (memcmp(szComp, szBuffer, 2) == 0)
				return pInfo->nReturn;
			
			pTemp+= 2;	
		}		
	}
	return -1;
}

bool CPySearch::CheckSpChar(char p)
{
	static nstrSize = sizeof(cstr);
	for (int i=0; i < nstrSize; i++)
	{
		if (p == cstr[i])
			return true;
	}
	return false;
}

void CPySearch::Big52Gb(BYTE *szBuffer, const int& nBuffer)
{
	DWORD offset=0;
	DWORD i=0;
	while (i<nBuffer-1)
	{
		if(szBuffer[i]<0xA1||(szBuffer[i+1]<0x40)) 
		{
			i++;
		}
		else //是BIG5的汉字码
		{
			offset=((szBuffer[i]-0xA1)*0xBF+szBuffer[i+1]-0x40)*2+1;
			szBuffer[i+1]=(pBIGTable[offset]);
			szBuffer[i]	=(pBIGTable[offset-1]);
			i+=2;
		}
	}	
}

BOOL CPySearch::TryGetPyJC(char* &pBuffer, char* pPyjc, int& nNamePos, int& nPyPos, int nLeft)
{//nNamePos 调用处还要再加一

	int nPos = GetPyFirst(pBuffer);
	
	if (nPos >= 0)
	{
		MulPyjc* pTemp = SearchMulPy(pBuffer, nLeft, nPos);
		if (pTemp != NULL)
		{
			strncpy(pPyjc, pTemp->strPY, pTemp->strPY.GetLength());
			nPyPos += pTemp->strPY.GetLength();
			nNamePos += pTemp->strName.GetLength() - 1; 
			pBuffer +=  pTemp->strName.GetLength();
			return TRUE;
		}
	}

	if (nPos < 0)
		nPos = SearchSpWord(pBuffer);

	if (nPos < 0)
	{
		nPos = SearchBigValue(pBuffer);
		if (nPos >= 0)
		{
			pPyjc[0] = cstr[nPos];	
			nPyPos ++;
			nNamePos += 1; 
			pBuffer += 2;
			return TRUE;
		}
	}

	if (nPos >= 0)
	{
		pPyjc[0] = PYarray[nPos];	
		nPyPos ++;
		nNamePos += 1; 
		pBuffer += 2;
		return TRUE;
	}

	return FALSE;
}

MulPyjc* CPySearch::SearchMulPy(char* pBuffer, const int& nLeft, int nPos)
{
	int nSize = PYExcure[nPos].GetSize();
	if (nSize <= 0)
		return NULL;

	int nLen = 0;
	for (int i =0; i < nSize; i++)
	{
		MulPyjc* pTemp = (MulPyjc*)PYExcure[nPos].GetAt(i);
		nLen = pTemp->strName.GetLength(); 
		if (nLen <= nLeft && memcmp(pBuffer, pTemp->strName, nLen) == 0)
			return pTemp;
	}
	return NULL;
}
//这里我修改了很多次，为什么总是被改回去？没有check in 成功？ by qcl
CString CPySearch::GetPYJC(char* pBuffer, int nBufferSize)
{
	CString strReturn;
	if(GetACP() == 950)
		return _T("");
	if (nBufferSize <= 0 || pBuffer == NULL)
		return strReturn;

	char* szReturn = strReturn.GetBuffer(nBufferSize + 1);
	memset(szReturn, '\0', nBufferSize + 1);
	int nReturnCode = 0;

	for( int i=0; i< nBufferSize; i++)
	{
		if (CheckSpChar(*pBuffer))
		{
			if (*pBuffer != ' ')
				szReturn[nReturnCode] = *pBuffer;
			else
			{
				pBuffer++;
				continue;
			}
		}
		else if (i < nBufferSize -1)
		{	
			if (TryGetPyJC(pBuffer, &szReturn[nReturnCode], i, nReturnCode, nBufferSize - i))
				continue;
			else
			{
				szReturn[nReturnCode] = *pBuffer;
				szReturn[nReturnCode + 1] = *(pBuffer + 1);
				nReturnCode++;
			}

			pBuffer++;
			i++;
		}
		else
			szReturn[nReturnCode] = *pBuffer;


		nReturnCode++;
		pBuffer++;
	}

	strReturn.ReleaseBuffer();
	FiltrateASCIIToSee(strReturn);
	return strReturn;
}

void CPySearch::LoadMulPyList(LPCTSTR lpszPath)
{	
	CString strFileName = _T("MULVOICE.DAT");
	if(lpszPath != NULL && lpszPath[0] != _T('\0'))
	{
		strFileName = lpszPath + strFileName;
	}

	CFile fp;
	if (fp.Open(strFileName, CFile::modeRead | CFile::shareExclusive | CFile::typeBinary, NULL))
	{
		fp.SeekToBegin();
		long nSize = fp.GetLength();
		if (nSize <= 0)
			return;

		TCHAR* szBuffer = new TCHAR[nSize + 1];
		memset(szBuffer, '\0', nSize + 1);
		TCHAR* szStore = szBuffer;

		fp.ReadHuge(szBuffer, nSize);
 		fp.Close();
		
		long nLen = strlen(szBuffer);
		int nPyPos;
		while(true)
		{
			nPyPos = GetPyFirst(szBuffer);
			MulPyjc* pPy = new MulPyjc;
			if (!pPy->SetMulPyInfo(szBuffer))
			{
				delete pPy;
				break;
			}
			BOOL bSucc = FALSE;
			if (nPyPos >= 0)
			{
				bSucc = InsertMulPy(nPyPos, pPy);
			}
			else
			{
				bSucc = InsertMulPy(EX_POS, pPy);
			}
			if(!bSucc)
				delete pPy;
		}
				
		delete [] szStore;
	}
	
}

BOOL CPySearch::InsertMulPy(int nPos, MulPyjc* pInsert)
{
	BOOL bComp;
	int nSize = PYExcure[nPos].GetSize();
	for (int i = 0; i < nSize; i++)
	{
		MulPyjc* pTemp = (MulPyjc*)PYExcure[nPos].GetAt(i);
		bComp = CompareInfo(pInsert, pTemp);
		if (bComp == FALSE)
		{//重复词组
			return FALSE;
		}
		else if (bComp < 0)
		{
			PYExcure[nPos].InsertAt(i, pInsert);
			return TRUE;
			break;
		}		
	}

	PYExcure[nPos].Add(pInsert);
	return TRUE;
}

BOOL CPySearch::CompareInfo(MulPyjc* pInsert, MulPyjc* pComp)
{
	int nInsert = pInsert->strName.GetLength();
	int nComp = pComp->strName.GetLength();
	WORD dwInsert, dwComp;
	BOOL bComp;
	for (int i =0; i < nInsert && i < nComp; i += 2)
	{
		dwInsert = MAKEWORD(pInsert->strName.GetAt(1 + i), pInsert->strName.GetAt(i));
		dwComp = MAKEWORD(pComp->strName.GetAt(1 + i), pComp->strName.GetAt(i));

		bComp = CompareDWORD(dwInsert, dwComp);

		if (bComp != FALSE)
			return bComp;
	}
	
	return nInsert < nComp ? TRUE : nInsert == nComp ? FALSE : -1;
}

BOOL CPySearch::CompareDWORD(WORD dwInsert, WORD dwComp)
{
	if (dwInsert == 0 && dwComp != 0)
		return TRUE;
	else if (dwInsert != 0 && dwComp == 0)
		return -1;

	if (dwInsert == dwComp)
		return FALSE;
	else if (dwInsert > dwComp)
		return TRUE;
	else
		return -1;
}


void CPySearch::LoadCurrentGlossary(LPCTSTR lpszPath)
{
	CString strFileName = _T("VOICE.DAT");
	if(lpszPath != NULL && lpszPath[0] != _T('\0'))
	{
		strFileName = lpszPath + strFileName;
	}
	
	CFile fp;
	if (fp.Open(strFileName, CFile::modeRead | CFile::shareExclusive | CFile::typeBinary, NULL))
	{
		fp.SeekToBegin();
		long nSize = fp.GetLength();
		if (nSize <= 0)
			return;
		m_pVoice = new char[nSize];
		char* pTemp = m_pVoice;
		char* pHead = m_pVoice;
		fp.ReadHuge(m_pVoice, nSize);
 		fp.Close();
		
		int nReturn = 0;
		int nBufferSize = 0;

		for(int i=0 ;i < nSize - 1; i += 2)
		{
			if (nReturn >= 23)
				return;

			if (*pTemp == '\r' && *(pTemp + 1) == '\n')
			{
				*pTemp = '\0';
				*(pTemp+1) = '\0';
				GlossaryWordInfo* pAdd = new GlossaryWordInfo;
				pAdd->szBuffer = pHead;
				pAdd->nWordSize = nBufferSize / 2;
				pAdd->nReturn = nReturn;

				m_Glossary.Add(pAdd);
				nReturn ++;
				pTemp += 2;
				pHead = pTemp;
				nBufferSize = 0;

			}
			else
			{
				pTemp += 2;
				nBufferSize += 2;
			}
		}

	}
}
//
// 过滤字符串中非(大写)字符和数字
//
void CPySearch::FiltrateASCIIToSee(CString &strTarget)
{
	int nSize = strTarget.GetLength();
	if(nSize == 0)
		return;
	char szTemp[32] = {0};
	int nPos = 0;
	for (int i = 0; i < nSize; i ++)
	{
		char cTemp = strTarget[i];
		if(('A'<= cTemp && cTemp <= 'Z')||
			('0' <= cTemp && cTemp <= '9'))
		{
			szTemp[nPos] = cTemp;
			nPos ++;
		}
	}
	strTarget = szTemp;
}
