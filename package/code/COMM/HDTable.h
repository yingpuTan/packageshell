// HDTable.h: interface for the CHDTable class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(_HDTBLE_H_)
#define _HDTBLE_H_

#pragma pack(1)

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/**
 * @file HDTable.h
 * 通用的表格数据处理头文件
 * @date 20040917
 */

#pragma warning(disable: 4786)
#include "DataField.h"
#include <map>
#include <string>
#include <vector>

typedef std::map<std::string, int>  StringToIntMap;
class CHDTable;

#define  NS_ID		_T("id")		///< 列ID
#define  NS_NAME	_T("name")		///< 列名称

/// @define 定义行属性的宏
#define  IS_DATA	_T("i_data")	///< 行属性定义，data值

/**
 * @fn CString  GetValue(CDataField& data, LPCTSTR lpszID, LPCTSTR lpszSep = _T("&"));
 * 获得某一列ID为lpszID的值
 * @param data  存放属性的CDataField对象
 * @param lpszID 属性的ID
 * @param lpszSep 属性存放的分割符
 * @return 返回属性lpszID的值
 */
CString  GetValue(CDataField& data, LPCTSTR lpszID, LPCTSTR lpszSep = _T("&"));

/**
 * @fn bool SetValue(CDataField& data, LPCTSTR lpszID, LPCTSTR lpszValue, LPCTSTR lpszSep = _T("&"));
 * 设置某一列的属性值
 * @param data 存放属性的CDataField对象
 * @param lpszID 属性的ID
 * @param lpszValue 属性值
 * @param lpszSep   属性存放的分割符
 * @return 成功true, 失败false
 */
bool     SetValue(CDataField& data, LPCTSTR lpszID, LPCTSTR lpszValue, LPCTSTR lpszSep = _T("&"));

template <typename T, typename T2>
T   tGetItemText(const CHDTable& table, int iItem, T2 subItem, T x = NULL)
{
	int iSubItem = table.GetColumn(subItem);
	if(iSubItem < 0)
		return NULL;
	
	CRowArray* pRow = table.Check(iItem, iSubItem);		
	if(NULL == pRow)
		return NULL;

	return (T)(*pRow)[iSubItem + 1];
}

typedef std::vector<CDataField>				CRowArray;
typedef std::vector<CRowArray>				CItemArray;
/**
 * @class CHDTable
 * @brief  通用表格处理包装类
 * 实现表格的内存存取功能
 * 主要的特性有：
 * <ul>
 * 		<li>列数据类型无关，每一列可以存放任意数据，包括整数、浮点数，字符串以及任意长度的二进制数据
 * 		<li>可以自定义列属性，类本身只定义了两个基本的列属性，id和name，用户可以根据需要自定义任意名称的列属性，以字符串形式存放
 * </ul>
 * @todo
 *  <ul>   
 * 	    <li>简单的统计功能
 * 	</ul>
 */

class CHDTable  
{
public:
	CHDTable();
	
	virtual ~CHDTable();

	enum  SortType
	{
		SORT_ASC = -1,	///< 升序
		SORT_DESC= 1    ///< 降序
	};

	enum  DataType
	{
		DT_ORI	  = 0,	///< 按数据本身的类型排序
		DT_STRING,		///< 将数据作为字符串
		DT_NUMBER		///< 将数据作为数字		
	};

	typedef struct _sortdata
	{
		int		 iSubItem;
		DataType dt;
		SortType type;
		_sortdata()
		{
			iSubItem = -1;
			dt		 = DT_STRING;
			type     = SORT_ASC;
		}
	}sortdata;

protected:
	/// 用来保存列属性的数组	
	CRowArray   m_header;
	/// 用来存放行数据的数组，这里每行的数据只是一个CRowArray对象的指针
	CItemArray  m_items;
	/// 表格列的总数量
	int			m_nColumn;

	/// 存放列属性的索引，用来加快搜索速度
	StringToIntMap m_ColumnMap;
protected:
	/// 
	void SetColumnIndexCache(LPCTSTR lpszProp, int iSubItem)
	{
		if(iSubItem >= 0)
			m_ColumnMap[lpszProp] = iSubItem;
	}
	
	int  GetColumnIndexFromCache(LPCTSTR lpszProp) const
	{
		if(m_ColumnMap.find(lpszProp) != m_ColumnMap.end())
			return m_ColumnMap.find(lpszProp)->second;

		return -1;
	}
	/// 取得某一行的的指针
	CRowArray*  GetItem(int nItem) const
	{
		if(nItem >= 0 && nItem < m_items.size())
			return (CRowArray *)&(m_items[nItem]);

//		ASSERT(0);
		return NULL;
	}

