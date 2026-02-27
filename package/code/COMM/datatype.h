#ifndef _INC_DATATYPE_H
#define _INC_DATATYPE_H

#include "defines.h"
#pragma	pack(1)
/////////////////////////////////////////////////////////////////////////////
//通用数据类型，共用16位表示
//其中高四位代表数据类型
//低十二位代表数据输出形式
#define	SF_DTO_MASK			0x0FFF
#define	SF_PRE_MASK			0x000F
// -----------------------------------------------------------------------
// | 15 | 14 | 13 | 12 | 11 | 10 | 9 | 8 | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 |
// -----------------------------------------------------------------------
// |<----------------->|<-->|<-->|<->|<->|<----->|<----->|<------------->|
//        数据类型       @1   @2   @3  @4   @5      @6       小数位数
//@1：保留
//@2：数字类型是否使用‘，’分割
#define	DTO_NUMBER_SPACE		0x0400		// use ','
//@3：数字类型是否使用科学记数法显示
#define	DTO_NUMBER_SCIENT		0x0200		// scientific enumerative
//@4：日期类型是否显示时间
#define	DTO_DATE_TIME			0x0100		//hh:mm:ss
//@5：日期类型使用的分割符
#define DTO_DATE_SPACE_MASK		0x00C0
#define	DTO_DATE_SLASH			0x0000		//  use '/'
#define	DTO_DATE_PREIOD			0x0040		//  use '.'
#define	DTO_DATE_HYPHEN			0x0080		//  use '-'
//@6：日期类型日期显示格式
#define DTO_DATE_TYPE_MASK		0x0030
#define	DTO_DATE_METRIC			0x0000		//yyyy-mm-dd
#define	DTO_DATE_EUROPEAN		0x0010		//dd-mm-yyyy
#define	DTO_DATE_LONG			0x0020		//yyyymmdd or ymmddhhnn

////////////////////////////////////////////////////////////////////////////
// CDataType - base class  for  datatype
class CDataType : public CObject
{
protected:
	DECLARE_SERIAL(CDataType);
public:
	CDataType();
	CDataType(double value);
	CDataType(CTime value);
	CDataType(long value, BOOL bDate = FALSE);
	CDataType(const CDataType& value);
	CDataType(const char* value, BOOL bDate = FALSE);
	~CDataType();

	void SetData(const void* value, long nDataLength = -1);
	virtual void Serialize(CArchive& ar);

	// data comparison
	int Compare(const CDataType&  dataSrc) const;       
	
	int Compare(const char*  dataSrc) const;       
	int Compare(double dataSrc) const;       
	int Compare(long   dataSrc) const;       
	int Compare(CTime  dataSrc) const;       

	operator CString() const;       // as a CString
	operator double() const;       // as a double
	operator long() const;       // as a long
	operator CTime() const;       // as a date
	operator CTimeSpan() const;       // as a timespan

	CDataType operator -() const;
	CDataType operator !() const;

	short GetDataType() const { return m_nDataType; }
	
	void Empty();		//数据类型为空
	BOOL IsEmpty() const { return m_nDataType == 0 ? TRUE : FALSE; }
	
	void SetDataNull();		//将数据置为空值
	BOOL IsDataNull() const;

	void SetOutputDateFormat(short nFormat);
	void SetOutputDateSpace(short nSpace);
	void SetOutputNumberFormat(BOOL bNormal);
	void SetOutputNumberSpace(BOOL bSpace);
	void SetOutputNumberPrecision(short nPrecision);

	// overloaded assignment
	const CDataType& operator=(const CDataType& dataSrc);
	const CDataType& operator=(double dataSrc);
	const CDataType& operator=(CTime dataSrc);
	const CDataType& operator=(long dataSrc);
	const CDataType& operator=(const char* dataSrc);

	const CDataType& operator+=(const CDataType& dataSrc);
	const CDataType& operator+=(double dataSrc);
	const CDataType& operator+=(long dataSrc);
	const CDataType& operator+=(const char* dataSrc);
	const CDataType& operator+=(CTime dataSrc);
	const CDataType& operator+=(CTimeSpan dataSrc);

	const CDataType& operator-=(const CDataType& dataSrc);
	const CDataType& operator-=(double dataSrc);
	const CDataType& operator-=(long  dataSrc);
	const CDataType& operator-=(CTimeSpan dataSrc);
 
