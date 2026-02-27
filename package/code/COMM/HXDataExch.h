// HXDataExch.h: interface for the CHXDataExch class.
// 数据处理模块头文件定义
// 时间：20001年9月15
// 程序：王建
// 描述：实现以字符形式传递信息的要求，可以在各种数据中进行自由转换，
//       同时支持数据表，可以同时存在多张表。对每一张表的存取过程是
//       分开进行的，互不干扰。对弈一般的数据，采用的是ID＝值的方式
//       来进行映射，通过ID来操作数据。
// 缺陷：不支持二进制的数据。
//////////////////////////////////////////////////////////////////////
#ifndef _HX_DATA_EXCH_H
#define _HX_DATA_EXCH_H

#pragma	pack(1)
#include "datatype.h"
class CDataType;

//     ----------------------------------------------------------------------
//     | 15 | 14 | 13 | 12 | 11 |10 | 9 | 8 | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 |
//     ----------------------------------------------------------------------
//     |<----------------->|<------>|<--------->|<->|<->|<->|<->|<--------->|
//          数据类型           @4                 @3  @2  @1      小数点位数

//@1:该列是否为关键列
#define HXD_KEY_COLUMN	0x0010

//@2:结构表示符，用来作为系统ID
#define HXD_SYS_ID		0x0020

//@3:由接口定义列标题
#define HXD_FIELD_NAME	0x0040

//@4:对齐方式
#define HXD_CENTER		0x0400
#define HXD_LEFT		0x0000
#define HXD_RIGHT		0x0800

#define HXD_PRE_MASK	0x000F			//小数点掩码
#define DTE_LIST		0x7000			//列表ID

#define DTE_LIST_INFO	0X0001			//表信息	ID+TYPE;POS;COLS;ITEMS
#define DTE_LIST_HEAD	0x0002			//表头的值  (ID+TYPE:POS);(ID+TYPE:POS)...
#define DTE_LIST_ITEM   0x0003			//表数据	数据;数据;数据...

struct DataInfo
{
	WORD m_nID;
	WORD m_nType;
	int  m_nPos;		//当前数据的位置，从0开始
						//对表的ID，表中列ID有效
	WORD m_nLen;		//列长度
						//浮点型数据，前十二位是整数部分长度，后四位是小数部分长度
						//其他数据则表示全部长度
//	CString m_strCaption;
	char m_strCaption[20];
	
	struct DataInfo()
	{
		m_nID   = -1;
		m_nPos  = -1;
		m_nType = 0;		
		m_nLen	= 0;
		memset(m_strCaption, 0, sizeof(m_strCaption));
//		m_strCaption.Empty();
	}

	~DataInfo()
	{		
	}
};

struct NameOfID
{
	WORD m_nID;
	TCHAR m_strName[64];
};
/////////////////////////////////////////////////////////////////////
//class CListData
//管理列表数据
class CListData
{
public:		
	CListData();
	~CListData();

	BOOL DeleteItem(int nItem);
	BOOL DeleteColumn(int nCol);
	BOOL DeleteColumn(WORD nColID);	
	void DeleteAll();
	BOOL FindItem(int nCol, long lItemData, int* pItem, int& nMaxCount);
	BOOL FindItem(int nCol, CString strItemData, int* pItem, int& nMaxCount);
	BOOL FindItem(int nCol, double fItemData, int* pItem, int& nMaxCount);
	BOOL FindItem(WORD nColID, long lItemData, int* pItem, int& nMaxCount);
	BOOL FindItem(WORD nColID, CString strItemData, int* pItem, int& nMaxCount);
	BOOL FindItem(WORD nColID, double fItemData, int* pItem, int& nMaxCount);
	

	int AddItem();
	int InsertColumn(int nColumn, WORD nColID, const TCHAR* pszCaption = NULL, short nFormat = 0, short nLen = 0);	
	int GetColumnCount(){return m_nSumCols;}
	int GetItemCount(){return m_nItems;}
	DataInfo* GetColumnStyle(int  nCol);
	DataInfo* GetColumnStyle(WORD nColID);
	
	CDataType& GetSubItem(int nItem, WORD nColID);
	CDataType& GetSubItem(int nItem, int  nCol);
	CDataType& operator()(int nItem, WORD nColID);
	CDataType& operator()(int nItem, int  nCol);
	const CListData& operator= (CListData& data);
	
	CString GetPacketData();
	BOOL HandleData(const TCHAR* pData, int nSrcLen);

	CString SeparateString(CString strSrc, CString& strRight, const TCHAR* pSep);
protected:	
	int m_nSumCols;
	int m_nItems;

	CMapWordToPtr m_mapListHead;	//表头的数据是DataInfo
	CMapWordToPtr m_mapListData;	//表的每一行的数据是CDataType
private:
	static CDataType	  m_tempData;
};

/////////////////////////////////////////////////////////////////////////
//class CHXDataExch
//管理一般数据和列表数据入口
class CHXDataExch : public CObject  
{
protected:
	DECLARE_SERIAL(CHXDataExch);

	BOOL SeparateOneField(const TCHAR* pData, int nLen);
protected:
	int m_nListCount;
	CString m_strPacketData;	
	CMapWordToPtr m_mapDataInfo;
	CMapWordToPtr m_mapSimpleData;	
public:	
	CHXDataExch();
	CHXDataExch(CHXDataExch& data);
	virtual ~CHXDataExch();
	/*
	static CMapWordToPtr m_mapNameOfIDs;
	static void InitNameOfID(NameOfID* pNames, int nCount = 0);
	static void FreeNameOfID();
	static BOOL GetIDName(WORD wID, CString& strName);
	*/
public:	
	void GetData(long& lValue, WORD wID);
	void GetData(CString& strValue, WORD wID);
	void GetData(double& fValue, WORD wID);
	BOOL HandleData(const TCHAR* pData, int nSrcLen);
#ifdef _UNICODE
	BOOL HandleData(const char* pData, int nSrcLen);
#endif
	BOOL IsEmpty(WORD nID = -1);
	DataInfo* GetType(WORD wID);
	CString& GetPacketData();
	
	int GetListCount(){return m_nListCount;}
	int AddList(WORD nID = -1);
	CListData& GetList(int nList);
	CListData& GetList(WORD nListID);
	
	POSITION   GetHeadPosition();
	DataInfo*  GetNextDatainfo(POSITION& pos);

	CDataType& operator[](UINT nID);
	CHXDataExch& operator=(CHXDataExch& data);
	CHXDataExch& operator+=(CHXDataExch& data);

	void DeleteAll();
	BOOL DeleteOne(WORD wID);
private:
	int m_nCount;
//	static CDataType	  m_tempData;
};

BOOL EmptyMap(CMapWordToPtr* pMap, BOOL bData = TRUE);
void RepacleChar(const TCHAR* pszSrc, BOOL bPacket = TRUE);
#pragma pack()
#endif // !defined(AFX_HXDATAEXCH_H__82E078BC_48CD_453C_A2F8_EF4A146A42B9__INCLUDED_)
