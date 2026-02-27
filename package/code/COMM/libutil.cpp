#include "stdafx.h"
#include "libutil.h"
#include "defines.h"
#include "tools.h"

#include <share.h>
#include <io.h>

int  ChangeHD10ToHDTable(CHDTable& table, void* pBuffer, long lLen, char* pszPrefix/* = NULL*/, RowColorCallback callback/* = NULL*/)
{
	long lTime = GetTickCount();

	if(pBuffer == NULL || lLen <= 0)
	{
		return 0;
	}
	DbFileFlag* pHead = (DbFileFlag*)pBuffer;
	if(memcmp(pHead->m_szFlag, "hd1.0", sizeof(pHead->m_szFlag)))
	{
		return 0;
	}
	int nTotalSize = pHead->m_nHeadSize + pHead->m_lRecordSum * pHead->m_nRecordLen;
	if(nTotalSize > lLen || pHead->m_nField <= 0 || pHead->m_nRecordLen <= 0)
	{
		return 0;
	}
	
	DbFieldName* pFieName = (DbFieldName*)((char*)pHead + pHead->m_nHeadSize - pHead->m_nField * sizeof(DbFieldName));

	table.Empty();
	table.SetColumnNumber(pHead->m_nField + 2);		// 增加一列用于存放字体显示颜色
	table.SetColumnProperty(pHead->m_nField, NS_NAME, "FCOLOR");
	table.SetColumnProperty(pHead->m_nField + 1, NS_NAME, "BCOLOR");
	
	void* pValue = NULL;
	for(int j = 0; j < pHead->m_nField; j++)
	{
		pValue = NULL;

		table.SetColumnProperty(j, NS_ID, pHead->m_dfDescr[j].m_nType & ~SF_TYPE_MASK);
		if(pszPrefix != NULL)
		{
			CString strID;
			strID.Format(_T("%s%d"), pszPrefix, pHead->m_dfDescr[j].m_nType & ~SF_TYPE_MASK);
			table.SetColumnProperty(j, NS_NAME, strID);
		}
		
		table.SetColumnProperty(j, "type",   pHead->m_dfDescr[j].m_nType);
		table.SetColumnProperty(j, "format", pHead->m_dfDescr[j].m_cFormat);
		
		if(pHead->m_dfDescr[j].m_cFormat & DD_FIELD_NAME)
		{
			table.SetColumnProperty(j, "caption", pFieName[j].m_szFieldName);
		}

		short nType = pHead->m_dfDescr[j].m_nType & SF_TYPE_MASK;
		if((nType == DTE_CHAR) || (nType == DTE_STRING))
		{
			table.SetColumnProperty(j, "width", pHead->m_dfDescr[j].m_cLength);						
		}
		else if(nType != DTE_MEMO)
		{
			table.SetColumnProperty(j, "width", 
				((pHead->m_dfDescr[j].m_cLength >> 4) & 0x0F) + (pHead->m_dfDescr[j].m_cLength & 0x0F));									
			table.SetColumnProperty(j, "dec", (pHead->m_dfDescr[j].m_cLength & 0x0F));
		}
	}

	unsigned char* pcLength = (unsigned char *)new char[pHead->m_nField];
	int nOffset = 0;
	for(int i = 0; i < pHead->m_nField; i++)
	{
		short nType = pHead->m_dfDescr[i].m_nType & SF_TYPE_MASK;
		if((nType == DTE_LONG) || (nType == DTE_DATETIME))
		{
			pcLength[i] = 4;
		}
		else if((nType == DTE_DOUBLE) || (nType == DTE_MEMO))
		{
			pcLength[i] = 8;
		}
		else
		{
			pcLength[i] = pHead->m_dfDescr[i].m_cLength;
		}
		nOffset += pcLength[i];
	}

	LANGID wID = GetSystemDefaultLangID();
	BOOL bBig5 = (wID == 0x404 || wID == 0xC04);

	char* pData = (char*)pBuffer + pHead->m_nHeadSize;
	int nCurIndex = -1;
	char szTemp[256];
	for(i = 0; i < (long)pHead->m_lRecordSum; i++)
	{
		nCurIndex = table.InsertItem();
		if(nCurIndex < 0)
			continue;

		char* pField = pData;
		CSmartBuffer bufferKey;
		for(int j = 0; j < pHead->m_nField; j++)
		{
			int nFieldLen = 0;
			switch(pHead->m_dfDescr[j].m_nType & SF_TYPE_MASK)
			{
				case DTE_CHAR:
				case DTE_STRING:
				{
					nFieldLen = (int)pHead->m_dfDescr[j].m_cLength;

					memset(szTemp, 0, sizeof(szTemp));
					memcpy(szTemp, pField, min(pcLength[j], sizeof(szTemp) - 1));
					CString strTemp(szTemp, (int)pHead->m_dfDescr[j].m_cLength);
					strTemp.TrimLeft();
					strTemp.TrimRight();


					if(bBig5)
					{
						GB2Big(strTemp.GetBuffer(0), strTemp.GetLength());
					}
					
					table.SetItemText(nCurIndex, j, strTemp);
					break;
				}
				case DTE_LONG:
				case DTE_DATETIME:
				{
					nFieldLen = 4;

					table.SetItemText(nCurIndex, j, *(long*)pField);
					break;
				}
				case DTE_DOUBLE:
				{
					nFieldLen = 4;

					table.SetItemText(nCurIndex, j, *(double*)pField);
					break;
				}
				case DTE_MEMO:
				{
					nFieldLen = 8;

					long* pl = (long*)pField;
					long  nLen = pl[1];
					long  nOffset = pl[0];

					char* pMemo = (char*)pBuffer + nTotalSize + nOffset;
					if(((nOffset + nLen) <= (lLen - nTotalSize)) 
						&& nLen > 0 && nOffset >= 0)
					{
						const char szPath[] = ".\\mail\\";
						_smkdir(szPath);
						char* pFileName = _tempfname(szPath, "m", "txt");
						if(pFileName != NULL)
						{
							FILE* fp = _fsopen(pFileName, "wb", _SH_DENYNO);
							if(fp != NULL)
							{
								table.SetItemText(nCurIndex, j, pFileName);
								fwrite(pMemo, 1, nLen, fp);
								fclose(fp);
							}
						}
					}
/*
					long* pl = (long*)pField;
					long  nOffset = pl[0];
					long  nLen = pl[1];

					char* pMemo = (char*)pBuffer + nTotalSize + nOffset;
					if(((nOffset + nLen) <= (lLen - nTotalSize)) && nLen > 0 && nOffset >= 0)
					{
						char* pszMemoBuffer = new char[nLen + 1];
						memset(pszMemoBuffer, 0, nLen + 1);
						memcpy(pszMemoBuffer, pMemo, nLen);

						table.SetItemText(nCurIndex, j, pszMemoBuffer);
					}*/
					break;
				}
			}
			if(pHead->m_dfDescr[j].m_cFormat & DD_KEY)
			{
				bufferKey.Append(pField, nFieldLen);
			}
			
			pField += pcLength[j];
		}
		
		long lID = 0;
		if(bufferKey.GetBufferLen() > 0)
		{
			lID = GetMessageAuth(bufferKey.GetBuffer(), bufferKey.GetBufferLen());
		}
		else
		{
			lID = GetMessageAuth(pData, pHead->m_nRecordLen);
		}
		table.SetItemData(nCurIndex, lID);

		if(callback != NULL)
		{
			COLORREF cr = callback(table, nCurIndex);
			CString strColor;
			strColor.Format("%x", cr);
			table.SetItemText(nCurIndex, "FCOLOR", strColor);
		}
//		else
//			table.SetItemText(nCurIndex, "FCOLOR", "000000");

		pData += pHead->m_nRecordLen;
	}
	
	delete[] pcLength;

	lTime = GetTickCount() - lTime;
//	TRACE("ChangeHD10ToHDTable Cost %d ms\n", lTime);
	
	return table.GetItemCount();
}

