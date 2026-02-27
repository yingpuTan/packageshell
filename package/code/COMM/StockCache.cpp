// StockCache.cpp: implementation of the StockCache class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"

#include "struct3.h"
#include "defines.h"
#include "tools.h"
#include "StockCache.h"

#include <share.h>

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

int GetStringInfo(const char* pBuffer,int sMin,CByteArray& pos2);
void SetString2(CString& string,int pos1,CByteArray& pos2);
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

struct Qentry{
	int left;
	int right;
};

CStockCache::CStockCache()
{
	m_dirtyFlag = true;
	m_nSize = 0;

	m_nGrowBy = 5000;
	m_ptrData.SetSize(0,m_nGrowBy);
	m_ptrIndexType.SetSize(0,m_nGrowBy);
	m_ptrIndexDate.SetSize(0,m_nGrowBy);
	m_ptrIndexCode.SetSize(0,m_nGrowBy);
	m_ptrDeleteData.SetSize(0,10);
}

CStockCache::~CStockCache()
{
	SaveCacheToFile();
	FreeMemory();
}

BOOL CStockCache::Add(CacheData *pData,int nCount,BOOL bSort/* = TRUE*/)
{
try{
	//------------------------------------
	CacheData *pCache = new CacheData[nCount];
	m_ptrDeleteData.Add(pCache);
	//------------------------------------
	CacheIndex* pIndexType = new CacheIndex[nCount];
	CacheIndex* pIndexDate = new CacheIndex[nCount];
	CacheIndex* pIndexCode = new CacheIndex[nCount];

	m_ptrIndexDeleteData.Add(pIndexType);
	m_ptrIndexDeleteData.Add(pIndexDate);
	m_ptrIndexDeleteData.Add(pIndexCode);
	//------------------------------------
	for(int i = 0;i < nCount;i ++)
	{
			memcpy(pCache,pData,sizeof(StockFinanceKey));
			pCache->data = pData->data;
			int no = m_ptrData.Add(pCache);
			pIndexType->no = no;
			pIndexDate->no = no;
			pIndexCode->no = no;

			pIndexType->type = pData->m_sfKey.m_nType & 0X0FFF;
			pIndexDate->date = pData->m_sfKey.m_lDate;
			memcpy(pIndexCode->code,pData->m_sfKey.m_szCode,8);

			m_ptrIndexType.Add(pIndexType++);
			m_ptrIndexDate.Add(pIndexDate++);
			m_ptrIndexCode.Add(pIndexCode++);
			//==========
			pData++;
			pCache++;
	}
//---------------------------------------------------------------
	if(bSort) SortIndex();
//---------------------------------------------------------------
}catch(...)	{
		TRACE("Add() Error!");
		return false;
	}
	m_nSize += nCount;
	m_dirtyFlag = true;
	return TRUE;
}

