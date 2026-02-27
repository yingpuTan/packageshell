// DataFile.cpp: implementation of the CHXDataFile class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "tools.h"

#ifdef _RSAKEY
#include "rsaapi.h"
#include "rsaapiex.h"
#endif

#include "DataFile.h"
#include "malloc.h"
#include "math.h"
#include <time.h>
#include "ZipPack.h"
#include <afxtempl.h>
#include <vector>
using namespace std;
#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////


int CTableFile::m_nDecimal = 4;	

//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 10:34]
extern BOOL m_bCryptedByGM ;          // 是否国密算法加密
//__Add_by_lirenbo_SEC_VER_<[53402]>END	

void RandString(char *szBuf, int nSize)
{
	long lTime;

	time(&lTime);
	srand((unsigned int) lTime); 

	for (int i = nSize; i >= 0; i--)
		szBuf[i] = (char ) (rand() & 0xFF);
	return;
}

int MakePairKey(const char* szPwd, char* szKey1, char* szKey2)
{
	int  nPwdLen;
	char szRand[128];   
	char szSign[32];

	if ((nPwdLen = strlen(szPwd)) > sizeof(szRand))
		return 1;

	memset(szKey1, 0, 8);
	memset(szKey2, 0, 8);
	strcpy(szRand, szPwd); 
	//DigestPacket((unsigned char* )szRand, nPwdLen, (unsigned char* )szSign);
	//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 10:35]
	if (m_bCryptedByGM)
	{
		DigestPacketEx((unsigned char* )szRand, nPwdLen, (unsigned char* )szSign);
	} 
	else
	{
		DigestPacket((unsigned char* )szRand, nPwdLen, (unsigned char* )szSign);
	}
	//__Add_by_lirenbo_SEC_VER_<[53402]>END
	memcpy(szKey1, szSign, 8);
	memcpy(szKey2, szSign+8, 8);
	return 0;
}

int MakePairKeyOld(const char* szPwd, char* szKey1, char* szKey2)
{
	int nLen;
	if ((nLen = strlen(szPwd)) > 16)
		return 1;

	memset(szKey1, 0, 8);
	memset(szKey2, 0, 8);

	if (nLen > 8)
	{
		memcpy(szKey1, szPwd, 8);
		memcpy(szKey2, szPwd+8, nLen - 8);
	}
	else
		memcpy(szKey1, szPwd, nLen);

	return 0;
}

void CreatePwdSign(const char *szPwd, char *szEncode, int nSize)
{
	char szRand[128];   // 随机串
	long nLen;
	char szKey1[8];
	char szKey2[8];

	ASSERT(nSize == 128);

	if (MakePairKey(szPwd, szKey1, szKey2))
		return;

	RandString(szRand, 112);
	//DigestPacket((unsigned char *) szRand, 112, (unsigned char *) &szRand[112]);
	//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 10:38]
	if (m_bCryptedByGM)
	{
		DigestPacketEx((unsigned char *) szRand, 112, (unsigned char *) &szRand[112]);
	} 
	else
	{
		DigestPacket((unsigned char *) szRand, 112, (unsigned char *) &szRand[112]);
	}
	//__Add_by_lirenbo_SEC_VER_<[53402]>END

	nLen = 128;
	//SPacket3Des(szRand, szEncode, &nLen, szKey1, szKey2, 0);
	//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 10:39]
	if (m_bCryptedByGM)
	{
		SPacket3DesEx(szRand, szEncode, &nLen, szKey1, szKey2, 0);
	}
	else
	{
		SPacket3Des(szRand, szEncode, &nLen, szKey1, szKey2, 0);
	}
	//__Add_by_lirenbo_SEC_VER_<[53402]>END

}

int CheckPwdSign(const char *szPwd, char *szEncode, int nSize, DWORD dwVer)
{
	char szRand[128];   
	char szSign[32];
	long nLen;
	char szKey1[8];
	char szKey2[8];

	ASSERT(nSize == 128);

	if (dwVer == 0x10000)
	{
		if (MakePairKeyOld(szPwd, szKey1, szKey2))
			return IDS_LC_ERR_PWD_LEN;
	}
	else
	{
		if (MakePairKey(szPwd, szKey1, szKey2))
			return IDS_LC_ERR_PWD_LEN;
	}

	nLen = 128;
	//SPacket3Des(szEncode, szRand, &nLen, szKey1, szKey2, 1);

	//DigestPacket((unsigned char* )szRand, 112, (unsigned char* )szSign);

	//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 10:39]
	if (m_bCryptedByGM)
	{
		SPacket3DesEx(szEncode, szRand, &nLen, szKey1, szKey2, 1);
		DigestPacketEx((unsigned char* )szRand, 112, (unsigned char* )szSign);
	} 
	else
	{
		SPacket3Des(szEncode, szRand, &nLen, szKey1, szKey2, 1);
		DigestPacket((unsigned char* )szRand, 112, (unsigned char* )szSign);
	}
	//__Add_by_lirenbo_SEC_VER_<[53402]>END

	return memcmp(&szRand[112], szSign, 16);
}



#define InfoMessage(x)  \
{ \
	CString strMesg; \
	strMesg.FormatMessage(x); \
	AfxMessageBox(strMesg); \
}

CHXDataFile::CHXDataFile()
{
	memset(&m_fileHead, 0, sizeof(m_fileHead));
	m_pListInfo=NULL;
	m_nStatus = DATAFILE_CLOSE;
	m_cCrypted = 0;
	m_uError = 0;
}

CHXDataFile::~CHXDataFile()
{
	Close();
}

BOOL CHXDataFile::ReadFileHead(CFile &file)
{
	return TRUE;
}

/*
void  CHXDataFile::AddTableFile(CTableFile *pTable)
{
	ASSERT(pTable != NULL);

	m_listTable.AddTail(pTable);

	m_fileHead.m_nListCount++;

}
*/


void CHXDataFile::Close()
{
	CTableFile *pTable;
	POSITION pos;

	for( pos = m_listTable.GetHeadPosition(); pos != NULL; )
	{
		pTable = (CTableFile *) m_listTable.GetNext(pos);
		if (pTable)
		{
			BOOL bOK = pTable->DeleteAllViews();
			ASSERT(bOK);
			delete pTable;   // 注意CHXDataFile中pTable必须是使用New分配，否则析构有问题
		}
	}
	m_listTable.RemoveAll();

	if (m_pListInfo)
	{
		delete m_pListInfo;
		m_pListInfo = NULL;
	}
	m_nStatus = DATAFILE_CLOSE;

	return ;
}

BOOL CHXDataFile::Open(const char *pszBuffer, UINT cbBuffer, const char *szPwd)
{
	//m_strFile是空的，因为文件来自buffer
	if(szPwd != NULL) m_strPwd.Format("%s", szPwd);

	Close();
	if(pszBuffer == NULL || cbBuffer <= 0)
		return FALSE;

	UINT nOffset = 0;
	if(cbBuffer >= sizeof(m_fileHead))
	{
		memcpy(&m_fileHead, pszBuffer + nOffset, sizeof(m_fileHead));
		nOffset += sizeof(m_fileHead);
	}
	else
		return FALSE;

	m_pListInfo = new ListInfo[m_fileHead.m_nListCount];
	if(m_pListInfo == NULL)
		return FALSE;

	nOffset = m_fileHead.m_wHeadSize;
	ListInfo* pList = m_pListInfo;
	memcpy(m_pListInfo, pszBuffer+nOffset, sizeof(ListInfo)*m_fileHead.m_nListCount);

	// 读数据表
	bool bZip = IsZip(m_fileHead);
	if(!bZip)	//old version
	{
		for(int i = 0; i < m_fileHead.m_nListCount; i++)
		{
			CTableFile *pTable = new CTableFile;
			if (pTable)
			{
				nOffset = pList->m_dwListOffset;
				if(nOffset >= cbBuffer)
				{
					delete pTable;
					return FALSE;
				}
				pTable->SetCrypted(m_fileHead.m_cCrypted);
				
				VERIFY(pTable->ReadFromBuf((char *)(pszBuffer + nOffset), 
					pList->m_dwListSize, szPwd, m_fileHead.m_dwVersion) == 0);
				
				m_listTable.AddTail(pTable);			
			}
			pList++;
		}
	}
	else	//new version
	{
		ListInfo *pListInfo1 = &m_pListInfo[1];
		for (int i =0; i< m_fileHead.m_nListCount; i++)
		{
			CTableFile *pTable = new CTableFile;
			if (pTable)
			{
				size_t nowsize;
				if(i == m_fileHead.m_nListCount-1)
				{
					nowsize = cbBuffer - pList->m_dwListOffset;
				}
				else
				{
					nowsize = pListInfo1->m_dwListOffset - pList->m_dwListOffset;
					pListInfo1++;
				}
				ASSERT(nowsize > 0);
				pTable->SetCrypted(m_cCrypted);
				//保证能从文件中读出数据
				VERIFY(pTable->ReadFromBuf((char *)(pszBuffer + pList->m_dwListOffset), 
					nowsize, szPwd, m_fileHead.m_dwVersion, true) == 0);
				
				m_listTable.AddTail(pTable);
			}
			pList++;
		}
	}
	
	ASSERT(m_listTable.GetCount()== m_fileHead.m_nListCount);

	m_nStatus = DATAFILE_OPEN;
	return TRUE;
}


CString CHXDataFile::GetErrorMesg()
{
	return m_strError;
}

void CHXDataFile::SetFileError(CFileException* ex)
{
	char buf[255];
	ex->GetErrorMessage(buf, sizeof(buf));
	m_strError = buf;

	return ;
}

void CHXDataFile::SetError(UINT e)
{
	m_uError = e;
	m_strError.LoadString(m_uError);
	return ;
}

BOOL CHXDataFile::Open(const char *szFile, const char *szPwd)
{
	if(szFile != NULL) m_strFile.Format("%s", szFile);
	if(szPwd != NULL) m_strPwd.Format("%s", szPwd);

	Close();
	CFile file;
	CFileException ex;
	int nRet;

	ASSERT(szFile!=NULL);
	ASSERT(m_nStatus==DATAFILE_CLOSE);

	if(!file.Open(szFile, CFile::modeRead, &ex))
	{
		SetFileError(&ex);
		return FALSE;
	}

	try
	{
		// 读数据文件头
		file.SeekToBegin();
		file.Read(&m_fileHead, sizeof(m_fileHead));

		
		if (m_fileHead.m_dwVersion > FDF_VERSION)
			throw ((int) IDS_LC_ERR_BADVER); 

		m_cCrypted = m_fileHead.m_cCrypted;
		if ((szPwd == NULL || strlen(szPwd) == 0) && m_cCrypted)
			throw ((int) IDS_LC_ERR_PWD_EMPTY);


		if (m_cCrypted && CheckPwdSign(szPwd, m_fileHead.m_szMac, 
			sizeof(m_fileHead.m_szMac), m_fileHead.m_dwVersion))
			throw ((int) IDS_LC_ERR_PWD_BAD);


		m_pListInfo = new ListInfo[m_fileHead.m_nListCount];
		if (m_pListInfo==NULL)
			throw ((int) IDS_LC_ERR_NEWMEM);

		ListInfo *pListInfo = m_pListInfo;

		file.Seek( m_fileHead.m_wHeadSize, CFile::begin);
		file.Read((void *)m_pListInfo, sizeof(ListInfo)*m_fileHead.m_nListCount);

		bool bZip = IsZip(m_fileHead);
		// 读数据表
		if(!bZip)	//new version
		{
			for (int i =0; i< m_fileHead.m_nListCount; i++)
			{
				CTableFile *pTable = new CTableFile;
				if (pTable)
				{
					char *pBuf = new char [pListInfo->m_dwListSize];
					if (pBuf)  
					{
						file.Seek(pListInfo->m_dwListOffset, CFile::begin);
						file.Read(pBuf, pListInfo->m_dwListSize);
						
						pTable->SetCrypted(m_cCrypted);
						//保证能从文件中读出数据
						if (nRet = (pTable->ReadFromBuf(pBuf, pListInfo->m_dwListSize, 
							szPwd, m_fileHead.m_dwVersion)))
						{
							delete [] pBuf;
							throw ((int)nRet);
						}
						
						m_listTable.AddTail(pTable);
						delete [] pBuf;
					}
				}
				pListInfo++;
			}
		}
		else	//old version
		{
			ListInfo *pListInfo1 = &m_pListInfo[1];
			for (int i =0; i< m_fileHead.m_nListCount; i++)
			{
				CTableFile *pTable = new CTableFile;
				if (pTable)
				{
					file.Seek(pListInfo->m_dwListOffset, CFile::begin);
					size_t nowsize;
					if(i == m_fileHead.m_nListCount-1)
					{
						nowsize = file.GetLength() - pListInfo->m_dwListOffset;
					}
					else
					{
						nowsize = pListInfo1->m_dwListOffset - pListInfo->m_dwListOffset;
						pListInfo1++;
					}
					ASSERT(nowsize > 0);
					char *pBuf = new char[nowsize];
					file.Read(pBuf, nowsize);
					pTable->SetCrypted(m_cCrypted);
					//保证能从文件中读出数据
					if (nRet = (pTable->ReadFromBuf(pBuf, nowsize, 
						szPwd, m_fileHead.m_dwVersion, true)))
					{
						delete [] pBuf;
						throw ((int)nRet);
					}
					
					m_listTable.AddTail(pTable);
					delete [] pBuf;
				}
				pListInfo++;
			}
		}

		// 读入的表个数需要和文件头的个数一样
		ASSERT(m_listTable.GetCount()== m_fileHead.m_nListCount);

		file.Close();
	}
	catch(CFileException* e)
	{
		file.Abort();
		SetFileError(e);
		return FALSE;
	}
	catch(int e)
	{
		file.Close();
		SetError((UINT) e);
		return FALSE;
	}

	m_nStatus = DATAFILE_OPEN;
	return TRUE;
}

int CHXDataFile::GetHeadSize()
{
    // 文件头足够大
	ASSERT(FDF1_HEADSIZE>sizeof(m_fileHead));
	return FDF1_HEADSIZE;
}


CTableFile *CHXDataFile::GetTable(DWORD dwTableID)
{
	POSITION pos = NULL;
	for( pos = m_listTable.GetHeadPosition(); pos != NULL; )
	{
		CTableFile *pTable = (CTableFile *) m_listTable.GetNext(pos);
		if (pTable)
		{
			if (pTable->GetTableID()==dwTableID)
				return pTable;
		}
	}
	return NULL;
}


