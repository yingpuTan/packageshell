#include "stdafx.h"

#include "tools.h"
#include "xbase3.h"
#include "errormsg.h"

#include <math.h>
//functions for read DBF
static HINSTANCE g_hResourceHandle = NULL;

CString SafeLoadString(UINT uID)
{
	CString strTemp;			
	
	if(g_hResourceHandle != NULL)
	{
		TCHAR szBuf[256];
		if(::LoadString(g_hResourceHandle, uID, szBuf, sizeof(szBuf)) != 0)
		{
			strTemp = szBuf;
		}
	}
	else
	{
		strTemp.LoadString(uID);
	}

	return strTemp;
}

CDataBaseFile::CDataBaseFile() : CSupperFileObj()
{
	memset(&m_FieldHead, 0, sizeof(FieldFlag));
	m_pFieDescr = NULL;

	m_nOffset  = 0;

	m_pCompCount = NULL;
	m_pSendCount = NULL;

	m_szCurRecord = NULL;

	m_pFile = NULL;
	InitResourceHandle();
}

CDataBaseFile::CDataBaseFile(LPCTSTR lpszFileName, UINT nOpenFlags)
			: CSupperFileObj(lpszFileName, nOpenFlags)
{
	memset(&m_FieldHead, 0, sizeof(FieldFlag));
	m_pFieDescr = NULL;
	m_nOffset  = 0;
	m_pCompCount = NULL;
	m_pSendCount = NULL;
	m_szCurRecord = NULL;
	InitResourceHandle();
}

void CDataBaseFile::InitResourceHandle()
{
#ifndef _WINDLL
	CString strAppName =  ::AfxGetApp()->m_pszAppName;
	if(strAppName.Find(".exe") < 0)
		strAppName += ".exe";
	g_hResourceHandle = GetModuleHandle(strAppName);
	if(g_hResourceHandle == NULL)
	{
		g_hResourceHandle = AfxGetResourceHandle();
	}
#endif
//	if(g_hResourceHandle == NULL && pszError != NULL && nLen > 0)
//	{
//		HINSTANCE hInst = (HINSTANCE)atol(pszError);
//		if(hInst != NULL)
//		{
//			g_hResourceHandle = hInst;
//		}
//	}
}

CDataBaseFile::~CDataBaseFile()
{
	Close();
}

BOOL CDataBaseFile::Open(LPCTSTR lpszFileName, UINT nOpenFlags)
{
	if(!CSupperFileObj::Open(lpszFileName, nOpenFlags))
	{
		CString strFormat = SafeLoadString(MSG_CANT_OPEN);		
		m_strErrorMessage.Format(strFormat, lpszFileName);
//		m_strErrorMessage.Format(MSG_CANT_OPEN, lpszFileName);
		Close();
		return FALSE;
	}
	m_pFieDescr = NULL;
	m_pCompCount = NULL;
	m_pSendCount = NULL;
	m_szCurRecord = NULL;
	
	m_pFile = new CFile;
	UINT nFlags = CFile::shareDenyNone | CFile::typeBinary;
	if(nOpenFlags & PF_READ_ONLY)
	{
		nFlags |= CFile::modeRead;
	}
	else
	{
		nFlags |= CFile::modeReadWrite;
	}
	try
	{
		if(!m_pFile->Open(lpszFileName, nFlags))
		{
			Close();
			return FALSE;
		}
	}
	catch(CFileException e)
	{
		Close();
		return FALSE;
	}
	
	if(!BuildDataBaseInfo())
	{
		Close();
		return FALSE;
	}
	return TRUE;
}

