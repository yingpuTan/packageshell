#include "stdafx.h"
#include "struct3.h"

#include "datatype.h"

#include "tools.h"

#include <math.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
IMPLEMENT_SERIAL(CDataType, CObject,0)

CDataType::CDataType()
{
	//memset(this, 0, sizeof(CDataType));
	m_nDataType = 0;
	m_fData = 0;
}

void CDataType::Empty()
{
	if(((m_nDataType & SF_TYPE_MASK) == DTE_STRING) && (m_pszData != NULL))
	{
		delete[] m_pszData;
		m_pszData = NULL;
		m_lLength = 0;
	}

	//modify by smm 2001-3-14
//	memset(this, 0, sizeof(CDataType));
	m_nDataType = 0;
	m_fData = 0;
}

void CDataType::BuildDataType(short dataType, const void* value, long dataLength)
{
	Empty();
	if((dataLength == 0) || (value == NULL))
	{
		return;
	}
	m_nDataType = dataType;
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_DOUBLE:
		{
			m_fData = *(double*)value;
			SetOutputNumberPrecision(2);
			break;
		}
		case DTE_STRING:
		{
			if(dataLength == -1)
			{
				dataLength = strlen((const char*)value);
			}
			if(dataLength <= 8)
			{
				m_nDataType &= ~SF_TYPE_MASK;
				m_nDataType |= DTE_CHAR;
				strcpyn(m_cData, sizeof(m_cData), (const char*)value, dataLength);
			}
			else
			{
				m_lLength = dataLength + 1;
				m_pszData = new char[m_lLength];
				memset(m_pszData, 0, m_lLength);
				memcpy(m_pszData, value, dataLength);
			} 
			break;
		}
		case DTE_CHAR:
		{
			if(dataLength == -1)
			{
				dataLength = strlen((const char*)value);
			}
			strcpyn(m_cData, sizeof(m_cData), (const char*)value, dataLength);
			break;
		}
		case DTE_DATETIME:
		{
			m_tmData = LongToTime(*(time_t*)value);
			if(m_tmData  <= DTE_DATETIME_NULL)
			{
				m_tmData = *(time_t*)value;
				if(m_tmData <= DTE_DATETIME_NULL)
				{
					m_nDataType &= ~SF_TYPE_MASK;
					m_nDataType |= DTE_LONG;
					m_lData[0]   = m_tmData;
					m_lData[1]   = m_tmData;
				}
			}
			break;
		}
		case DTE_LONG:
		{
			m_lData[0] = *(long*)value;
			m_lData[1] = m_lData[0];
			break;
		}
		default:
		{
			Empty();
			return;
		}
	}
}

CDataType::CDataType(double value)
{
	BuildDataType(DTE_DOUBLE, &value);
}

CDataType::CDataType(CTime value)
{
	time_t tm = value.GetTime();
	BuildDataType(DTE_DATETIME, &tm);
}

CDataType::CDataType(long value, BOOL bDate)
{
	if(bDate)
	{
		BuildDataType(DTE_DATETIME, &value);
	}
	else
	{
		BuildDataType(DTE_LONG, &value);
	}
}

CDataType::CDataType(const CDataType& value)
{
	long lDataLength = -1;
	const void* pData = value.m_cData;
	if((value.m_nDataType & SF_TYPE_MASK) == DTE_STRING)
	{
		lDataLength = value.m_lLength;
		pData = value.m_pszData;
	}
	BuildDataType(value.m_nDataType, pData, lDataLength);
}

CDataType::CDataType(const char* value, BOOL bDate)
{
	AllTrim(value);
	if(!(*value & 0x80) && (isdigit(*value) || *value == '.' || *value == '-')) 
    {
		if(*value == '-' && strlen(value) == 1)
		{
			BuildDataType(DTE_CHAR, value);
		}
		else if(strchr(value,'-') != NULL && bDate)
		{
			time_t tm = StringToTime(value);
			BuildDataType(DTE_DATETIME,&tm);
		}
		else if(strchr(value,'.') == NULL)
		{
			long val = atol(value);
			BuildDataType(DTE_LONG,&val);
		}
		else   
		{
			double val = atof(value);
			BuildDataType(DTE_DOUBLE,&val);
		}
	}
	else 
	{
		BuildDataType(DTE_STRING,value);
	}
}

CDataType::~CDataType()
{
	Empty();
}

BOOL CDataType::IsDataNull() const
{
	if(IsEmpty())
	{
		return TRUE;
	}
	BOOL bEmpty = FALSE;
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_CHAR:
		{
			if(!strcmp(m_cData, DTE_CHAR_NULL))
			{
				bEmpty = TRUE;
			}
			break;
		}
		case DTE_STRING:
		{
			if(m_pszData == NULL || m_lLength <= 0 || !strcmp(m_cData, DTE_CHAR_NULL))
			{
				bEmpty = TRUE;
			}
			break;
		}
		case DTE_DATETIME:
		{
			if(m_tmData <= DTE_DATETIME_NULL)
			{
				bEmpty = TRUE;
			}
			break;
		}
		case DTE_LONG:
		{
			if(m_lData[0] == DTE_LONG_NULL)
			{
				bEmpty = TRUE;
			}
			break;
		}
		case DTE_DOUBLE:
		{
			if(m_fData == DTE_DOUBLE_NULL)
			{
				bEmpty = TRUE;
			}
			break;
		}
	}
	return bEmpty;
}

