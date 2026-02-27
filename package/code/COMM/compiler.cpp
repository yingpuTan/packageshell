#include "stdafx.h"
#include "compiler.h"

#include "tools.h"
#include "smart.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
//错误信息
#define ER_INPUT_NULL				"输入的源程序为空"
#define ER_BRACE_NO_MATCH			"语句块标志\"{ }\"不匹配"
#define ER_ELSE_NO_IF				"\"else\"语句与\"if\"语句不匹配"
#define ER_NO_MATCH_PARENTHESES		"\"()\"不匹配"
#define ER_IF_NO_CONDITION			"\"if\"语句中没有条件"
#define ER_LESS_OPERATOR			"操作数不合法或缺少操作符"
#define ER_STRING_LESS_END			"字符串缺少结束符<\">或<'>"

#define ER_INVALID_CHAR				"非法字符"
#define ER_OUTPUT_NULL				"输出为空"
#define ER_STRING_INTE_ERROR		"字符串内部错误"
#define ER_ASSIGN_NO_VAR			"赋值语句没有变量"
#define ER_OPERATOR_ERROR			"操作符使用不合法"
#define ER_REFR_NULL				"变量引用操作符[]内不能为空"
#define ER_FUNC_PARAM_NO_MATCH		"函数变量个数不匹配"
#define ER_FUNC_LESS_INPUT			"函数缺少输入变量"
#define ER_VAR_NO_EXIST				"变量不存在"
#define ER_STACK_INTE_ERROR			"操作符栈内部错误"
#define ER_FUNC_INTE_ERROR			"函数内部错误"
#define ER_OPERATOR_LEFT_NO_MATCH	"操作符\" ( [ << \"不匹配"
#define ER_OPERATOR_RIGHT_NO_MATCH	"操作符\" ) ] >> \"不匹配"
#define ER_ASSIGN_VAR				"赋值语句缺少变量"
#define ER_LESS_OPERAND				"缺少操作数"
#define ER_OPER_INTE_ERROR			"操作符内部错误"

#define OT_PASSED					"#PASSED#"
#define OT_RETURN					"#RETURN#"
/////////////////////////////////////////////////////////////////////////////

struct KeyWord
{
	char	m_cType;
	char	m_szKey[8];
};

static KeyWord  gKeyWord[] = 
{
	{CP_IF, "if"},				//IF语句
	{CP_ELSE, "else"},			//ELSE语句
	{CP_BLOCK,  "{ }"},			//语句块
	{CP_RETURN, "return"},		//返回语句
	{CP_DELETE, "@ @"}			//已删除的语句
};

//公式语言编译和计算

CCompiler::CCompiler()
{
}

CCompiler::~CCompiler()
{
	ClearAll();
}
   
void CCompiler::ClearAll()
{
	POSITION pos = m_mapTempVarTable.GetStartPosition();
	CString strKey;
	CObject* pObj;
	while(pos != NULL)
	{
		m_mapTempVarTable.GetNextAssoc(pos, strKey, pObj);
		if(pObj != NULL)
		{
			m_mapTempVarTable.RemoveKey(strKey);
			delete pObj;
		}
	}
	m_skData.RemoveAll();
}

CString CCompiler::Compile(const char* pszSource, CStatement* pHead, CSmartVariable* pVar)
{
	if(pszSource == NULL || pszSource[0] == '\0' || pHead == NULL)
	{
		return ER_INPUT_NULL;
	}
	int nLen = strlen(pszSource) + 1;
	char* pBuffer = new char[nLen];
	strcpy(pBuffer, pszSource);
	
	ClearAll();
	char* pError = SplitStatement(pBuffer, pHead);
	delete[] pBuffer;
	if(pError != NULL)
	{
		return pError;
	}
	return pHead->Compile(this, pVar);
}

struct IfStatement
{
	CStatement*	m_pIf;
	CStatement*	m_pPrevNext;
	CStatement*	m_pPrevElse;
	short		m_nState;
	char		m_szBlock[8];
	IfStatement()
	{
		memset(this, 0, sizeof(IfStatement));
	}
};

#define IS_START		0x0
#define IS_STOP			0x1
#define IS_NEXT			0x0
#define IS_ELSE			0x2

#define IS_NEXT_START	(IS_NEXT | IS_START)
#define IS_NEXT_STOP	(IS_NEXT | IS_STOP)	
#define IS_ELSE_START	(IS_ELSE | IS_START)
#define IS_ELSE_STOP	(IS_ELSE | IS_STOP)