//UINT CStockCache::Delete(UINT uNum)
//{
//	CacheData* pData = (CacheData*)m_ptrData[uNum];
//
//	//if(pData->m_sfKey.m_nType & 0xf000 == SF_STRING)
//		//m_sString.Delete(pData->m_lData[0],pData->m_lData[1]);
//		//pStockData->data
//	m_ptrData.RemoveAt(uNum);
//	m_dirtyFlag = true;
//	return 1;
//}
//
//UINT CStockCache::Delete(StockFinanceKey *pData)
//{
//	int size = 0;
//	CDWordArray result;
//	
//	if(Search(pData,result))
//	{
//		size = result.GetSize();
//		for(int i = 0;i < size;i ++)
//			m_ptrData.RemoveAt(result[i]);
//		m_dirtyFlag = true;
//	}
//	CreateIndex();
//	return size;
//}
void CStockCache::Compact(CPtrArray& ptrData)
{
	int iCount		= ptrData.GetSize(),
		iResult		= 0,no1 = 0,no2 = 0,
		typeLow		= 0,typeLowSave = typeLow,
		typeHigh	= iCount - 1,
		codeLow		= 0;

	CacheData *p1 = NULL,*p2 = NULL;
	BOOL sortTypeFlag = FALSE,sortCodeFlag = FALSE;

	if(iCount < 2) return;
	//-----------------------------------------------------------------------------
	//分别按TYPE，CODE，DATE排序。
try{
	KQuickSort QSData;

	QSData.m_pData		= &ptrData;
	QSData.m_nKeyLen	= QS_SHORT;
	QSData.m_nDataLen	= sizeof(CPtrArray);
	QSData.m_nKeyOffset	= 0;
	QSData.m_nLow		= 0;
	QSData.m_nHigh		= iCount - 1;
	QSort(&QSData);//按TYPE排序。
	for(int i = 0;i < typeHigh;i ++)
	{
		p1 = (CacheData*)ptrData[i];
		p2 = (CacheData*)ptrData[i + 1];
		sortCodeFlag = false;
		if(p1->m_sfKey.m_nType != p2->m_sfKey.m_nType)
		{
sort_code:	QSData.m_nLow		= typeLow;
			QSData.m_nHigh		= i;
			QSData.m_nKeyOffset	= sizeof(short);
			QSData.m_nKeyLen	= 8;
			QSort(&QSData);//按CODE排序。
			sortCodeFlag = TRUE;
			codeLow = typeLow;

			int j;
			for(j = codeLow;j < i - 1;j ++)
			{
				p1 = (CacheData*)ptrData[j];
				p2 = (CacheData*)ptrData[j + 1];
				if(smartcmp(p1->m_sfKey.m_szCode,p2->m_sfKey.m_szCode,6) != 0)
				{
date_sort:			QSData.m_nLow		= codeLow;
					QSData.m_nHigh		= j;
					QSData.m_nKeyOffset	= sizeof(short) + sizeof(char) * 8;
					QSData.m_nKeyLen	= QS_LONG;
					QSort(&QSData);//按DATE排序。
					codeLow = j + 1;
				}
			}
			if(codeLow == typeLow){
				j ++;
				goto date_sort;
			}
			typeLowSave = typeLow;
			typeLow = i + 1;
		}
	}
	if(!sortCodeFlag) goto sort_code;
}
catch(...)
{
	TRACE("Compact 按TYPE，CODE，DATE排序。 ERROR!");
}
	//-----------------------------------------------------------------------------
	//选出重复的数据
	CDWordArray delArray;
	delArray.SetSize(0,5000);
	for(int i = iCount - 1;i > 0;i --)
	{
		p1	= (CacheData*)ptrData[i];
		p2	= (CacheData*)ptrData[i - 1];
		if(p1->m_sfKey.m_lDate == p2->m_sfKey.m_lDate)
			if(smartcmp(p1->m_sfKey.m_szCode,p2->m_sfKey.m_szCode,6) == 0)
				if(p1->m_sfKey.m_nType == p2->m_sfKey.m_nType)
					delArray.Add(i - 1);
	}
	//-----------------------------------------------------------------------------
	//删除重复的数据
	iCount = delArray.GetSize();
	if(!iCount) return;
	KQuickSort delArrayQSData;
	delArrayQSData.m_pData		= &delArray[0];
	delArrayQSData.m_nDataLen	= sizeof(long);
	delArrayQSData.m_nKeyOffset	= 0;
	delArrayQSData.m_nKeyLen	= QS_LONG;
	delArrayQSData.m_nLow		= 0;
	delArrayQSData.m_nHigh		= iCount - 1;
	QuickSortDescend2(&delArrayQSData);

	//当欲删除数据为连续时,一次性将其取出再删除.
	for(i = 0;i < iCount;)
	{
		for(int j = i;j < iCount - 1 && (delArray[j] - delArray[j + 1] == 1);j ++);
		ptrData.RemoveAt(delArray[j],j - i + 1);
		i = j + 1;
	}
	/*
	for(i = 0;i < iCount;i ++)
	{
		ptrData.RemoveAt(delArray[i]);
	}
	*/
	//-----------------------------------------------------------------------------
}

