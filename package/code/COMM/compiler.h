// compiler.h - class declare for all objects
//
#ifndef _INC_COMPILER_H
#define _INC_COMPILER_H

#include "dataType.h"
#include "template.h"

/////////////////////////////////////////////////////////////////////////////
class CSmartVariable;
class CStatement;
/////////////////////////////////////////////////////////////////////////////
//π´ Ω”Ô—‘±‡“Î∫Õº∆À„
//”Ôæ‰∑÷¿‡
#define	CP_NORMAL		0x00		//∏≥÷µ”Ôæ‰
#define	CP_IF			0x10		//IF”Ôæ‰
#define	CP_ELSE			0x20		//ELSE”Ôæ‰
#define	CP_BLOCK		0x30		//”Ôæ‰øÈ
#define	CP_DELETE		0x40		//“—…æ≥˝µƒ”Ôæ‰
#define CP_RETURN		0x50		//∑µªÿ”Ôæ‰

struct ExternalData;
class CCompiler
{
public:
	CCompiler();
	~CCompiler();
	CString Compile(const char* pszSource, CStatement* pHead, CSmartVariable* pVar); //÷˜∫Ø ˝
	CDataType CalcValue(CStatement* pHead, CSmartVariable* pVar, ExternalData* pExtData, long lIndex);
protected:
	void  ClearAll();
	char* SplitStatement(char* pBuffer, CStatement* pHead);
	
	char* SkipSpaceAndString(char* pBuffer);
	int GetMatchParenthesesPos(const char* pBuffer, int nLen = -1);
	
	char  ClassStatement(const char* pszStatement);
	char* GetStatementKey(char cType);
	CStatement* AddStatement(const char* pszStatement, CStatement* pPrev, CPtrArray& ayIf);

protected:
	CString CompileStatement(const char* pszStatement, CSmartVariable* pVar);
	CDataType CalcStatement(const char* pszStatement, CSmartVariable* pVar, ExternalData* pExtData, long lIndex);

	char* Number(char*& pcurr, CString& strOut, BOOL bFraction = TRUE);
	char* String(char*& pcurr, CString& strOut);
	char* Variable(char*& pcurr, CString& strOut, CSmartVariable* pVar);
	char* Operator(char*& pcurr, CString& strOut, char cLen, char cPrec);
	char* EndCompile(CString& strOut);

	char* PushOperator(const char* pszOper, char cLen, char cPrec, CString& strOut);
	char  IsOperator(const char* p, char& cLen);
	
	CSmartVariable* GetValidVariable(const char* pszVarName, CSmartVariable* pVar);

	CDataType GetVariableValue(const char* pszVar, CSmartVariable* pVar, ExternalData* pExtData, long lIndex); 
	CDataType HandleOperator(const char* pszOper, CSmartVariable* pVar, ExternalData* pExtData, long lIndex);
protected:
	friend class CStatement;
	CMapStringToOb	m_mapTempVarTable;

	CDataStack<CDataType>	m_skData;
	CStringArray	m_ayString;
};

/////////////////////////////////////////////////////////////////////////////
//π´ Ω”Ô—‘±‡“Î∫Õº∆À„”Ôæ‰Ω·ππ
class CStatement : public CObject
{
protected:
	DECLARE_SERIAL(CStatement);
public:
	CStatement(const char* pszStatement = NULL);
	~CStatement();
	CString GetStatement();
	char*	GetStatement(short& nLen);

	void SetStatement(const char* pszStatement);
	
	void SetNextStatement(CStatement* pStatement);
	void SetElseStatement(CStatement* pStatement);

	BOOL IsEmpty();
	void Empty();
public:
	short	m_nRefrence;
	static CCompiler m_cpCompiler;
protected:
	CString Compile(CCompiler* pComp, CSmartVariable* pVar);
	CDataType CalcValue(CCompiler* pComp, CSmartVariable* pVar, ExternalData* pExtData, long lIndex);
	friend class CCompiler;
protected:
	char*	m_pszStatement;
	short	m_nStatementLen;
	CStatement*	m_pNextStatement;
	CStatement*	m_pElseStatement;
	
};

#endif
