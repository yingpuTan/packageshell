#include "stdafx.h"
#include "smart.h"
#include "compiler.h"

#include "tools.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
static long LongToLongTime(long lDate)
{
	time_t tm = LongToTime(lDate);
	lDate = 0;
	if(tm > SS_MINTIME)
	{
		CTime ctm(tm);
		CString strTime;
		strTime.Format("%d%02d%02d", ctm.GetYear(), ctm.GetMonth(), ctm.GetDay());
		lDate = atol(strTime);
	}
	return lDate;
}

/////////////////////////////////////////////////////////////////////////////

CMapStringToOb CSmartVariable::m_mapVarTable;
/////////////////////////////////////////////////////////////////////////////
//智能处理类
IMPLEMENT_SERIAL(CSmartVariable, CObject, 0)

CSmartVariable::CSmartVariable()
{
	m_nCode = 0;
	memset(m_szShortName, 0, sizeof(m_szShortName));
	memset(m_szFullName, 0, sizeof(m_szFullName));
}

CSmartVariable::CSmartVariable(short nCode, const char* pszShortName, const char* pszFullName)
{
	m_nCode = nCode;
	m_szShortName[0] = '\0';
	if(pszShortName != NULL)
	{
		strcpyn(m_szShortName, sizeof(m_szShortName) - 1, pszShortName);
	}
	m_szFullName[0] = '\0';
	if(pszFullName != NULL)
	{
		strcpyn(m_szFullName, sizeof(m_szFullName) - 1, pszFullName);
	}
}

CSmartVariable::CSmartVariable(const CSmartVariable& svData)
{
	Clone(&svData);
}

BOOL CSmartVariable::IsEmpty()
{
	return (m_nCode == 0 || m_szShortName[0] == '\0');
}

void CSmartVariable::Clone(const CSmartVariable* psvData)
{
	m_nCode = psvData->m_nCode;
	strcpy(m_szShortName, psvData->m_szShortName);
	strcpy(m_szFullName, psvData->m_szFullName);
}

CDataType CSmartVariable::CalcValue(ExternalData* pExtData, long lSize, long lOffset)
{
	short nVar = m_nCode & ~SF_TYPE_MASK;
	if(lSize < 0 || lOffset < 0)
	{
		return CDataType();
	}
	long lIndex = lSize - lOffset;
	if(lIndex < 0)
	{
		lIndex = 0;
	}
	if(nVar <= SM_HQ_BEGIN || nVar == SM_USERS_VAR)
	{
		return m_dtVarValue;
	}
	else if(nVar == SM_USERS_VARREFR)
	{
		if(!m_dtVarValue.IsDataNull())
		{
			CString strValue = (CString)m_dtVarValue;
			CSmartVariable* pVar = GetValidVariable(strValue);
			if(pVar != NULL)
			{
				return pVar->CalcValue(pExtData, lIndex, lOffset);
			}
		}
		return CDataType();
	}
	if(pExtData == NULL)
	{
		return m_dtVarValue;
	}
	if(nVar > SM_HQ_BEGIN && nVar < SM_HQ_END)
	{
		if(pExtData->m_pDay != NULL)
		{
			long lValue = 0;
			if(lOffset > SS_MINDATE)
			{
				for(int i = lSize; i >= 0; i--)
				{
					if(pExtData->m_pDay[i].m_lDate == lOffset)
					{
						lIndex = i;
						break;
					}
				}
			}
			switch(nVar)
			{
				case SM_HQ_OPENPRICE:	//开盘价
				{
					lValue = pExtData->m_pDay[lIndex].m_lOpenPrice;
					break;
				}
				case SM_HQ_HIGHPRICE:	//最高价
				{
					lValue = pExtData->m_pDay[lIndex].m_lMaxPrice;
					break;
				}
				case SM_HQ_LOWPRICE:	//最低价
				{
					lValue = pExtData->m_pDay[lIndex].m_lMinPrice;
					break;
				}
				case SM_HQ_CLOSEPRICE:	//收盘价
				{
					lValue = pExtData->m_pDay[lIndex].m_lClosePrice;
					break;
				}
				case SM_HQ_VOLUME:		//成交量
				{
					lValue = pExtData->m_pDay[lIndex].m_lTotal;
					break;
				}
				case SM_HQ_OUTVOL:		//外盘成交量
				{
					lValue = pExtData->m_pDay[lIndex].m_lOutside;
					break;
				}
				case SM_HQ_VOLAMOUNT:	//成交次数
				{
					lValue = pExtData->m_pDay[lIndex].m_nVolAmount;
					break;
				}
				case SM_HQ_OPENVOL:		//开盘成交量
				{
					lValue = pExtData->m_pDay[lIndex].m_nOpenVolumn;
					break;
				}
				case SM_HQ_ZEROVOL:		//对倒成交量
				{
					lValue = pExtData->m_pDay[lIndex].m_nZeroVol;
					break;
				}
				case SM_HQ_DATE:		//日期
				{
					lValue = pExtData->m_pDay[lIndex].m_lDate;
					break;
				}
				case SM_HQ_TIME:
				{
					lValue = lSize;
					break;
				}
			}
			m_dtVarValue = lValue;
		}
	}
	else if(nVar > SM_FD_BEGIN && nVar < SM_FD_END)
	{
		if(pExtData->m_pMapFinance != NULL)
		{
			StockFinanceKey	sKey;
			memset(&sKey, 0, sizeof(sKey));
			strcpy(sKey.m_szCode, pExtData->m_szCode);
			sKey.m_nType = m_nCode;
			if(lOffset > SS_MINDATE)
			{
				sKey.m_lDate = lOffset;
			}
			else if(pExtData->m_pDay != NULL)
			{
				sKey.m_lDate = LongToLongTime(pExtData->m_pDay[lIndex].m_lDate);
			}
			void* pValue = NULL;
			if(pExtData->m_pMapFinance->Lookup(&sKey, pValue) && pValue != NULL)
			{
				m_dtVarValue = *(CDataType*)pValue;
			}
		}
	}
	return m_dtVarValue;
}