int _BinarySearch(const struct KQuickSort* pQSData,const void* pKeySearchFor)
{
	long mid,iLow,iHigh;
	int nRet;
	if((pQSData == NULL) || (pKeySearchFor == NULL))
	{
		return -1;
	}
	iLow = pQSData->m_nLow;
	iHigh = pQSData->m_nHigh;		
	if(iHigh < iLow)
		return -1;
	
	CPtrArray* pData = (CPtrArray*)pQSData->m_pData;
	char* pKey = (char*)pData->GetAt(0) + pQSData->m_nKeyOffset;
	char* pKeyCur;

	short sMin = pQSData->m_nKeyLen;
	CByteArray pos;
	
	if(sMin > 0)
	{
		sMin = GetStringInfo((char*)pKeySearchFor,sMin,pos);
	}
	do
	{
		mid = (iLow + iHigh) / 2;
		//pKeyCur = pKey + mid*pQSData->m_nDataLen;
		pKeyCur = (char*)pData->GetAt(mid) + pQSData->m_nKeyOffset;
		
		if(sMin > 0)
		{
			CString str = pKeyCur;
			SetString2(str,sMin,pos);
			nRet = smartcmp(str,pKeySearchFor,sMin);
		}else
			nRet = smartcmp(pKeyCur,pKeySearchFor,sMin);
		if(nRet == 0)
			return mid;
		if(nRet > 0)
			iHigh = mid - 1;
		else
			iLow  = mid + 1;
	}while (iLow <= iHigh);
	return -1;
}
int GetStringInfo(const char* pBuffer,int sMin,CByteArray& pos2)
{
	void* p;
	short sLen;


	if((p = memchr(pBuffer,'\0',sMin)) != NULL)
	{
		sLen = (char*)p - (char*)pBuffer;
		if((sLen > 0) && (sLen < sMin))
		{
			sMin = sLen;
		}	
	}

	if((p = memchr(pBuffer,' ',sMin)) != NULL)
	{
		sLen = (char*)p - (char*)pBuffer;
		if((sLen > 0) && (sLen < sMin))
		{
			sMin = sLen;
		}	
	}

	if((p = memchr(pBuffer,'*',sMin)) != NULL)
	{
		sLen = (char*)p - (char*)pBuffer;
		if((sLen > 0) && (sLen < sMin))
		{
			sMin = sLen;
		}	
	}
	
	int pos = 0;
	char* pChar = (char*)pBuffer;
	while((p = memchr(pChar,'?',sMin - pos)) != NULL)
	{
		pos = (char*)p - (char*)pBuffer;
		pos2.Add(pos);
		pChar = (char*)pBuffer + pos + 1;
	}

	return sMin;
}
void SetString2(CString& string,int pos1,CByteArray& pos2)
{
	int size = pos2.GetSize();
	for(int i = 0;i < size;i ++)
		string.SetAt(pos2[i],'?');
	string = string.Left(pos1);
}                               
BOOL CStockCache::Search(const StockFinanceKey *pData,CPtrArray& resultData)
{
	try{
	StockFinanceKey* pSearch = NULL;
	CDWordArray result;
	int iCount = m_nSize,i,flag = 3;

	if(iCount == 0) return FALSE;

	KQuickSort QSData;
	QSData.m_pData		= &m_ptrIndexType;
	QSData.m_nDataLen		= sizeof(CacheIndex);
	QSData.m_nKeyOffset	= 0;
	QSData.m_nKeyLen		= QS_SHORT;
	QSData.m_nLow		= 0;
	QSData.m_nHigh		= iCount - 1;		

	CDWordArray ptrTemp;
	ptrTemp.SetSize(0,1024);
	//比较TYPE
	if(pData->m_nType)
	{
		i = _BinarySearch(&QSData,&(pData->m_nType));
		if(i != -1)
		{
			int c = i;
			while(pData->m_nType == (((CacheIndex*)m_ptrIndexType[c])->type))
			{
				ptrTemp.Add(((CacheIndex*)m_ptrIndexType[c])->no);
				if(++c >= iCount) break;
			}
			c = i - 1;
			if(i)
			while(pData->m_nType == (((CacheIndex*)m_ptrIndexType[c])->type))
			{
				ptrTemp.Add(((CacheIndex*)m_ptrIndexType[c])->no);
				if(--c < 0) break;
			}
		}else 
			return FALSE;
	}else flag--;
	//比较DATE
	if(pData->m_lDate)
	{
		QSData.m_pData		= &m_ptrIndexDate;
		QSData.m_nDataLen	= sizeof(CacheIndex);
		QSData.m_nKeyOffset	= 0;
		QSData.m_nKeyLen	= QS_LONG;
		QSData.m_nLow		= 0;
		QSData.m_nHigh		= iCount - 1;		

		i = _BinarySearch(&QSData,&pData->m_lDate);
		//get all value
		if(i != -1)
		{
			int c = i;
			while(pData->m_lDate == ((CacheIndex*)m_ptrIndexDate[c])->date)
			{
				ptrTemp.Add(((CacheIndex*)m_ptrIndexDate[c])->no);
				if(++c >= iCount) break;
			}
			c = i - 1;
			if(i)
				while(pData->m_lDate == ((CacheIndex*)m_ptrIndexDate[c])->date)
				{
					ptrTemp.Add(((CacheIndex*)m_ptrIndexDate[c])->no);
					if(--c < 0) break;
				}
		}else 
			return FALSE;
	}else flag--;

	//比较CODE
	if(pData->m_szCode[0] != '\0')
	{
		QSData.m_pData		= &m_ptrIndexCode;
		QSData.m_nDataLen	= sizeof(CacheIndex);
		QSData.m_nKeyOffset	= 0;
		QSData.m_nKeyLen	= 8;
		QSData.m_nLow		= 0;
		QSData.m_nHigh		= iCount - 1;		
		i = _BinarySearch(&QSData,pData->m_szCode);
		if(i != -1)
		{
			long pos = i;
			short sLen = 8;
			CByteArray pos2;
			LPCTSTR pBuffer1 = (char *)pData->m_szCode;

			sLen = GetStringInfo(pBuffer1,sLen,pos2);
			CString str;
			do
			{
				str = ((CacheIndex*)m_ptrIndexCode[pos])->code;
				SetString2(str,sLen,pos2);
				ptrTemp.Add(((CacheIndex*)m_ptrIndexCode[pos])->no);
				if(++pos >= iCount) break;
			}while(smartcmp(pBuffer1,str,sLen) == 0);
			pos = i - 1;
			if(i)
			{
				CString str = ((CacheIndex*)m_ptrIndexCode[pos])->code;
				SetString2(str,sLen,pos2);
				while(smartcmp(pBuffer1,str,sLen) == 0)
				{
					ptrTemp.Add(((CacheIndex*)m_ptrIndexCode[pos])->no);
					if(--pos < 0) break;
					str = ((CacheIndex*)m_ptrIndexCode[pos])->code;
					SetString2(str,sLen,pos2);
				}
			}
		}else 
			return FALSE;
	}else flag--;

	int iSize = ptrTemp.GetSize();
	if(iSize)
	{
		KQuickSort ptrTempQSData;
		ptrTempQSData.m_pData		= &ptrTemp[0];
		ptrTempQSData.m_nDataLen	= sizeof(long);
		ptrTempQSData.m_nKeyOffset	= 0;
		ptrTempQSData.m_nKeyLen		= QS_LONG;
		ptrTempQSData.m_nLow		= 0;
		ptrTempQSData.m_nHigh		= iSize - 1;
		QuickSortAscend2(&ptrTempQSData);
		//取出重复FLAG次的数据
		if(flag > 1)
		{
			int iPtr = 0;
			while(iPtr < iSize)
			{
				int c = 0,start;
				while(c < flag - 1)
				{
					//====================
					start = iPtr + c;
					if(start + 1 >= iSize) break;
					if(ptrTemp[start] != ptrTemp[start + 1]) break;
					//====================
					c ++;
				}
				if(c == flag - 1){
					result.Add(ptrTemp[iPtr]);
					iPtr += flag;
				}
				else
					iPtr ++;
			}
		}else if(flag == 1)
			result.Copy(ptrTemp);

		int iResult = result.GetSize();
		if(iResult){
			resultData.SetSize(iResult);
			for(i = 0;i < iResult;i ++)
				resultData[i] = m_ptrData[result[i]];
			Compact(resultData);
			
			return TRUE;
		}
		return FALSE;
	}
	}catch(...){
#ifdef ERROR_OUT
		CString strError("CStockCache::Search()");
		TRACE(strError);
		m_fileError.SetErrorMsg(strError);
#endif
	}
	return FALSE;
}
//BOOL CStockCache::Search(const StockFinanceKey *pData,CDWordArray& result)
//{
//return FALSE;
//	CacheData* pSearch = NULL;
//	int iCount = m_nSize,i,flag = 3;
//
//	if(iCount == 0) return FALSE;
//try{
//	KQuickSort QSData;
//	QSData.m_pData		= &m_ptrIndexType;
//	QSData.m_nDataLen		= sizeof(CacheIndex);
//	QSData.m_nKeyOffset	= 0;
//	QSData.m_nKeyLen		= QS_SHORT;
//	QSData.m_nLow		= 0;
//	QSData.m_nHigh		= iCount - 1;		
//
//	CDWordArray ptrTemp;
//	//比较TYPE
//	if(pData->m_nType)
//	{
//		i = _BinarySearch(&QSData,&(pData->m_nType));
//		//get all value
//		if(i != -1)
//		{
//			int c = i;
//			while(pData->m_nType == (((CacheIndex*)m_ptrIndexType[c])->type))
//			{
//				ptrTemp.Add(((CacheIndex*)m_ptrIndexType[c])->no);
//				if(++c >= iCount) break;
//			}
//			c = i - 1;
//			if(i)
//			while(pData->m_nType == (((CacheIndex*)m_ptrIndexType[c])->type))
//			{
//				ptrTemp.Add(((CacheIndex*)m_ptrIndexType[c])->no);
//				if(--c < 0) break;
//			}
//		}
//	}else flag--;
//	//比较DATE
//	if(pData->m_lDate)
//	{
//		QSData.m_pData		= &m_ptrIndexDate;
//		QSData.m_nDataLen		= sizeof(CacheIndex);
//		QSData.m_nKeyOffset	= 0;
//		QSData.m_nKeyLen		= QS_LONG;
//		QSData.m_nLow		= 0;
//		QSData.m_nHigh		= iCount - 1;
//
//		i = _BinarySearch(&QSData,&pData->m_lDate);
//		//get all value
//		if(i != -1)
//		{
//		int c = i;
//		while(pData->m_lDate == ((CacheIndex*)m_ptrIndexDate[c])->date)
//		{
//			ptrTemp.Add(((CacheIndex*)m_ptrIndexDate[c])->no);
//			if(++c >= iCount) break;
//		}
//		c = i - 1;
//		if(i)
//		while(pData->m_lDate == ((CacheIndex*)m_ptrIndexDate[c])->date)
//		{
//			ptrTemp.Add(((CacheIndex*)m_ptrIndexDate[c])->no);
//			if(--c < 0) break;
//		}
//		}
//	}else flag--;
//
//	//比较CODE
//	if(pData->m_szCode[0] != '\0')
//	{
//		QSData.m_pData		= &m_ptrIndexCode;
//		QSData.m_nDataLen		= sizeof(CacheIndex);
//		QSData.m_nKeyOffset	= 0;
//		QSData.m_nKeyLen		= 8;
//		QSData.m_nLow		= 0;
//		QSData.m_nHigh		= iCount - 1;		
//
//		i = _BinarySearch(&QSData,pData->m_szCode);
//		//get all value
//		if(i != -1)
//		{
//			long pos = i;
//			short sLen = 8;
//			CByteArray pos2;
//			LPCTSTR pBuffer1 = (char *)pData->m_szCode;
//
//			sLen = GetStringInfo(pBuffer1,sLen,pos2);
//
//			CString str;
//			do
//			{
//				str = ((CacheIndex*)m_ptrIndexCode[pos])->code;
//				SetString2(str,sLen,pos2);
//				ptrTemp.Add(((CacheIndex*)m_ptrIndexCode[pos])->no);
//				if(++pos >= iCount) break;
//			}while(smartcmp(pBuffer1,str,sLen) == 0);
//			pos = i - 1;
//			if(i)
//			{
//				CString str = ((CacheIndex*)m_ptrIndexCode[pos])->code;
//				SetString2(str,sLen,pos2);
//				while(smartcmp(pBuffer1,str,sLen) == 0)
//				{
//					ptrTemp.Add(((CacheIndex*)m_ptrIndexCode[pos])->no);
//					if(--pos < 0) break;
//					str = ((CacheIndex*)m_ptrIndexCode[pos])->code;
//					SetString2(str,sLen,pos2);
//				}
//			}
//		}
//	}else flag--;
//
//	//write result
//	int iSize = ptrTemp.GetSize();
//	if(iSize)
//	{
//		KQuickSort ptrTempQSData;
//		ptrTempQSData.m_pData		= &ptrTemp[0];
//		ptrTempQSData.m_nDataLen	= sizeof(long);
//		ptrTempQSData.m_nKeyOffset	= 0;
//		ptrTempQSData.m_nKeyLen		= QS_LONG;
//		ptrTempQSData.m_nLow		= 0;
//		ptrTempQSData.m_nHigh		= iSize - 1;
//		QuickSortAscend2(&ptrTempQSData);
//		//取出重复FLAG次的数据
//		if(flag > 1)
//		{
//			int iPtr = 0;
//			while(iPtr < iSize)
//			{
//				int c = 0,start;
//				while(c < flag - 1)
//				{
//					//====================
//					start = iPtr + c;
//					if(start + 1 >= iSize) break;
//					if(ptrTemp[start] != ptrTemp[start + 1]) break;
//					//====================
//					c ++;
//				}
//				if(c == flag - 1){
//					result.Add(ptrTemp[iPtr]);
//					iPtr += flag;
//				}
//				else
//					iPtr ++;
//			}
//		}else if(flag == 1)
//			result.Copy(ptrTemp);
////----------------------------------------------------------------
//		int iResult = result.GetSize();
//		CacheData* pTempData = new CacheData[iResult];
//		CPtrArray ptrData;
//		if(iResult){
//			ptrData.SetSize(iResult);
//			for(i = 0;i < iResult;i ++)
//			{
//				memcpy(pTempData + i,m_ptrData[result[i]],sizeof(StockFinanceKey));
//				(pTempData + i)->data = (long)result[i];
//				ptrData[i] = pTempData + i;
//			}
//			Compact(ptrData);
//			iResult = ptrData.GetSize();
//			result.SetSize(iResult);
//			for(i = 0;i < iResult;i++)
//				result[i] = (long)((CacheData*)ptrData[i])->data;
//		}
//		delete[] pTempData;
////----------------------------------------------------------------
//		if(iResult)
//			return TRUE;
//		return FALSE;
//	}
//	return FALSE;
//}catch(...){
//#ifdef ODBC_DISPLAY_ERRORINFO_IN_DIALOG
//		AfxMessageBox("Search() Error!");
//#else
//		TRACE("Search() Error!");
//#endif
//		return false;
//}
//}
void CStockCache::Update(UINT uNum,const CacheData* pData)
{

	void* p = m_ptrData[uNum];
	memcpy(p,pData,sizeof(CacheData));	
	m_dirtyFlag = true;
}
int CStockCache::GetSize()
{
	return m_nSize;
}
const CacheData* CStockCache::GetValue(UINT uNum)
{
	ASSERT(uNum < (UINT)m_nSize);
	return (CacheData*)m_ptrData[uNum];
}
void CStockCache::FreeMemory()
{
	int iCount = m_ptrDeleteData.GetSize();
	for(int i = 0;i < iCount;i ++)
		delete[] (CacheData*)m_ptrDeleteData[i];
	m_ptrDeleteData.RemoveAll();

	iCount = m_ptrIndexDeleteData.GetSize();
	for(i = 0;i < iCount;i ++)
		delete[] m_ptrIndexDeleteData[i];
	m_ptrIndexDeleteData.RemoveAll();

	m_ptrIndexType.RemoveAll();
	m_ptrIndexDate.RemoveAll();
	m_ptrIndexCode.RemoveAll();
	m_ptrData.RemoveAll();
}