char* CCompiler::SplitStatement(char* pBuffer, CStatement* pHead)
{
	char* pError = SkipSpaceAndString(pBuffer);
	if(pError != NULL)
	{
		return pError;
	}
	char* p = pBuffer;
	char* s = p;
	int nLen = 0;
	int nBrace = 0;
	CStringArray ayStatement;
	while(1)
	{
		if(*p == ';' || *p == '{' || *p == '}' || *p == '\0')
		{
			if(nLen > 0)
			{
				ayStatement.Add(CString(s, nLen + 1));
			}
			if(*p == '{')
			{
				CString strState;
				char* pKeyBlock = GetStatementKey(CP_BLOCK);
				strState.Format("%s%d", pKeyBlock, ++nBrace);
				ayStatement.Add(strState);
			}
			else if(*p == '}')
			{
				CString strState;
				char* pKeyBlock = GetStatementKey(CP_BLOCK);
				strState.Format("%s%d", pKeyBlock, nBrace);
				ayStatement.Add(strState);
				nBrace--;
			}
			nLen = 0;
			if(*p == '\0')
			{
				break;
			}
			s = ++p;
		}
		else
		{
			p++;
			nLen++;
		}
	}
	if(nBrace != 0)
	{
		return ER_BRACE_NO_MATCH;
	}
	int nSize = ayStatement.GetSize();
	if(nSize <= 0)
	{
		return ER_INPUT_NULL;
	}
	
	pHead->Empty();
	CStatement*	pPrev = pHead;
	CPtrArray ayIf;
	for(int i = 0; i < nSize; i++)
	{
		CString strStatement = ayStatement[i];
		char cType = ClassStatement(strStatement);
		switch(cType & 0xF0)
		{
			case CP_RETURN:
			{
				char cPos = cType & 0x0F;
				strStatement = strStatement.Mid(cPos);
				strStatement = OT_RETURN + strStatement;
			}
			case CP_NORMAL:			//赋值语句
			{
				pPrev = AddStatement(strStatement, pPrev, ayIf);
				break;
			}
			case CP_IF:				//IF语句
			{
				char cPos = cType & 0x0F;
				if(cPos < 0)
				{
					pError = ER_IF_NO_CONDITION;
					break;
				}
				strStatement = strStatement.Mid(cPos);
				int nPos = GetMatchParenthesesPos(strStatement);
				if(nPos < 0)
				{
					pError = ER_NO_MATCH_PARENTHESES;
					break;
				}
				if(nPos == 0)
				{
					pError = ER_IF_NO_CONDITION;
					break;
				}
				CString strLeft = strStatement.Left(nPos);
				pPrev = AddStatement(strLeft, pPrev, ayIf);
				strStatement = strStatement.Mid(nPos + 1);
				if(!strStatement.IsEmpty() && strStatement[0] != ';')
				{
					IfStatement* pIf = new IfStatement;
					pIf->m_pIf = pPrev;
					ayIf.Add(pIf);
					if(strStatement[0] != '{')
					{
						ayStatement.InsertAt(i+1, strStatement);
						nSize++;
					}
				}
				break;
			}
			case CP_ELSE:			//ELSE语句
			{
				int nIfSize = ayIf.GetSize() - 1;
				if(nIfSize < 0)
				{
					pError = ER_ELSE_NO_IF;
					break;
				}
				IfStatement* pIf = (IfStatement*)ayIf[nIfSize];
				if(pIf->m_nState != IS_NEXT_STOP)
				{
					pError = ER_ELSE_NO_IF;
					break;
				}
				pIf->m_nState = IS_ELSE_START;
				char cPos = cType & 0x0F;
				strStatement = strStatement.Mid(cPos);
				if(!strStatement.IsEmpty())
				{
					ayStatement.InsertAt(i+1, strStatement);
					nSize++;
				}
				break;
			}
			case CP_BLOCK:			//语句块
			{
				int nIfSize = ayIf.GetSize() - 1;
				if(nIfSize < 0)
				{
					break;
				}
				IfStatement* pIf = (IfStatement*)ayIf[nIfSize];
				if(pIf->m_nState & IS_STOP)
				{
					break;
				}
				if(pIf->m_szBlock[0] == '\0')
				{
					strcpy(pIf->m_szBlock, strStatement);
				}
				else if(!strcmp(pIf->m_szBlock, strStatement))
				{
					memset(pIf->m_szBlock, 0, sizeof(pIf->m_szBlock));
					pIf->m_nState |= IS_STOP;
				}
				break;
			}
		}
		if(pError != NULL)
		{
			break;
		}
	}
	int nIfSize = ayIf.GetSize();
	for(i = 0; i < nIfSize; i++)
	{
		IfStatement* pIf = (IfStatement*)ayIf[i];
		delete pIf;
	}
	return pError;
}

char* CCompiler::SkipSpaceAndString(char* pBuffer)
{
	CString strText;
	m_ayString.RemoveAll();
	int nLen = strlen(pBuffer);
	for(int i = 0; i < nLen; i++)
	{
		if(!(!(pBuffer[i] & 0x80) && pBuffer[i] <= 0x20))
		{
			if(pBuffer[i] == '\'' || pBuffer[i] == '"')
			{
				char cEnd = pBuffer[i];
				CString strString;
				for(; i < nLen; i++)
				{
					strString += pBuffer[i];
					if(pBuffer[i] == cEnd)
					{
						break;
					}
				}
				if(i >= nLen)
				{
					return ER_STRING_LESS_END;
				}
				int nIndex = m_ayString.Add(strString);
				strString.Format("\"%d\"", nIndex);
				strText += strString;
				i++;
			}
			else
			{
				strText += pBuffer[i];
			}
		}
	}
	strcpy(pBuffer, strText);
	return NULL;
}

int CCompiler::GetMatchParenthesesPos(const char* pBuffer, int nLen)
{
	int nParentheses = 1;
	if(nLen < 0)
	{
		nLen = strlen(pBuffer);
	}
	for(int i = 0; i < nLen; i++)
	{
		if(pBuffer[i] == '(')
		{
			nParentheses++;
		}
		else if(pBuffer[i] == ')')
		{
			if(nParentheses-- == 1)
			{
				return i;
			}
		}
	}
	return -1;
}