BOOL CDataBaseFile::BuildDataBaseInfo()
{
	if(m_pFieDescr != NULL)
	{
		SeekToBegin();
		FieldFlag fHead;
		if(Read(&fHead, sizeof(FieldFlag)) == sizeof(FieldFlag))
		{
			memcpy(m_FieldHead.date, fHead.date, sizeof(fHead.date)) ;
			if(!memcmp(&fHead, &m_FieldHead, sizeof(FieldFlag)))
			{
				int nFie = GetFieldAmount();
				if(nFie <= 0)
				{
					CString strFormat = SafeLoadString(MSG_ERROR_DATATYPE);		
					m_strErrorMessage.Format(strFormat, GetFilePath());
// 					m_strErrorMessage.Format(MSG_ERROR_DATATYPE, GetFilePath());
					return FALSE;
				}
				FieldDescr*	pFieDescr = new FieldDescr[nFie];
				Read(pFieDescr, nFie * sizeof(FieldDescr));
				unsigned long lBegPos = 1;
				for(int i = 0; i < nFie; i++)
				{
					pFieDescr[i].BegPos = lBegPos;
					lBegPos += pFieDescr[i].FieLen;
				}
				if(!memcmp(m_pFieDescr, pFieDescr, nFie * sizeof(FieldDescr)))
				{
					delete[] pFieDescr;
					GoTop();
					return TRUE;
				}
				delete[] pFieDescr;
			}
		}
		else
		{
			CString strFormat = SafeLoadString(MSG_ERROR_DATATYPE);		
			m_strErrorMessage.Format(strFormat, GetFilePath());
//   		m_strErrorMessage.Format(MSG_ERROR_DATATYPE, GetFilePath());
			return FALSE;
		}
	}

	SeekToBegin();
	Read(&m_FieldHead, sizeof(FieldFlag));

	int nFie = GetFieldAmount();
	if(nFie <= 0)
	{
		CString strFormat = SafeLoadString(MSG_ERROR_DATATYPE);		
		m_strErrorMessage.Format(strFormat, GetFilePath());
//		m_strErrorMessage.Format(MSG_ERROR_DATATYPE, GetFilePath());
		return FALSE;
	}
	if(m_pFieDescr != NULL)
	{		
		delete[] m_pFieDescr;
	}
	m_pFieDescr = new FieldDescr[nFie];
	if(m_pFieDescr == NULL)
	{
		m_strErrorMessage = SafeLoadString(MSG_NO_MEMORY);	
// 		m_strErrorMessage.LoadString(MSG_NO_MEMORY);
		return FALSE;
	}

	Read(m_pFieDescr, nFie * sizeof(FieldDescr));

	unsigned long lBegPos = 1;
	for(int i = 0; i < nFie; i++)
	{
		m_pFieDescr[i].BegPos = lBegPos;
		lBegPos += m_pFieDescr[i].FieLen;
	}
	if(m_FieldHead.RecordLen > 0)
	{
		long lRecordSum = (GetLength() - m_FieldHead.dbfHeadSize) / m_FieldHead.RecordLen;
		if(lRecordSum < (long)m_FieldHead.RecordSum)
		{
			m_FieldHead.RecordSum = lRecordSum;
		}
	}

	if(m_FieldHead.RecordSum > 0)
	{
		if(m_pCompCount != NULL)
		{
			delete[] m_pCompCount;
		}
		if(m_pSendCount != NULL)
		{
			delete[] m_pSendCount;
		}
		m_pCompCount = new int[m_FieldHead.RecordSum * (nFie + 1)];
		m_pSendCount = new int[m_FieldHead.RecordSum * (nFie + 1)];
		
		if(m_pCompCount == NULL || m_pSendCount == NULL)
		{
			m_strErrorMessage = SafeLoadString(MSG_NO_MEMORY);	
// 			m_strErrorMessage.LoadString(MSG_NO_MEMORY);
			return FALSE;
		}		
		memset(m_pCompCount, 0, sizeof(int) * m_FieldHead.RecordSum * (nFie + 1));
		memset(m_pSendCount, 0, sizeof(int) * m_FieldHead.RecordSum * (nFie + 1));
	}
	if(m_szCurRecord != NULL)
	{
		delete[] m_szCurRecord;
	}
	m_szCurRecord = new char[m_FieldHead.RecordLen];
	if(m_szCurRecord == NULL)
	{
		m_strErrorMessage = SafeLoadString(MSG_NO_MEMORY);	
// 		m_strErrorMessage.LoadString(MSG_NO_MEMORY);
		return FALSE;
	}
	Read(m_szCurRecord, m_FieldHead.RecordLen);
	m_strValue.Empty();
	m_nOffset = 0;

	return TRUE;
}

void CDataBaseFile::Close()
{
	CSupperFileObj::Close();
	memset(&m_FieldHead, 0, sizeof(FieldFlag));
	if(m_pFieDescr)
	{
		delete[] m_pFieDescr;
		m_pFieDescr = NULL;
	}
	m_strValue.Empty();
	m_nOffset  = 0;

	if(m_pCompCount != NULL)
	{
		delete[] m_pCompCount;
		m_pCompCount = NULL;
	}
	if(m_pSendCount != NULL)
	{
		delete[] m_pSendCount;
		m_pSendCount = NULL;
	}
	if(m_szCurRecord != NULL)
	{
		delete[] m_szCurRecord;
		m_szCurRecord = NULL;
	}
	if(m_pFile != NULL)
	{
		delete m_pFile;
		m_pFile = NULL;
	}
}