	const CDataType& operator*=(const CDataType& dataSrc);
	const CDataType& operator*=(double dataSrc);
	const CDataType& operator*=(long  dataSrc);

	const CDataType& operator/=(const CDataType& dataSrc);
	const CDataType& operator/=(double dataSrc);
	const CDataType& operator/=(long  dataSrc);

	//operator '+'
	friend CDataType AFXAPI operator+(const CDataType& dataSrc1,const CDataType& dataSrc2);
	
	friend CDataType AFXAPI operator+(const CDataType& dataSrc1, double dataSrc2);
	friend CDataType AFXAPI operator+(double dataSrc1, const CDataType& dataSrc2);

	friend CDataType AFXAPI operator+(const CDataType& dataSrc1, long dataSrc2);
	friend CDataType AFXAPI operator+(long dataSrc1, const CDataType& dataSrc2);
	
	friend CDataType AFXAPI operator+(const CDataType& dataSrc1, const char* dataSrc2);
	friend CDataType AFXAPI operator+(const char* dataSrc1, const CDataType& dataSrc2);

	friend CDataType AFXAPI operator+(const CDataType& dataSrc1, CTimeSpan dataSrc2);
	friend CDataType AFXAPI operator+(CTimeSpan dataSrc1, const CDataType& dataSrc2);
	
	//operator '-'
	friend CDataType AFXAPI operator-(const CDataType& dataSrc1,const CDataType& dataSrc2);
	
	friend CDataType AFXAPI operator-(const CDataType& dataSrc1, double dataSrc2);
	friend CDataType AFXAPI operator-(double dataSrc1, const CDataType& dataSrc2);
	
	friend CDataType AFXAPI operator-(const CDataType& dataSrc1, long dataSrc2);
	friend CDataType AFXAPI operator-(long dataSrc1, const CDataType& dataSrc2);
	
	friend CDataType AFXAPI operator-(const CDataType& dataSrc1, CTimeSpan dataSrc2);
	
	//operator '*'
	friend CDataType AFXAPI operator*(const CDataType& dataSrc1,const CDataType& dataSrc2);
	
	friend CDataType AFXAPI operator*(const CDataType& dataSrc1, double dataSrc2);
	friend CDataType AFXAPI operator*(double dataSrc1, const CDataType& dataSrc2);
	
	friend CDataType AFXAPI operator*(const CDataType& dataSrc1, long dataSrc2);
	friend CDataType AFXAPI operator*(long dataSrc1, const CDataType& dataSrc2);
	
	//operator '/'
	friend CDataType AFXAPI operator/(const CDataType& dataSrc1,const CDataType& dataSrc2);
	
	friend CDataType AFXAPI operator/(const CDataType& dataSrc1, double dataSrc2);
	friend CDataType AFXAPI operator/(double dataSrc1, const CDataType& dataSrc2);

	friend CDataType AFXAPI operator/(const CDataType& dataSrc1, long dataSrc2);
	friend CDataType AFXAPI operator/(long dataSrc1, const CDataType& dataSrc2);
	
	friend CArchive& AFXAPI operator<<(CArchive& ar, CDataType data);
	friend CArchive& AFXAPI operator>>(CArchive& ar, CDataType& data);
	
	//math's functions
	void abs();	
	void sqrt();
	void sin();
	void cos();
	void tan();

	static CString DataToString(short nDataType, const void* value);
protected:
	void BuildDataType(short dataType, const void* value, long dataLength = -1);
	void AddString(const char* pszData);
protected:
	short		m_nDataType;
	union
	{
		double	m_fData;
		long	m_lData[2];
		char	m_cData[8];
		time_t	m_tmData;
		struct
		{
			char*	m_pszData;
			long	m_lLength;
		};
	};
};

// Compare helpers

//operator '=='
inline BOOL AFXAPI operator==(const CDataType& data1, const CDataType& data2)
       {  return data1.Compare(data2) == 0; }

inline BOOL AFXAPI operator==(const CDataType& data1, const char* data2)
       {  return data1.Compare(data2) == 0; }
inline BOOL AFXAPI operator==(char* data1, const CDataType& data2)
       {  return data2.Compare(data1) == 0; }

inline BOOL AFXAPI operator==(const CDataType& data1, double data2)
       {  return data1.Compare(data2) == 0; }