char CCompiler::ClassStatement(const char* pszStatement)
{
	char cType = 0;
	int nSize = sizeof(gKeyWord) / sizeof(KeyWord);
	for(int i = 0; i < nSize; i++)
	{
		if(strstr(pszStatement, gKeyWord[i].m_szKey) == pszStatement)
		{
			break;
		}
	}
	if(i < nSize)
	{
		char cType = gKeyWord[i].m_cType; 
		char cPos  = (char)strlen(gKeyWord[i].m_szKey);
		if(cType == CP_IF)
		{
			if(pszStatement[cPos] == '(')
			{
				cPos++;
			}
			else if(pszStatement[cPos] == '\0')
			{
				cPos = 0;
			}
			else
			{
				cPos  = 0;
				cType = CP_NORMAL;
			}
		}
		cType |= cPos;
	}
	return cType;
}

char* CCompiler::GetStatementKey(char cType)
{
	int nSize = sizeof(gKeyWord) / sizeof(KeyWord);
	cType &= 0xF0;
	for(int i = 0; i < nSize; i++)
	{
		if(gKeyWord[i].m_cType == cType)
		{
			return gKeyWord[i].m_szKey;
		}
	}
	return NULL;
}

CStatement* CCompiler::AddStatement(const char* pszStatement, CStatement* pPrev, CPtrArray& ayIf)
{
	CStatement* pNew = new CStatement(pszStatement);
	int nIfSize = ayIf.GetSize();
	if(pPrev == NULL)
	{
		return pNew;
	}
	else if(pPrev->IsEmpty())
	{
		pPrev->SetStatement(pszStatement);
		delete pNew;
		pNew = pPrev;
	}
	else if(nIfSize < 0)
	{
		pPrev->SetNextStatement(pNew);	
	}
	else
	{
		IfStatement* pIf = (IfStatement*)ayIf[nIfSize];
		switch(pIf->m_nState)
		{
			case IS_NEXT_START:
			{
				if(pIf->m_pPrevNext == NULL)
				{
					pIf->m_pIf->SetNextStatement(pNew);
				}
				else
				{
					pIf->m_pPrevNext->SetNextStatement(pNew);
				}
				pIf->m_pPrevNext = pNew;
				if(pIf->m_szBlock[0] == '\0')
				{
					pIf->m_nState = IS_NEXT_STOP;
				}
				break;
			}
			case IS_NEXT_STOP:
			{
				pIf->m_pIf->SetElseStatement(pNew);
				if(pIf->m_pPrevNext == NULL)
				{
					pIf->m_pIf->SetNextStatement(pNew);
				}
				else
				{
					pIf->m_pPrevNext->SetNextStatement(pNew);
				}
				ayIf.RemoveAt(nIfSize);
				delete pIf;
				break;
			}
			case IS_ELSE_START:
			{
				if(pIf->m_pPrevElse == NULL)
				{
					pIf->m_pIf->SetElseStatement(pNew);
				}
				else
				{
					pIf->m_pPrevElse->SetNextStatement(pNew);
				}
				pIf->m_pPrevElse = pNew;
				if(pIf->m_szBlock[0] == '\0')
				{
					pIf->m_nState = IS_ELSE_STOP;
				}
				break;
			}
			case IS_ELSE_STOP:
			{
				if(pIf->m_pPrevNext == NULL)
				{
					pIf->m_pIf->SetNextStatement(pNew);
				}
				else
				{
					pIf->m_pPrevNext->SetNextStatement(pNew);
				}
				if(pIf->m_pPrevElse == NULL)
				{
					pIf->m_pIf->SetElseStatement(pNew);
				}
				else
				{
					pIf->m_pPrevElse->SetNextStatement(pNew);
				}
				ayIf.RemoveAt(nIfSize);
				delete pIf;
				break;
			}
		}
	}
	return pNew;
}
	
struct OperatorPrec
{
	char	m_cChar[3];
	char	m_cPrec;
};

//输出类型
#define OT_OPER				'$'				//操作符
#define OT_VAR				'#'				//变量
#define OT_VARTIME			'['				//变量取时间
#define OT_FUNC				'@'				//函数
#define OT_FUNCPAR			'*'				//函数自变量
#define OT_REFR_B			'('				//变量引用开始
#define OT_REFR_E			')'				//变量引用结束

//操作符优先级
#define OT_PUSH				0
#define OT_POPUP			1
#define OT_NULL				OT_POPUP			

#define OT_ASSIGN			9
#define OT_BINARY_START		10
#define OT_UNARY_START		100

static OperatorPrec gOper[] = 
{
	{"(", OT_PUSH }, {"[", OT_PUSH }, {"<<", OT_PUSH }, {"@", OT_PUSH },	//栈底
	{")", OT_POPUP}, {"]", OT_POPUP}, {">>", OT_POPUP}, {",", OT_POPUP}, //全部出栈

	{"==",  OT_BINARY_START +  3 },							//等于
	
	{"=",   OT_ASSIGN },									//赋值

	{"|",   OT_BINARY_START +  0 },							//逻辑或
	{"&",   OT_BINARY_START +  1 },							//逻辑与
	{"!=",  OT_BINARY_START +  2 },							//不等于
	{"<>",  OT_BINARY_START +  2 },							//不等于
	{">=",  OT_BINARY_START +  4 },							//大于等于
	{">",   OT_BINARY_START +  5 },							//大于
	{"<=",  OT_BINARY_START +  6 },							//小于等于
	{"<",   OT_BINARY_START +  7 },							//小于
	{"-",   OT_BINARY_START +  8 },							//减
	{"+",   OT_BINARY_START +  9 },							//加
	{"/",   OT_BINARY_START + 10 },							//除
	{"*",   OT_BINARY_START + 11 },							//乘

	{"\"",  OT_UNARY_START + 0 },							//一元加(正号)
	{"'",  OT_UNARY_START + 1 },							//一元减(负号)
	{"!",   OT_UNARY_START + 2 }							//逻辑非(一元)
};