void CDataType::SetDataNull()
{
	if(IsEmpty())
	{
		m_nDataType = DTE_DOUBLE;
		m_fData = DTE_DOUBLE_NULL;
		return;
	}
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_STRING:
		{
			if(m_pszData != NULL)
			{
				delete[] m_pszData;
				m_pszData = NULL;
				m_lLength = 0;
			}
			m_nDataType &= ~SF_TYPE_MASK;
			m_nDataType |= DTE_CHAR;
		}
		case DTE_CHAR:
		{
			strcpy(m_cData, DTE_CHAR_NULL);
			break;
		}
		case DTE_DATETIME:
		{
			m_tmData = DTE_DATETIME_NULL;
			break;
		}
		case DTE_LONG:
		{
			m_lData[0] = DTE_LONG_NULL;
			m_lData[1] = DTE_LONG_NULL;
			break;
		}
		case DTE_DOUBLE:
		{
			m_fData = DTE_DOUBLE_NULL;
			break;
		}
	}
}

void CDataType::Serialize(CArchive& ar)
{
	CObject::Serialize(ar);
	if (ar.IsStoring())
	{
		ar << m_nDataType;
		if(m_nDataType == DTE_STRING)
		{
			if(m_pszData != NULL && m_lLength > 0)
			{
				ar << m_lLength;
				ar.Write(m_pszData, m_lLength);
			}
			else
			{
				long lTemp = 0;
				ar << lTemp;
			}
		}
		else
		{
			ar.Write(m_cData, sizeof(m_cData));
		}
	}
	else
	{    
		Empty();
		ar >> m_nDataType;
		if(m_nDataType == DTE_STRING)
		{
			ar >> m_lLength;
			if(m_lLength > 0)
			{
				m_pszData = new char[m_lLength];
				ar.Read(m_pszData, m_lLength);
			}
		}
		else
		{
			ar.Read(m_cData, sizeof(m_cData));
		}
	}
}

CDataType::operator CString() const
{
	if(IsDataNull())
	{
		return DTE_CHAR_NULL;
	}
	CString strOut;
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_DOUBLE:
		case DTE_LONG:
		case DTE_DATETIME:
		{
			strOut = DataToString(m_nDataType, m_cData);
			break;
		}
		case DTE_CHAR:
		{
			CString strTemp(m_cData, 8);
			strOut = strTemp;
			break;
		}
		case DTE_STRING:
		{
			strOut = m_pszData;
			break;
		}
	}
	return strOut;
}

CString CDataType::DataToString(short nDataType, const void* value)
{
	CString strOut;
	switch(nDataType & SF_TYPE_MASK)
	{
		case DTE_LONG:
		{
			if(nDataType & DTO_NUMBER_SCIENT)
			{
				strOut.Format("%lE", *(long*)value);
			}
			else
			{
				strOut.Format("%ld", *(long*)value);
			}
			break;
		}
		case DTE_DOUBLE:
		{
			char cType = 'f';
			if(nDataType & DTO_NUMBER_SCIENT)
			{
				cType = 'E';
			}
			int nPrecision = nDataType & SF_PRE_MASK;
			CString strFormat;
			strFormat.Format("%%-30.%dl%c", nPrecision, cType);
			strOut.Format(strFormat, *(double*)value);
			strOut.TrimRight();
			break;
		}
		case DTE_DATETIME:
		{
			CTime tm(*(time_t*)value);
			char ch;
			switch(nDataType & DTO_DATE_SPACE_MASK)
			{
				case DTO_DATE_PREIOD:
				{
					ch = '.';
					break;
				}
				case DTO_DATE_HYPHEN:
				{
					ch = '-';
					break;
				}
				case DTO_DATE_SLASH:
				default:
				{
					ch = '/';
					break;
				}
			}  
			switch(nDataType & DTO_DATE_TYPE_MASK)
			{
				case DTO_DATE_EUROPEAN:
				{
					if(nDataType & DTO_DATE_TIME)
					{
						strOut.Format("%02d%c%02d%c%d %02d:%02d:%02d",
									tm.GetDay(), ch, tm.GetMonth(), ch, tm.GetYear(), 
									tm.GetHour(), tm.GetMinute(), tm.GetSecond());
					}
					else
					{
						strOut.Format("%02d%c%02d%c%d",
									tm.GetDay(),ch,tm.GetMonth(),ch,tm.GetYear());
					}
					break;
				}
				case DTO_DATE_LONG:
				{
					if(nDataType & DTO_DATE_TIME)
					{
						strOut.Format("%d%02d%02d%02d%02d", tm.GetYear() - 1990, 
									tm.GetMonth(), tm.GetDay, tm.GetHour(), tm.GetMinute());
					}
					else
					{
						strOut.Format("%d%02d%02d",
							tm.GetYear(), tm.GetMonth(), tm.GetDay());
					}
					break;
				}
				case DTO_DATE_METRIC:     
				default:
				{
					if(nDataType & DTO_DATE_TIME)
					{
						strOut.Format("%d%c%02d%c%02d %02d:%02d:%02d",
									tm.GetYear(), ch, tm.GetMonth(), ch, tm.GetDay, 
									tm.GetHour(), tm.GetMinute(), tm.GetSecond());
					}
					else
					{
						strOut.Format("%d%c%02d%c%02d",
							tm.GetYear(),ch,tm.GetMonth(),ch,tm.GetDay());
					}
					break;
				}
			}
			break;
		}
	}
	if((nDataType & DTO_NUMBER_SPACE) && strOut.GetLength() > 0 &&
	   ((nDataType & SF_TYPE_MASK) == DTE_LONG || (nDataType & SF_TYPE_MASK) == DTE_DOUBLE))
	{
		int nLen = strOut.GetLength() + 1;
		char* pTemp = new char[2*nLen];
		strcpy(pTemp, strOut);
		InsertNumberSpace(pTemp);
		strOut = pTemp;
		delete[] pTemp;
	}
	
	return strOut;
}