#define GetBufferPos(bf, pos)  ((bf).GetBuffer()[(pos)])
int SplitString(CStringMap& mp, const char* pszData, BOOL bUrlEncode/* = TRUE*/, long nDataLen/* = 0*/, BOOL bIgnoreNull/* = TRUE*/)
{
	if(pszData == NULL || pszData[0] == '\0')
		return 0;

	DWORD dwBegin = GetTickCount();
#if 1
	int nCount = 0;
	char c;
	CSmartBuffer buffer;
	CSmartBuffer dumpStr;
	if(nDataLen > 0)
	{
		dumpStr.Append(pszData, nDataLen);
	}
	else
	{
		dumpStr << pszData;
	}

	for(int i = 0; i < dumpStr.GetBufferLen(); i ++)
	{
		c = GetBufferPos(dumpStr, i);

		if(c == '&' || c == '\r' || c == '\n' || c == '\001')
			GetBufferPos(dumpStr, i) = '\0';
	}

	char* pszName = NULL;
	char* pszValue = NULL;
	int   nPos = 0;	
	while(1)
	{
		while(nPos < dumpStr.GetBufferLen() && GetBufferPos(dumpStr, nPos) == '\0') nPos ++;
		if(nPos >= dumpStr.GetBufferLen()) break;

		pszName = dumpStr.GetBuffer() + nPos;

		while(nPos < dumpStr.GetBufferLen() && GetBufferPos(dumpStr, nPos) != '=') nPos ++;
		if(nPos >= dumpStr.GetBufferLen()) break;

		dumpStr.GetBuffer()[nPos] = '\0';
		nPos ++;
		pszValue = dumpStr.GetBuffer() + nPos;

		if(*pszValue != '\0')
		{
			nPos += strlen(pszValue);
			buffer.Empty();
			buffer.Append(pszValue);

			int nLen = buffer.GetBufferLen();
			if(bUrlEncode)
				nLen = php_url_decode(buffer.GetBuffer(), buffer.GetBufferLen());

			mp[pszName] = std::string(buffer.GetBuffer(), nLen);		

			nCount ++;
		}
		else if (!bIgnoreNull)
		{
			// 增加空字符串
			buffer.Empty();
			buffer.Append("");
			
			mp[pszName] = std::string(buffer.GetBuffer());		
			
			nCount ++;
		}	
	}

#else
	int nCount = 0;
	CRegExp exObj("([^=&\r\n]+)=([^=&\r\n]*)");
	BOOL bMatched = exObj.Exec(pszData);
	CSmartBuffer buffer;
	while(bMatched)
	{	
		buffer.Empty();
		buffer.Append((LPCTSTR)exObj.GetMatch(2));		

		int nLen = php_url_decode(buffer.GetBuffer(), buffer.GetBufferLen());
		
		mp[(LPCTSTR)exObj.GetMatch(1)] = std::string(buffer.GetBuffer(), nLen);
		
		bMatched = exObj.Exec();
		nCount ++;
	}
#endif
	return nCount;
}