inline BOOL AFXAPI operator==(double data1, const CDataType& data2)
       {  return data2.Compare(data1) == 0; }

inline BOOL AFXAPI operator==(const CDataType& data1, long data2)
       {  return data1.Compare(data2) == 0; }
inline BOOL AFXAPI operator==(long data1, const CDataType& data2)
       {  return data2.Compare(data1) == 0; }

inline BOOL AFXAPI operator==(const CDataType& data1,  CTime data2)
       {  return data1.Compare(data2) == 0; }
inline BOOL AFXAPI operator==(CTime data1, const CDataType& data2)
       {  return data2.Compare(data1) == 0; }

//operator '!='
inline BOOL AFXAPI operator!=(const CDataType& data1, const CDataType& data2)
       {  return data1.Compare(data2) != 0; }

inline BOOL AFXAPI operator!=(const CDataType& data1, const char* data2)
       {  return data1.Compare(data2) != 0; }
inline BOOL AFXAPI operator!=(char* data1, const CDataType& data2)
       {  return data2.Compare(data1) != 0; }

inline BOOL AFXAPI operator!=(const CDataType& data1, double data2)
       {  return data1.Compare(data2) != 0; }
inline BOOL AFXAPI operator!=(double data1, const CDataType& data2)
       {  return data2.Compare(data1) != 0; }

inline BOOL AFXAPI operator!=(const CDataType& data1, long data2)
       {  return data1.Compare(data2) != 0; }
inline BOOL AFXAPI operator!=(long data1, const CDataType& data2)
       {  return data2.Compare(data1) != 0; }

inline BOOL AFXAPI operator!=(const CDataType& data1,  CTime data2)
       {  return data1.Compare(data2) != 0; }
inline BOOL AFXAPI operator!=(CTime data1, const CDataType& data2)
       {  return data2.Compare(data1) != 0; }

//operator '<'
inline BOOL AFXAPI operator<(const CDataType& data1, const CDataType& data2)
       {  return data1.Compare(data2) < 0; }

inline BOOL AFXAPI operator<(const CDataType& data1, const char* data2)
       {  return data1.Compare(data2) < 0; }
inline BOOL AFXAPI operator<(char* data1, const CDataType& data2)
       {  return data2.Compare(data1) > 0; }

inline BOOL AFXAPI operator<(const CDataType& data1, double data2)
       {  return data1.Compare(data2) < 0; }
inline BOOL AFXAPI operator<(double data1, const CDataType& data2)
       {  return data2.Compare(data1) > 0; }

inline BOOL AFXAPI operator<(const CDataType& data1, long data2)
       {  return data1.Compare(data2) < 0; }
inline BOOL AFXAPI operator<(long data1, const CDataType& data2)
       {  return data2.Compare(data1) > 0; }

inline BOOL AFXAPI operator<(const CDataType& data1,  CTime data2)
       {  return data1.Compare(data2) < 0; }
inline BOOL AFXAPI operator<(CTime data1, const CDataType& data2)
       {  return data2.Compare(data1) > 0; }

//operator '>'
inline BOOL AFXAPI operator>(const CDataType& data1, const CDataType& data2)
       {  return data1.Compare(data2) > 0; }

inline BOOL AFXAPI operator>(const CDataType& data1, const char* data2)
       {  return data1.Compare(data2) > 0; }
inline BOOL AFXAPI operator>(char* data1, const CDataType& data2)
       {  return data2.Compare(data1) < 0; }

inline BOOL AFXAPI operator>(const CDataType& data1, double data2)
       {  return data1.Compare(data2) > 0; }
inline BOOL AFXAPI operator>(double data1, const CDataType& data2)
       {  return data2.Compare(data1) < 0; }

inline BOOL AFXAPI operator>(const CDataType& data1, long data2)
       {  return data1.Compare(data2) > 0; }
inline BOOL AFXAPI operator>(long data1, const CDataType& data2)
       {  return data2.Compare(data1) < 0; }

inline BOOL AFXAPI operator>(const CDataType& data1,  CTime data2)
       {  return data1.Compare(data2) > 0; }
inline BOOL AFXAPI operator>(CTime data1, const CDataType& data2)
       {  return data2.Compare(data1) < 0; }

//operator '<='
inline BOOL AFXAPI operator<=(const CDataType& data1, const CDataType& data2)
       {  return data1.Compare(data2) <= 0; }