	/**
	 * @brief 比较两行的某一列
	 * @param i1  需要比较的第一行索引
	 * @param i2  需要比较的第二行索引
	 * @param sort 条件
	 * @return 如果需要两行交换，那么返回-1,相等返回0，不需要交换返回1
	 */
	int CompareItem(int i1, int i2, sortdata* sort)
	{
		if(sort == NULL)
			return 0;

		int nCount = m_items.size();
		if(i1 >= nCount || i2 >= nCount || i1 < 0 || i2 < 0 || i1 == i2 || sort->iSubItem < 0)
			return 0;

		CRowArray* pRow1 = Check(i1, sort->iSubItem + 1);
		CRowArray* pRow2 = Check(i2, sort->iSubItem + 1);
		
		if(pRow1 == NULL || pRow2 == NULL)
			return 0;

		int nRet = 0;
		if(sort->dt == DT_NUMBER)
			nRet = (*pRow1)[sort->iSubItem + 1] - (double)(*pRow2)[sort->iSubItem + 1];
		else if(sort->dt == DT_STRING)
			nRet = (*pRow1)[sort->iSubItem + 1] - (LPCTSTR)(*pRow2)[sort->iSubItem + 1];
		else if(sort->dt == DT_ORI)
			nRet = (*pRow1)[sort->iSubItem + 1] - (*pRow2)[sort->iSubItem + 1];

		return nRet * sort->type;
	}

	/**
	 * @brief 比较两行的大小
	 * @i1 第一行的索引
	 * @i2 第二行的索引
	 * @sort 排序条件
	 * @n    sort的个数
	 * @return 如果需要两行交换，那么返回-1,相等返回0，不需要交换返回1
	 */
	int CompareItem(int i1, int i2, sortdata* sort, int n)
	{
		if(n < 0)
			return 0;

		int nRet = 0;
		for(int i = 0; i < n; i ++)
		{
			nRet = CompareItem(i1, i2, &sort[i]);
			if(nRet != 0)
				break;
		}
		return nRet;
	}
public:
//////////////////////////////////////////////////////////////////////////
	/**
	 * @brief 交换两行的数据
	 * @param i1 需要交换的第一行
	 * @param i2 需要交换的第二行
	 * @return 成功交换返回true，否则返回false
	 */
	bool ExchangeItem(int i1, int i2)
	{
#ifdef _DEBUG
		CString str;
		str.Format("切换 列%d  列%d \n" ,i1,i2);
		TRACE0(str);
#endif
		int nCount = m_items.size();

		if(i1 >= nCount || i2 >= nCount || i1 < 0 || i2 < 0 || i1 == i2)
			return false;

		CRowArray dwTemp = m_items[i1];
		m_items[i1] = m_items[i2];
		m_items[i2] = dwTemp;

		return true;	
	}

	 /**
	 * @brief 将数据置顶
	 * @param curIndex 需要需要置顶的行号
	 * @return 成功交换返回true，否则返回false
	 */
	bool MoveItemTop(int curIndex)
	{
		int nCount = m_items.size();

		if(curIndex >= nCount || curIndex < 0)
			return false;

		for(int i = curIndex;i>=0;i--)
		{
			ExchangeItem(i,i-1);
		}

		return true;	
	}

//////////////////////////////////////////////////////////////////////////
	
	/**
	 * @brief 对单列进行排序
	 * @param col 		指定的列，可以使用列索引，列名称和列ID
	 * @param stType    排序的方式 SORT_ASC 升序 SORT_DESC 降序
	 * @param dtType    数据的处理方式 DT_ORI 按存储的类型比较 DT_NUMBER 作为数字处理 DT_STRING 作为字符串处理
	 * @param nItem		对前nItem行进行排序
	 * @return 无
	 */
	template<typename T>
	void Sort(T col,int nItem = 0, SortType stType = SORT_ASC, DataType dtType = DT_ORI)
	{
		sortdata data;
		data.iSubItem = GetColumn(col);
		data.type     = stType;
		data.dt       = dtType;

		Sort(&data, 1,nItem);		
	}