long CHXDataFile::GetBufferSize()
{
	long lBuffer = GetHeadSize();
	lBuffer += m_fileHead.m_nListCount * sizeof(ListInfo);

	POSITION pos;
	for( pos = m_listTable.GetHeadPosition(); pos != NULL; )
	{
		CTableFile *pTable = (CTableFile *) m_listTable.GetNext(pos);
		if (pTable)
		{
			lBuffer += pTable->GetBufferSize();			
		}	
	}
	return lBuffer;
}

BOOL CHXDataFile::WriteToBuffer(char *pBuffer, long lBufSize, const char* szPwd)
{
	ASSERT(m_fileHead.m_nListCount==m_listTable.GetCount());

	DWORD dwOffset = GetHeadSize();

	m_fileHead.m_nListCount = m_listTable.GetCount();
	if (m_fileHead.m_nListCount>0)
	{
		ListInfo *pListInfoNew = new ListInfo [m_fileHead.m_nListCount];
		ListInfo *pListInfo = pListInfoNew;
		dwOffset += m_fileHead.m_nListCount * sizeof(ListInfo);
		POSITION pos;
		for( pos = m_listTable.GetHeadPosition(); pos != NULL; )
		{
			CTableFile *pTable = (CTableFile *) m_listTable.GetNext(pos);
			if (pTable && pListInfo)
			{
				pTable->SetCrypted(m_cCrypted);

				pListInfo->m_dwListSize = pTable->GetBufferSize();
				pListInfo->m_dwListType = pTable->GetTableID();
				pListInfo->m_dwListOffset = dwOffset;

				char *pBuf = new char [pListInfo->m_dwListSize];
				if (pBuf)
				{
					pTable->WriteToBuf(pBuf, pListInfo->m_dwListSize, szPwd);
					memcpy(pBuffer + pListInfo->m_dwListOffset, pBuf, 
						pListInfo->m_dwListSize);					
					delete [] pBuf;
				}
				dwOffset += pListInfo->m_dwListSize;
				pListInfo++;
			}
		}

		memcpy(pBuffer + GetHeadSize(), (void *)pListInfoNew,
				sizeof(ListInfo)*m_fileHead.m_nListCount);

		delete [] pListInfoNew;
	}
	
	m_fileHead.m_wHeadSize = GetHeadSize();

	m_fileHead.m_dwVersion = FDF_OLDVERSION;	//lxm,2003.9.26,use old version
												//该函数目前只提供未压缩版本
	m_fileHead.m_cZip = 2;						//目前没有用，为将来版本预留

	strcpy(m_fileHead.m_szFlag, FFILE_FLAG);

	if (m_cCrypted)
	{
		m_fileHead.m_cCrypted = 1;
		if (szPwd)
			CreatePwdSign(szPwd, m_fileHead.m_szMac, sizeof(m_fileHead.m_szMac));
		else
			ASSERT(0);
	}
	else
		m_fileHead.m_cCrypted = 0;
	
	memcpy(pBuffer, (void *)&m_fileHead, sizeof(m_fileHead));
	return TRUE;
}


int CHXDataFile::WriteToFile(const char *szFile, const char *szPwd, bool bZip/*=false*/)
{
	CFile file;
	CFileException ex;
	CString strTmp;

	strTmp = szFile; strTmp += ".TMP";

	ASSERT(szFile!=NULL);
	ASSERT(m_nStatus==DATAFILE_OPEN);
	if(!file.Open(strTmp, CFile::modeCreate|CFile::modeWrite, &ex))
	{
		SetFileError(&ex);
		return FALSE;
	}

	try
	{
		ASSERT(m_fileHead.m_nListCount==m_listTable.GetCount());

		DWORD dwOffset = GetHeadSize();

		m_fileHead.m_nListCount = m_listTable.GetCount();
		if (m_fileHead.m_nListCount>0)
		{
			ListInfo *pListInfoNew = new ListInfo [m_fileHead.m_nListCount];
			ListInfo *pListInfo = pListInfoNew;
			dwOffset += m_fileHead.m_nListCount * sizeof(ListInfo);
			POSITION pos;
			for( pos = m_listTable.GetHeadPosition(); pos != NULL; )
			{
				CTableFile *pTable = (CTableFile *) m_listTable.GetNext(pos);
				if (pTable && pListInfo)
				{
					pTable->SetCrypted(m_cCrypted);

					pListInfo->m_dwListSize = pTable->GetBufferSize();
					pListInfo->m_dwListType = pTable->GetTableID();
					pListInfo->m_dwListOffset = dwOffset;

					char *pBuf = new char [pListInfo->m_dwListSize];
					DWORD dwZipSize = pListInfo->m_dwListSize;
					if (pBuf)
					{
						if(bZip)
							pTable->WriteToBufZip(dwZipSize, pBuf, pListInfo->m_dwListSize, szPwd);
						else
							pTable->WriteToBuf(pBuf, pListInfo->m_dwListSize, szPwd);

						file.Seek(pListInfo->m_dwListOffset, CFile::begin);
						file.Write(pBuf, dwZipSize);
						delete [] pBuf;
					}
					dwOffset += dwZipSize; //pListInfo->m_dwListSize;
					pListInfo++;
				}
			}

			file.Seek(GetHeadSize(), CFile::begin);
			file.Write((void *)pListInfoNew, sizeof(ListInfo)*m_fileHead.m_nListCount);
			delete [] pListInfoNew;
		}
		
		m_fileHead.m_wHeadSize = GetHeadSize();
		strcpy(m_fileHead.m_szFlag, FFILE_FLAG);
		if(bZip)
		{
			m_fileHead.m_dwVersion = FDF_VERSION;
			m_fileHead.m_cZip = 1;
		}
		else
		{
			m_fileHead.m_cZip = 2;
			m_fileHead.m_dwVersion = FDF_OLDVERSION;
		}

		if (m_cCrypted)
		{
			m_fileHead.m_cCrypted = 1;
			if (szPwd)
				CreatePwdSign(szPwd, m_fileHead.m_szMac, sizeof(m_fileHead.m_szMac));
			else
				ASSERT(0);
		}
		else
			m_fileHead.m_cCrypted = 0;


		file.Seek(0, CFile::begin);
		file.Write((void *)&m_fileHead, sizeof(m_fileHead));

		file.Close();
	}
	catch(CFileException *e)
	{
		file.Abort();
		SetFileError(e);
		return FALSE;
	}

	unlink(szFile);
	if (!MoveFile(strTmp, szFile))
		return FALSE;

	m_nStatus = DATAFILE_OPEN;
	return TRUE;
}


CTableFile::CTableFile(int nOption)
{
	m_pRecord = NULL;
	m_pBuffer = NULL;
	m_pListColInfo = NULL;
	m_nOption = nOption;
	m_bHasKey = FALSE;
	m_pos = -1;
	m_cCrypted = 0;
	memset(&m_tableHead, 0, sizeof(m_tableHead));
}


CTableFile::~CTableFile()
{
	Empty();	
}


void CTableFile::Empty()
{
	if (m_nOption == FTBL_WITHDATA)
	{
		char *p;
		for (long i = 0;i < m_aryRecord.GetSize(); i++)
		{
		  p = (char *)m_aryRecord[i];
		  if (p)
			  delete p;
		}
	}

	if (m_pListColInfo)
	{
		delete [] m_pListColInfo;
		m_pListColInfo = NULL;
	}

	m_aryRecord.RemoveAll();
	if (m_pBuffer)
		delete m_pBuffer;
	m_pBuffer = NULL;
	m_pRecord = NULL;

	ASSERT(m_listView.GetCount()==0);  // plEAsE call DeleteView()
}
int CTableFile::ReadFromBuf(char *szBuf, DWORD dwSize, const char *szPwd, DWORD dwVer, bool bZip)
{
	ASSERT(szBuf!=NULL);

	char* pTmpMem;

	if (m_cCrypted)
	{
		char szKey1[8], szKey2[8];

		pTmpMem = new char [dwSize];
		if (pTmpMem == NULL)
			return  IDS_LC_ERR_NEWMEM;
		
		if (szPwd == NULL)
			return  IDS_LC_ERR_PWD_EMPTY;


		if (dwVer == 0x10000)
		{
			if (MakePairKeyOld(szPwd, szKey1, szKey2))
				return IDS_LC_ERR_PWD_LEN;
		}
		else
		{
			if (MakePairKey(szPwd, szKey1, szKey2))
				return IDS_LC_ERR_PWD_LEN;
		}


		long  nLen = dwSize;
		if(bZip)	//new version
		{
			//PacketDes(szBuf, pTmpMem, &nLen, szKey1, 0);
			//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 10:40]
			if (m_bCryptedByGM)
			{
				PacketDesEx(szBuf, pTmpMem, &nLen, szKey1, 0);
			} 
			else
			{
				PacketDes(szBuf, pTmpMem, &nLen, szKey1, 0);
			}
			//__Add_by_lirenbo_SEC_VER_<[53402]>END
		}
		else
		{
			//SPacket3Des(szBuf, pTmpMem, &nLen, szKey1, szKey2, 0);
			//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 10:40]
			if (m_bCryptedByGM)
			{
				SPacket3DesEx(szBuf, pTmpMem, &nLen, szKey1, szKey2, 0);
			} 
			else
			{
				SPacket3Des(szBuf, pTmpMem, &nLen, szKey1, szKey2, 0);
			}
			//__Add_by_lirenbo_SEC_VER_<[53402]>END
		}

		memcpy(szBuf, pTmpMem, dwSize);
		delete [] pTmpMem;
	}

	char* pNewFinanceBuf;
	if(bZip)	//new version
	{
		char* output;
		size_t newsize = Unzip(szBuf, dwSize, &output);
		ASSERT(newsize > 0);
		pNewFinanceBuf = new char[newsize];
		memcpy(pNewFinanceBuf, output, newsize);
 		FreeMiddle(&output);
	}
	else
	{
		pNewFinanceBuf = new char[dwSize];
		memcpy(pNewFinanceBuf, szBuf, dwSize);
	}

	memcpy(&m_tableHead, pNewFinanceBuf, sizeof(m_tableHead));

	// 数据表头长度是否合法
	ASSERT(sizeof(m_tableHead)< m_tableHead.m_wHeadSize);

	// 检查数据表标志
	if (memcmp(m_tableHead.m_szFlag, FTABLE_FLAG, _tcslen(FTABLE_FLAG)))
		return -1;

	// 数据表的字段数检查
	if (m_tableHead.m_dwColCount<0)
		return -2;

	int nColStrLen = sizeof(ListColInfo);	

	if(m_tableHead.m_nColStrLen == 0 || 
		(unsigned short)m_tableHead.m_nColStrLen == 0xcdcd ||
		m_tableHead.m_nColStrLen < 0 ||
		m_tableHead.m_nColStrLen > 256)

		nColStrLen = 27;
	else if(m_tableHead.m_nColStrLen != sizeof(ListColInfo))
		nColStrLen = m_tableHead.m_nColStrLen;	

	// 读入数据表的字段描述
	m_pListColInfo = new ListColInfo [m_tableHead.m_dwColCount];
	if (m_pListColInfo==NULL)
		return -3;

	ZeroMemory(m_pListColInfo, sizeof(ListColInfo) * m_tableHead.m_dwColCount);

	if(nColStrLen == sizeof(ListColInfo))
		memcpy(m_pListColInfo, pNewFinanceBuf+GetHeadSize(), 
			   m_tableHead.m_dwColCount*sizeof(ListColInfo));
	else
	{
		int nCopyLen = min(sizeof(ListColInfo), nColStrLen);
		char* pBaseAdd = (char *)m_pListColInfo;
		for(unsigned int i = 0;i < m_tableHead.m_dwColCount; i++)
		{
			memcpy(pBaseAdd + i * sizeof(ListColInfo),
					pNewFinanceBuf + GetHeadSize() + i * nColStrLen,
					nCopyLen);
		}
	}

	m_tableHead.m_nColStrLen = sizeof(ListColInfo);
	ListColInfo *pCol = m_pListColInfo;
	for (unsigned int j = 0; j < m_tableHead.m_dwColCount; j++, pCol++ )
	{
		if(pCol->m_wDataType & FDT_KEY)
		{
			m_bHasKey = TRUE;
			break;
		}
	}

	// 读入数据表的所有记录
	char *pRecord;
//	char *pBaseRecord = szBuf + GetHeadSize()
//		                + m_tableHead.m_dwColCount*sizeof(ListColInfo);

	char *pBaseRecord = pNewFinanceBuf + GetHeadSize()
		                + m_tableHead.m_dwColCount*nColStrLen;
	DWORD dwOffset = 0;
	unsigned long  lMesgSignature;
	for (DWORD i=0; i < m_tableHead.m_dwRowCount; i++)
	{
		pRecord = AllocRecord();
		if (pRecord==NULL)
			return -4;
		if (*(pRecord+1)==0)
		{
			memcpy(pRecord+2, pBaseRecord+dwOffset, m_tableHead.m_wRecordLen);

			lMesgSignature = GenSign(pRecord+2, m_tableHead.m_wRecordLen);
			memcpy(pRecord+m_tableHead.m_wRecordLen+4, &lMesgSignature, 4);

			m_aryRecord.Add(pRecord);
		}

		dwOffset += m_tableHead.m_wRecordLen;

	}
	delete [] pNewFinanceBuf;
	// 分配一条记录缓冲
	m_pBuffer = AllocRecord();
	if (!m_pBuffer)
		return -5;
	
	return 0;
}

// 根据数据项目找到数据表中字段的描述
ListColInfo *CTableFile::FindColInfo(DWORD dwColID)
{
	ASSERT(m_pListColInfo!=NULL);

	ListColInfo *pListInfo = m_pListColInfo;
	for (DWORD i=0; i < m_tableHead.m_dwColCount; i++)
	{
		if (pListInfo->m_dwColID == dwColID)
			return pListInfo;
		pListInfo++;
	}
	return NULL;
};


ListColInfo *CTableFile::FindColInfo(const char *szColName)
{
	ASSERT(m_pListColInfo!=NULL);

	int n = strlen(szColName);

	ListColInfo *pListInfo = m_pListColInfo;
	for (DWORD i=0; i < m_tableHead.m_dwColCount; i++)
	{
		if (strncmp(szColName, pListInfo->m_szColName, n)==0)
			return pListInfo;
		pListInfo++;
	}
	return NULL;
};

ListColInfo* CTableFile::FindColInfoEx(const char* szAlias)
{
	ASSERT(m_pListColInfo!=NULL);
	
	int n = strlen(szAlias);
	
	ListColInfo *pListInfo = m_pListColInfo;
	for (DWORD i=0; i < m_tableHead.m_dwColCount; i++)
	{
		if (strncmp(szAlias, pListInfo->m_szAlias, n)==0)
			return pListInfo;
		pListInfo++;
	}
	return NULL;
}