inline BOOL AFXAPI operator<=(const CDataType& data1, const char* data2)
       {  return data1.Compare(data2) <= 0; }
inline BOOL AFXAPI operator<=(char* data1, const CDataType& data2)
       {  return data2.Compare(data1) >= 0; }

inline BOOL AFXAPI operator<=(const CDataType& data1, double data2)
       {  return data1.Compare(data2) <= 0; }
inline BOOL AFXAPI operator<=(double data1, const CDataType& data2)
       {  return data2.Compare(data1) >= 0; }

inline BOOL AFXAPI operator<=(const CDataType& data1, long data2)
       {  return data1.Compare(data2) <= 0; }
inline BOOL AFXAPI operator<=(long data1, const CDataType& data2)
       {  return data2.Compare(data1) >= 0; }

inline BOOL AFXAPI operator<=(const CDataType& data1,  CTime data2)
       {  return data1.Compare(data2) <= 0; }
inline BOOL AFXAPI operator<=(CTime data1, const CDataType& data2)
       {  return data2.Compare(data1) >= 0; }

//operator '>='
inline BOOL AFXAPI operator>=(const CDataType& data1, const CDataType& data2)
       {  return data1.Compare(data2) >= 0; }

inline BOOL AFXAPI operator>=(const CDataType& data1, const char* data2)
       {  return data1.Compare(data2) >= 0; }
inline BOOL AFXAPI operator>=(char* data1, const CDataType& data2)
       {  return data2.Compare(data1) <= 0; }

inline BOOL AFXAPI operator>=(const CDataType& data1, double data2)
       {  return data1.Compare(data2) >= 0; }
inline BOOL AFXAPI operator>=(double data1, const CDataType& data2)
       {  return data2.Compare(data1) <= 0; }

inline BOOL AFXAPI operator>=(const CDataType& data1, long data2)
       {  return data1.Compare(data2) >= 0; }
inline BOOL AFXAPI operator>=(long data1, const CDataType& data2)
       {  return data2.Compare(data1) <= 0; }

inline BOOL AFXAPI operator>=(const CDataType& data1,  CTime data2)
       {  return data1.Compare(data2) >= 0; }
inline BOOL AFXAPI operator>=(CTime data1, const CDataType& data2)
       {  return data2.Compare(data1) <= 0; }

//operator '||'
inline BOOL AFXAPI operator||(const CDataType& data1, const CDataType& data2)
       {  return data1 != 0L || data2 != 0L; }

inline BOOL AFXAPI operator||(const CDataType& data1, const char* data2)
       {  return data2 != NULL || data1 != 0L; }
inline BOOL AFXAPI operator||(char* data1, const CDataType& data2)
       {  return data1 != NULL || data2 != 0L; }

inline BOOL AFXAPI operator||(const CDataType& data1, double data2)
       {  return data2 != 0L || data1 != 0L; }
inline BOOL AFXAPI operator||(double data1, const CDataType& data2)
       {  return data1 != 0L || data2 != 0L; }

inline BOOL AFXAPI operator||(const CDataType& data1, long data2)
       {  return data2 != 0L || data1 != 0L; }
inline BOOL AFXAPI operator||(long data1, const CDataType& data2)
       {  return data1 != 0L || data2 != 0L; }

//operator '&&'
inline BOOL AFXAPI operator&&(const CDataType& data1, const CDataType& data2)
       {  return data1 != 0L && data2 != 0L; }

inline BOOL AFXAPI operator&&(const CDataType& data1, const char* data2)
       {  return data2 != NULL && data1 != 0L; }
inline BOOL AFXAPI operator|(char* data1, const CDataType& data2)
       {  return data1 != NULL && data2 != 0L; }

inline BOOL AFXAPI operator&&(const CDataType& data1, double data2)
       {  return data2 != 0L && data1 != 0L; }
inline BOOL AFXAPI operator&&(double data1, const CDataType& data2)
       {  return data1 != 0L && data2 != 0L; }

inline BOOL AFXAPI operator&&(const CDataType& data1, long data2)
       {  return data2 != 0L && data1 != 0L; }
inline BOOL AFXAPI operator&&(long data1, const CDataType& data2)
       {  return data1 != 0L && data2 != 0L; }

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
#pragma pack()
#endif
