// Param.h: interface for the CParam class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(__PARAM_H__)
#define __PARAM_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "libutil.h"
#pragma pack(1)
class CParam  
{
public:
	CParam(const char* pszData = "")
	{
		SplitString(m_data, pszData);
	}
	CParam(std::string data)
	{
		SplitString(m_data, data.c_str());
	}
	CParam(CParam& data)
	{
		CStringMap& data2 = data.GetData();
		m_data = data2;
	}
	//virtual ~CParam();

public:
	CStringMap& GetData()
	{
		return m_data;
	}

	void Empty()
	{
		m_data.erase(m_data.begin(), m_data.end());
	}

	CParam& operator = (const CParam& data)
	{
		m_data = data.m_data;		
		return *this;
	}

	template<typename T>
	bool SetOpt(const char* pszOpt, T val)
	{
		CDataField v(val);

		m_data[pszOpt] = (LPCTSTR)v;
		return true;
	}

	bool SetOpt(const char* pszOpt, const char* pData, int len)
	{
		len = len > 0 ? len : strlen(pData);
		if(len <= 0)
		{
			m_data[pszOpt] = "";
			return false;
		}
		
		m_data[pszOpt] = std::string(pData, len);
		return true;
	}
	
	const char* operator [] (const char* pszOpt)
	{
		return GetData(pszOpt);
	}
	
	const char* GetData(const char* pszOpt, const char* def = "")
	{
		return GetDataField(m_data, pszOpt, def);
	}
	
	long        GetDataLong(const char* pszOpt, const char* def = "")
	{
		return GetDataFieldLong(m_data, pszOpt, def);
	}

	double		GetDataDouble(const char* pszOpt, const char* def = "")
	{
		return  GetDataFieldDouble(m_data, pszOpt, def);
	}

	std::string  GetCombineString(const char* Sep1 = "=", const char* Sep2 = "&", BOOL bUrlEncode = TRUE)
	{
		return CombineString(m_data, Sep1, Sep2, bUrlEncode);
	}

	bool  ParseString(const char*  strData, const char* Sep1 = "=", const char* Sep2 = "&", BOOL bUrlDecode = TRUE, BOOL bDelOld = TRUE)
	{
		if(bDelOld)
			Empty();
		return SplitString(m_data, strData, bUrlDecode) > 0;
	}

	bool  ParseString(const char*  strData, long nDataLen, const char* Sep1 = "=", const char* Sep2 = "&", BOOL bUrlDecode = TRUE, BOOL bDelOld = TRUE)
	{
		if(bDelOld)
			Empty();
		return SplitString(m_data, strData, bUrlDecode, nDataLen) > 0;
	}

	bool  ParseString(std::string&  strData, const char* Sep1 = "=", const char* Sep2 = "&", BOOL bUrlDecode = TRUE, BOOL bDelOld = TRUE)
	{
		if(bDelOld)
			Empty();
		return SplitString(m_data, strData.c_str(), bUrlDecode) > 0;
		
	}
protected:
	CStringMap  m_data;	
};
#pragma pack()
#endif // !defined(__PARAM_H__)