	/**
	 * @brief 对多个条件进行排序
	 * @param sort 排序条件的指针
	 * @param n    排序条件的个数
	 * @return 无
	 */
	void Sort(sortdata* sort, int n,int nItem = 0)
	{
#ifdef _DEBUG
		DWORD dwBegin = GetTickCount();
#endif

		int nCount = (nItem == 0) ? GetItemCount():nItem;
		for(int i = 0;i < nCount; i ++)
		{
			for(int j = nCount - 1; j > i; j--)
			{
				if(CompareItem(j - 1, j, sort, n) < 0)
					ExchangeItem(j - 1, j);
			}
		}
#ifdef _DEBUG
		TCHAR szBuf[256];
		sprintf(szBuf, "排序统计：排序列 %d  总行数 %d 时间 %d\r\n", n, nCount, GetTickCount() - dwBegin);
		OutputDebugString(szBuf);
#endif
	}

	/**
	 * @brief 对多个条件进行快速排序
	 * @param sort 排序条件的指针
	 * @param n    排序条件的个数
	 * @return 无
	 */
	void QSort(sortdata* sort, int n)
	{
		const int base = 0, width = 1;
		int	lo, hi;
		int mid;
		int loguy, higuy;
		unsigned size;
		int lostk[30], histk[30];
		int stkptr;

		if (m_items.size() < 2 || width == 0)
			return;

		stkptr = 0;

		lo = base;
		hi = base + width * (m_items.size()-1);

	recurse:

		size = (hi - lo) / width + 1;

		if (size <= 8) {
			 ShortSort(lo, hi, sort, n);
		}
		else {
			mid = lo + (size / 2) * width;
			ExchangeItem(mid, lo);

			loguy = lo;
			higuy = hi + width;

			for (;;) {

				do  {
					loguy += width;
				} while (loguy <= hi && CompareItem(loguy, lo, sort, n) <= 0);

				do  {
					higuy -= width;
				} while (higuy > lo && CompareItem(higuy, lo, sort, n) >= 0);

				if (higuy < loguy)
					break;

				ExchangeItem(loguy, higuy);
			}

			ExchangeItem(lo, higuy);

			if ( higuy - 1 - lo >= hi - loguy ) {
				if (lo + width < higuy) {
					lostk[stkptr] = lo;
					histk[stkptr] = higuy - width;
					++stkptr;
				}

				if (loguy < hi) {
					lo = loguy;
					goto recurse;
				}
			}
			else {
				if (loguy < hi) {
					lostk[stkptr] = loguy;
					histk[stkptr] = hi;
					++stkptr;
				}

				if (lo + width < higuy) {
					hi = higuy - width;
					goto recurse;
				}
			}
		}

		--stkptr;
		if (stkptr >= 0) {
			lo = lostk[stkptr];
			hi = histk[stkptr];
			goto recurse;
		}
		else
			return;
	}

	/**
	 * @brief      对部分数据用多个条件进行排序
	 * @param lo   排序起始下标
	 * @param hi   排序结束下标
	 * @param sort 排序条件的指针
	 * @param n    排序条件的个数
	 * @return 无
	 */
	void ShortSort(int lo, int hi, sortdata* sort, int n)
	{
		const int width = 1;
		int p, max;

		while (hi > lo) {
			max = lo;
			for (p = lo+width; p <= hi; p += width) {
				if (CompareItem(p, max, sort, n) > 0) {
					max = p;
				}
			}

			ExchangeItem(max, hi);

			hi -= width;
		}
	}

	/**
	 *  检查第iItem行，第iSubItem列的数据是否合法，合法返回这列的CRowArray指针，否则NULL
	 *  @param	iItem  第iItem行
	 *  @param  iSubItem 第iSubItem列
	 *  @return 合法返回该行的CRowArray指针，否则为NULL
	 */
	CRowArray* Check(int iItem, int iSubItem) const
	{
		CRowArray* pRow = GetItem(iItem);
//		ASSERT(pRow);
		if(NULL == pRow)
			return NULL;

		if(iSubItem > m_nColumn)
		{
//			ASSERT(FALSE);
			return NULL;
		}

		if(m_nColumn >= pRow->size())
			pRow->resize(m_nColumn + 1);

		return pRow;
	}

	/// 取得当前表格总的列数
	int GetColumnNumber() const
	{
		return m_nColumn;
	}
	
	/// 取得当前表格总的行数
	int  GetItemCount() const
	{
		return m_items.size();
	}