CSmartVariable* CSmartVariable::GetValidVariable(const char* pszVarName)
{
	if(pszVarName == NULL || pszVarName[0] == '\0')
	{
		return NULL;
	}
	if(!strcmp(pszVarName, m_szShortName))
	{
		return this;
	}
	return GetVariable(pszVarName);
}

const CSmartVariable& CSmartVariable::operator=(const CSmartVariable& dataSrc)
{
	Clone(&dataSrc);
	return *this;
}

const CSmartVariable& CSmartVariable::operator=(const CDataType& dataSrc)
{
	m_dtVarValue = dataSrc;
	return *this;
}

/////////////////////////////////////////////////////////////////////////////
//智能处理类 - 函数类
IMPLEMENT_SERIAL(CSmartFunction, CSmartVariable, 0)

CSmartFunction::CSmartFunction()
				: CSmartVariable()
{
	m_pCompiled = NULL;
}
CSmartFunction::CSmartFunction(short nCode, const char* pszShortName, const char* pszFullName)
				: CSmartVariable(nCode, pszShortName, pszFullName)
{
	m_pCompiled = NULL;
}
	
CSmartFunction::CSmartFunction(const CSmartFunction& sfData)
{
	Clone(&sfData);
}

CSmartFunction::~CSmartFunction()
{
	DeleteStatement();
}

void CSmartFunction::DeleteStatement()
{
	if(m_pCompiled != NULL && (--m_pCompiled->m_nRefrence) <= 0)
	{
		delete m_pCompiled;
	}
	m_pCompiled = NULL;
}

CDataType CSmartFunction::CalcValue(ExternalData* pExtData, long lSize, long lOffset)
{
	short nVar = m_nCode & ~SF_TYPE_MASK;
	if(nVar <= SM_FUC_BEGIN || pExtData == NULL || lSize < 0 || lOffset < 0)
	{
		return CDataType();
	}
	long lIndex = lSize - lOffset;
	if(lIndex < 0)
	{
		lIndex = 0;
	}
	CDataType& dtData = m_ayValue.ElementAt(lIndex);
	if(!dtData.IsEmpty())
	{
		return dtData;
	}
	if(nVar < SM_FUC_END)
	{
		switch(nVar)
		{
			case SM_FUC_AVERAGE://求平均值（包括加权）
			{
				dtData = Average(pExtData, lIndex);
				break;
			}
			case SM_FUC_MIN://最小值
			{
				dtData = MaxMin(pExtData, lIndex, FALSE);
				break;
			}
			case SM_FUC_MAX://最大值
			{
				dtData = MaxMin(pExtData, lIndex, TRUE);
				break;
			}
		}
	}
	else if(nVar == SM_USERS_FUC)
	{
		dtData = CStatement::m_cpCompiler.CalcValue(m_pCompiled, this, pExtData, lIndex);
	}
	return dtData;
}

CSmartVariable* CSmartFunction::GetValidVariable(const char* pszVarName)
{
	if(pszVarName == NULL || pszVarName[0] == '\0')
	{
		return NULL;
	}
	CSmartVariable* pVar = NULL;
	int nIndex = m_ayInputVarTable.FindIndex(pszVarName);
	if(nIndex >= 0)
	{
		return &m_ayInputVarTable.ElementAt(nIndex);
	}
	return CSmartVariable::GetValidVariable(pszVarName);
}

void CSmartFunction::SetFuncValue(CDataType dtValue, int nIndex)
{
	m_ayValue.SetAtGrow(nIndex, &dtValue);
}
	
void CSmartFunction::EmptyAllFuncValue()
{
	POSITION pos = m_mapVarTable.GetStartPosition();
	CObject* pObj = NULL;
	CString strKey;
	while(pos != NULL)
	{
		m_mapVarTable.GetNextAssoc(pos, strKey, pObj);
		if(pObj != NULL && pObj->IsKindOf(RUNTIME_CLASS(CSmartFunction)))
		{
			((CSmartFunction*)pObj)->EmptyFuncValue();
		}
	}
}

