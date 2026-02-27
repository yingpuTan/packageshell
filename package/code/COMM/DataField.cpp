#include "stdafx.h"
#include "DataField.h"
#include <math.h>
/**
 * @file  DataField.cpp
 * @brief CDataField类与其他数据类型比较的函数实现文件
 * @date  2004-09-10
 */
bool operator == (CDataField& d1, CDataField& d2)
{
	if(d1.m_type != d2.m_type)
		return false;

	if(d1.m_type == CDataField::DT_FLOAT)
	{
		return fabs(d1.m_data.fDouble - d2.m_data.fDouble) < g_verylow;
	}
	else if(d1.m_type == CDataField::DT_LONG)
	{
		return d1.m_data.fLong == d2.m_data.fLong;
	}
	else if(d1.m_type == CDataField::DT_STRING)
		return d1.m_data.fString == d2.m_data.fString;
	
	return false;
}

bool operator == (CDataField& d1, int d2)
{
	if(d1.m_type != CDataField::DT_LONG)
		return false;

	return d1.m_data.fLong == (__int64)d2;
}

bool operator == (CDataField& d1, double d2)
{
	if(d1.m_type != CDataField::DT_FLOAT)
		return false;

	return fabs(d1.m_data.fDouble - d2) < g_verylow;
}

bool operator == (CDataField& d1, const char* pd2)
{
	if(d1.m_type != CDataField::DT_STRING)
		return false;

	if((size_t)d1.m_data.fString.GetBufferLen() != strlen(pd2))
		return false;

	return memcmp(d1.m_data.fString.GetBuffer(), pd2, d1.m_data.fString.GetBufferLen()) == 0;
}

int  operator-(CDataField& d1, CDataField& d2)
{
	double fResult = 0.0f;
	if(d1.m_type == CDataField::DT_FLOAT)
	{
		fResult = (double)d1 - (double)d2;
		if(fabs(fResult) < g_verylow)
			fResult = 0.0f;
	}
	else if(d1.m_type == CDataField::DT_LONG)
		fResult = (double)((__int64)d1 - (__int64)d2);
	else if(d1.m_type == CDataField::DT_STRING)
		return strcmp((LPCTSTR)d1, (LPCTSTR)d2);

	if(fResult > 0.0f)
		return 1;
	else if(fResult < 0.0f)
		return -1;

	return 0;
}

int  operator-(CDataField& d1, double d2)
{
	double fResult = 0.0f;
	
	fResult = (double)d1 - (double)d2;
	if(fabs(fResult) < g_verylow)
		fResult = 0.0f;

	if(fResult > 0.0f)
		return 1;
	else if(fResult < 0.0f)
		return -1;

	return 0;
}

int  operator-(CDataField&  d1, LPCTSTR d2)
{
	return strcmp((LPCTSTR)d1, (LPCTSTR)d2);	
}