long CDataBaseFile::Append(long lCount, const char* pData)
{
	if(!IsOpen() || (m_nOpenFlags & PF_READ_ONLY))
	{
		CString strFormat = SafeLoadString(MSG_DBF_NOT_OPEN);		
		m_strErrorMessage.Format(strFormat, GetFilePath());
//		m_strErrorMessage.Format(MSG_DBF_NOT_OPEN, GetFilePath());
		return -1;
	}
	long lOffset = m_FieldHead.dbfHeadSize + m_FieldHead.RecordSum * m_FieldHead.RecordLen;
	if(lCount < 1)
	{
		lCount = 1;
	}
	SeekToBegin();
	m_FieldHead.RecordSum += lCount;
	Write(&m_FieldHead, sizeof(FieldFlag));
	Seek(lOffset, FILE_BEGIN);
	
	if(pData != NULL)
	{
		Write(pData, m_FieldHead.RecordLen * lCount);
		memcpy(m_szCurRecord, pData + (lCount - 1) * m_FieldHead.RecordLen, m_FieldHead.RecordLen);
	}
	else
	{
		memset(m_szCurRecord, 0x20, m_FieldHead.RecordLen);
		for(long l = 0; l < lCount; l++)
		{
			Write(m_szCurRecord, m_FieldHead.RecordLen);
		}
	}

	char chEnd = DBF_FILE_END;
	Write(&chEnd, 1);
	Seek(-1, FILE_CURRENT);

	int nFie = GetFieldAmount();
	
	int* pCompCount = new int[m_FieldHead.RecordSum * (nFie + 1)];
	int* pSendCount = new int[m_FieldHead.RecordSum * (nFie + 1)];
	
	memset(pCompCount, 0, sizeof(int) * m_FieldHead.RecordSum * (nFie + 1));
	memset(pSendCount, 0, sizeof(int) * m_FieldHead.RecordSum * (nFie + 1));
	
	if(m_pCompCount != NULL)
	{
	   memcpy(pCompCount, m_pCompCount, sizeof(int) * (m_FieldHead.RecordSum - lCount) * (nFie + 1));
	   delete[] m_pCompCount;
	}
	if(m_pSendCount != NULL)
	{
	   memcpy(pSendCount, m_pSendCount, sizeof(int) * (m_FieldHead.RecordSum - lCount) * (nFie + 1));
	   delete[] m_pSendCount;
	}
	
	m_pCompCount = pCompCount;
	m_pSendCount = pSendCount;
	
	return m_FieldHead.RecordSum;
}

long CDataBaseFile::Update(const char* pData, BOOL bSubmit/* = TRUE*/)
{
	if(m_szCurRecord == NULL || (m_nOpenFlags & PF_READ_ONLY))
	{
		return -1;
	}
	if(pData != NULL)
	{
		memcpy(m_szCurRecord, pData, m_FieldHead.RecordLen);
	}
	else
	{
		memset(m_szCurRecord, 0x20, m_FieldHead.RecordLen);
	}
	if(bSubmit)
	{
		return Submit();	
	}
	return 0;
}

long CDataBaseFile::Update(const char* pData, const char* strFieName)
{
	if(m_szCurRecord == NULL || (m_nOpenFlags & PF_READ_ONLY))
	{
		return -1;
	}
	int nDesSum = GetFieldAmount();
	for(int i = 0; i < nDesSum; i++)
	{
		if(stricmp(m_pFieDescr[i].FieName,strFieName) == 0)
		{
			break;
		}
	}
	if(i >= nDesSum)
	{
		CString strFormat = SafeLoadString(MSG_DBF_NO_FIELD);		
		m_strErrorMessage.Format(strFormat, strFieName);
//		m_strErrorMessage.Format(MSG_DBF_NO_FIELD, strFieName);
		return NULL;
	}
	
	int nOffset = (int)m_pFieDescr[i].BegPos;
	memset(m_szCurRecord + nOffset, 0x20, m_pFieDescr[i].FieLen);
	if(pData != NULL)
	{
		int nValLen = strlen(pData);
		if(nValLen > m_pFieDescr[i].FieLen)
		{
			nValLen = m_pFieDescr[i].FieLen;
		}
		nOffset += m_pFieDescr[i].FieLen - nValLen;
		memcpy(m_szCurRecord + nOffset, pData, nValLen);
	}
	return 0;
}