DWORD CTableFile::GetIDFromAlias(const TCHAR *pszName)
{
	ASSERT(m_pListColInfo!=NULL);

	int n = strlen(pszName);
	int m = 0;
	ListColInfo *pListInfo = m_pListColInfo;
	for (DWORD i=0; i < m_tableHead.m_dwColCount; i++,pListInfo++)
	{
		m = strlen(pListInfo->m_szAlias);
		if(n != m)
			continue;

		if (strnicmp(pszName, pListInfo->m_szAlias, n)==0)
			return pListInfo->m_dwColID;		
	}

	return 0;
}

ListColInfo *CTableFile::GetColInfo(int nIndex)
{
	ASSERT(m_pListColInfo!=NULL);
	ASSERT(nIndex >= 0);
	ASSERT((DWORD)nIndex < m_tableHead.m_dwColCount);

	return m_pListColInfo+nIndex;
};

CString CTableFile::GetDataItemText(DWORD dwDataID)
{
	CString strText;
	if(GetDataItem(dwDataID, strText))
		return strText;

	return _T("");
}

long CTableFile::GetDataItemLong(DWORD dwDataID)
{
	CString strText = GetDataItemText(dwDataID);

	return _atol(strText);
}

double CTableFile::GetDataItemDouble(DWORD dwDataID)
{
	double fValue = 0.0f;
	ListColInfo* pListColInfo = NULL;

	if (m_pRecord==NULL)
		return  fValue;

	if ((pListColInfo=FindColInfo(dwDataID))==NULL)
		return fValue;

	if((pListColInfo->m_wDataType & FDT_MASK) == FDT_DOUBLE)
		GetDataItem(dwDataID, fValue);
	else
	{
		CString strText = GetDataItemText(dwDataID);
		fValue = _atof(strText);
	}
	return fValue;
}

char* CTableFile::GetDataItem(const TCHAR* pszField)
{
	DWORD dwID = GetIDFromAlias(pszField);	
	return GetDataItem(dwID);
}

char* CTableFile::GetDataItem(DWORD dwDataID)
{
	ListColInfo *pListColInfo;

	if (m_pRecord==NULL)
		return  FALSE;

	if ((pListColInfo=FindColInfo(dwDataID))==NULL)
		return FALSE;

	return (char *)(m_pBuffer+pListColInfo->m_wOffset+2);
}

BOOL CTableFile::GetDataItem(DWORD dwDataID, CString &str)
{
	ListColInfo *pListColInfo;
	long l; double d;

	if (m_pRecord==NULL)
		return  FALSE;

	if ((pListColInfo=FindColInfo(dwDataID))==NULL)
		return FALSE;

	CString strFormat;
	strFormat.Format(_T("%%.%ldlf"), m_nDecimal);

	switch(pListColInfo->m_wDataType & FDT_MASK)
	{
	case FDT_STRING:
		str = CString(m_pBuffer+pListColInfo->m_wOffset+2);
//		str = CString(m_pBuffer+pListColInfo->m_wOffset+2, pListColInfo->m_wDataLen);
		break;
		
	case FDT_DOUBLE:
		d = *(double *)(m_pBuffer+pListColInfo->m_wOffset+2);
		str.Format(strFormat, d);
		break;

	case FDT_DWORD:
		l = *(long *)(m_pBuffer+pListColInfo->m_wOffset+2);
		str.Format("%ld", l);
		break;

	default:
		ASSERT(FALSE); 
	}	
	str.TrimRight();

	return TRUE;
}

CString CTableFile::GetDataItemText(const TCHAR* pszField)
{
	DWORD dwID = GetIDFromAlias(pszField);	
	return GetDataItemText(dwID);
}

long CTableFile::GetDataItemLong(const TCHAR* pszField)
{
	DWORD dwID = GetIDFromAlias(pszField);	
	return GetDataItemLong(dwID);
}

double CTableFile::GetDataItemDouble(const TCHAR* pszField)
{
	DWORD dwID = GetIDFromAlias(pszField);	
	return GetDataItemDouble(dwID);
}

BOOL CTableFile::GetDataItem(const TCHAR* pszField, int& nData)
{
	DWORD dwID = GetIDFromAlias(pszField);
	if(dwID == 0)
		return FALSE;

	return GetDataItem(dwID, nData);
}

BOOL CTableFile::GetDataItem(const TCHAR* pszField, DWORD& dwData)
{
	DWORD dwID = GetIDFromAlias(pszField);
	if(dwID == 0)
		return FALSE;

	return GetDataItem(dwID, dwData);
}

BOOL CTableFile::GetDataItem(const TCHAR* pszField, CString &str)
{
	DWORD dwID = GetIDFromAlias(pszField);
	if(dwID == 0)
		return FALSE;

	return GetDataItem(dwID, str);
}

BOOL CTableFile::GetDataItem(const TCHAR* pszField, long &l)
{
	DWORD dwID = GetIDFromAlias(pszField);
	if(dwID == 0)
		return FALSE;

	return GetDataItem(dwID, l);
}

BOOL CTableFile::GetDataItem(const TCHAR* pszField, double &d)
{
	DWORD dwID = GetIDFromAlias(pszField);
	if(dwID == 0)
		return FALSE;

	return GetDataItem(dwID, d);
}

BOOL CTableFile::GetDataItem(DWORD dwDataID, int &nData)
{
	long  lData = 0;
	BOOL  bRet = GetDataItem(dwDataID, lData);
	nData = lData;
	return bRet;
}

BOOL CTableFile::GetDataItem(DWORD dwDataID, DWORD &dwData)
{
	long  lData = 0;
	BOOL  bRet = GetDataItem(dwDataID, lData);
	dwData = lData;
	return bRet;
}

BOOL  CTableFile::GetDataItem(DWORD dwDataID, long &l)
{
	ListColInfo *pListColInfo;
	if (m_pBuffer==NULL)
		return  FALSE;

	if ((pListColInfo=FindColInfo(dwDataID))==NULL)
		return FALSE;

	ASSERT((pListColInfo->m_wDataType&FDT_MASK)==FDT_DWORD);
	l = *(long *)(m_pBuffer+pListColInfo->m_wOffset+2);
	return TRUE;
}

BOOL  CTableFile::GetDataItem(DWORD dwDataID, double &d)
{
	ListColInfo *pListColInfo;
	if (m_pBuffer==NULL)
		return  FALSE;

	if ((pListColInfo=FindColInfo(dwDataID))==NULL)
		return FALSE;

	ASSERT((pListColInfo->m_wDataType&FDT_MASK)==FDT_DOUBLE);
	d = *(double *)(m_pBuffer+pListColInfo->m_wOffset+2);
	return TRUE;
}

BOOL CTableFile::SetDataItem(const TCHAR* pszField, char* pData, long lSize, char *p)
{
	DWORD dwID = GetIDFromAlias(pszField);
	if(dwID == 0)
		return FALSE;

	return SetDataItem(dwID, pData, lSize, p);
}

BOOL CTableFile::SetDataItem(DWORD dwDataID, char *pData, long lSize, char *pRecord)
{
	if(lSize <= 0)
		return FALSE;

	if (pRecord==NULL)
	{
		pRecord = m_pBuffer;
	}

	ListColInfo *pListColInfo;
	if (pRecord==NULL)
		return  FALSE;

	if ((pListColInfo=FindColInfo(dwDataID))==NULL)
		return FALSE;

	memset(pRecord+pListColInfo->m_wOffset+2, 0, pListColInfo->m_wDataLen);
	switch(pListColInfo->m_wDataType & FDT_MASK)
	{
		case FDT_STRING:
			{
				memcpy(pRecord+pListColInfo->m_wOffset+2, pData, min(lSize, pListColInfo->m_wDataLen));
				break;
			}
		default:
			ASSERT(FALSE);
	}
	return TRUE;
}

BOOL CTableFile::SetDataItem(DWORD dwDataID, const char *szDataItem, char *pRecord)
{
	if (pRecord==NULL)
	{
		pRecord = m_pBuffer;
	}

	ListColInfo *pListColInfo;
	if (pRecord==NULL)
		return  FALSE;

	if ((pListColInfo=FindColInfo(dwDataID))==NULL)
		return FALSE;

	CString strNumber = szDataItem;
	strNumber.Remove(_T(','));
	memset(pRecord+pListColInfo->m_wOffset+2, 0, pListColInfo->m_wDataLen);
	switch(pListColInfo->m_wDataType & FDT_MASK)
	{
	case FDT_STRING:
		{
			strncpy(pRecord+pListColInfo->m_wOffset+2, szDataItem, pListColInfo->m_wDataLen-1);
			break;
		}
		
	case FDT_DOUBLE:
		{
			double d = atof(strNumber);
			*(double *)(pRecord+pListColInfo->m_wOffset+2) = d;
			break;
		}

	case FDT_DWORD:
		{
			long l = atol(strNumber);
			*(long *)(pRecord+pListColInfo->m_wOffset+2) = l;
			break;
		}

	default:
		ASSERT(FALSE);
	}
	return TRUE;
}

BOOL CTableFile::SetDataItem(const TCHAR* pszField, const char *szDataItem, char *p)
{
	DWORD dwID = GetIDFromAlias(pszField);
	return SetDataItem(dwID, szDataItem, p);
}
BOOL CTableFile::SetDataItem(const TCHAR* pszField, long l, char *p)
{
	DWORD dwID = GetIDFromAlias(pszField);
	return SetDataItem(dwID, l, p);
}
BOOL CTableFile::SetDataItem(const TCHAR* pszField, double d, char *p)
{
	DWORD dwID = GetIDFromAlias(pszField);
	return SetDataItem(dwID, d, p);
}
BOOL CTableFile::SetDataItem(DWORD dwDataID, long l, char *pRecord)
{
	if (pRecord==NULL)
	{
		pRecord = m_pBuffer;
	}

	ListColInfo *pListColInfo;
	if (pRecord==NULL)
		return  FALSE;

	if ((pListColInfo=FindColInfo(dwDataID))==NULL)
		return FALSE;

	memset(pRecord+pListColInfo->m_wOffset+2, 0, pListColInfo->m_wDataLen);
	ASSERT((pListColInfo->m_wDataType & FDT_MASK)==FDT_DWORD);
	*(long *)(pRecord+pListColInfo->m_wOffset+2) = l;

	return TRUE;
}

BOOL CTableFile::SetDataItem(DWORD dwDataID, double d, char *pRecord)
{
	if (pRecord == NULL)
		pRecord = m_pBuffer;

	ListColInfo *pListColInfo;
	if (pRecord==NULL)
		return  FALSE;

	if ((pListColInfo=FindColInfo(dwDataID))==NULL)
		return FALSE;

	memset(pRecord+pListColInfo->m_wOffset+2, 0, pListColInfo->m_wDataLen);
	ASSERT((pListColInfo->m_wDataType & FDT_MASK)==FDT_DOUBLE);
	*(double *)(pRecord+pListColInfo->m_wOffset+2) = d;

	return TRUE;
}

/*
BOOL CTableFile::AddNew()
{
	ASSERT(m_nOption==FTBL_WITHDATA);

	m_pRecord = AllocRecord();
	if (m_pRecord)
	{
		m_aryRecord.Add(m_pRecord);
		m_tableHead.m_dwRowCount++;
		return TRUE;
	}
	else
		return FALSE;
}

*/
BOOL CTableFile::Append(char* pszRecord, BOOL bForceUpdate/* = FALSE */)
{
	if(pszRecord == NULL)
		return FALSE;

	char* pTemp = m_pBuffer;
		
	m_pBuffer = pszRecord;
	BOOL bRet = Append(bForceUpdate);

	m_pBuffer = pTemp;
	
	return bRet;
}

BOOL CTableFile::Append(BOOL bForceUpdate)
{
	ASSERT(m_nOption==FTBL_WITHDATA);

	unsigned long lMesgSignature;

	if (m_bHasKey)
	{
		lMesgSignature = GenSign(m_pBuffer+2, m_tableHead.m_wRecordLen);
		char* pExsist = CheckSign(lMesgSignature);
		if (pExsist)
		{
			if(!bForceUpdate)
				return FALSE;
			else
			{
				memcpy(pExsist+2, m_pBuffer+2,m_tableHead.m_wRecordLen);	
				long lCount = m_aryRecord.GetSize();

				char *p;
				for (long j = 0; j < lCount; j++)
				{
					p = (char *)m_aryRecord[j];
					if(p == pExsist)
					{
						SetPostion(j);
						break;
					}
						
				}
				return TRUE;
			}
		}
	}

	m_pRecord = AllocRecord();
	if (m_pRecord)
	{
		memcpy(m_pRecord+2, m_pBuffer+2, m_tableHead.m_wRecordLen);
		memcpy(m_pRecord+m_tableHead.m_wRecordLen+4, &lMesgSignature, 4);
		m_pos = m_aryRecord.Add(m_pRecord);
		m_tableHead.m_dwRowCount++;
		return TRUE;
	}
	
//	SetError(IDS_LC_ERR_NEWMEM);
	return FALSE;
}

char *CTableFile::AllocRecord()
{
	// 保证已经读入表结构
	ASSERT(m_tableHead.m_dwVersion>0);
	ASSERT(m_tableHead.m_wRecordLen!=0);

	char *pRecord = new char [m_tableHead.m_wRecordLen+8];

	if (pRecord==NULL)
		return NULL;

	ClearRecord(pRecord);

	return pRecord;
}

extern unsigned long GetMessageAuth(void* pBuffer, long lLength);

unsigned long CTableFile::GenSign(char *pRecord, int nSize)
{
	char *p;
	p = (char *)_alloca(nSize);
	if (p==NULL)
		return 0;

	ListColInfo *pCol = m_pListColInfo;
	int nCol = m_tableHead.m_dwColCount;

	ASSERT(pCol); 
	ASSERT(nCol>0);

	memset(p, 0, nSize);
	for (int i=0; i < nCol; i++, pCol++)
	{
		if (pCol->m_wDataType & FDT_KEY)
			memcpy(p+pCol->m_wOffset, pRecord+pCol->m_wOffset, pCol->m_wDataLen);
	}
	return GetMessageAuth(p, nSize);
}

