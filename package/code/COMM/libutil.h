#ifndef __LIBUTIL_H__
#define __LIBUTIL_H__

#pragma warning(disable: 4786)
/**
 * \file libutil.h
 *  将一些常用的类放在这个lib中，防止在各个模块编译中出现重复使用的问题	
 * \section asdfasd
 */

#include "smartbuffer.h"

#include "hexinpacket.h"

#include "hexinxml.h"

#include "CRegExp.h"

#include "xmlstream.h"

#include "hexin_xml_parse.h"

#include "libhttp.h"

#include "DataField.h"

#include "HDTable.h"

#include "HDFile.h"

#include "MultiLang.h"


typedef COLORREF (WINAPI* RowColorCallback)(CHDTable& table, long nRow);

unsigned long GetMessageAuth(void* pBuffer, long lLength);

int ChangeHD10ToHDTable(CHDTable& table, void* pBuffer, long lLen, char* pszPrefix = "", RowColorCallback callback = NULL);


#include <string>
#include <map>

///  将形如 key1=val1&key2=val2...的字符串分割为一个映射表
///  返回key的数量
typedef  std::map<std::string, std::string>  CStringMap;
int SplitString(CStringMap& mp, const char* pszData, BOOL bUrlEncode = TRUE, long nDataLen = 0, BOOL bIgnoreNull = TRUE);
std::string CombineString(CStringMap& mp, const char* pszSep1, const char* pszSep2, BOOL bUrlEncode = TRUE);

/*
 *	将CHDFile对象转换为文本数据
 */
int ChangeHDFile2Txt(CHDFile& file, CSmartBuffer& buffer);

/*
 *	将CHDFile对象转换为xml格式数据
 */
int ChangeHDFIle2XML(CHDFile& file, CSmartBuffer& buffer);

/*
 *	转换数字，10进制和16进制(0xddddd)均可
 */
long  ChangeDigital(const char* pszData);

int	  CopyMap2HDFile(CStringMap& md, CHDFile& data);

char  GetDataFieldChar(CStringMap& md, const char* pszName, int index, char def = '\0');

const char* GetDataField(CStringMap& md, const char* pszName, const char* pszDef = "");

long  GetDataFieldLong(CStringMap& md, const char* pszName, const char* pszDef = "");

double GetDataFieldDouble(CStringMap& md, const char* pszName, const char* pszDef = "");

template <class T>
void  SetStringMapValue(CStringMap& md, const char* pszName, T val)
{
	CDataField sd(val);
	md[pszName] = (LPCTSTR)sd;
}


#include "Param.h"
#endif //__LIBUTIL_H__