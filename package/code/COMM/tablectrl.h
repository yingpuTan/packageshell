#if !defined(AFX_TABLECTRL_H__0E9B4462_FD85_11D2_8EB3_0CE104C10000__INCLUDED_)
#define AFX_TABLECTRL_H__0E9B4462_FD85_11D2_8EB3_0CE104C10000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// TableCtrl.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CTableCtrlCellCombo window
class CTableCtrlCellCombo : public CComboBox
{
	DECLARE_DYNCREATE(CTableCtrlCellCombo)
// Construction
public:
	CTableCtrlCellCombo();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTableCtrlCellCombo)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CTableCtrlCellCombo();

	// Generated message map functions
protected:
	//{{AFX_MSG(CTableCtrlCellCombo)
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnSelchange();
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// CTableCtrlCellEdit window
class CTableCtrlCellEdit : public CEdit
{
	DECLARE_DYNCREATE(CTableCtrlCellEdit)
// Construction
public:
	CTableCtrlCellEdit();

// Attributes
public:
	void SetEditExStyle(DWORD dwStyle);
	
	DWORD GetEditExStyle() { return m_dwStyle; }
	
	void SetWindowText(LPCTSTR lpszString);
	int  GetWindowText(LPTSTR lpszStringBuf, int nMaxCount) const;
	void GetWindowText(CString& rString) const;

// Operations
public:
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTableCtrlCellEdit)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CTableCtrlCellEdit();

	// Generated message map functions
protected:
	//{{AFX_MSG(CTableCtrlCellEdit)
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
protected:
	BOOL IsValidInput(UINT nChar);
protected:
	DWORD m_dwStyle;
};

/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// CTableCtrl window
//m_dwStyle 
//m_dwStyle低十二位：宽度
#define TC_EDIT			0x00001000	//本列可以编辑
#define TC_NUMBER		0x00002000	//本列是数字
#define TC_SPACE		0x00004000	//用‘，’分隔数字
#define TC_FILLZERO		0x00008000	//数字前补零
#define TC_COMBO		0x00010000	//本列由列表框选择
#define TC_KEY			0x00020000	//本列是关键列，可用于行检索
#define TC_MEMO			0x00040000	//本列是不定长的备注，用其他窗口显示
#define TC_HIDE			0x00080000	//本列是不定长的备注，用其他窗口显示

#define	TC_WD_STRETCH	0x00100000	//列宽可调整
#define	TC_WD_SCALE		0x00200000	//比例列宽，低十二位代表列宽比例
#define	TC_WD_FIXED		0x00400000	//固定列宽，低十二位代表列宽
#define	TC_WD_AVERAGE	0x00800000	//平均列宽

//列的状态
#define TC_TS_SHOWMEMO		0x01000000	//显示备注的状态：大窗口显示
#define TC_TS_DESCENDING	0x02000000	//排序的状态：降序

class CTableCtrl;
struct TableColumn
{
	short	m_nID;		//列标志
	DWORD	m_dwStyle;
	short	m_nScale;	//放大、缩小比例
	unsigned char	m_cInteger;	//数字中整数部分长度（包括符号位），0 表示不限制。
	unsigned char	m_cDecimal;	//数字中小数部分长度

	TableColumn()
	{
		memset(this, 0, sizeof(TableColumn));
		m_nScale  = 1;
	}
	CWnd* GetColumnWnd()
	{
		return m_pWnd;
	}
protected:
	CWnd*	m_pWnd;

	friend class CTableCtrl;
};

#define  MAX_COLUMN    20
struct ParamSort
{
	CTableCtrl*	m_pCtrl;						// 指向要排序的列表框的指针
	DWORD		m_dwStyle;						// 排序的方式 降序是TC_TS_DESCENDING 升序为其取反
	int			m_nColCount;					// 要排序的列数
	int         m_nCollect;						// 用于汇总的列数
	short       m_pColumn[MAX_COLUMN];			// 要排序的列
	int         m_nCollectNumber;				// 要汇总的列数
	short       m_pCollectColumn[MAX_COLUMN];	// 要汇总的列
	int         m_nDeleteNumber;				// 要删除的列数
	short       m_pDeleteColumn[MAX_COLUMN];	// 要删除的列
	BOOL        m_bNumber;						// 指明列是用序号还是用标识符 TRUE序号 FALSE标识符
	short		m_pColForCollect[MAX_COLUMN];	// 用于汇总的列
	ParamSort()
	{
		memset(this, 0, sizeof(ParamSort));
		m_bNumber = TRUE;
	}
};