CDataType::operator double() const
{
	double fData = DTE_DOUBLE_NULL;
	if(IsDataNull())
	{
		return fData;
	}
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_DOUBLE:
			fData = m_fData;
			break;
		case DTE_LONG:
			fData = (double)m_lData[0];
			break;
		case DTE_CHAR:
			fData = _atof(m_cData, sizeof(m_cData));
			break;
		case DTE_STRING:
			fData = _atof(m_pszData, m_lLength);
			break;
	}       
	return fData;
}

CDataType::operator CTime() const
{
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_DATETIME:
		{
			if(m_tmData > DTE_DATETIME_NULL)
			{
				return CTime(m_tmData);
			}
			break;
		}
	}       
	return CTime(1980, 1, 1, 0, 0, 0);
}

CDataType::operator CTimeSpan() const
{
	long lData = 0;
	if(!IsDataNull())
	{
		switch(m_nDataType & SF_TYPE_MASK)
		{
			case DTE_DOUBLE:
				lData = (long)m_fData;
				break;
			case DTE_LONG:
				lData = m_lData[0];
				break;
			case DTE_CHAR:
				lData = _atol(m_cData, sizeof(m_cData));
				break;
			case DTE_STRING:
				lData = _atol(m_pszData, m_lLength);
				break;
			case DTE_DATETIME:
			{
				lData = m_tmData;
				break;
			}
		}
	}
	return CTimeSpan(lData);
}

CDataType::operator long() const
{
	long lData = DTE_LONG_NULL;
	if(IsDataNull())
	{
		return lData;
	}
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_DOUBLE:
			lData = (long)m_fData;
			break;
		case DTE_LONG:
			lData = m_lData[0];
			break;
		case DTE_CHAR:
			lData = _atol(m_cData, sizeof(m_cData));
			break;
		case DTE_STRING:
			lData = _atol(m_pszData, m_lLength);
			break;
		case DTE_DATETIME:
		{
			CString strTemp = DataToString(m_nDataType, &m_tmData);
			if(!strTemp.IsEmpty())
			{
				lData = atol(strTemp);
			}
			break;
		}
	}       
	return lData;
}

CDataType CDataType::operator -() const
{
	CDataType dtTemp = *this;
	if(!IsDataNull())
	{
		switch(dtTemp.m_nDataType & SF_TYPE_MASK)
		{
			case DTE_DOUBLE:
				dtTemp.m_fData = -dtTemp.m_fData;
				break;
			case DTE_LONG:
				dtTemp.m_lData[0] = -dtTemp.m_lData[0];
				break;
		}
	}       
	return dtTemp;
}

CDataType CDataType::operator !() const
{
	CDataType dtTemp;
	if(!IsDataNull() && Compare(0L) != 0L)
	{
		dtTemp = 0L;
	}       
	else
	{
		dtTemp = 1L;
	}       
	return dtTemp;
}

void CDataType::SetOutputDateFormat(short nFormat)
{
	m_nDataType &= ~DTO_DATE_TYPE_MASK;
	m_nDataType |= (nFormat | DTO_DATE_TYPE_MASK);
}

void CDataType::SetOutputDateSpace(short nSpace)
{
	m_nDataType &= ~DTO_DATE_SPACE_MASK;
	m_nDataType |= (nSpace | DTO_DATE_SPACE_MASK);
}