int FileVer = 1;
BOOL CStockCache::SaveCacheToFile()
{
	try{
		if(m_sFilename.IsEmpty() || !m_dirtyFlag) return FALSE;
		CFile f;
		if(!f.Open( m_sFilename, CFile::modeCreate | CFile::modeWrite)) return false;
		CArchive ar(&f, CArchive::store);
		ar << FileVer - 1;
		
		Compact(m_ptrData);
		int iDataCount = m_ptrData.GetSize();
		ar << iDataCount;
		CacheData *p = NULL;
		for(int i = 0;i < iDataCount;i ++)
		{
			p = (CacheData*)m_ptrData[i];
			ar << p->m_sfKey.m_nType;
			ar << p->m_sfKey.m_lDate;
			ar.Write(p->m_sfKey.m_szCode,8);
			ar << (p->data);
		}
		ar.Flush();
		CFile* pf = ar.GetFile();
		pf->SeekToBegin();
		ar << FileVer;
		
		ar.Close();
		m_dirtyFlag = false;
		return TRUE;
	}catch(...){
		TRACE("Save file to cache Error !\n");
		return false;
	}
}
BOOL CStockCache::LoadCacheFromFile()
{
	try
	{
		
		if(m_sFilename.IsEmpty()) return FALSE;
		CFile f;
		if(!f.Open( m_sFilename, CFile::modeRead)) return false;
		CArchive ar(&f, CArchive::load);
		int Ver = - 1;
		
		ar >> Ver;
		if(Ver != FileVer) return false;
		int iDataCount;
		
		ar >> iDataCount;
		CacheData *pData = new CacheData[iDataCount],*pSave = pData;
		for(int i = 0;i < iDataCount;i ++)
		{
			ar >> pData->m_sfKey.m_nType;
			ar >> pData->m_sfKey.m_lDate;
			ar.Read(pData->m_sfKey.m_szCode,8);
			ar >> pData->data;
			pData++;
		}
		Add(pSave,iDataCount,TRUE);
		delete[] pSave;
		m_dirtyFlag = false;
		ar.Close();
		return TRUE;
	}catch(...){
		TRACE("Load file to cache Error !\n");
		return false;
	}
}
BOOL CStockCache::SetProFile(CString sFile)
{
	m_sFilename = sFile;
	return LoadCacheFromFile();
}