//#define LVIS_ACTIVATING         0x0020		
#define LVIS_SUCCESS			0x0040			//成功
#define LVIS_MODIFIED			0x0080			//单元格内容已改变

#define LVS_EX_AUTOADD		0x10000000			//自动增加行
#define LVS_EX_SELECTALL	0x20000000			//全部选择行
//--
#define LVS_SUM_ITEM        0x80000000          //本行是一个汇总行
//--
#define LVE_INSERT			0x0001				//插入一新行
#define LVE_CHECK			0x0002				//检查本行是否合法
#define LVE_OPEN			0x0004				//打开本行（双击，回车等）

//--
#define LVE_CHECK_CHANGE	0x0001				//checkbox状态改变
class CTableCtrl : public CListCtrl
{
// Construction
public:
	CTableCtrl();
// Attributes
public:
	BOOL IsModified() { return m_bModified; }
	void SetModify(BOOL bModified) { m_bModified = bModified; }
	
	BOOL IsModified(int nItem, int nSubItem);
	void SetModify(int nItem, int nSubItem, BOOL bModified);

	BOOL IsModified(int nItem, short nID);
	void SetModify(int nItem, short nID, BOOL bModified);
	
	BOOL SetItemState(int nItem, UINT nState, UINT nStateMask);
	BOOL SetItemState(int nItem, LVITEM* pItem);

	int InsertItem(int nItem, long lData);
	int InsertItem(int nItem, double fData);
	int InsertItem( int nItem, LPCTSTR lpszItem );

	BOOL GetItemText(int nItem, int nSubItem, long* lData);
	BOOL GetItemText(int nItem, int nSubItem, double* fData);
	CString GetItemText( int nItem, int nSubItem );

	BOOL SetItemText(int nItem, int nSubItem, long lData);
	BOOL SetItemText(int nItem, int nSubItem, double fData);
	BOOL SetItemText( int nItem, int nSubItem, const TCHAR* lpszText );


	BOOL GetItemText(int nItem, short nID, long* lData);
	BOOL GetItemText(int nItem, short nID, double* fData);
	CString GetItemText( int nItem, short nID);

	BOOL SetItemText(int nItem, short nID, long lData);
	BOOL SetItemText(int nItem, short nID, double fData);
	BOOL SetItemText( int nItem, short nID, const TCHAR* lpszText );

	int AddComboColString(const TCHAR* pszText, int nCol);
	int AddComboColString(const TCHAR* pszText, short nID);

	int CleanComboColString(int nCol);
	int CleanComboColString(short nId);
	
	int AddComboColString(CStringArray* payText, int nCol);
	int AddComboColString(CStringArray* payText, short nID);
	
	BOOL IsComboColEmpty(int nCol);
	BOOL IsComboColEmpty(short nID);

	void EmptyComboCol(int nCol);
	void EmptyComboCol(short nID);
	
	void SetComboText(int nCol, const TCHAR* pszText);
	
	DWORD GetColumnStyle(int nCol);
	DWORD GetColumnStyle(short nID);
	
	int  FindColumn(short nID) const;

	int GetCurSel();
	int SetCurSel(int nIndex);

	CPoint GetCurPos() { return m_ptCurpos; }
	BOOL DeleteItem(int nItem);

	int FindItemEx(const TCHAR* pszData, int nCol, int nBegin = -1);
	int FindItemEx(const TCHAR* pszData, short nID, int nBegin = -1);
	int FindItemEx(DWORD dwSign, int nBegin = -1);
	//printing support
	int  PrintItemTo(CDC* pDC, LPCRECT lpRect, int nBegin, int nEnd = -1);
	BOOL SaveItemToFile(FILE* fp, TCHAR* szSep = _T("\t"));
// Operations
public:
	virtual int SetData(void* pBuffer, int nCount) = 0;
	virtual int GetData(void* pBuffer, int nCount, int nBegin = 0) = 0;