long CDataBaseFile::Update(double dData, const char* strFieName)
{
	if(m_szCurRecord == NULL || (m_nOpenFlags & PF_READ_ONLY))
	{
		return -1;
	}
	int nDesSum = GetFieldAmount();
	for(int i = 0; i < nDesSum; i++)
	{
		if(stricmp(m_pFieDescr[i].FieName,strFieName) == 0)
		{
			break;
		}
	}
	if(i >= nDesSum)
	{
		CString strFormat = SafeLoadString(MSG_DBF_NO_FIELD);		
		m_strErrorMessage.Format(strFormat, strFieName);
//		m_strErrorMessage.Format(MSG_DBF_NO_FIELD, strFieName);
		return NULL;
	}
	
	int nOffset = (int)m_pFieDescr[i].BegPos;
	memset(m_szCurRecord + nOffset, 0x20, m_pFieDescr[i].FieLen);
	
	char szData[32];
	if(m_pFieDescr[i].DotLen > 0)
	{
		char szFormat[32];
		sprintf(szFormat, "%%.%dlf", m_pFieDescr[i].DotLen);
		sprintf(szData, szFormat, dData);
	}
	else
	{
		sprintf(szData, "%.0lf", dData);
	}
	int nValLen = strlen(szData);
	if(nValLen > m_pFieDescr[i].FieLen)
	{
		nValLen = m_pFieDescr[i].FieLen;
	}
	nOffset += m_pFieDescr[i].FieLen - nValLen;
	memcpy(m_szCurRecord + nOffset, szData, nValLen);
	return 0;
}

long CDataBaseFile::Update(long lData, const char* strFieName)
{
	return Update((double)lData, strFieName);
}

long CDataBaseFile::Delete()
{
	if(m_szCurRecord == NULL || (m_nOpenFlags & PF_READ_ONLY))
	{
		return -1;
	}
	m_szCurRecord[0] = DBF_DELETE_RECORD;
	return 0;
}

long CDataBaseFile::DeleteAll(BOOL bCheck/* = FALSE*/)
{
	if(m_nOpenFlags & PF_READ_ONLY)
	{
		return 0;
	}
	long lDeleted = 0;
	if(bCheck)
	{
		if(GoTop())
		{
			do
			{
				lDeleted++;
				Delete();
				Submit();
			}while(Skip());
		}
	}
	else
	{
		lDeleted = m_FieldHead.RecordSum;
		SeekToBegin();
		m_FieldHead.RecordSum = 0;
		Write(&m_FieldHead, sizeof(FieldFlag));
		SetLength(m_FieldHead.dbfHeadSize);
		char chEnd = DBF_FILE_END;
		Write(&chEnd, 1);
		Seek(-1, FILE_CURRENT);
		if(m_pCompCount != NULL)
		{
			delete[] m_pCompCount;
			m_pCompCount = NULL;
		}
		if(m_pSendCount != NULL)
		{
			delete[] m_pSendCount;
			m_pSendCount = NULL;
		}
	}
	return lDeleted;
}

long CDataBaseFile::Submit()
{
	if(m_nOpenFlags & PF_READ_ONLY)
	{
		return 0;
	}
	long lRecord = GetCurrentRecord();
	if(lRecord == DBF_TOP || lRecord == DBF_EOF || m_szCurRecord == NULL)
	{
		return lRecord;	
	}
	Seek(-m_FieldHead.RecordLen, FILE_CURRENT);
	Write(m_szCurRecord, m_FieldHead.RecordLen);
	return 0;
}

long CDataBaseFile::Pack()
{
	if(m_nOpenFlags & PF_READ_ONLY)
	{
		return 0;
	}
	return 0;
}