CString CCompiler::CompileStatement(const char* pszStatement, CSmartVariable* pVar)
{
	if(pszStatement == NULL || pszStatement[0] == '\0' || pVar == NULL)
	{
		return ER_INPUT_NULL;
	}
	CString strOut = OT_PASSED;
	char* pcurr = (char*)pszStatement;
	char* pError = NULL;
	char cLen, cPrec;
	if(strstr(pcurr, OT_RETURN) == pcurr)
	{
		strOut += OT_RETURN;
		pcurr += strlen(OT_RETURN);
	}
	while(*pcurr != '\0' && *pcurr != ';' && pError == NULL)
	{
		cPrec = IsOperator(pcurr, cLen);
		if(cPrec < 0)
		{
			if(!(*pcurr & 0x80) && (isdigit(*pcurr) || *pcurr == '.'))  //常量
			{
				pError = Number(pcurr, strOut);
			}
			else if(*pcurr == '"')                         //字符串
			{
				pError = String(pcurr, strOut);			
			}
			else if(__iscsymf(*pcurr) || (*pcurr & 0x80))  //变量
			{
				pError = Variable(pcurr, strOut, pVar);
			}
			else
			{
				pError = ER_INVALID_CHAR;					//非法字符
			}
		}
		else
		{
			pError = Operator(pcurr, strOut, cLen, cPrec);
		}
	}
	if(pError != NULL)
	{
		return pError;
	}
	pError = EndCompile(strOut);
	return pError == NULL ? strOut : pError;
}

char* CCompiler::Number(char*& pcurr, CString& strOut, BOOL bFraction/* = TRUE*/)
{
	while(!(*pcurr & 0x80) && isdigit(*pcurr))
	{
		strOut += *pcurr++;
	}
	if( bFraction && *pcurr == '.')
	{
		strOut += *pcurr++;
		return Number(pcurr, strOut, FALSE);
	}
	char cLen;
	char cPrec = IsOperator(pcurr, cLen);
	if( cPrec < OT_POPUP || cPrec >= OT_UNARY_START)
	{
		return ER_LESS_OPERATOR;
	}
	strOut += ' ';
	return NULL;
}

char* CCompiler::String(char*& pcurr, CString& strOut)
{
	pcurr++;
	int nIndex = atoi(pcurr);
	while((*pcurr != '"') && (*pcurr != '\0'))
	{
		pcurr++;
	}
	if(*pcurr == '\0')
	{
		return ER_STRING_LESS_END;
	}
	if(nIndex >= m_ayString.GetSize())
	{
		return ER_STRING_INTE_ERROR;
	}
	strOut += m_ayString[nIndex];
	pcurr++;
	char cLen;
	char cPrec = IsOperator(pcurr, cLen);
	if( cPrec < OT_POPUP || cPrec >= OT_UNARY_START)
	{
		return ER_LESS_OPERATOR;
	}
	strOut += ' ';
	return NULL;
}

char* CCompiler::Variable(char*& pcurr, CString& strOut, CSmartVariable* pVar)
{
	CString strIdent;
	char cPrec;
	char cLen = 0;
	while((cPrec = IsOperator(pcurr, cLen)) < 0)
	{
		strIdent += *pcurr++;
	}
	for(int i = 0; i < strIdent.GetLength(); i++)
	{
		if(!(__iscsymf(*pcurr) || (*pcurr & 0x80) || (*pcurr == '.')))
		{
			return ER_INVALID_CHAR;
		}
	}
	CSmartVariable* pTheVar = GetValidVariable(strIdent, pVar);
	char* pError = NULL;
	if(cPrec == OT_ASSIGN)
	{
		if(pTheVar == NULL)
		{
			CSmartVariable* pTemp = new CSmartVariable(SM_USERS_VAR, strIdent, NULL);
			m_mapTempVarTable.SetAt(strIdent, pTemp);
		}
		else if(!pTheVar->IsKindOf(RUNTIME_CLASS(CSmartVariable)))
		{
			return ER_ASSIGN_NO_VAR;			//赋值语句没有变量
		}
		strOut += OT_VAR;
		strOut += strIdent + ' ';
		pError = PushOperator(pcurr, cLen, cPrec, strOut);
	}
	else if(pTheVar != NULL)
	{
		if(pTheVar->IsKindOf(RUNTIME_CLASS(CSmartVariable)))
		{
			if(*pcurr == OT_VARTIME)
			{
				strIdent = OT_VARTIME + strIdent;
				pError = PushOperator(strIdent, -1, cPrec, strOut);
			}
			else if(cPrec >= OT_POPUP && cPrec < OT_UNARY_START)
			{
				strOut += OT_VAR;
				strOut += strIdent + ' ';
				return NULL;
			}
			else
			{
				return ER_OPERATOR_ERROR;		//操作符使用不合法
			}
		}
		else
		{
			CSmartFunction* pFunc = (CSmartFunction*)pTheVar;
			int nInput = pFunc->GetInputVarCount();
			if(*pcurr == '[')
			{
				if(pcurr[1] == ']')
				{
					return ER_REFR_NULL;		//变量引用操作符[]内不能为空
				}
				CString strFunc;
				if(nInput < 0)
				{
					nInput = 0;
				}
				strFunc.Format("%c%c%s%c%d", 
					OT_VARTIME, OT_FUNC, strIdent, OT_FUNCPAR, nInput);
				pError = PushOperator(strFunc, -1, cPrec, strOut);
			}
			else if(*pcurr == '(')
			{
				BOOL bParam = FALSE;
				char* p = pcurr;
				while(*p != '\0' && *p != ')')
				{
					if(*p++ != '(')
					{
						bParam = TRUE;
						break;
					}
				}
				if(nInput < 0)
				{
					nInput = 0;
				}
				if(bParam && (nInput == 0))
				{
					return ER_FUNC_PARAM_NO_MATCH;			//函数变量个数不匹配
				}
				CString strFunc;
				strFunc.Format("%c%s%c%d", OT_FUNC, strIdent, OT_FUNCPAR, nInput);
				if(bParam)
				{
					strFunc += OT_FUNCPAR;
				}
				pError = PushOperator(strFunc, -1, cPrec, strOut);
			}
			else if(cPrec >= OT_POPUP && cPrec < OT_UNARY_START)
			{
				strOut += OT_VAR;
				strOut += strIdent + ' ';
				return NULL;
			}
			else
			{
				return ER_OPERATOR_ERROR;		//操作符使用不合法
			}
		}
	}
	else
	{
		return ER_VAR_NO_EXIST;					//变量不存在
	}
	pcurr += cLen;
	return pError;
}

