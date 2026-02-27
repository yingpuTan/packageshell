#ifndef DATAFIELD_H
#define DATAFIELD_H
#pragma pack(1)

/**
 * \file DataField.h
 * \brief  提供通用数据处理的头文件
 * \author 王建
 * \date   2004-9-5
 */
//#include <math.h>
#include "SmartBuffer.h"

/// 定义一个浮点型比较需要的精度
const double g_verylow = 0.0000001f;

/**
 * @class CDataField
 * @brief  采用一个通用的类来保存诸如浮点型、整型、字符型数据，对外提供同一个的接口
 * 
 * 对外提供简单而且精确的数据接口用来保存
 *  - 对于整型，提供64位的存储空间
 *  - 对于浮点型，提供精确的小数位数的信息
 *  - 对于字符型（包括二进制），提供长度的准确信息
 *
 * @warning CDataField与其他类型的比较都是要判断数据类型的，如果类型不匹配，那么肯定是不相等的
 */
class CDataField
{
public:
	CDataField()
	{
		m_data.fLong = 0;
		m_data.fDouble = 0.0f;
	}
	CDataField(const CDataField& data)
	{
		*this = data;
	}

	CDataField(int data)
	{
		SetLong(data);
	}

	CDataField(__int64 data)
	{
		SetLongLong(data);
	}

	CDataField(LPCTSTR lpszData, long lLen = 0)
	{
		SetString(lpszData, lLen);
	}

	CDataField(double data)
	{
		SetFloat(data);
	}

	virtual ~CDataField(){};

protected:	
	/// 当前的数据类型
	/// 定义保存的数据类型
	enum DT_TYPE 
	{
			DT_LONG = 1,	///< 整型
			DT_FLOAT,		///< 浮点型
			DT_STRING		///< 字符型
	};

	struct _Data
	{
		union
		{
			__int64		  fLong;
			double  	  fDouble;
		};
		CSmartBuffer  fString;
		_Data() : fString(32, false),fLong(0), fDouble(0.0f)
		{
		}
	};

	/// 当前数据的数据类型
	DT_TYPE m_type;		

	/// 当前数据的存储对象
	_Data   m_data;

	/**
	 * @brief 存储数字类型的时候将数字同时转换成字符串保存一份
	 *
	 * 保存的字符串可以在(LPCTSTR)操作类型的时候直接返回，就不用重新生成了
	 * @param fData 需要转换的数据
	 * @param nDecimal 数据保留的小数点位数
	 * @return 无
	 */
	void SetNumber2String(double fData, int nDecimal = 6)
	{
		char szFormat[24];
		sprintf(szFormat, _T("%%0.%df"), nDecimal);
		char szBuffer[512];
		memset(szBuffer, 0, sizeof(szBuffer));
		sprintf(szBuffer, szFormat, fData);
		m_data.fString.Empty();
		m_data.fString.Append(szBuffer, strlen(szBuffer));
	}

public:
	/**
	 * 保存整型数据
	 * @param lData 数据
	 */
	CDataField& SetLong(int lData)
	{
		SetNumber2String((double)lData, 0);

		m_data.fLong = (__int64)lData;
		m_type = DT_LONG;
		return *this;
	}