CString CSmartFunction::AddInputVariable(CSmartVariable* pNewVariable, int nPos/*= -1*/)
{
	CString strError;
	if(pNewVariable == NULL || !pNewVariable->IsKindOf(RUNTIME_CLASS(CSmartVariable)))
	{
		strError = "输入错误";
		return strError;
	}
	
	CSmartVariable* pVar = GetValidVariable(pNewVariable->GetShortName());
	if(pVar != NULL)
	{
		strError.Format("变量名<%s>已存在。", pNewVariable->GetShortName());
		return strError;
	}
	if(nPos < 0)
	{
		m_ayInputVarTable.Add(pNewVariable);
	}
	else
	{
		m_ayInputVarTable.InsertAt(nPos, pNewVariable);
	}
	return strError;
}

void CSmartFunction::SetInputVarTable(CDataType* pData, int nSize, int nPos /*= 0 */)
{
	if(pData == NULL || nSize <= 0 || !pData->IsKindOf(RUNTIME_CLASS(CDataType)))
	{
		return;
	}
	int nVarSize = m_ayInputVarTable.GetSize();
	for(int i = nPos, j = 0; (i < nVarSize && j < nSize); i++, j++)
	{
		m_ayInputVarTable[i] = pData[j];	
	}
}

int CSmartFunction::GetInputVarCount()
{
	return m_ayInputVarTable.GetSize();
}

void CSmartFunction::AddStatement(CStatement* pCompiled)
{
	DeleteStatement();
	m_pCompiled = pCompiled;
	if(m_pCompiled != NULL)
	{
		m_pCompiled->m_nRefrence++;
	}
}

void CSmartFunction::Clone(const CSmartFunction* psfData)
{
	CSmartVariable::Clone(psfData);
	m_ayInputVarTable = psfData->m_ayInputVarTable;
	m_strSource = psfData->m_strSource;
	AddStatement(psfData->m_pCompiled);
}

const CSmartFunction& CSmartFunction::operator=(const CSmartFunction& dataSrc)
{
	Clone(&dataSrc);
	return *this;
}

//内部函数
CDataType CSmartFunction::MaxMin(ExternalData* pExtData, long lIndex, BOOL bMax)
{
	CSmartVariable svPrice = m_ayInputVarTable[0];
	if(svPrice.IsEmpty())
	{
		svPrice = *GetValidVariable("C");
	}
	long lLength = (long)m_ayInputVarTable[1].CalcValue(NULL, lIndex);
	if(lLength <= 0 || lLength > (lIndex + 1))
	{
		lLength = lIndex + 1;
	}
	long lBegin = lIndex - lLength + 1;
	CDataType dtData, dtMax, dtMin;
	for(long l = lBegin; l <= lIndex; l++)
	{
		dtData = svPrice.CalcValue(pExtData, l);
		if(dtMax.IsDataNull() || dtData > dtMax)
		{
			dtMax = dtData;
		}
		if(dtMin.IsDataNull() || (!dtData.IsDataNull() && dtMin > dtData))
		{
			dtMin = dtData;
		}
	}
	if(bMax)
	{
		return dtMax;
	}
	return dtMin;
}

CDataType CSmartFunction::Average(ExternalData* pExtData, long lIndex)
{
	CDataType dtData;
	CSmartVariable svPrice = m_ayInputVarTable[0];
	if(svPrice.IsEmpty())
	{
		svPrice = *GetValidVariable("C");
	}
	long lLength = (long)m_ayInputVarTable[1].CalcValue(NULL, lIndex);
	if(lLength <= 0 || lLength > (lIndex + 1))
	{
		lLength = lIndex + 1;
	}
	int nMode = (int)(long)m_ayInputVarTable[2].CalcValue(NULL, lIndex);
	if(nMode < 0)
	{
		nMode = 0;
	}
	long lBegin = lIndex - lLength + 1;
	CDataType dtTemp, dtLast;
	lLength = 0;
	for(long l = lBegin, i = 1; l <= lIndex; l++, i++)
	{
		dtTemp = svPrice.CalcValue(pExtData, l);
		switch(nMode)
		{
			case 0:				//不加权
			{
				lLength++;
				break;
			}
			case 1:				//线性加权
			{
				lLength += i;
				dtTemp *= i;
				break;
			}
			case 2:				//阶梯式加权
			{
				if(i == 1)
				{
					dtLast = dtTemp;
					dtTemp.SetDataNull();
				}
				else
				{
					CDataType dt;
					lLength += 2 * (i - 1);
					dt = (dtLast + dtTemp) * (long)(i - 1);
					dtLast = dtTemp;
					dtTemp = dt;
				}
				break;
			}
			case 3:				//平方系数加权
			{
				lLength += i * i;
				dtTemp *= (i * i);
				break;
			}
		}
		if(!dtTemp.IsDataNull())
		{
			dtData += dtTemp;
		}
	}
	if(lLength > 0)
	{
		dtData /= lLength;
	}
	else
	{
		dtData.SetDataNull();
	}
	return dtData;
}