char* CCompiler::Operator(char*& pcurr, CString& strOut, char cLen, char cPrec)
{
	char* pError = NULL;
	if(cPrec == OT_PUSH)
	{
		if(*pcurr == '(' || *pcurr == '<')
		{
			if(*pcurr == '<')
			{
				strOut += OT_REFR_B;
				strOut += ' ';
			}
			pError = PushOperator(pcurr, cLen, cPrec, strOut);
		}
		else
		{
			return ER_OPERATOR_ERROR;
		}
		pcurr += cLen;
	}
	else if(cPrec == OT_POPUP)
	{
		CDataType dtStack;
		char cStackLen;
		char cStackPrec;
		while(1)
		{
			if(!m_skData.Pop(dtStack))
			{
				return ER_OPERATOR_LEFT_NO_MATCH;		//操作符" ( [ << "不匹配
			}
			cStackPrec = IsOperator((const char*)(CString)dtStack, cStackLen);
			if(cStackPrec == OT_PUSH)
			{
				break;
			}
			strOut += OT_OPER;
			strOut += (const char*)(CString)dtStack;
			strOut += ' ';
		}
		CString strStack = (CString)dtStack;
		if(strStack[0] == '@' && (*pcurr == ')' || *pcurr == ','))
		{
			if(*pcurr == ')')
			{
				int nPos = strStack.Find(OT_FUNCPAR);
				if(nPos < 0)
				{
					return ER_FUNC_INTE_ERROR;		//函数内部错误
				}
				CString strParam = strStack.Mid(nPos + 1);
				strStack = strStack.Left(nPos);
				if(strParam.IsEmpty())
				{
					return ER_FUNC_INTE_ERROR;		//函数内部错误
				}
				int nFuncParam = atoi(strParam);
				nPos = strParam.Find(OT_FUNCPAR);
				int nParam = 0;
				if(nPos > 0)
				{
					strParam = strParam.Mid(nPos);
					nParam = strParam.GetLength();
				}
				if(nParam > nFuncParam)
				{
					return ER_FUNC_PARAM_NO_MATCH;			//函数变量个数不匹配
				}
				strParam.Format("%s%c%d  ", strStack, OT_FUNCPAR, nParam);
				strOut += strParam;
			}
			else
			{
				strStack += OT_FUNCPAR;
				dtStack = strStack;
				m_skData.Push(&dtStack);
			}
		}
		else if(strStack[0] == '(' && *pcurr == ')')
		{
		}
		else if(strStack[0] == '[' && *pcurr == ']')
		{
			if(strStack[1] == OT_FUNC)
			{
				int nPos = strStack.Find(OT_FUNCPAR);
				if(nPos < 0)
				{
					return ER_FUNC_INTE_ERROR;		//函数内部错误
				}
				CString strParam = strStack.Mid(nPos + 1);
				if(strParam.IsEmpty())
				{
					return ER_FUNC_INTE_ERROR;		//函数内部错误
				}
				int nFuncParam = atoi(strParam);
				if(nFuncParam < 0)
				{
					return ER_FUNC_INTE_ERROR;		//函数内部错误
				}
				if(pcurr[1] == '(')
				{
					BOOL bParam = FALSE;
					char* p = ++pcurr;
					while(*p != '\0' && *p != ')')
					{
						if(*p++ != '(')
						{
							bParam = TRUE;
							break;
						}
					}
					if(bParam && (nFuncParam == 0))
					{
						return ER_FUNC_PARAM_NO_MATCH;			//函数变量个数不匹配
					}
					if(bParam)
					{
						strStack += OT_FUNCPAR;
					}
					strStack.SetAt(0, OT_FUNC);
					strStack.SetAt(1, OT_VARTIME);
					dtStack = strStack;
					m_skData.Push(&dtStack);
					pcurr++;
					return NULL;
				}
				else
				{
					strStack.SetAt(1, OT_VARTIME);		
					strStack = strStack.Mid(1, nPos - 1);
					strOut += strStack + ' ';
				}
			}
			else
			{
				strOut += strStack + ' ';
			}
		}
		else if(strStack[0] == '<' && *pcurr == '>')
		{
			strOut += OT_REFR_E;
			strOut += ' ';
		}
		else
		{
			return ER_OPERATOR_LEFT_NO_MATCH;		//操作符" ( [ << "不匹配
		}
		pcurr += cLen;
		cPrec = IsOperator(pcurr, cLen);
		if(cPrec < OT_POPUP || cPrec >= OT_UNARY_START)
		{
			return ER_LESS_OPERATOR;
		}
	}
	else if(cPrec == OT_ASSIGN)
	{
		return ER_ASSIGN_VAR;
	}
	else if(cPrec >= OT_BINARY_START)
	{
		CDataType dtStack;
		char cStackPrec = OT_PUSH;
		if(m_skData.Exam(dtStack))
		{
			char cStackLen;
			cStackPrec = IsOperator((const char*)(CString)dtStack, cStackLen);
		}
		if(cStackPrec == OT_PUSH && cPrec < OT_UNARY_START)
		{
			if(*pcurr == '+')
			{
				*pcurr = '"';
			}
			else if(*pcurr == '-')
			{
				*pcurr = '\'';
			}
			else
			{
				return ER_LESS_OPERAND;			//缺少操作数
			}
		}
		pError = PushOperator(pcurr, cLen, cPrec, strOut);
		if(pError != NULL)
		{
			return pError;
		}
		pcurr += cLen;
		char cNewPrec = IsOperator(pcurr, cLen);
		if((cPrec >= OT_UNARY_START && cNewPrec >= OT_POPUP) ||
		   (cPrec <  OT_UNARY_START && cNewPrec >= OT_POPUP && cNewPrec <  OT_UNARY_START))
		{
			return ER_LESS_OPERAND;
		}
	}
	return NULL;
}