unsigned long CTableFile::GenSign(char *pRecord, int nSize, ListColInfo *pCol)
{
	char *p;
	p = (char *)_alloca(nSize);
	if (p==NULL)
		return 0;
	
	int nCol = m_tableHead.m_dwColCount;
	
	ASSERT(pCol); 
	ASSERT(nCol>0);
	
	memset(p, 0, nSize);
	for (int i=0; i < nCol; i++, pCol++)
	{
		if(pCol->m_szAlias[0] == '\r')
			continue;

		memcpy(p+pCol->m_wOffset, pRecord+pCol->m_wOffset, pCol->m_wDataLen);
	}
	
	return GetMessageAuth(p, nSize);
}

void  CTableFile::CheckMemory()
{
	ASSERT(m_tableHead.m_dwVersion>0);
	ASSERT(m_tableHead.m_wRecordLen!=0);

	char *p;
	for( long  i = 0; i < m_aryRecord.GetSize(); i++)
	{
		p = (char *) m_aryRecord[i];
		if (p)
		{
			ASSERT(*p==0xcc);
			ASSERT(*(p+m_tableHead.m_wRecordLen+2)==0xcc);
			ASSERT(*(p+m_tableHead.m_wRecordLen+3)==0xcc);
		}
	}
}

BOOL CTableFile::MoveFirst()
{
	if(m_tableHead.m_dwRowCount <= 0)
		return FALSE;

	m_pos = -1;
	return (MoveNext());
}


BOOL CTableFile::MoveNext()
{
	ASSERT(m_pBuffer);  // 缓冲必须先分配
	if (m_pBuffer==NULL)
		return FALSE;

	char *p;
	
	for( m_pos++; m_pos < m_aryRecord.GetSize(); m_pos++)
	{
		p = (char *) m_aryRecord[m_pos];
		if (p)
		{
			if (*(p+1)==0)
			{
				m_pRecord = p;
				memcpy(m_pBuffer, m_pRecord, m_tableHead.m_wRecordLen+4);
				return TRUE;
			}
		}
	}
	if(m_pos >= m_aryRecord.GetSize())
		m_pos = m_aryRecord.GetSize() -1;

	m_pRecord = NULL;
	return FALSE;
}

BOOL CTableFile::MovePrev()
{
	//func not finished
	ASSERT(FALSE);
	return FALSE;


	ASSERT(m_pBuffer);  // 缓冲必须先分配
	if (m_pBuffer==NULL)
		return FALSE;

	char *p;
	
	for( m_pos--; m_pos >= 0; m_pos--)
	{
		p = (char *) m_aryRecord[m_pos];
		if (p)
		{
			if (*(p+1)==0)
			{
				m_pRecord = p;
				memcpy(m_pBuffer, m_pRecord, m_tableHead.m_wRecordLen+4);
				return TRUE;
			}
		}
	}
	if(m_pos < 0)
		m_pos = 0;

	m_pRecord = NULL;
	return FALSE;	
}

BOOL CTableFile::MoveToNotDeleted(int nIndex)
{
	//not tested
//	ASSERT(FALSE);

	if(nIndex < 0 || nIndex >= GetCount())
	{
		return FALSE;
	}
	else
	{
		int nCountNotDeleted = 0;
		int nSumCount = m_aryRecord.GetSize();
		int i = 0;
		for(i = 0; i < nSumCount; i++)
		{
			char* p = (char *) m_aryRecord[i];
			if(p == NULL)
				return FALSE;

			if(*(p+1) == 1)
				continue;
			
			if(nCountNotDeleted == nIndex)
				break;

			nCountNotDeleted++;
		}
		if(i < nSumCount)
			SetPostion(i);
		return TRUE;
	}
}

BOOL CTableFile::Delete()
{
	if (m_pRecord)
	{
		*(m_pRecord+1)=1;
		m_tableHead.m_dwRowCount--;
		ASSERT(m_tableHead.m_dwRowCount>=0);
		return TRUE;
	}
	return FALSE;
}

BOOL CTableFile::IsDelete()
{
	if(m_pRecord)
	{
		if(*(m_pRecord + 1) == 1)
			return TRUE;		
	}
	return FALSE;
}

BOOL CTableFile::Update()
{
	ASSERT(m_pBuffer && m_pRecord);  // 缓冲必须先分配
	if (m_pBuffer && m_pRecord)
	{
		if (m_bHasKey)
		{
			unsigned long  lMesgSignature;
			lMesgSignature = GenSign(m_pBuffer+2, m_tableHead.m_wRecordLen);
			char *pSameSign = CheckSign(lMesgSignature);

			if (pSameSign && pSameSign != m_pRecord)
			{
//				SetError(IDS_LC_ERR_KEYDUP);
				return FALSE;
			}

			memcpy(m_pRecord+m_tableHead.m_wRecordLen+4, &lMesgSignature, 4);

		}

		memcpy(m_pRecord+2, m_pBuffer+2, m_tableHead.m_wRecordLen);
		return TRUE;
	}
	else
		return FALSE;
}

DWORD CTableFile::WriteToBufZip(DWORD& dwRetSize, char *szBuf, DWORD dwSize, const char* szPwd)
{
	char* pTmpBuf;
	ASSERT(szBuf!=NULL);
	ASSERT(sizeof(m_tableHead)< m_tableHead.m_wHeadSize);
	
	pTmpBuf = new char [dwSize];
	if (pTmpBuf == NULL)
		return  IDS_LC_ERR_NEWMEM;

	if (m_cCrypted)
	{
		ASSERT(dwSize % 8 == 0); 
		if (szPwd == NULL)
			return  IDS_LC_ERR_PWD_EMPTY;
	}

	m_tableHead.m_wHeadSize = GetHeadSize();

	char *pRecord;
	char *pBaseRecord = pTmpBuf + GetHeadSize() 
		                +m_tableHead.m_dwColCount*sizeof(ListColInfo);

	DWORD dwOffset = 0;
	DWORD dwRowCount = 0;
	for (long i=0; i < m_aryRecord.GetSize(); i++)
	{
		pRecord = (char *)m_aryRecord[i];
		if (pRecord == NULL)
			continue;
		if (*(pRecord+1) == 1)
			continue;

		ASSERT(dwOffset+m_tableHead.m_wRecordLen+GetHeadSize() < dwSize);

		memcpy(pBaseRecord+dwOffset, pRecord+2, m_tableHead.m_wRecordLen);
		dwOffset += m_tableHead.m_wRecordLen;
		dwRowCount++;
	}

	// 记录个数需要和表头中个数一样
	ASSERT(dwRowCount == m_tableHead.m_dwRowCount);
    //m_tableHead.m_dwRowCount = dwRowCount;
	m_tableHead.m_dwVersion = FDT1_VERSION;
	strcpy(m_tableHead.m_szFlag, FTABLE_FLAG);

	m_tableHead.m_cCrypted = m_cCrypted;


	memcpy(pTmpBuf, &m_tableHead, sizeof(m_tableHead));
	memcpy(pTmpBuf+GetHeadSize(), m_pListColInfo, 
		        m_tableHead.m_dwColCount*sizeof(ListColInfo));

	char* pZip;
	dwRetSize = Zipup(pTmpBuf, dwSize, &pZip);
	
	ASSERT(dwRetSize <= dwSize);
// 	char* pNewZip = new char[dwRetSize];
//	memcpy(pNewZip, pZip, dwRetSize);
//	FreeMiddle(&pZip);

	if (m_cCrypted)
	{
		char szKey1[8], szKey2[8];

		if (MakePairKey(szPwd, szKey1, szKey2))
		{
			FreeMiddle(&pZip);
			delete [] pTmpBuf;
			return IDS_LC_ERR_PWD_LEN;
		}
		
		if((dwRetSize % 8) != 0)
			dwRetSize = dwRetSize / 8 * 8 + 8;
		long  nLen = dwRetSize;
		//PacketDes(pZip, szBuf, &nLen, szKey1, 1);
		//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 10:41]
		if (m_bCryptedByGM)
		{
			PacketDesEx(pZip, szBuf, &nLen, szKey1, 1);
		} 
		else
		{
			PacketDes(pZip, szBuf, &nLen, szKey1, 1);
		}
		//__Add_by_lirenbo_SEC_VER_<[53402]>END
		
		ASSERT( nLen == (int) dwRetSize);
	}
	else
	{
		memcpy(szBuf, pZip, dwRetSize);
	}

	FreeMiddle(&pZip);
	delete [] pTmpBuf;

	return dwOffset;
}

DWORD CTableFile::WriteToBuf(char *szBuf, DWORD dwSize, const char* szPwd)
{
	char* pTmpBuf;
	ASSERT(szBuf!=NULL);
	ASSERT(sizeof(m_tableHead)< m_tableHead.m_wHeadSize);
	
	if (m_cCrypted)
	{
		
		ASSERT(dwSize % 8 == 0); 
		
		if (szPwd == NULL)
			return  IDS_LC_ERR_PWD_EMPTY;
		
		pTmpBuf = new char [dwSize];
		if (pTmpBuf == NULL)
			return  IDS_LC_ERR_NEWMEM;
		
	}
	else
		pTmpBuf = szBuf;
	
	m_tableHead.m_wHeadSize = GetHeadSize();
	
	char *pRecord;
	char *pBaseRecord = pTmpBuf + GetHeadSize() 
		+m_tableHead.m_dwColCount*sizeof(ListColInfo);
	
	DWORD dwOffset = 0;
	DWORD dwRowCount = 0;
	for (long i=0; i < m_aryRecord.GetSize(); i++)
	{
		pRecord = (char *)m_aryRecord[i];
		if (pRecord == NULL)
			continue;
		if (*(pRecord+1) == 1)
			continue;
		
		ASSERT(dwOffset+m_tableHead.m_wRecordLen+GetHeadSize() < dwSize);
		
		memcpy(pBaseRecord+dwOffset, pRecord+2, m_tableHead.m_wRecordLen);
		dwOffset += m_tableHead.m_wRecordLen;
		dwRowCount++;
	}
	
	// 记录个数需要和表头中个数一样
	ASSERT(dwRowCount == m_tableHead.m_dwRowCount);
    //m_tableHead.m_dwRowCount = dwRowCount;
	m_tableHead.m_dwVersion = FDT1_VERSION;
	strcpy(m_tableHead.m_szFlag, FTABLE_FLAG);
	
	m_tableHead.m_cCrypted = m_cCrypted;
	
	
	memcpy(pTmpBuf, &m_tableHead, sizeof(m_tableHead));
	memcpy(pTmpBuf+GetHeadSize(), m_pListColInfo, 
		m_tableHead.m_dwColCount*sizeof(ListColInfo));
	
	
	if (m_cCrypted)
	{
		char szKey1[8], szKey2[8];
		
		if (MakePairKey(szPwd, szKey1, szKey2))
		{
			delete [] pTmpBuf;
			return IDS_LC_ERR_PWD_LEN;
		}
		
		long  nLen = dwSize;
		//SPacket3Des(pTmpBuf, szBuf, &nLen, szKey1, szKey2, 1);
		//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-19 10:42]
		if (m_bCryptedByGM)
		{
			SPacket3DesEx(pTmpBuf, szBuf, &nLen, szKey1, szKey2, 1);
		} 
		else
		{
			SPacket3Des(pTmpBuf, szBuf, &nLen, szKey1, szKey2, 1);
		}
		//__Add_by_lirenbo_SEC_VER_<[53402]>END
		
		ASSERT( nLen == (int) dwSize);
		delete [] pTmpBuf;
		
	}
	return dwOffset;
}

DWORD CTableFile::GetBufferSize()
{
	DWORD dwSize;

	dwSize = GetHeadSize() +
		     m_tableHead.m_dwColCount*sizeof(ListColInfo) +
			 m_tableHead.m_dwRowCount*m_tableHead.m_wRecordLen;

	// 如果是加密方式，数据块的大小需要是8的倍数
	if (m_cCrypted)
	{
		if ((dwSize % 8) != 0)
			dwSize = ((dwSize - 1) / 8 + 1) * 8;
	}
	return dwSize;
}

int CTableFile::GetHeadSize()
{
	ASSERT(FDT1_HEADSIZE> sizeof(DataListHead));
	return FDT1_HEADSIZE;
}

int CTableFile::GetCount()
{
	DataListHead* pHead = GetHeadInfo();
	if(pHead == NULL)
		return 0;
	else
		return pHead->m_dwRowCount;
}

BOOL CTableFile::Create(DataListHead *pHead, ListColInfo *pList)
{
	ASSERT(pHead!=NULL);

	m_pRecord = NULL;
	memcpy(&m_tableHead, pHead, sizeof(m_tableHead));
	m_pListColInfo = new ListColInfo [m_tableHead.m_dwColCount];
	if (m_pListColInfo==NULL)
		return FALSE;

	WORD wOffset = 0;
	ListColInfo *p = m_pListColInfo;
	for (DWORD i = 0; i < m_tableHead.m_dwColCount; i++, p++, pList++)
	{
		memcpy(p, pList, sizeof(ListColInfo));

		if (pList->m_wDataType & FDT_KEY)
			m_bHasKey = TRUE;

		switch(pList->m_wDataType & FDT_MASK)
		{
		case FDT_STRING:
			break;
		case FDT_DOUBLE:
			p->m_wDataLen = 8;
			break;
		case FDT_DWORD:
			p->m_wDataLen = 4;
			break;
		default:
			ASSERT(FALSE);     // bad data type
		}

		p->m_wOffset = wOffset;
		wOffset += p->m_wDataLen;
	}

	m_tableHead.m_wRecordLen = wOffset;
	m_tableHead.m_nColStrLen = sizeof(ListColInfo);

	// 分配一条记录缓冲
	m_pBuffer = AllocRecord();
	if (m_pBuffer)
		return TRUE;
	return FALSE;
}

BOOL CTableFile::Dup(CTableFile *pTable)
{
	BOOL bRet;
	bRet = pTable->Create(this->GetHeadInfo(), this->GetListColInfo());
	if (bRet)
		pTable->m_tableHead.m_dwRowCount = 0;
	return bRet;
}