void CDataType::SetOutputNumberFormat(BOOL bNormal)
{
	m_nDataType &= ~DTO_NUMBER_SCIENT;
	if(bNormal)
	{
		m_nDataType |= DTO_NUMBER_SCIENT;
	}
}

void CDataType::SetOutputNumberSpace(BOOL bSpace)
{
	m_nDataType &= ~DTO_NUMBER_SPACE;
	if(bSpace)
	{
		m_nDataType |= DTO_NUMBER_SPACE;
	}
}

void CDataType::SetOutputNumberPrecision(short nPrecision)
{
	m_nDataType &= ~SF_PRE_MASK;
	m_nDataType |= (nPrecision | SF_PRE_MASK);
}

int CDataType::Compare(const CDataType& dataSrc) const
{
	if(IsDataNull())
	{
		if(dataSrc.IsDataNull())
		{
			return 0;
		}
		return -1;
	}
	if(dataSrc.IsDataNull())
	{
		return 1;
	}
	int ret = 0;
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_LONG:
		{
			long lData2 = (long)dataSrc;
			ret = m_lData[0] > lData2 ? 1 : (m_lData[0] == lData2 ? 0 : -1);
			break;
		}
		case DTE_DATETIME:
		{
			CTime cData1(m_tmData);
			CTime cData2 = (CTime)dataSrc;
			ret = cData1 > cData2 ? 1 : (cData1 == cData2 ? 0 : -1);
			break;
		}
		case DTE_DOUBLE:
		{
			double fData2 = (double)dataSrc; 
			ret = m_fData > fData2 ? 1 : (m_fData == fData2 ? 0 : -1);
			break;
		}
		case DTE_CHAR:
		{
			CString strData2 = (CString)dataSrc;
			int nLen = _strlen(m_cData, sizeof(m_cData));
			ret = strncmp(m_cData, strData2, nLen);
			break;
		}
		case DTE_STRING:
		{
			CString strData2 = (CString)dataSrc;
			ret = strcmp(m_pszData, strData2);
			break;
		}
	}
	return ret;
}
	
int CDataType::Compare(const char*  dataSrc) const
{
	if(IsDataNull())
	{
		if(dataSrc == NULL || dataSrc[0] == '\0' || !strcmp(dataSrc, DTE_CHAR_NULL))
		{
			return 0;
		}
		return -1;
	}
	if(dataSrc == NULL || dataSrc[0] == '\0' || !strcmp(dataSrc, DTE_CHAR_NULL))
	{
		return 1;
	}
	int ret = 0;
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_LONG:
		{
			long lData2 = atol(dataSrc); 
			ret = m_lData[0] > lData2 ? 1 : (m_lData[0] == lData2 ? 0 : -1);
			break;
		}
		case DTE_DOUBLE:
		{
			double fData2 = atof(dataSrc); 
			ret = m_fData > fData2 ? 1 : (m_fData == fData2 ? 0 : -1);
			break;
		}
		case DTE_CHAR:
		{
			int nLen = _strlen(m_cData, sizeof(m_cData));
			ret = strncmp(m_cData, dataSrc, nLen);
			break;
		}
		case DTE_STRING:
		{
			ret = strcmp(m_pszData, dataSrc);
			break;
		}
	}
	return ret;
}

int CDataType::Compare(double dataSrc) const
{
	if(IsDataNull())
	{
		if(dataSrc == DTE_DOUBLE_NULL)
		{
			return 0;
		}
		return -1;
	}
	if(dataSrc == DTE_DOUBLE_NULL)
	{
		return 1;
	}
	int ret = 0;
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_LONG:
		{
			ret = m_lData[0] > dataSrc ? 1 : (m_lData[0] == dataSrc ? 0 : -1);
			break;
		}
		case DTE_DOUBLE:
		{
			ret = m_fData > dataSrc ? 1 : (m_fData == dataSrc ? 0 : -1);
			break;
		}
		case DTE_CHAR:
		{
			double fData1 = _atof(m_cData, sizeof(m_cData));
			ret = fData1 > dataSrc ? 1 : (fData1 == dataSrc ? 0 : -1);
			break;
		}
		case DTE_STRING:
		{
			double fData1 = _atof(m_pszData, m_lLength);
			ret = fData1 > dataSrc ? 1 : (fData1 == dataSrc ? 0 : -1);
			break;
		}
		case DTE_DATETIME:
		{
			ret = m_tmData > dataSrc ? 1 : (m_tmData == dataSrc ? 0 : -1);
			break;
		}
	}
	return ret;
}

int CDataType::Compare(long dataSrc) const
{
	double fTemp = (double)dataSrc;
	return Compare(fTemp);
}

int CDataType::Compare(CTime dataSrc) const
{
	if(IsDataNull())
	{
		return -1;
	}
	int ret = 0;
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_DATETIME:
		{
			CTime tm(m_tmData);
			ret = tm > dataSrc ? 1 : (tm == dataSrc ? 0 : -1);
			break;
		}
	}
	return ret;
}