char* CCompiler::EndCompile(CString& strOut)
{
	CDataType dtStack;
	char cStackPrec, cStackLen;
	while(m_skData.Pop(dtStack))
	{
		cStackPrec = IsOperator((const char*)(CString)dtStack, cStackLen);
		if(cStackPrec == OT_PUSH)
		{
			return ER_OPERATOR_RIGHT_NO_MATCH;
		}
		strOut += OT_OPER;
		strOut += (const char*)(CString)dtStack;
		strOut += ' ';
	}
	return NULL;
}

char CCompiler::IsOperator(const char* p, char& cLen)
{
	cLen = 0;
	if(p != NULL && *p != '\0')
	{
		int nSize = sizeof(gOper) / sizeof(OperatorPrec);
		for(int i = 0; i < nSize; i++)
		{
			cLen = (char)strlen(gOper[i].m_cChar);		
			if(!memcmp(p, gOper[i].m_cChar, cLen))
			{
				return gOper[i].m_cPrec;
			}
		}
	}
	else
	{
		return OT_NULL;
	}
	return -1;
}

CSmartVariable* CCompiler::GetValidVariable(const char* pszVarName, CSmartVariable* pVar)
{
	if(pszVarName == NULL || pszVarName[0] == '\0')
	{
		return NULL;
	}
	char* p;
	if((p = strchr(pszVarName, '.')) != NULL)
	{
		CString strVarName = pszVarName;
		int nPos = strVarName.Find('.');
		strVarName = strVarName.Left(nPos);
		CSmartVariable* pTheVar = GetValidVariable(strVarName, pVar);
		if(pTheVar == NULL)
		{
			return NULL;
		}
		p++;
		if(*p != '\0')
		{
			return pTheVar->GetValidVariable(p);
		}
		return pTheVar;
	}
	CObject* pObj = NULL;
	m_mapTempVarTable.Lookup(pszVarName, pObj);
	if(pObj != NULL)
	{
		return (CSmartVariable*)pObj;
	}
	if(pVar == NULL)
	{
		return CSmartVariable::GetVariable(pszVarName);
	}
	return pVar->GetValidVariable(pszVarName);
}

char* CCompiler::PushOperator(const char* pszOper, char cLen, char cPrec, CString& strOut)
{
	if(pszOper == NULL || pszOper[0] == '\0' || cPrec < 0)
	{
		return ER_OPER_INTE_ERROR;
	}
	char cOper[128];
	memset(cOper, 0, sizeof(cOper));
	if(cLen < 0)
	{
		cLen = strlen(cOper);
	}
	memcpy(cOper, pszOper, cLen);
	CDataType dtData = cOper;
	if(cPrec != OT_PUSH)
	{
		CDataType dtStack;
		char cStackPrec;
		while(m_skData.Exam(dtStack))
		{
			cStackPrec = IsOperator((const char*)(CString)dtStack, cLen);
			if(cStackPrec < cPrec)
			{
				break;
			}
			m_skData.Pop(dtStack);
			strOut += OT_OPER;
			strOut += (const char*)(CString)dtStack;
			strOut += ' ';
		}
	}
	m_skData.Push(&dtData);
	return NULL;
}

CDataType CCompiler::CalcValue(CStatement* pHead, CSmartVariable* pVar, ExternalData* pExtData, long lIndex)
{
	if(pHead == NULL || pHead->IsEmpty())
	{
		return CDataType();
	}
	ClearAll();
	return pHead->CalcValue(this, pVar, pExtData, lIndex);
}