/*
void CTableFile::Close()
{
	char *p;
	for (long i = 0;i < m_aryRecord.GetSize(); i++)
	{
	  p = (char *)m_aryRecord[i];
	  if (p)
		  delete p;
	}
	m_pRecord = NULL;
}

*/
int CTableFile::Compare(char *p, char *q, ListColInfo *pCol,UINT nDec/* = 0 */)
{
	double d1, d2, d3;
	long   l1, l2;
	
	if(pCol == NULL)
		return 0;

	switch( pCol->m_wDataType & FDT_MASK)
	{
	case FDT_STRING:
		{
			CString strValue1(p+pCol->m_wOffset+2, pCol->m_wDataLen);
			CString strValue2(q+pCol->m_wOffset+2, pCol->m_wDataLen);

			//去掉结束空格的影响
			strValue2.TrimRight();
			strValue1.TrimRight();

			return  strValue1.Compare(strValue2);
//			return  memcmp(p+pCol->m_wOffset+2, q+pCol->m_wOffset+2, pCol->m_wDataLen);
		}
	case FDT_DOUBLE:
		// we should consider the decimal
		// modified by guhaiwei
		d1 = *(double *)(p+pCol->m_wOffset+2);
		d2 = *(double *)(q+pCol->m_wOffset+2);

		d3 = d1;
		if( nDec != 0 )
		{
			/*
				double dDelta = pow(10,nDec);
				d3 = (double)((long)(d1 * dDelta + 0.5));
				d3 = d3 / dDelta;
			*/
			d3 = floor(d1 * pow(10.0, nDec) + .5) / pow(10.0, nDec);
		}
		
		if (fabs(d3-d2)<0.0000001)
			return 0;
		else if ((d3-d2)>0.0000001)
			return 1;
		else
			return -1;
		break;

	case FDT_DWORD:
		l1 = *(long *)(p+pCol->m_wOffset+2);
		l2 = *(long *)(q+pCol->m_wOffset+2);
		if (l1 > l2)
			return 1;
		else if (l1==l2)
			return 0;
		else
			return -1;
		break;
	default:
		ASSERT(FALSE);
	}
	return 0;
}

void CTableFile::Sort(DWORD dwKeyID, BOOL bAscend)
{
	long lCount = m_aryRecord.GetSize();
	if(lCount == 0)
		return;

//	char *p, *q;
	ListColInfo *pColInfo;

	if ((pColInfo=FindColInfo(dwKeyID))==NULL)
		return ;

	quick(&m_aryRecord,0,lCount-1,pColInfo,bAscend);
	return;
	
/*
	long j, k, l;
	for (j = 0; j < lCount; j++)
	{
		l = j;
		p = (char *) m_aryRecord[j];
		for (k = j+1; k < lCount; k++)
		{
			q =  (char *) m_aryRecord[k];
			int nResult = Compare(p,q, pColInfo);
			if ((nResult > 0 && bAscend) || (nResult < 0 && !bAscend))
			{
				p = q;
				l = k;
			}
		}
		if (l!=j)
		{
			q = (char *)m_aryRecord[j];
			m_aryRecord[j] = m_aryRecord[l];
			m_aryRecord[l] = q;
		}
	}

	return ;*/

}

void CTableFile::quick(CPtrArray* array, int llimit, int rlimit,ListColInfo* pCol,BOOL bAscend) 
{
	void* temp;
	int left = llimit;
	int right = rlimit;
	int pivot = (left + right) / 2;	// find the median
	char* median = (char*)(*array)[pivot];
	
	do {
		BOOL bComp = Compare((char*)(*array)[left],median,pCol);
		while ( (bAscend ? bComp < 0 : bComp > 0) && left < rlimit) 
		{
			left++;
			bComp = Compare((char*)(*array)[left],median,pCol);
		}
		
		bComp = Compare(median,(char*)(*array)[right],pCol);
		while ( (bAscend ? bComp < 0 : bComp > 0) && right > llimit)
		{
			right--;
			bComp = Compare(median,(char*)(*array)[right],pCol);
		}
		
		if (left <= right) 
		{
			// swap elements
			temp = (*array)[left];
			(*array)[left] = (*array)[right];
			(*array)[right] = temp;
			left++;
			right--;
		}
		
	} while (left <= right);
	
	if (llimit < right) {
		quick(array, llimit, right, pCol,bAscend);
	}
	
	if (left < rlimit) {
		quick(array, left, rlimit, pCol,bAscend);
	}
}

// it's much slower...
// may i make it fast?
void CTableFile::Sort(DWORD dwKeyID[], int n, BOOL bAscend)
{
#ifdef _DEBUG
	// let's analys the performance
	long tmBegin = GetTickCount();
	TRACE("Time_Sort: 开始时间：%d",tmBegin);
#endif

	long lCount = m_aryRecord.GetSize();
	char *p, *q;
	ListColInfo *pColInfo, *pCol, *pFind;

	ASSERT(n>0);

	pColInfo = new ListColInfo[n];
	if (pColInfo==NULL)
		return ;

	// Column Info used for Compare..
	pCol = pColInfo;
	for (int i = 0; i < n; i++, pCol++)
	{
		if ((pFind=FindColInfo(dwKeyID[i]))==NULL)
		{
			ASSERT(0);
			delete [] pColInfo;
			return;
		}
		memcpy(pCol, pFind, sizeof(ListColInfo));
	}

//	pCol = pColInfo;
//	for(i = 0; i < n; i++ , pCol++ )
//		quick(&m_aryRecord,0,lCount-1,pCol,bAscend);


	long j, k, l;
	for (j = 0; j < lCount; j++)
	{
		l = j;
		p = (char *) m_aryRecord[j];
		for (k = j+1; k < lCount; k++)
		{
			q =  (char *) m_aryRecord[k];

			pCol=pColInfo;
			for ( i = 0; i < n; i++, pCol++)
			{
				int nResult;
				nResult = Compare(p,q, pCol);
				if ((nResult > 0 && bAscend) || (nResult < 0 && !bAscend))
				{
					p = q;
					l = k;
					break;
				}	 
				else if(nResult != 0)
					break;
			}
		}
		if (l!=j)
		{
			q = (char *)m_aryRecord[j];
			m_aryRecord[j] = m_aryRecord[l];
			m_aryRecord[l] = q;
		}
	}

	delete [] pColInfo;
	
#ifdef _DEBUG
	long tmEnd = GetTickCount();
	TRACE("Time_Sort: 结束时间：%d",tmEnd);	
	TRACE("Time_Sort: 所花时间：%d",tmEnd - tmBegin);
#endif
	return ;
}


int CHXDataFile::AddTable(CTableFile *pTable)
{
	if (NULL == pTable)
		return -1;
	else
	{
		m_listTable.AddTail(pTable);
		m_fileHead.m_nListCount++;
	}
	return m_fileHead.m_nListCount;
}


CTableFile * CHXDataFile::AllocTable()
{
	CTableFile *pTable;
	
	pTable = new CTableFile();
	if (pTable)
	{
		m_listTable.AddTail(pTable);
		m_fileHead.m_nListCount++;
	}
	return pTable;
}

int CHXDataFile::DeleteTableFile(DWORD dwTableID)
{
	BOOL bFinded = FALSE;
	POSITION pos;
	for( pos = m_listTable.GetHeadPosition(); pos != NULL; )
	{
		CTableFile *pTable = (CTableFile *) m_listTable.GetNext(pos);
		if (pTable)
		{
			if (pTable->GetTableID()==dwTableID)
			{
				pTable->DeleteAllViews();
				delete pTable;				
				m_fileHead.m_nListCount--;
				//2002.02.23 删除文件中最后一个表时,POS=0,会导致GetPrev和RemoveAt出错
				if(pos != NULL)
					m_listTable.GetPrev(pos);
				else
					pos = m_listTable.GetTailPosition();					
				bFinded = TRUE;
				break;
			}			
		}
	}
	if(bFinded)
		m_listTable.RemoveAt(pos);

	return m_listTable.GetCount();
}

//  搜索整个表，是否有关键字相同的字段
char *CTableFile::CheckSign(unsigned long lSign)
{
	long lCount = m_aryRecord.GetSize();
	char *p;


	for (long j = 0; j < lCount; j++)
	{
		p = (char *)m_aryRecord[j];
		if (p && *(p+1) != 1)
		{
			if (lSign== (*(unsigned long* )(p+m_tableHead.m_wRecordLen+4)))
				return p;
		}

	}
	return NULL;
}

void CTableFile::ClearRecord(char *pRecord)
{
	if (pRecord==NULL)
	{
		ASSERT(m_pBuffer);
		pRecord = m_pBuffer;
	}
	// 下面部分为程序增加哨兵字符，在记录前后加上0xcc，到时候能够
	// 字段检查0xcc是否被修改，如果被修该，说明程序有内存问题
	// pReocrd+1存放是该记录是否被删除标志，0未删除，1已经删除
	memset(pRecord, 0, m_tableHead.m_wRecordLen+8);
	*pRecord=(char) 0xcc;	*(pRecord+1)=(char)0x0;
	*(pRecord+m_tableHead.m_wRecordLen+2)=(char)0xcc;
	*(pRecord+m_tableHead.m_wRecordLen+3)=(char)0xcc;
	return ;	
}

void CTableFile::SetPostion(long lPos)
{
	if (lPos<0 || lPos >= m_aryRecord.GetSize())
	{	
		if(m_aryRecord.GetSize() > 0)
			ASSERT(0);  // BAD POS
		
		return ;
	}

	m_pos = lPos;
	m_pRecord = (char *) m_aryRecord[m_pos];
	memcpy(m_pBuffer, m_pRecord, m_tableHead.m_wRecordLen+8);
	return ;
}


BOOL CTableFile::Search(ListColInfo *pColInfo[], Query* pQuery, int n, char *pRecord)
{
	m_pos = -1;
	return (SearchNext(pColInfo, pQuery, n, pRecord));

}

int  CTableFile::GetRecordSize()
{
	return (m_tableHead.m_wRecordLen+8);
}


void  CTableFile::GetSearchKey(ListColInfo* pColInfo[], int& n, DWORD dwKeyID[])
{
	//如果找不到对应的列，那么跳过
	int nIndex = 0;
	for (int i=0; i < n ; i++)
	{
		pColInfo[nIndex]=FindColInfo(dwKeyID[i]);
//		ASSERT(pColInfo[i]);
		if(pColInfo[nIndex])
			nIndex++;
	}
	n = nIndex;
}

char *CTableFile::SearchNextRecord(ListColInfo *pList[], Query* pQuery, int n, char *pRecord)
{
	char *p;
	BOOL bMatch;

	for (m_pos++; m_pos < m_aryRecord.GetSize(); m_pos++)
	{
		bMatch=TRUE;
		p = (char *) m_aryRecord[m_pos];
		if ((*p==NULL) || (*(p+1)==1))
			continue;

		for (int i = 0; i < n; i++)
		{
			if(pQuery == NULL)
			{
				if (Compare(p, pRecord, pList[i])!=0)
				{
				   bMatch=FALSE;
				   break;
				}
			}
			else
			{
				if (pQuery[i].type == FTYPE_EQ && Compare(p, pRecord, pList[i],pQuery[i].m_nDec) != 0)  
				{
					bMatch=FALSE;
					break;
				}
				// ---
				else if(pQuery[i].type == FTYPE_LG && Compare(p, pRecord, pList[i],pQuery[i].m_nDec) <= 0) 
				{
					bMatch=FALSE;
					break;
				}
				else if(pQuery[i].type == FTYPE_LE && Compare(p, pRecord, pList[i],pQuery[i].m_nDec) < 0) 
				{
					bMatch=FALSE;
					break;
				}
				else if(pQuery[i].type == FTYPE_SM && Compare(p, pRecord, pList[i],pQuery[i].m_nDec) >= 0) 
				{
					bMatch=FALSE;
					break;
				}
				else if(pQuery[i].type == FTYPE_SE && Compare(p, pRecord, pList[i],pQuery[i].m_nDec) > 0) 
				{
					bMatch=FALSE;
					break;
				}
				else if(pQuery[i].type == FTYPE_NE && Compare(p, pRecord, pList[i],pQuery[i].m_nDec) == 0)
				{
					bMatch = FALSE;
					break;
				}
				// type: Contain.
				else if(pQuery[i].type == FTYPE_CN)
				{
					ListColInfo* pCol = pList[i];
					if((pCol->m_wDataType & FDT_MASK) == FDT_STRING)
					{
						CString strValue1(p+pCol->m_wOffset+2, pCol->m_wDataLen);
						CString strValue2(pRecord+pCol->m_wOffset+2, pCol->m_wDataLen);
						
						strValue2.TrimRight();
						strValue1.TrimRight();
						
						if(strValue1.Find(strValue2) == -1)
						{
							bMatch = FALSE;
							break;
						}
					}				
					else 
						ASSERT(FALSE); // plz check your FILTER_TYPE for string.
				}
			}
		}	
		if (bMatch)
			return p;
	}
	if(m_pos >= m_aryRecord.GetSize())
		m_pos = m_aryRecord.GetSize() - 1;
	
	return NULL;
}

BOOL CTableFile::SearchNext(ListColInfo *pColInfo[], Query* pQuery, int n, char *pRecord)
{
	char *p;

	if ((p=SearchNextRecord(pColInfo, pQuery, n, pRecord))!=NULL)
	{
		memcpy(m_pBuffer, p, m_tableHead.m_wRecordLen+4);
		m_pRecord = p;
		return TRUE;
	}
	return FALSE;
}

DWORD CTableFile::GetItemSign()
{	
	if (m_pRecord==NULL)
		return  0;

	DWORD d = *(DWORD *)(m_pRecord+m_tableHead.m_wRecordLen+4);
	return d;
}

BOOL CTableFile::FindSign(DWORD dwSign)
{	
	long lCount = m_aryRecord.GetSize();
	if(lCount == 0)
		return FALSE;

	char* p = NULL;
	long lPos = GetPostion();
	if(lPos < 0)	//if pos == 0xffff, it will cost too much system resource and is useless
		lPos = 0;
	SetPostion(lPos);
	for(long i = lPos; i < lCount; i++)
	{
		p = (char *)m_aryRecord[i];		
		if (p)
		{
			if (dwSign== (*(unsigned long* )(p+m_tableHead.m_wRecordLen+4))
				&& *(p+1) !=1)
			{
				SetPostion(i);
				return TRUE;
			}
		}		
	}

	for(i = lPos; i >= 0; i--)
	{
		p = (char *)m_aryRecord[i];		
		if (p)
		{
			if (dwSign== (*(unsigned long* )(p+m_tableHead.m_wRecordLen+4))
				&& *(p+1) !=1)
			{
				SetPostion(i);
				return TRUE;
			}
		}
	}
	
	return FALSE;
}

CTableFile *CTableFile::CreateView(ListColInfo *pColInfo[], Query* pQuery, int n, char *pRecord)
{
	CTableFile *pTableView = new CTableFile(FTBL_NODATA);

	if (!pTableView)
		return NULL;

	if (!Dup(pTableView))
	{
		delete pTableView;
		return NULL;
	}

	char* p;
	long i = 0;
	m_pos = -1;
	while ((p=SearchNextRecord(pColInfo, pQuery, n, pRecord))!=NULL)
	{
		pTableView->m_aryRecord.Add(p);
		pTableView->GetHeadInfo()->m_dwRowCount++;
	}
	m_listView.AddTail(pTableView);
	return pTableView;
}