	/**
	 * 保存64位的长整型数据
	 * @param lData 数据
	 */
	CDataField& SetLongLong(__int64 lData)
	{
		SetNumber2String((double)lData, 0);

		m_data.fLong = lData;
		m_type = DT_LONG;
		return *this;
	}
	/**
	 * 保存浮点型数据
	 * @param lData 数据
	 */
	CDataField& SetFloat(double fData)
	{
		SetNumber2String((double)fData);

		m_data.fDouble = fData;
		m_type = DT_FLOAT;
		return *this;
	}
	/**
	 * 保存字符串或二进制数据
	 * @param pData 数据指针
	 * @param lLen  数据长度，如果不指定长度，那么去strlen(pData)的结果
	 */
	CDataField& SetString(const char* pData, long lLen = 0)
	{
		lLen = lLen > 0 ? lLen : strlen(pData);
		m_data.fString.AllocBuffer(lLen + 1, FALSE);
		m_data.fString.Empty();
		if(pData != NULL)
			m_data.fString.Append(pData, lLen);

		m_type = DT_STRING;
		return *this;
	}
	/**
	 * 取字符串型数据的长度
	 * @return 返回当前保存的字符串或二进制数据的长度
	 */
	long  GetStringLen()
	{
		return m_data.fString.GetBufferLen();
	}
	/**
	 * 操作符重载，直接将__int64赋值给当前对象
	 */
	CDataField& operator = (__int64 lData)
	{	
		return SetLongLong(lData);
	}
	/**
	 * 操作符重载，直接将32位整数赋值给当前对象
	 */
	CDataField& operator = (int lData)
	{		
		return SetLong(lData);
	}
	/**
	 * 操作符重载，直接将无符号的32位整数赋值给当前对象
	 */
	CDataField& operator = (DWORD lData)
	{		
		return SetLong(lData);
	}
	/**
	 * 操作符重载，直接将浮点数据赋值给当前对象
	 */
	CDataField& operator = (double fData)
	{		
		return SetFloat(fData);
	}
	/**
	 * 操作符重载，直接将一个字符串赋值给当前对象
	 */
	CDataField& operator = (const char* pString)
	{
		return SetString(pString);
	}
	/**
	 * 操作符重载，直接将另一个CDataField对象赋值给当前对象
	 */
	CDataField& operator = (const CDataField& data)
	{
		m_data.fDouble = data.m_data.fDouble;
		m_data.fLong   = data.m_data.fLong;
		m_data.fString = data.m_data.fString;
		m_type = data.m_type;

		return *this;		
	}
	/**
	 * 操作符重载，将当前对象转换为__int64类型
	 */
	operator __int64()
	{
		if(m_type == DT_LONG)
			return m_data.fLong;
		return 0L;
	}
	/**
	 * 操作符重载，将当前对象转换为long类型
	 */
	operator long()
	{
		switch(m_type)
		{
			case DT_LONG:
				return (long)m_data.fLong;
			case DT_FLOAT:
				return (long)m_data.fDouble;
			case DT_STRING:
				return atol(m_data.fString.GetBuffer());		
		}
		return 0;
	}
	/**
	 * 操作符重载，直将当前对象转换为double类型
	 */
	operator double()
	{
		switch(m_type)
		{
			case DT_LONG:
				return (double)m_data.fLong;
			case DT_FLOAT:
				return m_data.fDouble;
			case DT_STRING:
				return atof(m_data.fString.GetBuffer());
		}
		return 0.0f;
	}
	/**
	 * 操作符重载，直直将当前对象转换为LPCTSTR(const char *)类型
	 */
	operator LPCTSTR()
	{		
		return m_data.fString.GetBuffer();
	}	
	
	friend bool operator==(CDataField& d1, CDataField& d2);
	friend bool operator==(CDataField& d1, int d2);
	friend bool operator==(CDataField& d1, double d2);
	friend bool operator==(CDataField& d1, const char* pd2);
	friend int  operator-(CDataField& d1, CDataField& d2);
	friend int  operator-(CDataField&  d1, double d2);
	friend int  operator-(CDataField&  d1, LPCTSTR d2);

};

/// 比较一个CDataField对象和另一个CDataField对象是否相等
bool operator==(CDataField& d1, CDataField& d2);
/// 比较一个CDataField对象和int数据是否相等
bool operator==(CDataField& d1, int d2);
/// 比较一个CDataField对象和double数据是否相等
bool operator==(CDataField& d1, double d2);
/// 比较一个CDataField对象和字符串是否是否相等
bool operator==(CDataField& d1, const char* pd2);
/// 比较两个CDataField的值，如果d1>d2,那么返回1;d1<d2,那么返回-1;d1=d2,那么返回0
int  operator-(CDataField&  d1, CDataField& d2);

/// 比较两个CDataField的值，如果d1>d2,那么返回1;d1<d2,那么返回-1;d1=d2,那么返回0
int  operator-(CDataField&  d1, double d2);

/// 比较两个CDataField的值，如果d1>d2,那么返回1;d1<d2,那么返回-1;d1=d2,那么返回0
int  operator-(CDataField&  d1, LPCTSTR d2);
#pragma pack()
#endif //DATAFIELD_H