CDataType CCompiler::CalcStatement(const char* pszStatement, CSmartVariable* pVar, ExternalData* pExtData, long lIndex)
{
	CDataType dtData;
	if(pszStatement == NULL || pszStatement[0] == '\0')
	{
		return dtData;
	}
	m_skData.RemoveAll();
	int nLen = strlen(pszStatement) + 1;
	char* pBuffer = new char[nLen];
	strcpy(pBuffer, pszStatement);
	char* p = strtok(pBuffer, " ");
	while(p != NULL)
	{
		switch(*p)
		{
			case OT_OPER:					//操作符
			{
				dtData = HandleOperator(p + 1, pVar, pExtData, lIndex);
				break;
			}
			case OT_VAR:					//变量
			case OT_VARTIME:				//变量取时间
			case OT_FUNC:					//函数
			{
				dtData = GetVariableValue(p, pVar, pExtData, lIndex);
				break;
			}
			case OT_REFR_B:				//变量引用开始
			{
				CString strVar;
				strVar = ++p;
				p = strtok(NULL, " ");
				while(p != NULL && *p != OT_REFR_E)
				{
					strVar += p;
					p = strtok(NULL, " ");
				}
				char cLen;
				char* pBuffer = (char*)strVar.GetBuffer(0);
				for(int i = 0; i < (int)strlen(pBuffer); i++)
				{
					if(IsOperator(&pBuffer[i], cLen) >= 0)
					{
						break;
					}
				}
				strVar.ReleaseBuffer();
				if(i >= strVar.GetLength())
				{
					dtData = strVar;
				}
				else
				{
					CObject* pObj = NULL;
					m_mapTempVarTable.Lookup(strVar, pObj);
					CSmartFunction* pFunc = (CSmartFunction*)pObj;
					if(pFunc == NULL)
					{
						pFunc = new CSmartFunction(SM_USERS_FUC, strVar, NULL);
						CStatement* pStatement = new CStatement(strVar);
						pFunc->AddStatement(pStatement);
						m_mapTempVarTable.SetAt(strVar, pFunc);
					}
					dtData = pFunc->GetShortName();
				}
				break;
			}
			default:
			{
				dtData = p;
				break;
			}
		}
		m_skData.Push(&dtData);
		p = strtok(NULL, " ");
	}
	if(!m_skData.Pop(dtData))
	{
		dtData.SetDataNull();
	}
	return dtData;
}

CDataType CCompiler::GetVariableValue(const char* pszVar, CSmartVariable* pVar, ExternalData* pExtData, long lIndex)
{
	CString strVar = pszVar + 1;
	BOOL bVarTime = FALSE;
	int  nParam = 0;
	CDataType dtData;
	switch(*pszVar)
	{
		case OT_VAR:					//变量
		{
			break;
		}
		case OT_VARTIME:				//变量取时间
		{
			bVarTime = TRUE;
			break;
		}
		case OT_FUNC:				//函数
		{
			if(pszVar[1] == OT_VARTIME)
			{
				bVarTime = TRUE;
				strVar = pszVar + 2;
			}
			int nPos = strVar.Find(OT_FUNCPAR);
			if(nPos > 0)
			{
				nParam = atoi(strVar.Mid(nPos + 1));
				strVar = strVar.Left(nPos);
			}
			break;
		}
		default:
		{
			return dtData;
		}
	}

	CSmartVariable* pTheVar = GetValidVariable(strVar, pVar);
	if(pTheVar == NULL)
	{
		dtData = strVar;
		return dtData;
	}
	long lOffset = 0;
	if(bVarTime && m_skData.Pop(dtData))
	{
		lOffset = (long)dtData;
	}
	if(nParam > 0)
	{
		CDataType* pParam = new CDataType[nParam];
		CString strParam = strVar;
		for(int i = nParam -1; i >= 0 && m_skData.Pop(pParam[i]); i--)
		{
			strParam += (CString)pParam[i];
		}
		CObject* pObj = NULL;
		m_mapTempVarTable.Lookup(strParam, pObj);
		if(pObj == NULL)
		{
			pObj = (CObject*) new CSmartFunction(*(CSmartFunction*)pTheVar);
			m_mapTempVarTable.SetAt(strParam, pObj);
		}
		((CSmartFunction*)pObj)->SetInputVarTable(pParam, nParam);
		pTheVar = (CSmartVariable*)pObj;
	}
	return pTheVar->CalcValue(pExtData, lIndex, lOffset);
}

CDataType CCompiler::HandleOperator(const char* pszOper, CSmartVariable* pVar, ExternalData* pExtData, long lIndex)
{
	char cLen = 0;
	char cPrec = IsOperator(pszOper, cLen);
	CDataType dtData;
	if(cPrec >= OT_ASSIGN && cPrec < OT_UNARY_START)
	{
		CDataType dtOper1, dtOper2;
		if(m_skData.Pop(dtOper2))
		{
			m_skData.Pop(dtOper1);
		}
		switch(*pszOper)
		{
			case '=':
			{
				if(pszOper[1] == '=')
				{
					dtData = (long)(dtOper1 == dtOper2);
				}
				else
				{
					CString strVar = (CString)dtOper1;
					CSmartVariable* pTheVar = GetValidVariable(strVar, pVar);
					if(pTheVar == NULL)
					{
						pTheVar = new CSmartVariable(SM_USERS_VAR, strVar, NULL);
					}
					*pTheVar = dtOper2;
					dtData   = dtOper2;
				}
				break;
			}
			case '|':
			{
				dtData = (long)(dtOper1 || dtOper2);
				break;
			}
			case '&':
			{
				dtData = (long)(dtOper1 && dtOper2);
				break;
			}
			case '!':
			{
				dtData = (long)(dtOper1 != dtOper2);
				break;
			}
			case '<':
			{
				switch(pszOper[1])
				{
					case '>':
					{
						dtData = (long)(dtOper1 != dtOper2);
						break;
					}
					case '=':
					{
						dtData = (long)(dtOper1 <= dtOper2);
						break;
					}
					default:
					{
						dtData = (long)(dtOper1 < dtOper2);
						break;
					}
				}
			}
			case '>':
			{
				if(pszOper[1] == '=')
				{
					dtData = (long)(dtOper1 >= dtOper2);
				}
				else
				{
					dtData = (long)(dtOper1 > dtOper2);
				}
			}
			case '-':
			{
				dtData = dtOper1 - dtOper2;
				break;
			}
			case '+':
			{
				dtData = dtOper1 + dtOper2;
				break;
			}
			case '/':
			{				
				dtData = dtOper1 / dtOper2;
				break;
			}
			case '*':
			{
				dtData = dtOper1 * dtOper2;
				break;
			}
		}
	}
	else if(cPrec >= OT_UNARY_START)
	{
		CDataType dtOper1;
		m_skData.Pop(dtOper1);
		switch(*pszOper)
		{
			case '"':
			{
				dtData = dtOper1;
				break;
			}
			case '\'':
			{
				dtData = -dtOper1;
				break;
			}
			case '!':
			{
				dtData = !dtOper1;
				break;
			}
		}
	}
	return dtData;
}
/////////////////////////////////////////////////////////////////////////////
//公式语言编译和计算语句结构
IMPLEMENT_SERIAL(CStatement, CObject, 0)