void CStockCache::QSort(struct KQuickSort* pQSData)
{
	long i,j,l,r,top = 0,PivotIndex = 0;

	CPtrArray* pData = (CPtrArray*)pQSData->m_pData;	
	i = pQSData->m_nLow;
	j = pQSData->m_nHigh;
	int iSize = j - i + 1;
	
	short  nDataLen = pQSData->m_nDataLen;
	short  nKeyLen  = pQSData->m_nKeyLen;

	if(nDataLen <= 0 || iSize <= 1) return;
	void* pTemp;
	char* pivot = NULL;

	if(iSize == 2)
	{
		if(smartcmp((char*)(*pData)[i] + pQSData->m_nKeyOffset,(char*)(*pData)[j] + pQSData->m_nKeyOffset,nKeyLen) < 0)
		{
			pTemp		= (*pData)[i];
			(*pData)[i]	= (*pData)[j];
			(*pData)[j]	= pTemp;
		}
	return;
	}
	Qentry* pStack = new Qentry[100];
	pStack->left  = i;
	pStack->right = j;
	while(top >= 0)
	{
		//Pop Stack
		i = (pStack + top)->left;
		j = (pStack + top--)->right;

		//Find Pivot
		PivotIndex = (i + j) >> 1;
		pivot = (char*)(*pData)[PivotIndex] + pQSData->m_nKeyOffset;

		//Stick pivot at end
		pTemp				= (*pData)[PivotIndex];
		(*pData)[PivotIndex]	= (*pData)[j];
		(*pData)[j]			= pTemp;

		//Partition
		l = i - 1;
		r = j;
		do
		{
			while(smartcmp((char*)(*pData)[++l] + pQSData->m_nKeyOffset,pivot,nKeyLen) < 0);
			while(r && smartcmp((char*)(*pData)[--r] + pQSData->m_nKeyOffset,pivot,nKeyLen) > 0);
			pTemp			= (*pData)[l];
			(*pData)[l]		= (*pData)[r];
			(*pData)[r]		= pTemp;
		} while ( l < r );
		//==============================
		//Undo final swap
		pTemp			= (*pData)[l];
		(*pData)[l]		= (*pData)[r];
		(*pData)[r]		= pTemp;
		//==============================
		//Put pivot value in place
		pTemp			= (*pData)[l];
		(*pData)[l]		= (*pData)[j];
		(*pData)[j]		= pTemp;
		//==============================		
		if(l - i > 9)
		{
			top++;
			(pStack + top)->left = i;
			(pStack + top)->right = l - 1;
		}
		if(j - l > 9)
		{
			top++;
			(pStack + top)->left = l + 1;
			(pStack + top)->right = j;
		}
	}
	delete[] pStack;
	//Insertion Sort
	for(i = pQSData->m_nLow;i < pQSData->m_nHigh + 1;i ++)
		for(j = i;(j > pQSData->m_nLow) && (smartcmp((char*)(*pData)[j] + pQSData->m_nKeyOffset,(char*)(*pData)[j - 1] + pQSData->m_nKeyOffset,nKeyLen) < 0);j --)
		{
			pTemp			= (*pData)[j];
			(*pData)[j]		= (*pData)[j - 1];
			(*pData)[j - 1]	= pTemp;
		}

}

