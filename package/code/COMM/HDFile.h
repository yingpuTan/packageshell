#ifndef __HD_FILE__
#define __HD_FILE__
#pragma pack(1)
#include "HDTable.h"
#include "CRegExp.h"
#include <vector>

class CHDFile
{
public:
	CHDFile(){};
	virtual ~CHDFile(){Empty();}

	bool       HaveTable(const char* pszname) {
		TableList::iterator iter = m_tablelist.find(pszname);
		return iter != m_tablelist.end();			
	}

	CHDTable&  GetHDTable(const char* pszName) {
		ASSERT(pszName != NULL || pszName != "");
		return m_tablelist[pszName];
	}

	CHDTable*  GetHDTableByIndex(int index) {
		if(index >= GetTableCount())
			return NULL;

		TableList::iterator iter = m_tablelist.begin();
		while(index-- > 0)		
			iter ++;
		
		return &(iter->second);
	}

	CHDTable&  operator[] (const char* pszName)
	{
		return GetHDTable(pszName);
	}
	const size_t  GetTableCount() {
		return m_tablelist.size();
	}

	void Empty() {		
		m_tablelist.erase(m_tablelist.begin(), m_tablelist.end());
		m_globalvalue.erase(m_globalvalue.begin(), m_globalvalue.end());
	}
/*
	void SetGlobalValue(const char* pszkey, const char* pszvalue) {
		if(pszkey == NULL || pszkey == "")
			return;

		m_globalvalue[pszkey] = pszvalue;
	}
*/
	void SetGlobalValue(const char* pszKey, const char* pData, int cbSize) {
		m_globalvalue[pszKey] = CDataField(pData, cbSize);
	}

	template <typename T>
		void SetGlobalValue(const char* pszKey, T value) {
			CDataField  data(value);
			m_globalvalue[pszKey] = (LPCTSTR)data;
		}

	const char* GetGlobalValue(const char* pszkey, const char* pszDef = "") {
		GlobalValue::iterator iter = m_globalvalue.find(pszkey);
		if(iter != m_globalvalue.end())
			return (const char*)iter->second;

		return pszDef;
	}
	
	long GetGlobalValueLength(const char* pszkey) {
		GlobalValue::iterator iter = m_globalvalue.find(pszkey);
		if(iter == m_globalvalue.end())
			return 0;

		return iter->second.GetStringLen();
	}
	std::string  GetTableList()
	{
		std::string  tl;
		
		TableList::iterator iter = m_tablelist.begin();
		while(iter != m_tablelist.end())
		{
			tl = tl + iter->first;
			tl = tl + "|";
			tl = tl + iter->first;
			tl = tl + "|";
			iter++;
		}
		return tl;
	}

	CString  ReplaceValue(LPCTSTR lpszOri)
	{
		static CRegExp exObj("\\${(\\w+)}");
		CString strOld = lpszOri;		

		while(exObj.Exec(strOld))
		{
			strOld.Replace(exObj.GetMatch(0), GetGlobalValue(exObj.GetMatch(1)));
		}
		return strOld;
	}

	//得到全局变量列表，用分割串格开
	std::string   GetGlobalValueList(const char* pszSep = "\n")
	{
		std::string  vl;
		GlobalValue::iterator iter = m_globalvalue.begin();
		while(iter != m_globalvalue.end())
		{
			vl += iter->first;
			vl += _T("=");
			vl += (const char*)iter->second;
			vl += pszSep;

			iter ++;
		}
		return vl;
	}

	CHDFile& operator = (const CHDFile& df)
	{
		Empty();
		m_globalvalue = df.m_globalvalue;
		m_tablelist   = df.m_tablelist;		
		return *this;
	}

	//合并全局数据，用df的数据覆盖当前对象中的同名数据
	int  CombineGlobalData(CHDFile& df)
	{
		GlobalValue::iterator iter = df.m_globalvalue.begin();
		while(iter != df.m_globalvalue.end())
		{
			m_globalvalue[iter->first] = iter->second;
			iter++;
		}
		return df.m_globalvalue.size();
	}
protected:
	//std::vector<CHDTable>	m_file;
	typedef std::map<std::string, CHDTable> TableList;
	//typedef std::map<std::string, std::string> GlobalValue;
	typedef std::map<std::string, CDataField> GlobalValue;

	TableList	m_tablelist;
	GlobalValue m_globalvalue;
};
#pragma pack()
#endif //__HD_FILE__