CCompiler CStatement::m_cpCompiler;

CStatement::CStatement(const char* pszStatement)
{
	memset(this, 0, sizeof(CStatement));
	SetStatement(pszStatement);
}

CStatement::~CStatement()
{
	Empty();
}

CString CStatement::GetStatement()
{
	if(!IsEmpty())
	{
		return m_pszStatement;
	}
	return CString();
}

char* CStatement::GetStatement(short& nLen)
{
	if(!IsEmpty())
	{
		nLen = m_nStatementLen;
		return m_pszStatement;
	}
	nLen = 0;
	return NULL;
}

void CStatement::SetStatement(const char* pszStatement)
{
	if(!IsEmpty())
	{
		delete[] m_pszStatement;
		m_pszStatement = NULL;
		m_nStatementLen = 0;
	}
	if(pszStatement != NULL && pszStatement[0] != '\0')
	{
		m_nStatementLen = (short)strlen(pszStatement);
		if(m_nStatementLen > 0)
		{
			m_pszStatement = new char[m_nStatementLen + 1];
			strcpy(m_pszStatement, pszStatement);
		}
	}
}

void CStatement::SetNextStatement(CStatement* pStatement)
{
	if(m_pNextStatement != NULL)
	{
		if(m_pNextStatement->m_nRefrence <= 1)
		{
			delete m_pNextStatement;
		}
		else
		{
			m_pNextStatement->m_nRefrence--;
		}
	}
	m_pNextStatement = pStatement;
	if(m_pNextStatement != NULL)
	{
		m_pNextStatement->m_nRefrence++;
	}
}

void CStatement::SetElseStatement(CStatement* pStatement)
{
	if(m_pElseStatement != NULL)
	{
		if(m_pElseStatement->m_nRefrence <= 1)
		{
			delete m_pElseStatement;
		}
		else
		{
			m_pElseStatement->m_nRefrence--;
		}
	}
	m_pElseStatement = pStatement;
	if(m_pElseStatement != NULL)
	{
		m_pElseStatement->m_nRefrence++;
	}
}

BOOL CStatement::IsEmpty()
{
	return (m_pszStatement == NULL || m_nStatementLen <= 0 || m_pszStatement[0] == '\0');
}

void CStatement::Empty()
{
	if(!IsEmpty())
	{
		delete[] m_pszStatement;
	}
	SetElseStatement(NULL);
	SetNextStatement(NULL);
}

CString CStatement::Compile(CCompiler* pComp, CSmartVariable* pVar)
{
	if(IsEmpty())
	{
		return ER_INPUT_NULL;
	}
	if(strchr(m_pszStatement, ' '))
	{
		return CString("");
	}
	if(pComp == NULL)
	{
		pComp = &m_cpCompiler;
	}

	CString strOut = pComp->CompileStatement(m_pszStatement, pVar);
	if(strOut.Find(OT_PASSED) != 0)
	{
		return strOut;
	}
	int nLen = strlen(OT_PASSED);
	strOut = strOut.Mid(nLen);
	SetStatement(strOut);
	if(m_pNextStatement != NULL)
	{
		strOut = m_pNextStatement->Compile(pComp, pVar);
		if(!strOut.IsEmpty())
		{
			return strOut;
		}
	}
	if(m_pElseStatement != NULL)
	{
		strOut = m_pElseStatement->Compile(pComp, pVar);
		if(!strOut.IsEmpty())
		{
			return strOut;
		}
	}
	return CString("");
}

CDataType CStatement::CalcValue(CCompiler* pComp, CSmartVariable* pVar, ExternalData* pExtData, long lIndex)
{
	if(IsEmpty())
	{
		return CDataType();
	}
	if(pComp == NULL)
	{
		pComp = &m_cpCompiler;
	}

	int nPos = 0;
	if(strstr(m_pszStatement, OT_RETURN) == m_pszStatement)
	{
		nPos = strlen(OT_RETURN);
	}
	CDataType dtData = pComp->CalcStatement(&m_pszStatement[nPos], pVar, pExtData, lIndex);
	if(nPos == 0)
	{
		if(dtData == 0L && m_pElseStatement != NULL)
		{
			dtData = m_pElseStatement->CalcValue(pComp, pVar, pExtData, lIndex);
		}
		else if(m_pNextStatement != NULL)
		{
			dtData = m_pNextStatement->CalcValue(pComp, pVar, pExtData, lIndex);
		}
	}
	return dtData;
}