void CStockCache::SortIndex()
{
	int high = m_nSize - 1;
	if(high <= 0) return;

	try{
	KQuickSort QSData;
	QSData.m_nDataLen	= sizeof(CPtrArray);
	QSData.m_nKeyOffset	= 0;
	QSData.m_nLow		= 0;
	QSData.m_nHigh		= high;		

//	QSData.m_pData		= m_ptrIndexType.GetData();
	QSData.m_pData		= &m_ptrIndexType;
	QSData.m_nKeyLen		= QS_SHORT;
	QSort(&QSData);

	QSData.m_pData		= &m_ptrIndexDate;
	QSData.m_nKeyLen		= QS_SHORT;
	QSort(&QSData);

	QSData.m_pData		= &m_ptrIndexCode;
	QSData.m_nKeyLen		= QS_SHORT;
	QSort(&QSData);
	}
	catch(...)
	{
		TRACE("SortIndex ERROR !");
	}
}
//void CStockCache::CreateIndex()
//{
//	int size = m_ptrIndexDeleteData.GetSize();
//	for(int i = 0;i < size;i ++)
//		delete[] m_ptrIndexDeleteData[i];
//	m_ptrIndexDeleteData.RemoveAll();
//
//	size = m_nSize;
//
//	CacheIndex* pIndexType = new CacheIndex[size];
//	CacheIndex* pIndexDate = new CacheIndex[size];
//	CacheIndex* pIndexCode = new CacheIndex[size];
//	m_ptrIndexDeleteData.Add(pIndexType);
//	m_ptrIndexDeleteData.Add(pIndexDate);
//	m_ptrIndexDeleteData.Add(pIndexCode);
//
//	for(i = 0;i < size;i ++)
//	{
//		pIndexType->type = (((CacheData*)m_ptrData[i])->m_sfKey.m_nType & 0X0FFF);
//		pIndexType->no = i;
//		m_ptrIndexType.Add(pIndexType++);
//
//		pIndexDate->date = ((CacheData*)m_ptrData[i])->m_sfKey.m_lDate;
//		pIndexDate->no = i;
//		m_ptrIndexDate.Add(pIndexDate++);
//
//		memcpy(pIndexCode->code,((CacheData*)m_ptrData[i])->m_sfKey.m_szCode,8);
//		pIndexCode->no = i;
//		m_ptrIndexCode.Add(pIndexCode++);
//	}
//	SortIndex();
//}