BOOL CTableFile::DeleteView( CTableFile* pTableView )
{
	POSITION  pos1, pos2;
	for( pos1 = m_listView.GetHeadPosition(); ( pos2 = pos1 ) != NULL; )
	{
	   if( (CTableFile*) m_listView.GetNext( pos1 ) == pTableView )
	   {
		   m_listView.RemoveAt( pos2 );
		   delete pTableView;
		   return TRUE;
	   }
	}

	return FALSE;
}

long CTableFile::GetSumItems()
{
	return m_aryRecord.GetSize();
}

BOOL CTableFile::MultiSearch(Query *pQuery, int nCount, BOOL bNext)
{
	if(pQuery == NULL || nCount == 0)
		return FALSE;

	char* pRecord = NULL;
	pRecord = new char[GetRecordSize()];
	if(pRecord == NULL)
		return FALSE;
	
	ListColInfo** pList = (ListColInfo **)new DWORD[nCount];
	DWORD*	dwKey = new DWORD[nCount];

	for(int i = 0;i < nCount; i++)
		dwKey[i] = pQuery[i].m_dwColID;

	GetSearchKey(pList, nCount, dwKey);
	for(i = 0;i < nCount; i++)
	{
		if((pQuery[i].m_dwMask & FDT_MASK) == FDT_DWORD)
			SetDataItem(pQuery[i].m_dwColID, (long)pQuery[i].m_dwLongData, pRecord);
		else if((pQuery[i].m_dwMask & FDT_MASK) == FDT_DOUBLE)
			SetDataItem(pQuery[i].m_dwColID, pQuery[i].m_fDoubleData, pRecord);
		else if((pQuery[i].m_dwMask & FDT_MASK) == FDT_STRING)
			SetDataItem(pQuery[i].m_dwColID, pQuery[i].m_strStringData, pRecord);
	}

	BOOL bResult = FALSE;
	if(bNext)
		bResult = SearchNext(pList, pQuery, nCount, pRecord);
	else
		bResult = Search(pList, pQuery, nCount, pRecord);

	delete pRecord;
	delete []pList;
	delete dwKey;
	
	return bResult;		
}

//注意在返回的CTableFile使用完之后，必须调用那个DeleteView函数
CTableFile* CTableFile::FilterTable(Query *pQuery, int nCount)
{
	if(pQuery == NULL || nCount == 0)
		return NULL;

	char* pRecord = NULL;
	pRecord = new char[GetRecordSize()];
	if(pRecord == NULL)
		return NULL;
	
	ListColInfo** pList = (ListColInfo **)new DWORD[nCount];
	DWORD*	dwKey = new DWORD[nCount];

	for(int i = 0;i < nCount; i++)
	{
		dwKey[i] = pQuery[i].m_dwColID;
		if(FindColInfo(dwKey[i]) == NULL)
		{
			return NULL;
		}
	}

	GetSearchKey(pList, nCount, dwKey);
	for(i = 0;i < nCount; i++)
	{
		if((pQuery[i].m_dwMask & FDT_MASK) == FDT_DWORD)
			SetDataItem(pQuery[i].m_dwColID, (long)pQuery[i].m_dwLongData, pRecord);
		else if((pQuery[i].m_dwMask & FDT_MASK) == FDT_DOUBLE)
			SetDataItem(pQuery[i].m_dwColID, pQuery[i].m_fDoubleData, pRecord);
		else if((pQuery[i].m_dwMask & FDT_MASK) == FDT_STRING)
			SetDataItem(pQuery[i].m_dwColID, pQuery[i].m_strStringData, pRecord);
	}

	CTableFile *pTableView = CreateView(pList, pQuery, nCount, pRecord);
	
	delete []pRecord;
	delete []pList;
	delete []dwKey;

	if(pTableView != NULL)
		MoveFirst();
	
	return pTableView;	
	/*
	if (!pTableView)
		return NULL;
	
	if (!Dup(pTableView))
	{
		delete pTableView;
		return NULL;
	}
	
	int m_pos = -1;
	char *p;
	BOOL bMatch;
	
	for (m_pos++; m_pos < m_aryRecord.GetSize(); m_pos++)
	{
		bMatch=TRUE;
		p = (char *) m_aryRecord[m_pos];
		if ((*p==NULL) || (*(p+1)==1))
			continue;
		
		for (int i = 0; i < nCount; i++)
		{
			// Compare: 如果>,返回1；
			// ＝，返回0
			// < , 返回－1

			// this is the default, the default type is FTYPE_EQ, 
			// and the default m_nDec is 0.
			if (pQuery[i].type == FTYPE_EQ && Compare(p, pRecord, pList[i],pQuery[i].m_nDec) != 0)  
			{
				bMatch=FALSE;
				break;
			}
			// ---
			else if(pQuery[i].type == FTYPE_LG && Compare(p, pRecord, pList[i],pQuery[i].m_nDec) <= 0) 
			{
				bMatch=FALSE;
				break;
			}
			else if(pQuery[i].type == FTYPE_LE && Compare(p, pRecord, pList[i],pQuery[i].m_nDec) < 0) 
			{
				bMatch=FALSE;
				break;
			}
			else if(pQuery[i].type == FTYPE_SM && Compare(p, pRecord, pList[i],pQuery[i].m_nDec) >= 0) 
			{
				bMatch=FALSE;
				break;
			}
			else if(pQuery[i].type == FTYPE_SE && Compare(p, pRecord, pList[i],pQuery[i].m_nDec) > 0) 
			{
				bMatch=FALSE;
				break;
			}
			else if(pQuery[i].type == FTYPE_NE && Compare(p, pRecord, pList[i],pQuery[i].m_nDec) == 0)
			{
				bMatch = FALSE;
				break;
			}
			// type: Contain.
			else if(pQuery[i].type == FTYPE_CN)
			{
				ListColInfo* pCol = pList[i];
				if((pCol->m_wDataType & FDT_MASK) == FDT_STRING)
				{
					CString strValue1(p+pCol->m_wOffset+2, pCol->m_wDataLen);
					CString strValue2(pRecord+pCol->m_wOffset+2, pCol->m_wDataLen);
					
					strValue2.TrimRight();
					strValue1.TrimRight();
					
					if(strValue1.Find(strValue2) == -1)
					{
						bMatch = FALSE;
						break;
					}
				}
				else 
					ASSERT(FALSE); // plz check your FILTER_TYPE for string.
			}
		}
		if (bMatch)
		{
			pTableView->m_aryRecord.Add(p);
			pTableView->GetHeadInfo()->m_dwRowCount++;
		}
	}

	if(m_pos >= m_aryRecord.GetSize())
		m_pos = m_aryRecord.GetSize() - 1;

	m_listView.AddTail(pTableView);
	
	delete pRecord;
	delete []pList;
	delete dwKey;
	
	if(pTableView != NULL)
		MoveFirst();
	
	return pTableView;		
	*/
}

BOOL CTableFile::DeleteAllViews()
{
	POSITION  pos1, pos2;
	for( pos1 = m_listView.GetHeadPosition(); ( pos2 = pos1 ) != NULL; )
	{
		CTableFile* pTableView = (CTableFile*) m_listView.GetNext( pos1 );
	   if( pTableView != NULL )
	   {
		   m_listView.RemoveAt( pos2 );
		   delete pTableView;
	   }
	   else
	   {
			ASSERT(FALSE);
			return FALSE;
	   }
	}

	return TRUE;
}

BOOL CTableFile::IsValid()
{
	return (memcmp(m_tableHead.m_szFlag, FTABLE_FLAG, 5) == 0);
}

//从pTable中拷贝或者更新表记录
BOOL CTableFile::AddTable(CTableFile *pSource)
{
	if(!this->IsValid() || !pSource->IsValid())
		return FALSE;
	if(this->GetTableID() != pSource->GetTableID())
		return FALSE;
	if(this->GetHeadInfo()->m_dwColCount != pSource->GetHeadInfo()->m_dwColCount)
		return FALSE;

	BOOL bOK = pSource->MoveFirst();
	int nAdd = 0;
	while(bOK)
	{
#ifdef _DEBUG
		DWORD dwSign = pSource->GetItemSign();
		if(this->GetCount() > 0)
		{
			this->MoveFirst();
			if(this->FindSign(dwSign))
			{
				TRACE("CTableFile: same record found. Update it. ");
			}
		}
#endif
		char* pRecord = pSource->GetRecord();
		if(!this->Append(pRecord, TRUE))
		{
			ASSERT(FALSE);
			for(int i = 0; i < nAdd; i++)//删除已经增加了的记录
			{
				int nCount = this->GetCount();
				ASSERT(FALSE);
			}
			return FALSE;
		}
		else
		{
			nAdd++;
		}
		
		bOK = pSource->MoveNext();
	}

	return TRUE;
}

int CTableFile::CopyTable(CTableFile* pSource)
{
	if(pSource == NULL)
		return -1;
	
	int nCopyCount = 0;
	int nSCol = pSource->GetHeadInfo()->m_dwColCount;
	BOOL bOK = pSource->MoveFirst();
	while(bOK)
	{
		ClearRecord();
		ListColInfo* pInfo = NULL;
		for(int i = 0;i < nSCol; i++)
		{
			pInfo = pSource->GetColInfo(i);
			ListColInfo* pInfo2 = FindColInfo(pInfo->m_dwColID);
			if(pInfo2 == NULL)
				continue;
			
			CString strData;
			long	lData = 0;
			double  fData = 0.0f;
			pSource->GetDataItem(pInfo->m_dwColID, strData);
			
			if((pInfo2->m_wDataType & FDT_MASK) == FDT_DWORD)
			{
				lData = _atol(strData);
				SetDataItem(pInfo2->m_dwColID, lData);
			}
			else if((pInfo2->m_wDataType & FDT_MASK) == FDT_DOUBLE)
			{
				fData = _atof(strData);
				SetDataItem(pInfo2->m_dwColID, fData);
			}
			else if((pInfo2->m_wDataType & FDT_MASK) == FDT_STRING)
			{
				SetDataItem(pInfo2->m_dwColID, strData);
			}
		}
		
		
		if(Append(TRUE))
			nCopyCount++;
		
		bOK = pSource->MoveNext();
	}
	return nCopyCount;
}

CTableFile& CTableFile::operator =(CTableFile& otherTable)
{
#ifdef _DEBUG
	DWORD dwBegin = GetTickCount();
#endif
	
	Empty();

	memcpy(&m_tableHead, &otherTable.m_tableHead, sizeof(m_tableHead));
	m_pListColInfo = new ListColInfo[m_tableHead.m_dwColCount];
	memcpy((char *)m_pListColInfo, (char *)otherTable.m_pListColInfo, 
			m_tableHead.m_dwColCount * sizeof(ListColInfo));

	m_nOption = FTBL_WITHDATA;
	m_cCrypted = otherTable.m_cCrypted;
	m_bHasKey  = otherTable.m_bHasKey;
	m_pos	   = otherTable.m_pos;
	m_pBuffer  = AllocRecord();

	char* pRecord = NULL;
	BOOL bOK = otherTable.MoveFirst();
	while(bOK)
	{
		pRecord = AllocRecord();

		ASSERT(pRecord);
		if(pRecord)
		{
			memcpy(pRecord, otherTable.GetRecord(), m_tableHead.m_wRecordLen + 8);
			m_aryRecord.Add(pRecord);
		}
		bOK = otherTable.MoveNext();
	}
	
	if(m_pos >= 0 && m_pos < m_aryRecord.GetSize())
		m_pRecord = (char *)m_aryRecord[m_pos];
	else
		SetPostion(0);
#ifdef _DEBUG
	TRACE(_T("Copy Table! Col = %d, RowLen = %d, Rows = %d, Time = %d.\n"),
			m_tableHead.m_dwColCount, m_tableHead.m_wRecordLen, m_tableHead.m_dwRowCount,
			GetTickCount() - dwBegin);
#endif
	return *this;
}

char* CTableFile::GetRecord()
{
	return m_pRecord;
}


BOOL CTableFile::DeleteAllRecords()
{
	int nCount = GetCount();
	while(nCount > 0)
	{
		if(!MoveFirst())
		{
			TRACE("tablefile headinfo wrong!\n");
			ASSERT(FALSE);
			return FALSE;
		}
		if(!Delete())
		{
			ASSERT(FALSE);
			return FALSE;
		}
		nCount = GetCount();
	}

	return (GetCount() == 0);
}

BOOL CHXDataFile::IsFileOpened()
{
	return (m_nStatus == DATAFILE_OPEN);
}

BOOL CHXDataFile::WriteNewFile(const char *szFile, const char *szPwd)
{
	CFile file;
	if(file.Open(szFile, CFile::modeRead))
	{
		file.Close();
		ASSERT(FALSE);
		return FALSE;
	}

	m_nStatus = DATAFILE_OPEN;
	BOOL bRet = WriteToFile(szFile, szPwd);
	if(!bRet)
	{
		m_nStatus = DATAFILE_CLOSE;
	}

	return bRet;
}

CString CTableFile::QueryData(const DWORD dwIDIn, const TCHAR* strValueIn, const DWORD dwIDOut)
{
	CString strValueOut;
	
	Query query[5];
	query[0].m_dwColID = dwIDIn;
	query[0].m_dwMask  = FDT_STRING;
	query[0].m_strStringData = strValueIn;
	if(MultiSearch(query, 1))
	{
		GetDataItem(dwIDOut, strValueOut);
	}
	
	return strValueOut;
}

CString CTableFile::QueryData(const TCHAR* strAliasIn, 
							  const TCHAR* strValueIn, 
							  const TCHAR* strAliasOut)
{
	CString strValueOut;

	Query query[5];
	query[0].m_dwColID = GetIDFromAlias(strAliasIn);
	query[0].m_dwMask  = FDT_STRING;
	query[0].m_strStringData = strValueIn;
	if(MultiSearch(query, 1))
	{
		GetDataItem(strAliasOut, strValueOut);
	}

	return strValueOut;
}