std::string CombineString(CStringMap& mp, const char* pszSep1, const char* pszSep2, BOOL bUrlEncode/* = TRUE*/)
{
	DWORD dwBegin = GetTickCount();

	//std::string strData;
	CSmartBuffer strData;
	CSmartBuffer buffer;
	int          nLen = 0;
	char*		 pszUrl;

	int  nSep1Len = strlen(pszSep1);
	int  nSep2Len = strlen(pszSep2);

	CStringMap::iterator iter = mp.begin();
	while(iter != mp.end())
	{
		strData.Append(iter->first.c_str(), iter->first.size());
		strData.Append(pszSep1, nSep1Len);
		//strData += iter->first;
		//strData += pszSep1;

		
		
		if(bUrlEncode)
		{
			buffer.Empty();
			buffer.Append(iter->second.c_str(), iter->second.size());
			pszUrl = php_url_encode(buffer.GetBuffer(), buffer.GetBufferLen(), &nLen);
			if(pszUrl)
			{
				strData.Append(pszUrl, nLen);
				//strData += pszUrl;
				delete[] pszUrl;
			}
		}
		else
		{
			strData.Append(iter->second.c_str(), iter->second.size());
			//strData += buffer.GetBuffer();
		}

		strData.Append(pszSep2, nSep2Len);
		//strData += pszSep2;
		++iter;
	}
	return std::string(strData.GetBuffer(), strData.GetBufferLen());
}

#define  WIN_STYLE  _T("\r\n")
#define	 UNIX_STYLE _T("\n")

#define  LINE_END	 WIN_STYLE

//////////////////////////////////////////////////////////////////////////
int ChangeHDFile2Txt(CHDFile& file, CSmartBuffer& buffer)
{
	std::string globle = file.GetGlobalValueList(LINE_END);
	buffer.Append(globle.c_str(), globle.length());
	
	if(file.HaveTable("querydata"))
	{		
		buffer.Append(_T("[LIST querydata]"));
		buffer.Append(LINE_END);
		CHDTable& table = file.GetHDTable("querydata");
		
		int nItem   = table.GetItemCount();
		int nColumn = table.GetColumnNumber();
		
		for(int nIndex = 0; nIndex < nColumn; nIndex++)
		{
			buffer.Append(table.GetColumnProperty(nIndex));
			if(nIndex != nColumn - 1)
				buffer.Append("\t");
		}
		buffer.Append(LINE_END);
		
		for(int i = 0; i < nItem; i ++)
		{
			for(int j = 0; j < nColumn; j++)
			{				
				buffer.Append(table.GetItemText(i, j));
				if(j != nColumn - 1)
					buffer.Append("\t");
			}
			buffer.Append(LINE_END);
		}
	}
	return 0;
}

int ChangeHDFIle2XML(CHDFile& file, CSmartBuffer& buffer)
{
	ASSERT(FALSE);
	return 0;
}

long ChangeDigital(const char* pszData)
{
	static CRegExp  exObj("^0[xX]");
	if(exObj.Exec(pszData))	//判断是否为16进制的字符串
	{
		return _tcstol(pszData, NULL, 16);
	}
	else
	{
		return atol(pszData);
	}
}

int CopyMap2HDFile(CStringMap& md, CHDFile& data)
{
	CStringMap::iterator iter = md.begin();
	while(iter != md.end())
	{
		data.SetGlobalValue(iter->first.c_str(), iter->second.c_str());
		iter ++;
	}
	return md.size();
}

char  GetDataField(std::string data, int index, char def/* = '\0'*/)
{
	if(index >= data.size())
		return def;
	
	return data.at(index);
}

char GetDataFieldChar(CStringMap& md, const char* pszName, int index, char def /* = '\0' */)
{
	return GetDataField(GetDataField(md, pszName), index, def);
}

const char* GetDataField(CStringMap& md, const char* pszName, const char* pszDef)
{
	if(md.find(pszName) != md.end())
		return md[pszName].c_str();

	return pszDef;
}

long GetDataFieldLong(CStringMap& md, const char* pszName, const char* pszDef/* = ""*/)
{
	return ChangeDigital(GetDataField(md, pszName, pszDef));
}

double GetDataFieldDouble(CStringMap& md, const char* pszName, const char* pszDef /* = "" */)
{
	return atof(GetDataField(md, pszName, pszDef));
}

