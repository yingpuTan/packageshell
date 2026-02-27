#ifndef _INC_SMART_H
#define _INC_SMART_H

#include "defines.h"
#include "struct3.h"
#include "dataType.h"
#include "template.h"

/////////////////////////////////////////////////////////////////////////////
//
struct ExternalData
{
	char			m_szCode[8];
	StockDay*		m_pDay;
	CMapPtrToPtr*	m_pMapFinance;
	ExternalData()
	{
		memset(this, 0, sizeof(ExternalData));
	}
};

/////////////////////////////////////////////////////////////////////////////
//智能处理类 - 变量类
class CSmartVariable : public CObject
{
protected:
	DECLARE_SERIAL(CSmartVariable);
	CSmartVariable();
public:
	CSmartVariable(short nCode, const char* pszShortName, const char* pszFullName);
	CSmartVariable(const CSmartVariable& svData);
	
	virtual CDataType CalcValue(ExternalData* pExtData, long lSize, long lOffset = 0);
	virtual CSmartVariable* GetValidVariable(const char* pszVarName);
	
	BOOL IsEmpty();

	static CString AddVariable(CSmartVariable* pNewVariable);
	static CString DeleteVariable(const char* pszVarName);
	static CSmartVariable* GetVariable(const char* pszVarName);
	static POSITION GetStartPosition();
	static CSmartVariable* GetNextAssoc(POSITION& rNextPosition, BOOL& bCommon);

	static int GetVariableCount();
	static void InitHashTable(int nHash);

	friend void EmptyVaribleTable();

	const char* GetShortName() const { return m_szShortName; }
	const char*	GetFullName() const { return m_szFullName; }
	short GetVariableCode() const { return m_nCode; }
//operator '=='
	BOOL operator==(const CSmartVariable& data)
	{  
		return Compare(data) == 0; 
	}
	BOOL operator==(const char* data)
	{  
		return Compare(data) == 0;
	}
//operator '!='
	BOOL operator!=(const CSmartVariable& data)
	{  
		return Compare(data) != 0; 
	}
	BOOL operator!=(const char* data)
	{  
		return Compare(data) != 0;
	}
	const CSmartVariable& operator=(const CSmartVariable& dataSrc);
	const CSmartVariable& operator=(const CDataType& dataSrc);

protected:
	void Clone(const CSmartVariable* psvData);

	// data comparison
	int Compare(const CSmartVariable&  dataSrc) const
	{
		return Compare(dataSrc.m_szShortName);
	}
	int Compare(const char*  dataSrc) const
	{
		if(dataSrc == NULL)
		{
			return 1;
		}
		return strcmp(m_szShortName, dataSrc);
	}
protected:
	short	m_nCode;
	char	m_szShortName[9];
	char	m_szFullName[65];
	
	CDataType	m_dtVarValue;
protected:
	static CMapStringToOb	m_mapVarTable;
};

/////////////////////////////////////////////////////////////////////////////
//智能处理类 - 函数类
class CStatement;
class CSmartFunction : public CSmartVariable
{
protected:
	DECLARE_SERIAL(CSmartFunction);
	CSmartFunction();
public:
	CSmartFunction(short nCode, const char* pszShortName, const char* pszFullName);
	CSmartFunction(const CSmartFunction& sfData);
	~CSmartFunction();
	
	virtual CDataType CalcValue(ExternalData* pExtData, long lSize, long lOffset = 0);
	virtual CSmartVariable* GetValidVariable(const char* pszVarName);

	void SetFuncValue(CDataType dtValue, int nIndex);
	void EmptyFuncValue() { m_ayValue.RemoveAll(); }
	
	static void EmptyAllFuncValue();
	
	CString AddInputVariable(CSmartVariable* pNewVariable, int nPos = -1);
	void SetInputVarTable(CDataType* pData, int nSize, int nPos = 0);
	int  GetInputVarCount();

	void AddStatement(CStatement* pCompiled);
	const CSmartFunction& operator=(const CSmartFunction& dataSrc);
protected:
	void DeleteStatement();
	void Clone(const CSmartFunction* psfData);

	CDataType MaxMin(ExternalData* pExtData, long lIndex, BOOL bMax);
	CDataType Average(ExternalData* pExtData, long lIndex);
protected:
	CDataArray<CSmartVariable>	m_ayInputVarTable;
	CDataArray<CDataType>		m_ayValue;
	
	CString		m_strSource;
	CStatement*	m_pCompiled;
};

#endif