const CDataType& CDataType::operator=(const CDataType& dataSrc)
{
	long lDataLength = -1;
	const void* pData = dataSrc.m_cData;
	if((dataSrc.m_nDataType & SF_TYPE_MASK) == DTE_STRING)
	{
		lDataLength = dataSrc.m_lLength;
		pData = dataSrc.m_pszData;
	}
	BuildDataType(dataSrc.m_nDataType, pData, lDataLength);
	return *this;
}

const CDataType& CDataType::operator=(double dataSrc)
{
	short nType = m_nDataType & SF_DTO_MASK;
	if((m_nDataType & SF_TYPE_MASK) == DTE_DOUBLE)
	{
		m_fData = dataSrc;
	}
	else
	{
		BuildDataType(DTE_DOUBLE | nType, &dataSrc);
	}
	return *this;
}

const CDataType& CDataType::operator=(CTime dataSrc)
{
	time_t tm = dataSrc.GetTime();
	if((m_nDataType & SF_TYPE_MASK) == DTE_DATETIME)
	{
		m_fData = tm;
	}
	else
	{
		BuildDataType(DTE_DATETIME, &tm);
	}
	return *this;
}

const CDataType& CDataType::operator=(long dataSrc)
{
	short nType = m_nDataType & SF_DTO_MASK;
	if((m_nDataType & SF_TYPE_MASK) == DTE_LONG)
	{
		m_lData[0] = dataSrc;
	}
	else
	{
		BuildDataType(DTE_LONG | nType, &dataSrc);
	}
	return *this;
}

const CDataType& CDataType::operator=(const char* dataSrc)
{
	short nType = m_nDataType & SF_DTO_MASK;
	CDataType newData(dataSrc);
	*this = newData;
	m_nDataType |= nType;
	return *this;
}

const CDataType& CDataType::operator+=(const CDataType& dataSrc)
{
	if(IsDataNull())
	{
		*this = dataSrc;
		return *this;
	}
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_LONG:
		{
			m_lData[0] += (long)dataSrc;
			break;
		}
		case DTE_DOUBLE:
		{
			m_fData += (double)dataSrc;
			break;
		}
		case DTE_CHAR:
		case DTE_STRING:
		{
			CString strData2 = (CString)dataSrc;
			AddString(strData2);
			break;
		}
		case DTE_DATETIME:
		{
			CTimeSpan ts = (CTimeSpan)dataSrc;
			CTime tm(m_tmData);
			tm += ts;
			m_tmData = tm.GetTime();
			break;
		}
	}
	return *this;
}

const CDataType& CDataType::operator+=(double dataSrc)
{
	if(IsDataNull())
	{
		*this = dataSrc;
		return *this;
	}
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_LONG:
		{
			m_lData[0] += (long)dataSrc;
			break;
		}
		case DTE_DOUBLE:
		{
			m_fData += dataSrc;
			break;
		}
		case DTE_CHAR:
		case DTE_STRING:
		{
			short nDataType = (m_nDataType & SF_DTO_MASK) | DTE_DOUBLE;
			CString strData2 = DataToString(nDataType, &dataSrc);
			AddString(strData2);
			break;
		}
		case DTE_DATETIME:
		{
			CTimeSpan ts((long)dataSrc);
			CTime tm(m_tmData);
			tm += ts;
			m_tmData = tm.GetTime();
			break;
		}
	}
	return *this;
}

const CDataType& CDataType::operator+=(CTime dataSrc)
{
	if(IsDataNull())
	{
		*this = dataSrc;
		return *this;
	}
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_CHAR:
		case DTE_STRING:
		{
			short nDataType = (m_nDataType & SF_DTO_MASK) | DTE_DATETIME;
			CString strData2 = DataToString(nDataType, &dataSrc);
			AddString(strData2);
			break;
		}
	}
	return *this;
}

const CDataType& CDataType::operator+=(CTimeSpan dataSrc)
{
	if(IsDataNull())
	{
		CTime tm = CTime::GetCurrentTime() + dataSrc;
		*this = tm;
		return *this;
	}
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_CHAR:
		case DTE_STRING:
		{
			short nDataType = (m_nDataType & SF_DTO_MASK) | DTE_DATETIME;
			CString strData2 = DataToString(nDataType, &dataSrc);
			AddString(strData2);
			break;
		}
		case DTE_DATETIME:
		{
			CTime tm(m_tmData);
			tm += dataSrc;
			m_tmData = tm.GetTime();
			break;
		}
	}
	return *this;
}
const CDataType& CDataType::operator+=(long dataSrc)
{
	if(IsDataNull())
	{
		*this = dataSrc;
		return *this;
	}
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_LONG:
		{
			m_lData[0] += dataSrc;
			break;
		}
		case DTE_DOUBLE:
		{
			m_fData += dataSrc;
			break;
		}
		case DTE_CHAR:
		case DTE_STRING:
		{
			short nDataType = (m_nDataType & SF_DTO_MASK) | DTE_LONG;
			CString strData2 = DataToString(nDataType, &dataSrc);
			AddString(strData2);
			break;
		}
		case DTE_DATETIME:
		{
			CTimeSpan ts(dataSrc);
			CTime tm(m_tmData);
			tm += ts;
			m_tmData = tm.GetTime();
			break;
		}
	}
	return *this;
}