BOOL CHXDataFile::SaveQueryData(CHXDataFile *pQueryDataFile, TCHAR *pszName)
{
	CString strUnique("AFX_DATAFILE_H__DAEADC1E_2D80_4A54_89C7_36D99B06E1A0__INCLUDED_20030114_1007");
	DWORD dwUniqueID = GetMessageAuth(strUnique.GetBuffer(0), strUnique.GetLength());

	CTableFile* pIndexTable = GetTable(dwUniqueID);
	if(pIndexTable == NULL)
	{
		ListColInfo list[] = {
			{100,	"新ID",		FDT_DWORD | FDT_KEY,	0,	0},
			{200,	"原ID",	FDT_DWORD | FDT_KEY,	0,	0},
		};
		memcpy(list[0].m_szAlias, list[0].m_szColName, 10);
		memcpy(list[1].m_szAlias, list[1].m_szColName, 10);
		DataListHead head =	{
			FTABLE_FLAG, dwUniqueID, FDT1_VERSION, sizeof(DataListHead)+sizeof(list), 0, 2, 0
		};
		pIndexTable = new CTableFile();			//表ID对应表，用于保存pQueryDataFile中的表ID
		pIndexTable->Create(&head, list);
		AddTable(pIndexTable);
	}

	CString strName;
	int nIndex = 0;
	CTableFile* pTable = pQueryDataFile->GetFirstTable();
	while(pTable != NULL)
	{
		strName.Format("%s_%d", pszName, nIndex);
		DWORD dwNewID = GetMessageAuth(strName.GetBuffer(0), strName.GetLength());

		CTableFile* pTemp = GetTable(dwNewID);
		if(pTemp != NULL)
		{
			DeleteTableFile(dwNewID);
		}

		pTemp = AllocTable();
		pTable->Dup(pTemp);
		pTemp->AddTable(pTable);
		pTemp->GetHeadInfo()->m_dwTableID = dwNewID;
		
		pIndexTable->ClearRecord();
		pIndexTable->SetDataItem("原ID", (long)pTable->GetHeadInfo()->m_dwTableID);
		pIndexTable->SetDataItem("新ID", (long)pTemp->GetHeadInfo()->m_dwTableID);
		pIndexTable->Append(TRUE);
		
		pTable = pQueryDataFile->GetNextTable(pTable);
		nIndex++;
	}

	return TRUE;
}

BOOL CHXDataFile::GetQueryData(CHXDataFile *pQueryDataFile, TCHAR *pszName)
{
	CString strUnique("AFX_DATAFILE_H__DAEADC1E_2D80_4A54_89C7_36D99B06E1A0__INCLUDED_20030114_1007");
	DWORD dwUniqueID = GetMessageAuth(strUnique.GetBuffer(0), strUnique.GetLength());
	
	CTableFile* pIndexTable = GetTable(dwUniqueID);
	if(pIndexTable == NULL)
	{
		return FALSE;
	}
	
	for(int i = 0; i < 100; i++)
	{
		CString strName;
		strName.Format("%s_%d", pszName, i);
		DWORD dwNewID = GetMessageAuth(strName.GetBuffer(0), strName.GetLength());
		CTableFile* pTemp = GetTable(dwNewID);
		if(pTemp != NULL)
		{
			CString strValue;
			strValue.Format("%u", dwNewID);
			DWORD dwOriginID = atol(pIndexTable->QueryData("新ID", strValue, "原ID"));
			if(dwOriginID != 0)
			{
				if(pQueryDataFile->GetTable(dwOriginID) != NULL)
				{
					pQueryDataFile->DeleteTableFile(dwOriginID);
				}
				
				CTableFile* pAdd = pQueryDataFile->AllocTable();
				pTemp->Dup(pAdd);
				pAdd->AddTable(pTemp);
				pAdd->GetHeadInfo()->m_dwTableID = dwOriginID;
			}
		}
	}

	if(pQueryDataFile->GetTableCount() > 0)
		return TRUE;
	else
		return FALSE;
}

CTableFile* CHXDataFile::GetFirstTable()
{
	POSITION pos;
	for( pos = m_listTable.GetHeadPosition(); pos != NULL; )
	{
		CTableFile *pTable = (CTableFile *) m_listTable.GetNext(pos);
		if (pTable != NULL)
		{
			return pTable;
		}
	}
	return NULL;
}

CTableFile* CHXDataFile::GetNextTable(CTableFile *pTable)
{
	POSITION pos;
	for( pos = m_listTable.GetHeadPosition(); pos != NULL; )
	{
		CTableFile *pTemp = (CTableFile *) m_listTable.GetNext(pos);
		if (pTable)
		{
			if (pTemp->GetTableID()==pTable->GetTableID())
			{
				if(pos != NULL) 
				{
					pTemp = (CTableFile *) m_listTable.GetNext(pos);
					return pTemp;
				}
			}
		}
	}
	return NULL;
}

int CHXDataFile::GetTableCount()
{
	return m_listTable.GetCount();
}

//怎么防止新加COL的COLID和原有COL的COLID重复？
//当表的记录条数比较多的时候，这个函数很费资源。慎用。
BOOL CTableFile::InsertColumn(ListColInfo* pColInfo, int nCount)
{
	CTableFile* pTemp = new CTableFile();
	if(pTemp == NULL)
	{
		return FALSE;
	}

	for(int i = 0; i < nCount; i++)
	{
		if(FindColInfo(pColInfo[i].m_dwColID) != NULL)
		{
			ASSERT(FALSE);
			TRACE("\nsame col id found while InsertColumn 增加列时发现ID相同的列\n");
			return FALSE;
		}
	}
	
	ListColInfo* pNewInfo = new ListColInfo[GetHeadInfo()->m_dwColCount + nCount];
	memcpy(pNewInfo, m_pListColInfo, sizeof(ListColInfo)*GetHeadInfo()->m_dwColCount);
	memcpy(pNewInfo + GetHeadInfo()->m_dwColCount, pColInfo, sizeof(ListColInfo)*nCount);
	DataListHead head;
	memcpy(&head, GetHeadInfo(), sizeof(DataListHead));
	head.m_dwColCount += nCount;
	head.m_wHeadSize  = sizeof(DataListHead) + sizeof(ListColInfo)*head.m_dwColCount;
	head.m_dwRowCount = 0;
	head.m_wRecordLen = 0;
	for(DWORD j = 0; j < head.m_dwColCount; j++)
	{
		head.m_wRecordLen += pNewInfo[j].m_wDataLen;
	}

	BOOL bRet = FALSE;
	char ch = '0';
	switch(ch)
	{
	case '0':
	{
		if(!pTemp->Create(&head, pNewInfo))
			break;
		if(pTemp->CopyTable(this) < 0)
			break;
		
		this->DeleteAllRecords();
		this->DeleteAllViews();
		if(m_pListColInfo != NULL)
		{
			delete[] m_pListColInfo;
			m_pListColInfo = NULL;
		}
		if(m_pBuffer != NULL)
		{
			delete[] m_pBuffer;
			m_pBuffer = NULL;
		}
		if(!this->Create(&head, pNewInfo))
			break;
		if(!this->CopyTable(pTemp))
			break;

		bRet = TRUE;
		break;
	}
	default:
	{
		ASSERT(FALSE);
		break;
	}
	}

	pTemp->DeleteAllViews();
	delete pTemp;
	pTemp = NULL;
	delete[] pNewInfo;

	return bRet;
}

CTableFile* CHXDataFile::GetTable(const TCHAR *pszTableName)
{		
	DWORD dwTableID = GetMessageAuth((void *)pszTableName, strlen(pszTableName) * sizeof(TCHAR));
	return GetTable(dwTableID);
}

bool CHXDataFile::IsZip(const FileHead& fileHead)
{
	if( (fileHead.m_dwVersion >= 0x10002) && (fileHead.m_cZip != 2) )
	{
		return true;	
	}
	else
		return false;
}
//	----------------------------------------
//  2003.8.27  Added By GuHaiwei
//  -- Begin --
DWORD CTableFile::GetDataID(char* pRecord,ListColInfo* pMaskCol)
{
	return GenSign(pRecord+2, m_tableHead.m_wRecordLen, pMaskCol);
}

//	----------------------------------------
//  2003.8.27  Added By GuHaiwei
//  判断strFind是否是strValue(一个CSV)中的一个值
BOOL FindInString(const CString &strValue, const CString &strFind)
{
	CString strCurCol = "";
	int i = 0;
	AfxExtractSubString(strCurCol,strValue,0,',');
	strCurCol.TrimLeft();
	strCurCol.TrimRight();
	
	while(!strCurCol.IsEmpty())
	{	
		if(strCurCol == strFind)
			return TRUE;
		AfxExtractSubString(strCurCol,strValue,++i,',');
		strCurCol.TrimLeft();
		strCurCol.TrimRight();
	}
	return FALSE;
}

CString GetNextBracket(const CString &strFunc, int nStart,int& nFind)
{
	int nNextLeft = strFunc.Find(_T("("),nStart+1);
	int nNextRight = strFunc.Find(_T(")"),nStart+1);
	if(nNextLeft == -1)
	{
		nFind = nNextRight;
		return _T(")");
	}
	if(nNextRight == -1)
	{
		return "";
	}
	nFind = (nNextLeft > nNextRight) ? nNextRight : nNextLeft;
	return (nNextLeft > nNextRight) ? _T(")") : _T("(");
}

// ---------------------------------------
//	取子公式，即：sum(a*b)的话，返回a*b
CString GetSubFunc(const CString &strFunction,int nIndex,CString &strType)
{
	CString strFunc = strFunction;
	strFunc.Replace(_T(" "),_T(""));  // - 去除空格的影响

	int i = 0;
	int nStart = strFunc.Find(_T("("));
	while(nStart != -1)
	{
		if(nStart == 0)
		{
			nStart = strFunc.Find(_T("("),nStart+1);
			continue;			
		}
		int ch = strFunc.GetAt(nStart-1);
		if(isalpha(ch))
		{
			break;
		}
		nStart = strFunc.Find(_T("("),nStart+1);
	}
	
	while(nStart != -1)
	{
		if( i++ == nIndex )
		{
			int nCount = 1;
			int nFind = 0;
			int nStartBkt = nStart;
			do
			{
				if(GetNextBracket(strFunc,nStartBkt,nFind) == _T("("))
					nCount++;
				else if(GetNextBracket(strFunc,nStartBkt,nFind) == _T(")"))
					nCount--;
				else 
					return "";
				nStartBkt = nFind;
			}while(nCount != 0);

			// - 解析strType
			int ch = 0;
			int i = 0;
			do{
				if(i >= nStart )
					break;
				ch = strFunc.GetAt(nStart - (i++)-1);
			}while(isalpha(ch));
			
			if( i == nStart)
				strType = strType = strFunc.Mid(nStart-i,i);
			else
				strType = strFunc.Mid(nStart-i+1,i-1);
			//
			
			return strFunc.Mid(nStart+1,nFind - nStart-1);
		}
		
		nStart = strFunc.Find(_T("("),nStart+1);
		while(nStart != -1)
		{
			int ch = strFunc.GetAt(nStart-1);
			if(isalpha(ch))
			{
				break;
			}
			nStart = strFunc.Find(_T("("),nStart+1);
		}
	}
	return "";
}

double Computer(vector<CString>& vcs)
{
	double dResult = 0.0f;
	CString strRight = vcs[vcs.size()-1];
	vcs.pop_back();
	CString Op = vcs[vcs.size()-1];
	vcs.pop_back();
	CString strLeft = vcs[vcs.size()-1];
	vcs.pop_back();
	
	switch(Op[0])
	{
	case '+':
		{
			dResult = atof(strLeft) + atof(strRight);
			break;
		}
	case '*':
		{
			dResult = atof(strLeft) * atof(strRight);
			break;
		}
	case '-':
		{
			dResult = atof(strLeft) - atof(strRight);
			break;
		}
	case '/':
		{
			dResult = atof(strLeft) / atof(strRight);
		}
	default:
		break;
	}
	return dResult;
}

BOOL CanComputer(vector<CString> &vcs,TCHAR nextOp)
{
	if(vcs.size() < 3)
		return FALSE;

	CMap<char,char,int,int> map;
	map.SetAt('*',20);
	map.SetAt('/',20);
	map.SetAt('+',10);
	map.SetAt('-',10);
	map.SetAt('(',5);
	map.SetAt(')',5);
	map.SetAt('\0',0);
	
	CString str = vcs[vcs.size()-1];
	// 栈顶必须为数字
	if(isalnum(str[0]) || (str[0] == '-' && str != _T("-")))
	{	
		int n = 100;
		int m = 100;
		// 判断算符优先级
		CString temp = vcs[vcs.size()-2];
		map.Lookup(temp[0],n);
		map.Lookup(nextOp,m);
		
		if( temp != _T("(") && n >= m)
			return TRUE;
	}
	return FALSE;
}

CString Token(const CString &strFunc,int& nCurPos)
{
	if(nCurPos >= strFunc.GetLength())
		return _T("");

	CString strToParse = strFunc;
	strToParse.Replace(_T(" "),_T(""));

	int nStartPos = nCurPos;
	
	TCHAR ch = strToParse[nCurPos];
	if(isalpha(ch))  // 字母
	{
		while(isalpha(ch))
		{
			++nCurPos;
			if(nCurPos >= strToParse.GetLength())
				break;
			ch = strToParse[nCurPos];
		}
		return strToParse.Mid(nStartPos,nCurPos-nStartPos);
	}
	else if(isalnum(ch)) // 数字
	{
		while(isalnum(ch))
		{
			++nCurPos;
			if(nCurPos >= strToParse.GetLength())
				break;
			ch = strToParse[nCurPos];
			if( ch == '.')
				ch = '0';
		}
		return strToParse.Mid(nStartPos,nCurPos-nStartPos);
	}
	else  // 运算符
	{
		// 处理负号
		if(ch == '-' && (nCurPos == 0 || !isalnum(strToParse[nCurPos-1])))
		{
			++nCurPos;
			if(nCurPos >= strToParse.GetLength())
				return ch;
			ch = strToParse[nCurPos];
			
			while(isalnum(ch))
			{
				++nCurPos;
				if(nCurPos >= strToParse.GetLength())
					break;
				ch = strToParse[nCurPos];
				if( ch == '.')
					ch = '0';
			}
			return strToParse.Mid(nStartPos,nCurPos-nStartPos);
		}
		++nCurPos;
		return ch;
	}
}

double CTableFile::ParseFunc(const CString &strFunc)
{
	if(strFunc.GetLength() == 0)
		return 0;
	
	int nCurPos = 0;
	vector<CString> v;
	
	int i = 0;
	CString str = strFunc;
	
	while(str != _T(""))
	{
		char nextOp = nCurPos < strFunc.GetLength() ? strFunc[nCurPos] : '\0';
		if(CanComputer(v,nextOp))
		{
			str.Format("%f",Computer(v));
			v.push_back(str);
			continue;
		}
		else if( v.size() >= 3 && v[v.size()-1] == _T(")") && v[v.size()-3] == _T("("))
		{
			// 归并括号
			v.pop_back();
			str = v[v.size()-1];
			v.pop_back();
			v.pop_back();
			v.push_back(str);
		}
		else
		{
			str = Token(strFunc,nCurPos);
			if(str.GetLength() > 1 && isalpha(str[0])) // 如果是变量
			{
				str.Format("%f",GetDataItemDouble(str));
			}
			v.push_back(str);
		}
	}
	
	return atof(v[v.size()-2]);
}