	/**
	 *  @brief 查找属性lpszProp值为lpszValue的列，如果找到，返回第一个找到的列
	 *  @param lpszProp 属性ID
	 *  @param lpszValue 属性值
	 *  @return 返回第一个找到的列的序号，否则返回-1
	 */
	int GetColumn(LPCTSTR lpszProp, LPCTSTR lpszValue) const
	{
		ASSERT(lpszProp && lpszValue);

		if(lpszProp == NULL || lpszValue == NULL || *lpszProp == '\0' || *lpszValue == '\0')
			return -1;

		for(int i = 0;i < m_nColumn;i ++)
		{
			if(GetValue((CDataField &)m_header[i], lpszProp).CompareNoCase(lpszValue) == 0)
				return i;
		}
		return -1;
	}
	/**
	 * @brief 根据列名称查找列所在的位置
	 * @param lpszName 需要查找的列的名称
	 * @return 列所在的序号
	 */
	int GetColumn(LPCTSTR lpszName) const
	{
		int iSubItem = GetColumnIndexFromCache(lpszName);

		if(iSubItem < 0)
		{
			iSubItem = GetColumn(NS_NAME, lpszName);
		}

		return iSubItem;
	}
	/**
	 * @brief 根据列ID查找列所在的位置
	 * @param nID 需要查找的列的ID
	 * @return 列所在的序号
	 */
	int GetColumn(UINT nID) const
	{
		CString strID;
		strID.Format(_T("%d"), nID);
		return GetColumn(NS_ID, strID);
	}

	int GetColumn(DWORD dwID) const
	{
		return GetColumn((UINT)dwID);
	}
	/// 为了可以使用模板而建的函数
	int GetColumn(int iSubItem) const
	{		
		return iSubItem;
	}
//////////////////////////////////////////////////////////////////////////
	/**
	 * @brief 设置表格总的列数量
	 * @param iColumn 需要制定的列数量的值
	 * @return 无
	 * @warning 
	 * 所有和列有关的操作的列值如果大于总的列数量，那么这些操作肯定会失败（除了SetColumnProperty)
	 * 所以在增加数据之前必须初始化列数量
	 */
	void SetColumnNumber(int iColumn)
	{
		ASSERT(iColumn > 0);
		m_nColumn = iColumn;
		m_header.resize(m_nColumn);
	}

	/**
	 * @brief 设置列的属性
	 * @param iColumn  需要设置属性的列的索引，范围是>0，小于总的列数
	 * @param lpszProp 属性ID
	 * @param value    属性值，值的类型可以是整型，浮点型以及字符型数据
	 * @return 成功返回true，否则false
	 * @warning
	 *  如果iColumn大于总的列数量，那么总的列数会自动增加
	 */
	template <typename CT, typename T>
	bool SetColumnProperty(CT col, LPCTSTR lpszProp, T value)
	{
		int iColumn = GetColumn(col);
		if(iColumn < 0)
			return false;

		if(iColumn >= m_nColumn)
			SetColumnNumber(iColumn + 1);
			
		CDataField data;
		data = value;

		SetColumnIndexCache((LPCTSTR)data, iColumn);
		return SetValue((CDataField&)m_header[iColumn], lpszProp, (LPCTSTR)data);
	}

	/**
	 * @brief 取得某一列的属性lpszProp的值
	 * @param iColumn 列索引
	 * @param lpszProp 属性ID
	 * @return 返回该属性的值，如果不存在，那么返回一个空字符串
	 */
	template <typename CT>
	CString GetColumnProperty(CT col, LPCTSTR lpszProp) const
	{
		int iColumn = GetColumn(col);
		if(iColumn < 0)
			return _T("");
		
		if(iColumn >= m_nColumn)
			return _T("");

		return GetValue((CDataField &)m_header[iColumn], lpszProp);
	}