const CDataType& CDataType::operator+=(const char* dataSrc)
{
	if(IsDataNull())
	{
		*this = dataSrc;
		return *this;
	}
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_LONG:
		{
			m_lData[0] += atol(dataSrc);
			break;
		}
		case DTE_DOUBLE:
		{
			m_fData += atof(dataSrc);
			break;
		}
		case DTE_CHAR:
		case DTE_STRING:
		{
			AddString(dataSrc);
			break;
		}
	}
	return *this;
}

void CDataType::AddString(const char* pszData)
{
	if(pszData == NULL || pszData[0] == '\0')
	{
		return;
	}
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_CHAR:
		{
			int nLen = _strlen(m_cData, sizeof(m_cData)) + strlen(pszData);
			if(nLen <= sizeof(m_cData))
			{
				strcat(m_cData, pszData);
			}
			else
			{
				char szTemp[16];
				strcpyn(szTemp, sizeof(szTemp), m_cData, sizeof(m_cData));
				m_pszData = new char[nLen + 1];
				strcpy(m_pszData, szTemp);
				strcat(m_pszData, pszData);
				m_lLength = nLen + 1;
				m_nDataType &= SF_TYPE_MASK;
				m_nDataType |= DTE_STRING;
			}
			break;
		}
		case DTE_STRING:
		{
			m_lLength += strlen(pszData) + 1;
			char* pTemp = new char[m_lLength];
			strcpy(pTemp, m_pszData);
			strcat(pTemp, pszData);
			delete[] m_pszData;
			m_pszData = pTemp;
			break;
		}
	}
}

const CDataType& CDataType::operator-=(const CDataType& dataSrc)
{
	if(IsDataNull())
	{
		*this = -dataSrc;
		return *this;
	}
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_LONG:
		{
			m_lData[0] -= (long)dataSrc;
			break;
		}
		case DTE_DOUBLE:
		{
			m_fData -= (double)dataSrc;
			break;
		}
		case DTE_CHAR:
		case DTE_STRING:
		{
			break;
		}
		case DTE_DATETIME:
		{
			CTimeSpan ts = (CTimeSpan)dataSrc;
			CTime tm(m_tmData);
			tm -= ts;
			m_tmData = tm.GetTime();
			break;
		}
	}
	return *this;
}

const CDataType& CDataType::operator-=(double dataSrc)
{
	if(IsDataNull())
	{
		*this = -dataSrc;
		return *this;
	}
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_LONG:
		{
			m_lData[0] -= (long)dataSrc;
			break;
		}
		case DTE_DOUBLE:
		{
			m_fData -= dataSrc;
			break;
		}
		case DTE_CHAR:
		case DTE_STRING:
		{
			break;
		}
		case DTE_DATETIME:
		{
			CTimeSpan ts((long)dataSrc);
			CTime tm(m_tmData);
			tm -= ts;
			m_tmData = tm.GetTime();
			break;
		}
	}
	return *this;
}

const CDataType& CDataType::operator-=(CTimeSpan dataSrc)
{
	if(IsDataNull())
	{
		CTime tm = CTime::GetCurrentTime() + dataSrc;
		*this = tm;
		return *this;
	}
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_DATETIME:
		{
			CTime tm(m_tmData);
			tm -= dataSrc;
			m_tmData = tm.GetTime();
			break;
		}
	}
	return *this;
}

const CDataType& CDataType::operator-=(long dataSrc)
{
	if(IsDataNull())
	{
		*this = -dataSrc;
		return *this;
	}
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_LONG:
		{
			m_lData[0] -= dataSrc;
			break;
		}
		case DTE_DOUBLE:
		{
			m_fData -= dataSrc;
			break;
		}
		case DTE_CHAR:
		case DTE_STRING:
		{
			break;
		}
		case DTE_DATETIME:
		{
			CTimeSpan ts(dataSrc);
			CTime tm(m_tmData);
			tm -= ts;
			m_tmData = tm.GetTime();
			break;
		}
	}
	return *this;
}

const CDataType& CDataType::operator*=(const CDataType& dataSrc)
{
	if(IsDataNull())
	{
		*this = dataSrc;
		return *this;
	}
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_LONG:
		{
			m_lData[0] *= (long)dataSrc;
			break;
		}
		case DTE_DOUBLE:
		{
			m_fData *= (double)dataSrc;
			break;
		}
	}
	return *this;
}