char* CDataBaseFile::LocateFor(const char* strKey, const char* strValue,int nValLen)
{
	if(!IsOpen())
	{
		CString strFormat = SafeLoadString(MSG_DBF_NOT_OPEN);		
		m_strErrorMessage.Format(strFormat, GetFilePath());
//		m_strErrorMessage.Format(MSG_DBF_NOT_OPEN, GetFilePath());
		return NULL;
	}
	int nDesSum = GetFieldAmount();
	for(int i = 0; i < nDesSum; i++)
	{
		if(stricmp(m_pFieDescr[i].FieName,strKey) == 0)
		{
			break;
		}
	}
	if(i >= nDesSum)
	{
		CString strFormat = SafeLoadString(MSG_DBF_NO_FIELD);		
		m_strErrorMessage.Format(strFormat, strKey);
//		m_strErrorMessage.Format(MSG_DBF_NO_FIELD, strKey);
		return NULL;
	}
	
	m_nOffset = (int)m_pFieDescr[i].BegPos;
	if(nValLen == -1)
	{
		nValLen = strlen(strValue);
	}
	if(nValLen > m_pFieDescr[i].FieLen)
	{
		nValLen = m_pFieDescr[i].FieLen;
	}
	CString strTemp(strValue, nValLen);
	m_strValue = strTemp;
   
	if(memcmp(m_szCurRecord + m_nOffset, strValue, nValLen) == 0)
	{
		return m_szCurRecord;
	}
	return Continue();
}

char* CDataBaseFile::Continue()
{
	if(!IsOpen() || m_strValue.IsEmpty())
	{
		return NULL;
	}
	int bFirst = 1;
	while(1)
	{
		if(!Skip())
		{
			GoTop();
			if(bFirst)
			{
				bFirst = 0;
			}
			else
			{
				break;
			}
		}
		if((memcmp(m_szCurRecord + m_nOffset, m_strValue, m_strValue.GetLength()) == 0) &&
			!((m_nOpenFlags & DBF_DELETED_ON) && (m_szCurRecord[0] == DBF_DELETE_RECORD)))
		{
			return m_szCurRecord;
		}
	}
	m_strValue.Empty();
	return  NULL;
}

char* CDataBaseFile::GoTop()
{
	if(!IsOpen())
	{
		CString strFormat = SafeLoadString(MSG_DBF_NOT_OPEN);		
		m_strErrorMessage.Format(strFormat, GetFilePath());
//		m_strErrorMessage.Format(MSG_DBF_NOT_OPEN, GetFilePath());
		return NULL;
	}
	return GoTo(1);
}

char* CDataBaseFile::GoBottom()
{
	if(!IsOpen())
	{
		CString strFormat = SafeLoadString(MSG_DBF_NOT_OPEN);		
		m_strErrorMessage.Format(strFormat, GetFilePath());
//		m_strErrorMessage.Format(MSG_DBF_NOT_OPEN, GetFilePath());
		return NULL;
	}
	return GoTo(m_FieldHead.RecordSum);
}

char* CDataBaseFile::GoTo(long nRecord, BOOL bRefresh /*=TRUE*/)
{
	if(!IsOpen())
	{
		CString strFormat = SafeLoadString(MSG_DBF_NOT_OPEN);		
		m_strErrorMessage.Format(strFormat, GetFilePath());
//		m_strErrorMessage.Format(MSG_DBF_NOT_OPEN, GetFilePath());
		return NULL;
	}
	if(nRecord == -1)
	{
   		nRecord = GetCurrentRecord();
	}
	if(nRecord < 1 || nRecord > (int)m_FieldHead.RecordSum)
	{
		m_strErrorMessage = SafeLoadString(MSG_DBF_OUTOF_RECORD);	
//		m_strErrorMessage.LoadString(MSG_DBF_OUTOF_RECORD);
		return NULL;
	}
	if(!bRefresh && nRecord == GetCurrentRecord())
	{
		return m_szCurRecord;
	}
	long lOffset = m_FieldHead.dbfHeadSize + (nRecord - 1) * m_FieldHead.RecordLen;
	Seek(lOffset, FILE_BEGIN);
	if(Read(m_szCurRecord, m_FieldHead.RecordLen) !=  m_FieldHead.RecordLen)
	{
		return NULL;
	}
	return m_szCurRecord;
}