	BOOL SubclassDlgItem(UINT nID, CWnd* pParent);
	BOOL DeleteAllItems();

	virtual void EmptyTable();
	virtual BOOL DrawBack(CDC* pDC) {return FALSE;}

#if defined(_WIN32_WCE)
	BOOL GetSubItemRect(int iItem, int iSubItem, int nArea, CRect& ref);
	CHeaderCtrl* GetHeaderCtrl();
#endif
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTableCtrl)
	public:
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
	virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	//}}AFX_VIRTUAL

// Implementation
public:
	void SetSupportSepColor(BOOL bSupport = TRUE);
	int FindColumn(char* pszCaption);
	int GetCheckedCount();
	BOOL SetDefalutCol(int nDefaultCol);
	void SetSupportDelKey(BOOL bSupportDelKey = TRUE);
	int GetColumnCount();
	DWORD GetColumnID(int nCol);
	BOOL m_bKeepColor;      //此变量是用来控制汇总时候的颜色的，
							//FALSE表示用汇总颜色，TRUE表示用原来的颜色，默认是FALSE
	BOOL DeleteColumn(int nCol);
	BOOL DeleteColumn(short uID);
	BOOL m_bOnlySumItem;
	BOOL CollectItem(ParamSort* pSort,CTableCtrl* pCtrl,UINT uSumtipID, BOOL bSign = TRUE);
	BOOL CollectItem(ParamSort* pSort,CTableCtrl* pCtrl,LPCSTR lpszSumTip, BOOL bSign = TRUE);
	void ClearSumItem();
	void MultiSort(struct ParamSort *pSort);
	void SetItemHeight(int Height);
	virtual ~CTableCtrl();

	// Generated message map functions
protected:
	virtual void BeforeDeleteAllItems();
	virtual DWORD GetDataID(char* pBuffer, long lLength, char* pMask = NULL);
	void MoveTo(int cx, int cy);	

	void OwnerDrawItem(CDC* pDC, LPCRECT lpRect, int nItem, double fXRate = 1.0, double fYRate = 1.0);

	int DataToString(int nCol, double fData, TCHAR* pBuffer, int nLen);
	double  StringToData(int nCol, const TCHAR* pszText) const;
	//{{AFX_MSG(CTableCtrl)
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnColumnclick(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnDestroy();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	//}}AFX_MSG
	afx_msg LRESULT OnSetImageList(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnSetTextColor(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnSetTextBkColor(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnSetBkColor(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnSetFont(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnCellEditKillFocus(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
protected:
	static LPCTSTR MakeShortString(CDC* pDC, LPCTSTR lpszLong, int nColumnLen, int nOffset);
	int GetDefaultColumnWidth(int nCol, int cx, const TCHAR* pszColName = NULL);
	void InitColumn(LVCOLUMN* plvc, TableColumn* pcol, int ncol, BOOL bIsAdd = FALSE);
	void InitControlWnd();
	virtual void InitColumn(){}

	virtual COLORREF GetRowTextColor(int nRow) { return m_clrText; }

	BOOL InvalidateCell(int cx, int cy, BOOL bShow = TRUE);
	void ControlToCell(int cx, int cy, BOOL bHide = TRUE);
	void CellToControl(int cx, int cy, BOOL bShow = TRUE);

	void AddNewItem();
protected:
	int				m_nItemHeight;
	TableColumn*	m_pColumn;
	int				m_nColumn;

	CPoint	m_ptCurpos;
	int m_cxStateImageOffset;

// Implementation - list view colors
	COLORREF m_clrText;
	COLORREF m_clrTextBk;
	COLORREF m_clrBkgnd;
	COLORREF m_clrSepColor;

	BOOL m_bSepItem;
	BOOL m_bModified;

	BOOL m_bSupportDelKey;				//是否支持del键删除记录
	BOOL m_bWithGrid;					//是否显示带有横格子(通常结合m_bSepItem效果好)
	BOOL m_bDefaultWidth;				//是否宽度至少显示列名称
	int  m_nDefalutCol;					//移动行时，缺省的焦点列
};

/////////////////////////////////////////////////////////////////////////////
#endif // !defined(AFX_TABLECTRL_H__0E9B4462_FD85_11D2_8EB3_0CE104C10000__INCLUDED_)