const CDataType& CDataType::operator*=(double dataSrc)
{
	if(IsDataNull())
	{
		*this = dataSrc;
		return *this;
	}
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_LONG:
		{
			m_lData[0] *= (long)dataSrc;
			break;
		}
		case DTE_DOUBLE:
		{
			m_fData *= dataSrc;
			break;
		}
	}
	return *this;
}

const CDataType& CDataType::operator*=(long dataSrc)
{
	if(IsDataNull())
	{
		*this = dataSrc;
		return *this;
	}
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_LONG:
		{
			m_lData[0] *= dataSrc;
			break;
		}
		case DTE_DOUBLE:
		{
			m_fData *= dataSrc;
			break;
		}
	}
	return *this;
}

const CDataType& CDataType::operator/=(const CDataType& dataSrc)
{
	if(IsDataNull())
	{
		*this = dataSrc;
		return *this;
	}
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_LONG:
		{
			long lData = (long)dataSrc;
			if(lData != 0)
			{
				m_lData[0] /= lData;
			}
			break;
		}
		case DTE_DOUBLE:
		{
			double fData = (double)dataSrc;
			if(fData != 0)
			{
				m_fData /= fData;
			}
			break;
		}
	}
	return *this;
}

const CDataType& CDataType::operator/=(double dataSrc)
{
	if(IsDataNull())
	{
		*this = dataSrc;
		return *this;
	}
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_LONG:
		{
			if(dataSrc != 0)
			{
				m_lData[0] /= (long)dataSrc;
			}
			break;
		}
		case DTE_DOUBLE:
		{
			if(dataSrc != 0)
			{
				m_fData /= dataSrc;
			}
			break;
		}
	}
	return *this;
}

const CDataType& CDataType::operator/=(long dataSrc)
{
	if(IsDataNull())
	{
		*this = dataSrc;
		return *this;
	}
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_LONG:
		{
			if(dataSrc != 0)
			{
				m_lData[0] /= dataSrc;
			}
			break;
		}
		case DTE_DOUBLE:
		{
			if(dataSrc != 0)
			{
				m_fData /= dataSrc;
			}
			break;
		}
	}
	return *this;
}
//math's functions
void CDataType::abs()
{
	if(IsDataNull())
	{
		return;
	}
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_LONG:
		{
			m_lData[0] = ::abs(m_lData[0]);
			break;
		}
		case DTE_DOUBLE:
		{
			m_fData = fabs(m_fData);
			break;
		}
	}
}

void CDataType::sqrt()
{
	if(IsDataNull())
	{
		return;
	}
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_LONG:
		{
			m_nDataType &= ~SF_TYPE_MASK;
			m_nDataType |= DTE_DOUBLE;
			long lData = m_lData[0];
			m_fData = lData;
		}
		case DTE_DOUBLE:
		{
			m_fData = ::sqrt(m_fData);
			break;
		}
	}
}

void CDataType::sin()
{
	if(IsDataNull())
	{
		return;
	}
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_LONG:
		{
			m_nDataType &= ~SF_TYPE_MASK;
			m_nDataType |= DTE_DOUBLE;
			long lData = m_lData[0];
			m_fData = lData;
		}
		case DTE_DOUBLE:
		{
			m_fData = ::sin(m_fData);
			break;
		}
	}
}

void CDataType::cos()
{
	if(IsDataNull())
	{
		return;
	}
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_LONG:
		{
			m_nDataType &= ~SF_TYPE_MASK;
			m_nDataType |= DTE_DOUBLE;
			long lData = m_lData[0];
			m_fData = lData;
		}
		case DTE_DOUBLE:
		{
			m_fData = ::cos(m_fData);
			break;
		}
	}
}

void CDataType::tan()
{
	if(IsDataNull())
	{
		return;
	}
	switch(m_nDataType & SF_TYPE_MASK)
	{
		case DTE_LONG:
		{
			m_nDataType &= ~SF_TYPE_MASK;
			m_nDataType |= DTE_DOUBLE;
			long lData = m_lData[0];
			m_fData = lData;
		}
		case DTE_DOUBLE:
		{
			m_fData = ::tan(m_fData);
			break;
		}
	}
}

//operator '+'
CDataType AFXAPI operator+(const CDataType& dataSrc1,const CDataType& dataSrc2)
{
	CDataType dtData;
	dtData = dataSrc1; 
	dtData += dataSrc2;
	return dtData;
}
	
CDataType AFXAPI operator+(const CDataType& dataSrc1, double dataSrc2)
{
	CDataType dtData;
	dtData = dataSrc1; 
	dtData += dataSrc2;
	return dtData;
}

CDataType AFXAPI operator+(double dataSrc1, const CDataType& dataSrc2)
{
	CDataType dtData;
	dtData = dataSrc1; 
	dtData += dataSrc2;
	return dtData;
}

CDataType AFXAPI operator+(const CDataType& dataSrc1, long dataSrc2)
{
	CDataType dtData;
	dtData = dataSrc1; 
	dtData += dataSrc2;
	return dtData;
}