char* CDataBaseFile::Skip(long nStep)
{
	if(!IsOpen())
	{
		CString strFormat = SafeLoadString(MSG_DBF_NOT_OPEN);		
		m_strErrorMessage.Format(strFormat, GetFilePath());
//		m_strErrorMessage.Format(MSG_DBF_NOT_OPEN, GetFilePath());
		return NULL;
	}
   	long lCurpos = GetCurrentRecord();
	if(lCurpos == DBF_TOP)
	{
		lCurpos = 0;
	}
   	else if(lCurpos == DBF_EOF)
	{
		lCurpos = m_FieldHead.RecordSum + 1;
	}
	
	long nRecord = lCurpos + nStep;				
 	if(nRecord < 1 || nRecord > (int)m_FieldHead.RecordSum)
	{
		m_strErrorMessage = SafeLoadString(MSG_DBF_NOT_OPEN);
//		m_strErrorMessage.LoadString(MSG_DBF_OUTOF_RECORD);
		return NULL;
	}
	
	Seek((nStep -1) * m_FieldHead.RecordLen, FILE_CURRENT);
	if(Read(m_szCurRecord, m_FieldHead.RecordLen) !=  m_FieldHead.RecordLen)
	{
		return NULL;
	}
	return m_szCurRecord;
}

char* CDataBaseFile::GetFieldBuffer(int nFieCode,int& nFieLen)
{
	if(!IsOpen() || m_szCurRecord[0] == '\0')
	{
		CString strFormat = SafeLoadString(MSG_DBF_NOTOPEN_OR_NORECORD);		
		m_strErrorMessage.Format(strFormat, GetFilePath());
//		m_strErrorMessage.Format(MSG_DBF_NOTOPEN_OR_NORECORD, GetFilePath());
		return NULL;
	}
	int nDesSum = GetFieldAmount();
	if((nFieCode > nDesSum) || (nFieCode < 1))
	{
		m_strErrorMessage = SafeLoadString(MSG_DBF_NO_EXIST);
//		m_strErrorMessage.LoadString(MSG_DBF_NO_EXIST);
		return NULL;
	}
	nFieCode--;
	nFieLen = m_pFieDescr[nFieCode].FieLen;
	return m_szCurRecord + m_pFieDescr[nFieCode].BegPos;   
}

char* CDataBaseFile::GetFieldBuffer(const char* strFieName,int& nFieLen)
{
	if(!IsOpen() || m_szCurRecord[0] == '\0')
	{
		CString strFormat = SafeLoadString(MSG_DBF_NOTOPEN_OR_NORECORD);		
		m_strErrorMessage.Format(strFormat, GetFilePath());
//		m_strErrorMessage.Format(MSG_DBF_NOTOPEN_OR_NORECORD, GetFilePath());
		return NULL;
	}
	int nDesSum = GetFieldAmount();
	for(int i = 0; i < nDesSum; i++)
	{
		if(stricmp(m_pFieDescr[i].FieName,strFieName) == 0)
		{
			nFieLen = m_pFieDescr[i].FieLen;
			return m_szCurRecord + m_pFieDescr[i].BegPos;
		}
	}
	m_strErrorMessage = SafeLoadString(MSG_DBF_NO_EXIST);
//	m_strErrorMessage.LoadString(MSG_DBF_NO_EXIST);
	return NULL;	               
}

char* CDataBaseFile::CompFieldBuffer(int nFieCode,const char* pRecord,int& nFieLen, int nCount)
{
	if(!IsOpen())
	{
		CString strFormat = SafeLoadString(MSG_DBF_NOT_OPEN);		
		m_strErrorMessage.Format(strFormat, GetFilePath());
//		m_strErrorMessage.Format(MSG_DBF_NOT_OPEN, GetFilePath());
		return NULL;
	}
	long lCurpos = GetCurrentRecord();
	if((lCurpos == DBF_TOP) || (lCurpos == DBF_EOF))
	{
		m_strErrorMessage = SafeLoadString(MSG_DBF_NORECORD);
//		m_strErrorMessage.LoadString(MSG_DBF_NORECORD);
		return NULL;
	}
	int nDesSum = GetFieldAmount();
	if((nFieCode > nDesSum) || (nFieCode < 1))
	{
		m_strErrorMessage = SafeLoadString(MSG_DBF_NO_EXIST);	
//		m_strErrorMessage.LoadString(MSG_DBF_NO_EXIST);
		return NULL;
	}
	
	int nOffset = (lCurpos - 1) * (nDesSum + 1) + nFieCode;
	nFieCode--;
	nFieLen = m_pFieDescr[nFieCode].FieLen;

	if(nCount < 0 || memcmp(m_szCurRecord + m_pFieDescr[nFieCode].BegPos,
			      pRecord + m_pFieDescr[nFieCode].BegPos, nFieLen) != 0)
	{
		if(m_pCompCount != NULL && m_pSendCount != NULL)
		{
			m_pCompCount[nOffset] = 0;
			m_pSendCount[nOffset] = 0;
		}
		return m_szCurRecord + m_pFieDescr[nFieCode].BegPos;
	}
	else
	{
		if(m_pCompCount != NULL && m_pSendCount != NULL && nCount > 0)
		{
		   m_pCompCount[nOffset]++;
		   if(m_pCompCount[nOffset] == (int)pow(2, m_pSendCount[nOffset]) * nCount)
			{
				m_pSendCount[nOffset]++;
				return m_szCurRecord + m_pFieDescr[nFieCode].BegPos;
			}
		}
		return NULL;
	}
}