	/**
	 * @brief  取得某一列的所有属性
	 * @param iColumn 列索引	 
	 * @return 返回该属性的值，如果不存在，那么返回一个空字符串
	 */
	template <typename CT>
	LPCTSTR GetColumnProperty(CT col) const
	{
		int iColumn = GetColumn(col);
		if(iColumn < 0)
			return _T("");
		
		if(iColumn >= m_nColumn)
			return _T("");

		return (LPCTSTR)(CDataField &)m_header[iColumn];
	}

	
//////////////////////////////////////////////////////////////////////////
	/**
	 * @brief 清空表格中所有的数据
	 * @return 无
	 */
	void Empty()
	{
		DeleteAllItems();
		m_nColumn = 0;
		m_header.resize(0);
		//m_ColumnMap.clear();
		m_ColumnMap.erase(m_ColumnMap.begin(), m_ColumnMap.end());
	}
	/**
	 * @brief 删除某一行
	 * @param nItem 需要删除的行的索引
	 * @return 成功返回TRUE,失败返回FALSE
	 */
	BOOL DeleteItem(int nItem)
	{
		if(nItem < 0 || nItem >= m_items.size())
			return FALSE;

		m_items.erase(m_items.begin()+nItem);
		return TRUE;
	}
	/**
	 * @brief 删除所有的列
	 */
	void DeleteAllItems()
	{
		int nItemCount = GetItemCount();
		for(int i = nItemCount - 1; i >= 0; i--)
			DeleteItem(i);
	}
	/**
	 * @brief 插入一行
	 * @param nItem 需要插入的行的位置，如果为-1，那么插到最后
	 * @return 成功返回插入的位置，否则返回-1
	 */
	int  InsertItem(int nItem = -1)
	{
		if(m_nColumn <= 0)
			return -1;

		CRowArray  row;
		row.reserve(m_nColumn + 1);

		if(nItem >= 0 && nItem < m_items.size())
		{
			m_items.insert(m_items.begin() + nItem, row);
			return nItem;
		}

		m_items.push_back(row);
		return m_items.size() - 1;
	}

/////////////////////////////////////////////////////////////////////////
	template <typename T>
	bool SetItemProperty(int iItem, LPCTSTR lpszProp, T data)
	{
		CRowArray* pRow = GetItem(iItem);	
		if(NULL == pRow)
			return false;

		CDataField tmp = data;
		return SetValue((CDataField&)(*pRow)[0], lpszProp, (LPCTSTR)tmp);
	}

	CString GetItemProperty(int iItem, LPCTSTR lpszProp)
	{
		CRowArray* pRow = GetItem(iItem);	
		if(NULL == pRow)
			return _T("");

		return GetValue((*pRow)[0], lpszProp);		
	}
	/**
	 * @brief 设置某一行的内置属性值
	 * @param iItem 行索引
	 * @param data  需要设置的值
	 */
	template <typename T>
	void SetItemData(int iItem, T data)
	{
		SetItemProperty(iItem, IS_DATA, data);
	}

	/**
	 * @brief 返回某一列的内置的属性值
	 * @param iItem 行索引
	 * @return 转换为DWORD的属性值
	 */
	DWORD GetItemData(int iItem)
	{
		return (DWORD)_tcstol(GetItemProperty(iItem, IS_DATA), NULL, 10);
	}

//////////////////////////////////////////////////////////////////////////
	/**
	 * @brief 根据列名称对单元格赋值
	 * @param iItem 行索引
	 * @param lpszName 列名称
	 * @param data 需要设置的值，类型可以是整型、浮点型和字符型
	 * @return 成功返回TRUE,否则返回FALSE
	 */
	template <typename CT, typename T>
	BOOL SetItemText(int iItem, CT col, T data)
	{
		int iSubItem = GetColumn(col);
		if(iSubItem < 0)
			return FALSE;

		CRowArray* pRow = Check(iItem, iSubItem);		
		if(NULL == pRow)
			return FALSE;

		(*pRow)[iSubItem + 1] = data;
		return TRUE;		
	}	
//////////////////////////////////////////////////////////////////////////
	/// 取得单元格的整型数据
	template <typename T>
	long GetItemLong(int iItem, T col) const
	{		
		return tGetItemText<long, T>(*this, iItem, col);		
	}

	/// 取得单元格的浮点型数据
	template <typename T>
	double GetItemDouble(int iItem, T col) const
	{		
		return tGetItemText<double, T>(*this, iItem, col);		
	}

	/// 取得单元格的字符型数据
	template <typename T>
	LPCTSTR GetItemText(int iItem, T col) const
	{	
		return tGetItemText<LPCTSTR, T>(*this, iItem, col);
	}
//////////////////////////////////////////////////////////////////////////
	/**
	 * @brief 从另一个CHDTable复制数据
	 *
	 */
	CHDTable& operator=(const CHDTable& data)
	{
		m_nColumn = data.m_nColumn;
		m_header  = data.m_header;
		m_items	  = data.m_items;
		m_ColumnMap = data.m_ColumnMap;
		return *this;
	}
//////////////////////////////////////////////////////////////////////////
	/**
	 * @brief 将当前表格的数据dump到输出outs中，默认是标准输出
	 * @param outs 输入
	 * @return dump出的总的行数
	 */
	int   dump(FILE* outs = 0);
};
#pragma pack()
#endif // !_HDTBLE_H_
