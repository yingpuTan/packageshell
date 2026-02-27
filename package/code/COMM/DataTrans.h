// DataTrans.h: interface for the CDataTrans class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DATATRANS_H__096CE7A3_CCF3_4722_82C7_8AE9E63133EA__INCLUDED_)
#define AFX_DATATRANS_H__096CE7A3_CCF3_4722_82C7_8AE9E63133EA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <afxtempl.h>
#include "datafile.h"
#define		MK_NAME				1					//按市场名称转换
#define		MK_CODE				2					//按市场代码转换

//股票市场分类定义
#define SH_Bourse			0x10
#define SZ_Bourse			0x20
#define SC_Index			0x00
#define SC_StockA			0x01
#define SC_StockB			0x02
#define SC_Others			0x03
#define SC_StockS			0x04
//

//请求状态类型定义
#define		RE_READY			0X0001				//尚未执行
#define		RE_SENDING			0X0002				//正在执行
#define		RE_SUCCESS			0X0008				//执行成功
#define		RE_FAILED			0X0009				//执行失败，或者未发送就中断，或者尚未返回就中断

class CXMLElement;
typedef CMap<DWORD,DWORD, TCHAR*, TCHAR*> CMapDWordToString;
class CDataTrans  
{
protected:
	static CMapDWordToString	m_mapID;
	static CString				m_str3Mask;			//小数点有三位的证券代码mask

public:
	static DWORD TransDBNameToWTID(const TCHAR* pszDBName);		//将数据库返回字段的简称转换称委托的字段ID，正常返回最小为SM_WT_BEGIN
	static BOOL ChangeTableFileToDBF(CTableFile* pTable, void*& pFile, long& nFileLen);
	static int TransToDecimal(char cSetcode, CString strCode);
	static CString TransPrice(double fPrice, char cSetcode, CString strCode);	//根据市场代码和证券代码转换委托价格
	static CString TransToMoneyName(char cMoneyType);
	static char TransToMoneyTypeA(const TCHAR* pszMarketName);
	static char TransToMoneyType(const TCHAR* pszMoneyName);
	static int  ChangeDBFToTableFile(void *pBuffer, int nCount, CTableFile *pTable, DWORD dwTableID, BOOL bSaveHide = TRUE);
	static void Init();
	static void Free();
	static BOOL DWordToString(WORD dwType, WORD dwData, CString& strData);
	static void ViewTable(CTableFile* pTable);

	static BOOL TransTableToXML(CTableFile *pTable, CXMLElement* pParent, int nDecimal = 3);

	static BOOL TransDBFToXML(void *pBuffer, int nCount, CXMLElement* pParent);

	//将数据表pSource中的数据逐条拷贝到目标数据表， 
	//可以在目标数据表的每行记录中增加固定数据，放在pForceAdd中，nCount表示pForceAdd的数量
	//对于字段ID为0的列将略过
	static int CopyTable(CTableFile* pSource, CTableFile* pDest, Query* pForceAdd = NULL, int nCount = 0);

	//合并数据表pDest和pSource,并且强制将pQuery指定的数据加在新的数据表中，强制添加的数据格式从表pAddition中取得。
	//返回，如果新的数据表相对于pDest的列没有增加，那么返回NULL，新的数据添加在pDest中；否则将新生成一个表，并将其返回
	//对于字段ID为0的列将在CopyTable的时候略过
	static CTableFile* CombineTable(CTableFile* pDest, CTableFile* pSource, DWORD dwTableID = 0, CTableFile* pAddition = NULL, Query* pForceAdd = NULL, int nCount = 0);
	static CString TransMarketName(const TCHAR* pszData, int nFlag);	//MK_CODE处理下单返回的股票类型，注意不是正规的setcode
	static char TransToSetcode(const TCHAR* pszMarketName);		//缺省返回值'\0'
};

#endif // !defined(AFX_DATATRANS_H__096CE7A3_CCF3_4722_82C7_8AE9E63133EA__INCLUDED_)