char* CDataBaseFile::CompFieldBuffer(const char* strFieName,const char* pRecord,int& nFieLen, int nCount)
{
	if(!IsOpen())
	{
		CString strFormat = SafeLoadString(MSG_DBF_NOT_OPEN);		
		m_strErrorMessage.Format(strFormat, GetFilePath());
//		m_strErrorMessage.Format(MSG_DBF_NOT_OPEN, GetFilePath());
		return NULL;
	}
	int nDesSum = GetFieldAmount();
	for(int i = 0; i < nDesSum; i++)
	{
		if(stricmp(m_pFieDescr[i].FieName, strFieName) == 0)
		{
			return CompFieldBuffer(i + 1, pRecord, nFieLen, nCount);
		}
	}
	m_strErrorMessage = SafeLoadString(MSG_DBF_NO_EXIST);		
//	m_strErrorMessage.LoadString(MSG_DBF_NO_EXIST);
	return NULL;
}

int CDataBaseFile::CompRecord(const char* pRecord, int nCount)
{
	if(!IsOpen())
	{
		CString strFormat = SafeLoadString(MSG_DBF_NOT_OPEN);		
		m_strErrorMessage.Format(strFormat, GetFilePath());
//		m_strErrorMessage.Format(MSG_DBF_NOT_OPEN, GetFilePath());
		return NULL;
	}
	long lCurpos = GetCurrentRecord();
	if((lCurpos == DBF_TOP) || (lCurpos == DBF_EOF))
	{
		m_strErrorMessage = SafeLoadString(MSG_DBF_NORECORD);		
//		m_strErrorMessage.LoadString(MSG_DBF_NORECORD);
		return NULL;
	}
	
	if(nCount < 0)
	{
		return 1;
	}

	int nOffset = (lCurpos - 1) * (GetFieldAmount() + 1);
	int nRet = memcmp(m_szCurRecord, pRecord,m_FieldHead.RecordLen);
	if(nRet != 0)
	{
		if(m_pCompCount != NULL && m_pSendCount != NULL)
		{
			m_pCompCount[nOffset] = 0;
			m_pSendCount[nOffset] = 0;
		}
		return nRet;
	}
	else if(m_pCompCount != NULL && m_pSendCount != NULL && nCount > 0)
	{
		m_pCompCount[nOffset]++;
		//if(m_pCompCount[nOffset] == (int)pow(2, m_pSendCount[nOffset]) * nCount)
		if(!(m_pCompCount[nOffset] % nCount))
		{
			m_pSendCount[nOffset]++;
			return 1;
		}
	}
	return 0;
}

long CDataBaseFile::CopyToMemory(char* pMemory,long nFirst,long nCount)
{
	if(!IsOpen())
	{
		CString strFormat = SafeLoadString(MSG_DBF_NOT_OPEN);		
		m_strErrorMessage.Format(strFormat, GetFilePath());
//		m_strErrorMessage.Format(MSG_DBF_NOT_OPEN, GetFilePath());
		return -1;
	}
	if(GoTo(nFirst))
	{
		memcpy(pMemory, m_szCurRecord, m_FieldHead.RecordLen);
		if(nCount == -1)
		{
			nCount = m_FieldHead.RecordSum;
		}
		long lRead = Read(pMemory+m_FieldHead.RecordLen, (nCount - 1) * m_FieldHead.RecordLen);
		memcpy(m_szCurRecord, pMemory + lRead, m_FieldHead.RecordLen);
		return lRead / m_FieldHead.RecordLen + 1;
	}
	return -1;
}