CDataType AFXAPI operator+(long dataSrc1, const CDataType& dataSrc2)
{
	CDataType dtData;
	dtData = dataSrc1; 
	dtData += dataSrc2;
	return dtData;
}

CDataType AFXAPI operator+(const CDataType& dataSrc1, const char* dataSrc2)
{
	CDataType dtData;
	dtData = dataSrc1; 
	dtData += dataSrc2;
	return dtData;
}

CDataType AFXAPI operator+(const char* dataSrc1, const CDataType& dataSrc2)
{
	CDataType dtData;
	dtData = dataSrc1; 
	dtData += dataSrc2;
	return dtData;
}

CDataType AFXAPI operator+(const CDataType& dataSrc1, CTimeSpan dataSrc2)
{
	CDataType dtData;
	dtData = dataSrc1; 
	dtData += dataSrc2;
	return dtData;
}

CDataType AFXAPI operator+(CTimeSpan dataSrc1, const CDataType& dataSrc2)
{
	CDataType dtData;
	dtData = dataSrc2; 
	dtData += dataSrc1;
	return dtData;
}

//operator '-'
CDataType AFXAPI operator-(const CDataType& dataSrc1,const CDataType& dataSrc2)
{
	CDataType dtData;
	dtData  = dataSrc1; 
	dtData -= dataSrc2;
	return dtData;
}
	
CDataType AFXAPI operator-(const CDataType& dataSrc1, double dataSrc2)
{
	CDataType dtData;
	dtData  = dataSrc1; 
	dtData -= dataSrc2;
	return dtData;
}

CDataType AFXAPI operator-(double dataSrc1, const CDataType& dataSrc2)
{
	CDataType dtData;
	dtData  = dataSrc1; 
	dtData -= dataSrc2;
	return dtData;
}
	
CDataType AFXAPI operator-(const CDataType& dataSrc1, long dataSrc2)
{
	CDataType dtData;
	dtData  = dataSrc1; 
	dtData -= dataSrc2;
	return dtData;
}

CDataType AFXAPI operator-(long dataSrc1, const CDataType& dataSrc2)
{
	CDataType dtData;
	dtData  = dataSrc1; 
	dtData -= dataSrc2;
	return dtData;
}
	
CDataType AFXAPI operator-(const CDataType& dataSrc1, CTimeSpan dataSrc2)
{
	CDataType dtData;
	dtData  = dataSrc1; 
	dtData -= dataSrc2;
	return dtData;
}

//operator '*'
CDataType AFXAPI operator*(const CDataType& dataSrc1,const CDataType& dataSrc2)
{
	CDataType dtData;
	dtData  = dataSrc1; 
	dtData *= dataSrc2;
	return dtData;
}
	
CDataType AFXAPI operator*(const CDataType& dataSrc1, double dataSrc2)
{
	CDataType dtData;
	dtData  = dataSrc1; 
	dtData *= dataSrc2;
	return dtData;
}

CDataType AFXAPI operator*(double dataSrc1, const CDataType& dataSrc2)
{
	CDataType dtData;
	dtData  = dataSrc1; 
	dtData *= dataSrc2;
	return dtData;
}
	
CDataType AFXAPI operator*(const CDataType& dataSrc1, long dataSrc2)
{
	CDataType dtData;
	dtData  = dataSrc1; 
	dtData *= dataSrc2;
	return dtData;
}

CDataType AFXAPI operator*(long dataSrc1, const CDataType& dataSrc2)
{
	CDataType dtData;
	dtData  = dataSrc1; 
	dtData *= dataSrc2;
	return dtData;
}
	
//operator '/'
CDataType AFXAPI operator/(const CDataType& dataSrc1,const CDataType& dataSrc2)
{
	CDataType dtData;
	dtData  = dataSrc1; 
	dtData /= dataSrc2;
	return dtData;
}

CDataType AFXAPI operator/(const CDataType& dataSrc1, double dataSrc2)
{
	CDataType dtData;
	dtData  = dataSrc1; 
	dtData /= dataSrc2;
	return dtData;
}

CDataType AFXAPI operator/(double dataSrc1, const CDataType& dataSrc2)
{
	CDataType dtData;
	dtData  = dataSrc1; 
	dtData /= dataSrc2;
	return dtData;
}

CDataType AFXAPI operator/(const CDataType& dataSrc1, long dataSrc2)
{
	CDataType dtData;
	dtData  = dataSrc1; 
	dtData /= dataSrc2;
	return dtData;
}

CDataType AFXAPI operator/(long dataSrc1, const CDataType& dataSrc2)
{
	CDataType dtData;
	dtData  = dataSrc1; 
	dtData /= dataSrc2;
	return dtData;
}

CArchive& AFXAPI operator<<(CArchive& ar, CDataType data)
{
	data.Serialize(ar);
	return ar;
}

CArchive& AFXAPI operator>>(CArchive& ar, CDataType& data)
{
	data.Serialize(ar);
	return ar;
}
	