CString GetFunc(const CString &strFunc, const CString &strCol)
{
	CString strValue;
	AfxExtractSubString(strValue,strFunc,0,',');
	strValue.TrimLeft();
	strValue.TrimRight();
	int i = 1;
	CString str;
	while(!strValue.IsEmpty())
	{	
		int nStart = strValue.Find("as");
		str = strValue.Mid(nStart+3);
		str.TrimLeft();
		str.TrimRight();

		if(str == strCol)
		{
			str = strValue.Left(nStart);
			str.TrimLeft();
			str.TrimRight();
			return str;
		}

		AfxExtractSubString(strValue,strFunc,i++,',');
		strValue.TrimLeft();
		strValue.TrimRight();
	}
	return "";
}

CString GetFuncCol(const CString &strFunc)
{
	CString strValue;
	CString strCol = "";
	AfxExtractSubString(strValue,strFunc,0,',');
	strValue.TrimLeft();
	strValue.TrimRight();
	int i = 1;
	CString str;
	while(!strValue.IsEmpty())
	{	
		int nStart = strValue.Find("as");
		str = strValue.Mid(nStart+3);
		str.TrimLeft();
		str.TrimRight();
		
		strCol += str;
		strCol += ",";

		AfxExtractSubString(strValue,strFunc,i++,',');
		strValue.TrimLeft();
		strValue.TrimRight();
	}
	strCol.TrimRight(",");
	return strCol;	
}

int GetSubFuncCount(const CString &strFunction)
{
	CString strFunc = strFunction;
	strFunc.Replace(_T(" "),_T(""));  // - 去除空格的影响

	int nCount = 0;
	int nStart = strFunc.Find(_T("("));
	while(nStart != -1)
	{
		if(nStart == 0)
		{
			nStart = strFunc.Find(_T("("),nStart+1);
			continue;
		}
		int ch = strFunc.GetAt(nStart-1);
		if(isalpha(ch))
		{
			nCount++;
		}
		nStart = strFunc.Find(_T("("),nStart+1);
	}
	return nCount;
}

void ReplaceFunc2Null(CString &strFunc)
{
	CString strValue = strFunc;
	strFunc.Replace(_T(" "),_T(""));
	
	int nCount = GetSubFuncCount(strFunc);
	CString strType;
	for(int i = 0; i < nCount; i++)
	{
		GetSubFunc(strValue,i,strType);
		strFunc.Replace(strType,_T(""));
	}
}

void CTableFile::DoParse(const CString &strFunction, CTableFile *pSumTable,	CMapStringToPtr& map2)
{
	// let's make it fast too..
	// NYI
	CString strColNames = GetFuncCol(strFunction);
	CString strValue;
	AfxExtractSubString(strValue,strColNames,0,',');
	strValue.TrimLeft();
	strValue.TrimRight();
	
	int i = 1;
	BOOL bDivZero = FALSE;
	while(!strValue.IsEmpty())
	{	
		CString strFunc = GetFunc(strFunction,strValue);
		CString strFunc2 = strFunc;

		ReplaceFunc2Null(strFunc2);

		int nCount = GetSubFuncCount(strFunc);
		for(int j = 0; j< nCount; j++)
		{
			void* pData;
			CString strType;
			CString strSubFunc = GetSubFunc(strFunc,j,strType);
			map2.Lookup(strSubFunc,pData);
			
			CString str;
			str.Format("%f",*(double*)pData);
			
			if( *(double*)pData == 0.0 ) // 防止除0
			{
				CString strTemp = "/(" + strSubFunc + ")";
				if(strFunc2.Find(strTemp) != -1)
				{
					pSumTable->SetDataItem(strValue,"0");
					pSumTable->Update(); 
					bDivZero = TRUE;
					continue;
				}
			}
			strSubFunc = _T("(") + strSubFunc + _T(")");			
			strFunc2.Replace(strSubFunc,str);
		}
		if(!bDivZero)
		{	
			double data = ParseFunc(strFunc2);
			CString str;
			str.Format("%f",data);
			pSumTable->SetDataItem(strValue,str);
			pSumTable->Update(); 
		}
		bDivZero = FALSE;
		
		AfxExtractSubString(strValue,strColNames,i++,',');
		strValue.TrimLeft();
		strValue.TrimRight();
	}

	POSITION  pos;
	void* pData;
	CString str;
	for( pos = map2.GetStartPosition(); pos != NULL; )
	{
		map2.GetNextAssoc(pos,str,pData);
		*(double *)pData = 0;
	}
}

// ------------------------------------------------------
//	功能: 返回一个汇总以后的表格
//  strColAlias: 作为汇总条件的CSV（逗号分割的值）
//  strFunction: 汇总计算公式
//  strNum: 需要汇总的列(CSV)
// ------------------------------------------------------
CTableFile* CTableFile::GetSumTable(const CString& strColAlias,const CString& strFunction,const CString& strNum) 	// - 汇总条件,汇总公式
{
	CString strColToSum = strNum;	// - 需要汇总的列
	strColToSum.MakeLower();
	
	if(strColAlias != _T(""))
	{
		int nColCount = 1;
		
		int nStart = strColAlias.Find(',',0);
		while(nStart != -1)
		{
			nColCount++;
			nStart = strColAlias.Find(',',nStart+1);
		}
		
		CString strCurCol = "";
		DWORD* pKey = new DWORD[nColCount];
		int i = 0;
		
		// - 先排序
		// it's slow also
		// may i make it fast?
		// NYI
		AfxExtractSubString(strCurCol,strColAlias,0,',');
		strCurCol.TrimLeft();
		strCurCol.TrimRight();
		
		while(!strCurCol.IsEmpty())
		{	
			pKey[i++] = GetIDFromAlias(strCurCol);
			
			AfxExtractSubString(strCurCol,strColAlias,i,',');
			strCurCol.TrimLeft();
			strCurCol.TrimRight();
		}
		
		Sort(pKey,nColCount,TRUE);
		
		delete[] pKey;
	}

	// - 再汇总
	CTableFile* pSumTable = new CTableFile();
	Dup(pSumTable);
	
	// - 以下数据是由GetDataID使用的
	DataListHead* pHead = pSumTable->GetHeadInfo();
	ListColInfo* pMaskCol = new ListColInfo[pHead->m_dwColCount];
	memcpy((char *)pMaskCol, (char *)GetListColInfo(), 
		pHead->m_dwColCount * sizeof(ListColInfo));
	ListColInfo* pList = pMaskCol;
	for( int i = 0; i < pHead->m_dwColCount; i++, pList++)
	{
		if( !FindInString(strColAlias,pList->m_szAlias))
			pList->m_szAlias[0] = '\0';			
	}
	
	BOOL bOK = MoveFirst();
	if(!bOK) 
		return NULL;
	
	// - 保存中间结果的map
	int nCount = GetSubFuncCount(strFunction);
	
	CMapStringToPtr map;
	double* pData = new double[nCount];

	for(i = 0; i< nCount; i++)
	{
		CString strType = "";
		CString strSubFunc = GetSubFunc(strFunction,i,strType);
		map.SetAt(strSubFunc,pData+i);
		pData[i] = 0;
	}

	// - 加入第一条记录
	pSumTable->ClearRecord(); 
	BOOL bRet = pSumTable->Append(FALSE);

	memcpy(pSumTable->m_pRecord, m_pRecord, m_tableHead.m_wRecordLen + 8);
	memcpy(pSumTable->m_pBuffer, m_pRecord, m_tableHead.m_wRecordLen + 8);

	for(int j = 0; j< nCount ; j++)
	{
		CString strType = "";
		CString strSubFunc = GetSubFunc(strFunction,j,strType);
		if(strType == _T("count"))
			pData[j] = 1;
		else pData[j] += ParseFunc(strSubFunc);
	}

	// - 开始汇总
	char* pRecord = m_pRecord;
	char* pCurRecord = NULL;
	bOK = MoveNext();
	while(bOK)
	{
		pCurRecord = m_pRecord;
		
		if( GetDataID(pRecord,pMaskCol) == GetDataID(m_pRecord,pMaskCol))
		{
			// --------------- 汇总 ----------------
			// can make it fast?
			// NYI
			ListColInfo* pList = pSumTable->GetListColInfo();
			CString strValue = "";
			
			// - 需要计算
			// Do Computer
			for(int j = 0; j < nCount ; j++)
			{

				CString strType = "";
				CString strSubFunc = GetSubFunc(strFunction,j,strType);
				// ----------------------------------------------------
				double data = ParseFunc(strSubFunc);
				if(strType == _T("max"))
				{
					pData[j] =  (pData[j] > data) ? pData[j] : data;
				}
				else if(strType == _T("min"))
				{
					pData[j] =  (pData[j] < data) ? pData[j] : data;
				}
				else if(strType == _T("count"))
				{
					pData[j] += 1;
				}
				else // 求和 strType == "sum"
					pData[j] += data;

				// ----------------------------------------------------
			}

			for( i = 0; i < pHead->m_dwColCount; i++, pList++ )
			{
				// - 直接汇总
				if(FindInString(strColToSum,pList->m_szAlias))
				{
					CString strTemp = GetDataItemText(pList->m_szAlias);
					double lNum = _atof(strTemp);
					strTemp = pSumTable->GetDataItemText(pList->m_szAlias);
					lNum += _atof(strTemp);
					strValue.Format(_T("%f"),lNum);
					pSumTable->SetDataItem( pList->m_szAlias, strValue);
				}
			}
			pSumTable->Update();  
			
			bOK = MoveNext();
			if(!bOK)  // - 已经是最后一条记录了...
			{
				DoParse(strFunction,pSumTable,map);			
			}
		}
		else
		{
			DoParse(strFunction,pSumTable,map);			

			// - 添加新纪录
			// NYI
			pSumTable->ClearRecord();
			pSumTable->Append(FALSE);

			memcpy(pSumTable->m_pBuffer, m_pRecord, m_tableHead.m_wRecordLen + 8);
			memcpy(pSumTable->m_pRecord, m_pRecord, m_tableHead.m_wRecordLen + 8);

			for(int j = 0; j< nCount ; j++)
			{
				CString strType = "";
				CString strSubFunc = GetSubFunc(strFunction,j,strType);
				if(strType == _T("count"))
					pData[j] = 1;
				else pData[j] += ParseFunc(strSubFunc);
			}
			
			pRecord = pCurRecord;
			bOK = MoveNext();
		}
	}

	delete[] pMaskCol;
	delete[] pData;
	map.RemoveAll();

	return pSumTable;
}

// 根据ID汇总，暂时不支持公式
CTableFile* CTableFile::GetSumTableByID(const CString& strColIds,const CString& strNumIds) 
{
	CString strColToSum = strNumIds;
	
	if(strColIds != _T(""))
	{
		int nColCount = 1;
		
		int nStart = strColIds.Find(',',0);
		while(nStart != -1)
		{
			nColCount++;
			nStart = strColIds.Find(',',nStart+1);
		}
		
		CString strCurCol = "";
		DWORD* pKey = new DWORD[nColCount];
		int i = 0;
		
		// - 先排序
		// it's slow also
		// may i make it fast?
		// NYI
		AfxExtractSubString(strCurCol,strColIds,0,',');
		strCurCol.TrimLeft();
		strCurCol.TrimRight();
		
		while(!strCurCol.IsEmpty())
		{	
			pKey[i++] = atol(strCurCol);
			
			AfxExtractSubString(strCurCol,strColIds,i,',');
			strCurCol.TrimLeft();
			strCurCol.TrimRight();
		}
		
		Sort(pKey,nColCount,TRUE);
		
		delete[] pKey;
	}

	// - 再汇总
	CTableFile* pSumTable = new CTableFile();
	Dup(pSumTable);
	
	// - 以下数据是由GetDataID使用的
	DataListHead* pHead = pSumTable->GetHeadInfo();
	ListColInfo* pMaskCol = new ListColInfo[pHead->m_dwColCount];
	memcpy((char *)pMaskCol, (char *)GetListColInfo(), 
		pHead->m_dwColCount * sizeof(ListColInfo));
	ListColInfo* pList = pMaskCol;
	CString strColId;
	for( int i = 0; i < pHead->m_dwColCount; i++, pList++)
	{
		strColId.Format("%d",pList->m_dwColID);
		if( !FindInString(strColIds,strColId))
			pList->m_szAlias[0] = '\r';			
	}
	
	BOOL bOK = MoveFirst();
	if(!bOK) 
		return NULL;
	
	// - 加入第一条记录
	pSumTable->ClearRecord(); 
	BOOL bRet = pSumTable->Append(FALSE);

	memcpy(pSumTable->m_pRecord, m_pRecord, m_tableHead.m_wRecordLen + 8);
	memcpy(pSumTable->m_pBuffer, m_pRecord, m_tableHead.m_wRecordLen + 8);


	// - 开始汇总
	char* pRecord = m_pRecord;
	char* pCurRecord = NULL;
	bOK = MoveNext();
	while(bOK)
	{
		pCurRecord = m_pRecord;
		
		if( GetDataID(pRecord,pMaskCol) == GetDataID(m_pRecord,pMaskCol))
		{
			CString strValue;
			pList = GetListColInfo();

			for( i = 0; i < pHead->m_dwColCount; i++, pList++ )
			{
				// - 直接汇总
				CString strID;
				strID.Format("%d",pList->m_dwColID);
				if(FindInString(strColToSum,strID))
				{
					CString strTemp = GetDataItemText(pList->m_dwColID);
					double lNum = _atof(strTemp);
					strTemp = pSumTable->GetDataItemText(pList->m_dwColID);
					lNum += _atof(strTemp);
					strValue.Format(_T("%f"),lNum);
					pSumTable->SetDataItem( pList->m_dwColID, strValue);
				}
			}
			pSumTable->Update();  
			
			bOK = MoveNext();
		}
		else
		{
			// - 添加新纪录
			// NYI
			pSumTable->ClearRecord();
			pSumTable->Append(FALSE);

			memcpy(pSumTable->m_pBuffer, m_pRecord, m_tableHead.m_wRecordLen + 8);
			memcpy(pSumTable->m_pRecord, m_pRecord, m_tableHead.m_wRecordLen + 8);

			pRecord = pCurRecord;
			bOK = MoveNext();
		}
	}

	delete[] pMaskCol;
	return pSumTable;
}