long CDataBaseFile::GetRecordAmount()
{
	if(!IsOpen())
	{
		CString strFormat = SafeLoadString(MSG_DBF_NOT_OPEN);		
		m_strErrorMessage.Format(strFormat, GetFilePath());
//		m_strErrorMessage.Format(MSG_DBF_NOT_OPEN, GetFilePath());
		return -1;
	}
	return m_FieldHead.RecordSum;
}

int CDataBaseFile::GetRecordLength()
{
	if(!IsOpen())
	{
		CString strFormat = SafeLoadString(MSG_DBF_NOT_OPEN);		
		m_strErrorMessage.Format(strFormat, GetFilePath());
//		m_strErrorMessage.Format(MSG_DBF_NOT_OPEN, GetFilePath());
		return -1;
	}
	return m_FieldHead.RecordLen;
}

long CDataBaseFile::GetTotalLength()
{
	if(!IsOpen())
	{
		CString strFormat = SafeLoadString(MSG_DBF_NOT_OPEN);		
		m_strErrorMessage.Format(strFormat, GetFilePath());
//		m_strErrorMessage.Format(MSG_DBF_NOT_OPEN, GetFilePath());
		return -1;
	}
	return m_FieldHead.RecordSum * m_FieldHead.RecordLen;
}
	
FieldDescr* CDataBaseFile::GetFieldDescr(int nFieCode)
{
	nFieCode--;
	int nDesSum = GetFieldAmount();
	if(nFieCode < nDesSum && nFieCode >= 0)
		return &m_pFieDescr[nFieCode];

	return NULL;
}

FieldDescr* CDataBaseFile::GetFieldDescr(const char* strFieName)
{
	int nDesSum = GetFieldAmount();
	for(int i = 0; i < nDesSum; i++)
	{
		if(stricmp(m_pFieDescr[i].FieName,strFieName) == 0)
		{
			return GetFieldDescr(i);
		}
	}
	return NULL;
}

int CDataBaseFile::GetFieldAmount()
{
	if(m_FieldHead.flag != 0x03 && m_FieldHead.flag != 0x30)
	{
		return 0;
	}
	return (m_FieldHead.dbfHeadSize - 1 - sizeof(FieldFlag))/sizeof(FieldDescr);
}

long CDataBaseFile::GetCurrentRecord()
{
	if(!IsOpen())
	{
		CString strFormat = SafeLoadString(MSG_DBF_NOT_OPEN);		
		m_strErrorMessage.Format(strFormat, GetFilePath());
//		m_strErrorMessage.Format(MSG_DBF_NOT_OPEN, GetFilePath());
		return DBF_EOF;
	}
	long lRecord = (GetPosition() - m_FieldHead.dbfHeadSize) / m_FieldHead.RecordLen;
	if(lRecord <= 0)
	{
		lRecord = DBF_TOP;
	}
	else if(lRecord > (int)m_FieldHead.RecordSum)
	{
		lRecord = DBF_EOF;
	}
	return lRecord;
}

BOOL CDataBaseFile::ReadFromDisk()
{
	try
	{
		CString strFileName;
		if(!CSupperFileObj::ReadFromDisk(m_pFile))
		{
			if(m_pFile != NULL)
			{
				strFileName = m_pFile->GetFilePath();
			}
			CString strFormat = SafeLoadString(MSG_FILE_OPNE_ERROR);		
			m_strErrorMessage.Format(strFormat, strFileName);
//			m_strErrorMessage.Format(MSG_FILE_OPNE_ERROR, strFileName);
			Close();
			return FALSE;	
		}
		if(!BuildDataBaseInfo())
		{
			if(m_pFile != NULL)
			{
				strFileName = m_pFile->GetFilePath();
			}
			CString strError = m_strErrorMessage;
			CString strFormat = SafeLoadString(MSG_FILE_ERROR);		
			m_strErrorMessage.Format(strFormat, strFileName, strError);
//			m_strErrorMessage.Format(MSG_FILE_ERROR, strFileName, strError);
			Close();
			return FALSE;	
		}
	}
	catch(CFileException e)
	{
		Close();
		return FALSE;	
	}
	return TRUE;
}

BOOL CDataBaseFile::WriteToDisk()
{
	return CSupperFileObj::WriteToDisk(m_pFile);
}



 