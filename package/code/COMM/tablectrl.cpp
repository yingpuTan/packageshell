// TableCtrl.cpp : implementation file
//

#include "stdafx.h"
#include "TableCtrl.h"
#include "afxpriv.h"

#include "tools.h"

#include <share.h>
#include <io.h>
#include <windowsx.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#undef GlobalAllocPtr
#undef GlobalFreePtr
#define GlobalAllocPtr DebugGlobalAllocPtr
#define GlobalFreePtr  DebugGlobalFreePtr

#define WM_CELLEDIT_KILLFOCUS	WM_USER + 444

/////////////////////////////////////////////////////////////////////////////
// CTableCtrlCellCombo
IMPLEMENT_DYNCREATE(CTableCtrlCellCombo, CComboBox)

CTableCtrlCellCombo::CTableCtrlCellCombo()
{
}

CTableCtrlCellCombo::~CTableCtrlCellCombo()
{
}

BEGIN_MESSAGE_MAP(CTableCtrlCellCombo, CComboBox)
	//{{AFX_MSG_MAP(CTableCtrlCellCombo)
	ON_WM_KILLFOCUS()
	ON_WM_KEYDOWN()
	ON_CONTROL_REFLECT(CBN_SELCHANGE, OnSelchange)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTableCtrlCellCombo message handlers
BOOL CTableCtrlCellCombo::PreCreateWindow(CREATESTRUCT& cs) 
{
	// TODO: Add your specialized code here and/or call the base class
	//cs.style &= ~WS_TABSTOP;
	cs.style |= CBS_AUTOHSCROLL | CBS_DROPDOWNLIST | CBS_HASSTRINGS | CBS_DROPDOWN | WS_TABSTOP | WS_VSCROLL;
	return CComboBox::PreCreateWindow(cs);
}

void CTableCtrlCellCombo::OnKillFocus(CWnd* pNewWnd) 
{
	CComboBox::OnKillFocus(pNewWnd);
	if(pNewWnd == NULL)
	{
		return;
	}
	CWnd* pParent = GetParent();
	if(pParent != NULL && pParent->m_hWnd != pNewWnd->m_hWnd)
	{
		pParent->SendMessage(WM_KILLFOCUS, (WPARAM)pNewWnd->m_hWnd, 0);
	}
}

void CTableCtrlCellCombo::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// TODO: Add your message handler code here and/or call default
	if (nChar != VK_UP && nChar != VK_DOWN && nChar != VK_LEFT && nChar != VK_RIGHT && nChar != VK_F6
		&& nChar != VK_RETURN && nChar != VK_TAB && nChar != VK_DELETE && nChar != VK_INSERT)
	{
		CComboBox::OnKeyDown(nChar, nRepCnt, nFlags);
	}
	else
	{		
		CWnd* parent = GetParent();
		if(parent != NULL)
		{
			parent->SendMessage(WM_KEYDOWN, (WPARAM)nChar, MAKELONG(nRepCnt, nFlags));
		}	
	}
}

BOOL CTableCtrlCellCombo::PreTranslateMessage(MSG* pMsg)
{
	if((pMsg->message == WM_KEYDOWN) &&
		(pMsg->wParam == VK_ESCAPE || pMsg->wParam == VK_RETURN || pMsg->wParam == VK_TAB))
	{
		OnKeyDown(pMsg->wParam, LOWORD(pMsg->lParam), HIWORD(pMsg->lParam));
		return TRUE;
	}
	return CComboBox::PreTranslateMessage(pMsg);
}

void CTableCtrlCellCombo::OnSelchange() 
{
	// TODO: Add your control notification handler code here
	OnKeyDown(VK_F6, 1, 0);
}
/////////////////////////////////////////////////////////////////////////////
// CTableCtrlCellEdit
IMPLEMENT_DYNCREATE(CTableCtrlCellEdit, CEdit)

CTableCtrlCellEdit::CTableCtrlCellEdit()
{
	m_dwStyle = 0;
}

CTableCtrlCellEdit::~CTableCtrlCellEdit()
{
}

BOOL CTableCtrlCellEdit::IsValidInput(UINT nChar)
{
	BOOL bRet = FALSE;
	if(m_dwStyle & TC_NUMBER)
	{
		if((nChar >= '0' && nChar <= '9') || nChar == '.' || nChar == VK_BACK || nChar == '.' 
			 || nChar == VK_RETURN 
			 || nChar == VK_TAB
			 || nChar == VK_DELETE || ((nChar >= VK_LEFT && nChar <= VK_DOWN)))
		{
			bRet = TRUE;
		}
	}
	else
	{
		bRet = TRUE;
	}
	return bRet;
}

void CTableCtrlCellEdit::SetEditExStyle(DWORD dwStyle)
{
	if(m_dwStyle == dwStyle)
	{
		return;
	}
	m_dwStyle = dwStyle;
	if(m_dwStyle & TC_EDIT)
	{
		SetReadOnly(FALSE);
	}
	else
	{
		SetReadOnly(TRUE);
	}
}

BEGIN_MESSAGE_MAP(CTableCtrlCellEdit, CEdit)
	//{{AFX_MSG_MAP(CTableCtrlCellEdit)
	ON_WM_CHAR()
	ON_WM_KEYDOWN()
	ON_WM_KILLFOCUS()
	ON_WM_LBUTTONDBLCLK()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTableCtrlCellEdit message handlers

BOOL CTableCtrlCellEdit::PreCreateWindow(CREATESTRUCT& cs) 
{
	// TODO: Add your specialized code here and/or call the base class
	cs.style |= ES_AUTOHSCROLL | WS_TABSTOP;
	//cs.style &= ~WS_VSCROLL;
	
	return CEdit::PreCreateWindow(cs);
}

BOOL CTableCtrlCellEdit::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	if((pMsg->message == WM_KEYDOWN) &&
		(pMsg->wParam == VK_ESCAPE || pMsg->wParam == VK_RETURN || pMsg->wParam == VK_TAB))
	{
		OnKeyDown(pMsg->wParam, LOWORD(pMsg->lParam), HIWORD(pMsg->lParam));
		return TRUE;
	}
	return CEdit::PreTranslateMessage(pMsg);
}

void CTableCtrlCellEdit::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if(IsValidInput(nChar))
	{
		CEdit::OnChar(nChar,nRepCnt,nFlags);
	}
}

void CTableCtrlCellEdit::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// TODO: Add your message handler code here and/or call default
	if(!IsValidInput(nChar))
	{
		return;
	}
	
	if (nChar != VK_UP && nChar != VK_DOWN && nChar != VK_ESCAPE
		&& nChar != VK_RETURN && nChar != VK_TAB)
	{
		CPoint oldpos = GetCaretPos();
		CString strOldText;
		GetWindowText(strOldText);
		CEdit::OnKeyDown(nChar,nRepCnt,nFlags);
		CPoint newpos = GetCaretPos();
		CString strNewText;
		GetWindowText(strNewText);
		if (oldpos != newpos || strNewText != strOldText)
		{
			return;
		}
	}
	
	if(m_dwStyle & TC_TS_SHOWMEMO)
	{
		if(nChar == VK_ESCAPE)
		{
			nChar = VK_RETURN;
		}
		if(nChar != VK_RETURN)
		{
			CEdit::OnKeyDown(nChar,nRepCnt,nFlags);
			return;
		}
	}

	CWnd* parent = GetParent();
	if(parent != NULL)
	{
		parent->SendMessage(WM_KEYDOWN, (WPARAM)nChar, MAKELONG(nRepCnt, nFlags));
	}
}


void CTableCtrlCellEdit::SetWindowText(LPCTSTR lpszString)
{
	if(lpszString == NULL)
	{
		return;
	}
	CString strNumber = lpszString;
	if(m_dwStyle & TC_NUMBER)
	{
		strNumber.Empty();
		TCHAR* str = (TCHAR*)lpszString;
		while(*str != '\0' && !(*str & 0x80))
		{
			if(_istdigit(*str) || *str == '.' || *str == '-')
			{
				strNumber += *str;
			}
			str++;
		}
	}
	::SetWindowText(m_hWnd, strNumber);
}
void CTableCtrlCellEdit::OnKillFocus(CWnd* pNewWnd) 
{
	CEdit::OnKillFocus(pNewWnd);
	if(pNewWnd == NULL)
	{
		return;
	}
	CWnd* pParent = GetParent();
	if(pParent != NULL && pParent->m_hWnd != pNewWnd->m_hWnd && ::IsWindow(pParent->m_hWnd))
	{
		pParent->SendMessage(WM_CELLEDIT_KILLFOCUS, (WPARAM)pNewWnd->m_hWnd, 0);
	}
}

void CTableCtrlCellEdit::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	if(m_dwStyle & TC_MEMO)
	{
		CWnd* parent = GetParent();
		if(parent != NULL)
		{
			parent->SendMessage(WM_KEYDOWN, (WPARAM)VK_RETURN, MAKELONG(1, nFlags));
		}
	}
	CEdit::OnLButtonDblClk(nFlags, point);
}

int CTableCtrlCellEdit::GetWindowText(LPTSTR lpszStringBuf, int nMaxCount) const
{
	int nRet = ::GetWindowText(m_hWnd, lpszStringBuf, nMaxCount);
	if(nRet > 0 && (m_dwStyle & TC_NUMBER) && (m_dwStyle & TC_SPACE))
	{
		InsertNumberSpace(lpszStringBuf);
	}
	return nRet;
}

void CTableCtrlCellEdit::GetWindowText(CString& rString) const
{
	TCHAR szText[256];
	GetWindowText(szText, 255);
	rString = szText;
}

static int DI(int n, double f)
{
	//return (int)(n * f + 0.5);
	return (int)(n * f + 0.5);
}
/////////////////////////////////////////////////////////////////////////////
// CTableCtrl

CTableCtrl::CTableCtrl()
{
	m_pColumn = NULL;
	m_nColumn = 0;
	m_nItemHeight = 0;

	m_ptCurpos.x = -1;
	m_ptCurpos.y = -1;

	m_cxStateImageOffset = 0;

	m_clrText = ::GetSysColor(COLOR_WINDOWTEXT);
	m_clrTextBk = ::GetSysColor(COLOR_WINDOW);
	m_clrBkgnd = ::GetSysColor(COLOR_WINDOW);

	m_bModified = FALSE;
	m_bOnlySumItem = FALSE;
	m_bKeepColor   = FALSE;

	m_clrSepColor = RGB(222, 247, 255);
	m_bSepItem = FALSE;
	m_bSupportDelKey = TRUE;
	m_bWithGrid = TRUE;
	m_bDefaultWidth = TRUE;
	m_nDefalutCol = 0;
}

CTableCtrl::~CTableCtrl()
{
	if(m_pColumn != NULL)
	{
		for(int i = 0; i < m_nColumn; i++)
		{
			if(m_pColumn[i].m_pWnd != NULL)
			{
				delete m_pColumn[i].m_pWnd;
				m_pColumn[i].m_pWnd = NULL;
			}
		}
		delete[] m_pColumn;
	}
}

BEGIN_MESSAGE_MAP(CTableCtrl, CListCtrl)
	//{{AFX_MSG_MAP(CTableCtrl)
	ON_WM_KEYDOWN()
	ON_WM_CREATE()
	ON_WM_SETFOCUS()
	ON_WM_ERASEBKGND()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_LBUTTONDOWN()
	ON_WM_RBUTTONDOWN()
	ON_NOTIFY_REFLECT(LVN_COLUMNCLICK, OnColumnclick)
	ON_WM_KILLFOCUS()
	ON_WM_DESTROY()
	ON_WM_DRAWITEM()
	ON_WM_MEASUREITEM_REFLECT()
	//}}AFX_MSG_MAP

	ON_MESSAGE(LVM_SETIMAGELIST, OnSetImageList)
	ON_MESSAGE(LVM_SETTEXTCOLOR, OnSetTextColor)
	ON_MESSAGE(LVM_SETTEXTBKCOLOR, OnSetTextBkColor)
	ON_MESSAGE(LVM_SETBKCOLOR, OnSetBkColor)
	ON_MESSAGE(WM_SETFONT, OnSetFont)
	ON_MESSAGE(WM_CELLEDIT_KILLFOCUS, OnCellEditKillFocus)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTableCtrl message handlers
LRESULT CTableCtrl::OnCellEditKillFocus(WPARAM wParam, LPARAM lParam)
{
/*	这样做会造成外部程序取不到当前选中的列 yhm 2003.08.09
//	AfxMessageBox("got it");
	CPoint ptOld = m_ptCurpos;
	m_ptCurpos.x = -1;

	if((ptOld.x >= 0) && (ptOld.y >= 0))
		ControlToCell(ptOld.x, ptOld.y);
*/
	if((m_ptCurpos.x >= 0) && (m_ptCurpos.y >= 0))
	{
		ControlToCell(m_ptCurpos.x, m_ptCurpos.y, FALSE);
	}
	if(wParam != 0)
	{
		CWnd* pWnd = CWnd::FromHandle((HWND)wParam);
		OnKillFocus(pWnd);
	}
	return 0;
}


BOOL CTableCtrl::PreCreateWindow(CREATESTRUCT& cs) 
{
	// TODO: Add your specialized code here and/or call the base class
	cs.style &= ~LVS_TYPEMASK;
	cs.style |= LVS_REPORT | LVS_OWNERDRAWFIXED | LVS_SINGLESEL;//| LVS_SHOWSELALWAYS;
	return CListCtrl::PreCreateWindow(cs);
}

BOOL CTableCtrl::PreTranslateMessage(MSG* pMsg) 
{
	// TODO: Add your specialized code here and/or call the base class
	return CListCtrl::PreTranslateMessage(pMsg);
}

void CTableCtrl::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	// TODO: Add your message handler code here and/or call default
	CPoint ptNew = m_ptCurpos;
	switch(nChar)
	{
		case VK_UP:
		{
			ptNew.y--;
			if(ptNew.y < 0)
			{
				ptNew.y = GetItemCount() - 1;
			}
			break;
		}
		case VK_DOWN:
		{
			ptNew.y++;
			int n = GetItemCount();
			if(ptNew.y >= n)
			{
				ptNew.y = 0;
			}
			break;
		}
		case VK_LEFT:
		{
			CHeaderCtrl* pHeader = GetHeaderCtrl();
			HDITEM hdi;
			hdi.mask = HDI_ORDER;
			pHeader->GetItem(ptNew.x, &hdi);
			int nOrder = hdi.iOrder - 1;
			if(nOrder < 0)
			{
				nOrder = m_nColumn - 1;
			}
			ptNew.x = pHeader->OrderToIndex(nOrder);
			break;
		}
		case VK_TAB:
		case VK_RIGHT:
		{
			CHeaderCtrl* pHeader = GetHeaderCtrl();
			HDITEM hdi;
			hdi.mask = HDI_ORDER;
			pHeader->GetItem(ptNew.x, &hdi);
			int nOrder = hdi.iOrder + 1;
			if(nOrder >= m_nColumn)
			{
				nOrder = 0;
			}
			ptNew.x = pHeader->OrderToIndex(nOrder);
			break;
		}
		case VK_HOME:
		{
			ptNew.x = 0;
			break;
		}
		case VK_END:
		{
			ptNew.x = m_nColumn - 1;
			break;
		}
		case VK_RETURN:
		{
			if(ptNew.x >= 0 && ptNew.x < m_nColumn && 
				 (m_pColumn[ptNew.x].m_dwStyle & TC_MEMO))
			{
				CTableCtrlCellEdit* pEdit = (CTableCtrlCellEdit*)m_pColumn[ptNew.x].m_pWnd;
				if(pEdit != NULL)
				{
					DWORD dwStyle = pEdit->GetEditExStyle();
					dwStyle ^= TC_TS_SHOWMEMO;
					pEdit->SetEditExStyle(dwStyle);
					Invalidate();
				}
				break;
			}

			ControlToCell(ptNew.x, ptNew.y, FALSE);
			NMLISTVIEW nm;
			memset(&nm, 0, sizeof(NMLISTVIEW));
			nm.iSubItem = ptNew.x;
			ptNew.x++;
			if(ptNew.x >= m_nColumn)
			{
				ptNew.x = 0;
				nm.iSubItem = -1;
			}
			CWnd* pParent = GetParent();
			if(pParent != NULL)
			{
				nm.hdr.hwndFrom = m_hWnd;
				nm.hdr.idFrom   = GetDlgCtrlID();
				nm.hdr.code     = LVN_INSERTITEM;
				nm.iItem        = ptNew.y;
				nm.lParam       = LVE_CHECK;
				int n = GetItemCount();
				DWORD dwExStyle = GetExtendedStyle();
				if(ptNew.y == (n - 1) && (dwExStyle & LVS_EX_AUTOADD) && nm.iSubItem == -1)
				{
					nm.lParam |= LVE_INSERT;
				}
				else
				{
					ptNew.y++;
				}
				LRESULT lRet = pParent->SendMessage(WM_NOTIFY, nm.hdr.idFrom, (LPARAM)&nm);
				if(lRet >= 0)
				{
					ptNew.x = (int)HIWORD(lRet);
					ptNew.y = (int)LOWORD(lRet);
				}
			}
			break;
		}
		case VK_DELETE:
		{
			if(m_bSupportDelKey)
			{
				DeleteItem(ptNew.y);
			}
			else
			{
				CListCtrl::OnKeyDown(nChar, nRepCnt, nFlags);
			}
			return;
		}
		case VK_INSERT:
		{
			AddNewItem();
			return;
		}
		case VK_F6:
		{
			ControlToCell(ptNew.x, ptNew.y, FALSE);
			CWnd* pParent = GetParent();
			if(pParent != NULL)
			{
				NMLVODSTATECHANGE nm;
				memset(&nm, 0, sizeof(nm));
				nm.hdr.hwndFrom = m_hWnd;
				nm.hdr.idFrom   = GetDlgCtrlID();
				nm.hdr.code     = LVN_ODSTATECHANGED;
				nm.iFrom        = ptNew.y;			//nIndex of current cusor
				nm.iTo          = -ptNew.x;			//nSubIndex of current cusor
				nm.uNewState    = LVIS_SELECTED;
				nm.uOldState    = LVIS_SELECTED;
			
				pParent->SendMessage(WM_NOTIFY, nm.hdr.idFrom, (LPARAM)&nm);
			}
			return;
		}
		default:
		{
			CListCtrl::OnKeyDown(nChar, nRepCnt, nFlags);
			return;
		}
	}
	MoveTo(ptNew.x, ptNew.y);
}

BOOL CTableCtrl::DeleteItem(int nItem)
{
	if(m_ptCurpos.y == nItem)
	{
		SetCurSel(-2);
	}
	else if(m_ptCurpos.y > nItem)
	{
		m_ptCurpos.y--;
	}
	if(CListCtrl::DeleteItem(nItem))
	{
		//do not need to send the notification, for the base class will do this job
		return TRUE;
	}
	return FALSE;
}

BOOL CTableCtrl::OnEraseBkgnd(CDC* pDC)
{
	if(DrawBack(pDC))
		return TRUE;
	return CListCtrl::OnEraseBkgnd(pDC);
}

void CTableCtrl::OnLButtonDown(UINT nFlags, CPoint point) 
{
	// TODO: Add your message handler code here and/or call default
	CListCtrl::OnLButtonDown(nFlags, point);
	LVHITTESTINFO lvInfo;
	memset(&lvInfo, 0, sizeof(LVHITTESTINFO));
	lvInfo.pt.x = point.x;
	lvInfo.pt.y = point.y;

	CWnd* pParent = GetParent();
	SubItemHitTest(&lvInfo);
	if(lvInfo.iItem >= 0)
	{
		if(lvInfo.iSubItem == 0)
		{
			CRect rcIcon, rcBounds;
			GetSubItemRect(lvInfo.iItem, lvInfo.iSubItem, LVIR_ICON, rcIcon);
			GetSubItemRect(lvInfo.iItem, lvInfo.iSubItem, LVIR_BOUNDS, rcBounds);
			rcBounds.right = rcIcon.left;
			if(rcBounds.PtInRect(point))
			{
				BOOL bCheck = GetCheck(lvInfo.iItem);
				SetCheck(lvInfo.iItem, !bCheck);

				NMLISTVIEW nm;
				memset(&nm, 0, sizeof(NMLISTVIEW));
				nm.hdr.hwndFrom = m_hWnd;
				nm.hdr.idFrom	= GetDlgCtrlID();
				nm.hdr.code 	= LVN_ODSTATECHANGED;
				nm.iItem		= lvInfo.iItem;
				nm.iSubItem 	= -1;
				nm.lParam		= LVE_CHECK_CHANGE;
				LRESULT lRet = pParent->SendMessage(WM_NOTIFY, nm.hdr.idFrom, (LPARAM)&nm);				
				return;
			}
		}
		MoveTo(lvInfo.iSubItem, lvInfo.iItem);
	}
	else
	{
		AddNewItem();
	}
//	 CListCtrl::OnLButtonDown(nFlags, point);
}

void CTableCtrl::OnRButtonDown(UINT nFlags, CPoint point)
{
	CListCtrl::OnRButtonDown(nFlags, point);

	LVHITTESTINFO lvInfo;
	memset(&lvInfo, 0, sizeof(LVHITTESTINFO));
	lvInfo.pt.x = point.x;
	lvInfo.pt.y = point.y;
	
	SubItemHitTest(&lvInfo);
	if(lvInfo.iItem >= 0)
	{
		MoveTo(lvInfo.iSubItem, lvInfo.iItem);
	}
}

void CTableCtrl::AddNewItem()
{
	CWnd* pParent = GetParent();
	if(pParent != NULL)
	{
		NMLISTVIEW nm;
		memset(&nm, 0, sizeof(NMLISTVIEW));
		nm.hdr.hwndFrom = m_hWnd;
		nm.hdr.idFrom	= GetDlgCtrlID();
		nm.hdr.code 	= LVN_INSERTITEM;
		nm.iItem		= m_ptCurpos.y;
		nm.iSubItem 	= -1;
		nm.lParam		= LVE_CHECK;
		DWORD dwExStyle = GetExtendedStyle();
		if(dwExStyle & LVS_EX_AUTOADD)
		{
			nm.lParam |= LVE_INSERT;
		}
		LRESULT lRet = pParent->SendMessage(WM_NOTIFY, nm.hdr.idFrom, (LPARAM)&nm);
		if(lRet >= 0)
		{
			nm.iSubItem = (int)HIWORD(lRet);
			nm.iItem    = (int)LOWORD(lRet);
			MoveTo(nm.iSubItem, nm.iItem);
			if(!(dwExStyle & LVS_EX_AUTOADD) && (nm.iSubItem == 0))
			{
				MoveTo(m_nDefalutCol, nm.iItem);
			}
		}
	}
}

void CTableCtrl::OnSize(UINT nType, int cx, int cy) 
{
	CListCtrl::OnSize(nType, cx, cy);
/*
	if(nType == SIZE_RESTORED && m_pColumn != NULL && m_nColumn > 0)
	{
		int nWidth = 0, nUsed = 0;
		int nCol = -1;
		int nColWidth =0;
		if(m_pColumn[0].m_dwStyle & TC_WD_STRETCH)
		{
			nCol = 0;
		}
		else if(m_pColumn[m_nColumn - 1].m_dwStyle & TC_WD_STRETCH)
		{
			nCol = m_nColumn - 1;
		}
		for(int i = 0; i < m_nColumn; i++)
		{
			nWidth = GetDefaultColumnWidth(i, cx);
			if(i == nCol)
			{
				nColWidth = nWidth;
			}
			nUsed += nWidth;
			//SetColumnWidth(i, nWidth);
		}
		nWidth = max(cx - nUsed, nColWidth);
		if(nWidth > 0 && nCol >= 0)
		{
			SetColumnWidth(nCol, nWidth);
		}
	}
*/
}

LRESULT CTableCtrl::OnSetImageList(WPARAM wParam, LPARAM lParam)
{
	// if we're running Windows 4, there's no need to offset the
	// item text location

	OSVERSIONINFO info;
	info.dwOSVersionInfoSize = sizeof(info);
	VERIFY(::GetVersionEx(&info));

	if( (int) wParam == LVSIL_STATE && info.dwMajorVersion < 4)
	{
		int cx, cy;

		if(::ImageList_GetIconSize((HIMAGELIST)lParam, &cx, &cy))
			m_cxStateImageOffset = cx;
		else
			m_cxStateImageOffset = 0;
	}

	return Default();
}

LRESULT CTableCtrl::OnSetTextColor(WPARAM wParam, LPARAM lParam)
{
	m_clrText = (COLORREF)lParam;
	return Default();
}

LRESULT CTableCtrl::OnSetTextBkColor(WPARAM wParam, LPARAM lParam)
{
	m_clrTextBk = (COLORREF)lParam;
	return Default();
}

LRESULT CTableCtrl::OnSetBkColor(WPARAM wParam, LPARAM lParam)
{
	m_clrBkgnd = (COLORREF)lParam;
	return Default();
}

#define OFFSET_FIRST    2
#define OFFSET_OTHER    6

void CTableCtrl::MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct) 
{
	// TODO: Add your message handler code here and/or call default
	CFont* pFont = GetFont();
	CClientDC dc(this);
	CFont* pOldFont = NULL;
	if(pFont != NULL)
	{
		pOldFont = dc.SelectObject(pFont);	
	}	
	TEXTMETRIC tm;
	dc.GetTextMetrics(&tm);	
	if(pOldFont != NULL)
	{
		dc.SelectObject(pOldFont);
	}	
	lpMeasureItemStruct->itemHeight = tm.tmHeight + tm.tmExternalLeading;
	if(m_nItemHeight > (int)lpMeasureItemStruct->itemHeight)
		lpMeasureItemStruct->itemHeight = m_nItemHeight;
}

void CTableCtrl::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	//注意：CTableCtrl::GetItemText()内的ControlToCell()内的InvalidateCell()可能会导致WM_PAINT消息()
	//因此在DrawItem()、OwnerDrawItem()和GetRowTextColor()时注意必须使用基类的GetWindowText()
	static int nItem = 0;
	CDC* pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
	OwnerDrawItem(pDC, &lpDrawItemStruct->rcItem, lpDrawItemStruct->itemID);
}

static const char szDefaultMemo[] = "更多更多...";
void CTableCtrl::OwnerDrawItem(CDC* pDC, LPCRECT lpRect, int nItem, double fXRate, double fYRate)
{
	CImageList* pImageList;
	UINT uiFlags = ILD_TRANSPARENT;
	CRect rcItem(lpRect);
	BOOL bFocus = (GetFocus() == this);
	COLORREF clrText = GetRowTextColor(nItem);
	COLORREF clrTextSave = pDC->SetTextColor(clrText);
	COLORREF clrBkSave = pDC->SetBkColor(m_clrTextBk);
	COLORREF clrImage = m_clrBkgnd;
	static TCHAR szBuff[MAX_PATH];
	LPCTSTR pszText;

	if(fXRate <= 0)
	{
		fXRate = 1.0;
	}
	if(fYRate <= 0)
	{
		fYRate = 1.0;
	}
	CPen pen(PS_SOLID, DI(1, fXRate), RGB(128, 128, 128));
	CPen* pOldPen = pDC->SelectObject(&pen);

// get item data
	LV_ITEM lvi;
	memset(&lvi, 0, sizeof(lvi));
	lvi.mask = LVIF_TEXT | LVIF_IMAGE | LVIF_STATE;
	lvi.iItem = nItem;
	lvi.iSubItem = 0;
	lvi.pszText = szBuff;
	lvi.cchTextMax = sizeof(szBuff);
	lvi.stateMask = 0xFFFF;		// get all state flags
	GetItem(&lvi);

	BOOL bSelected = FALSE;
	CRect rcLabel;
	if(!pDC->IsPrinting())
	{
		bSelected = (bFocus || (GetStyle() & LVS_SHOWSELALWAYS)) && (lvi.state & LVIS_SELECTED);

		CRect rcAllLabels;
		GetItemRect(nItem, rcAllLabels, LVIR_BOUNDS);

		GetItemRect(nItem, rcLabel, LVIR_LABEL);

		rcAllLabels.left = rcLabel.left;
		pDC->FillRect(rcAllLabels, &CBrush(m_clrTextBk));

		// set color and mask for the icon

		if (lvi.state & LVIS_CUT)
		{
			clrImage = m_clrBkgnd;
			uiFlags |= ILD_BLEND50;
		}
		else if (bSelected)
		{
			clrImage = ::GetSysColor(COLOR_HIGHLIGHT);
			uiFlags |= ILD_BLEND50;
		}

		// draw state icon

		UINT nStateImageMask = lvi.state & LVIS_STATEIMAGEMASK;
		if (nStateImageMask)
		{
			int nImage = (nStateImageMask>>12) - 1;
			pImageList = GetImageList(LVSIL_STATE);
			if (pImageList)
			{
				pImageList->Draw(pDC, nImage, CPoint(rcAllLabels.left - 18, rcAllLabels.top), ILD_TRANSPARENT);
			}
		}

		// draw normal and overlay icon

		CRect rcIcon;
		GetItemRect(nItem, rcIcon, LVIR_ICON);
		pImageList = GetImageList(LVSIL_SMALL);
		if (pImageList)
		{
			UINT nOvlImageMask=lvi.state & LVIS_OVERLAYMASK;
			if (rcItem.left<rcItem.right-1)
			{
				ImageList_DrawEx(pImageList->m_hImageList, lvi.iImage,
							pDC->m_hDC,rcIcon.left,rcIcon.top, 16, 16,
							m_clrBkgnd, clrImage, uiFlags | nOvlImageMask);
			}
		}
		// draw item label
		GetItemRect(nItem, rcItem, LVIR_LABEL);
		rcItem.right -= m_cxStateImageOffset;
	}
	else
	{
		pDC->FillRect(rcItem, &CBrush(m_clrTextBk));
		CRect rect;
		GetItemRect(nItem, rect, LVIR_LABEL);
		rcItem.right = rcItem.left + DI(rect.right, fXRate);
	}

	if(m_pColumn[0].m_dwStyle & TC_MEMO)
	{
		strcpy(szBuff, szDefaultMemo);
	}
	pszText = MakeShortString(pDC, szBuff, rcItem.right - rcItem.left, 
		        DI(2*OFFSET_FIRST, fXRate));

	rcLabel = rcItem;
	rcLabel.left  += DI(OFFSET_FIRST, fXRate);
	rcLabel.right -= DI(OFFSET_FIRST, fXRate);

	DWORD dwExStyle = GetExtendedStyle( );

	if(bSelected && (m_ptCurpos.x == 0 || (dwExStyle & LVS_EX_SELECTALL)))
	{
		clrTextSave = pDC->SetTextColor(::GetSysColor(COLOR_HIGHLIGHTTEXT));
		clrBkSave   = pDC->SetBkColor(::GetSysColor(COLOR_HIGHLIGHT));
		
		pDC->FillRect(rcItem, &CBrush(::GetSysColor(COLOR_HIGHLIGHT)));
	}
	else
	{
		clrTextSave = pDC->SetTextColor(clrText);
		clrBkSave   = pDC->SetBkColor(m_clrTextBk);

		if(m_bSepItem)
		{
			if(nItem % 2 == 0)
				pDC->FillRect(rcItem, &CBrush(m_clrTextBk));
			else
				pDC->FillRect(rcItem, &CBrush(m_clrSepColor));
		}
		else
			pDC->FillRect(rcItem, &CBrush(m_clrTextBk));

	}
	
	pDC->DrawText(pszText,-1,rcLabel,DT_LEFT | DT_SINGLELINE | DT_NOPREFIX | DT_NOCLIP | DT_VCENTER);
	
	if(m_bWithGrid)
	{
		pDC->MoveTo(rcItem.left - DI(2, fXRate),  rcItem.bottom - DI(1, fYRate));
		pDC->LineTo(rcItem.right,   rcItem.bottom - DI(1, fYRate));
		pDC->MoveTo(rcItem.right - DI(1, fXRate), rcItem.top - DI(1, fYRate));
		pDC->LineTo(rcItem.right - DI(1, fXRate), rcItem.bottom - DI(1, fYRate));
	}
	else
	{
		pDC->MoveTo(rcItem.right - DI(1, fXRate), rcItem.top);
		pDC->LineTo(rcItem.right - DI(1, fXRate), rcItem.bottom);
	}
	
	pDC->SetTextColor(clrTextSave);
	pDC->SetBkColor(clrBkSave);

	// draw labels for extra columns
	LV_COLUMN lvc;
	lvc.mask = LVCF_FMT | LVCF_WIDTH;
				   
	int nOffset = DI(OFFSET_OTHER, fXRate);
	for(int nColumn = 1; GetColumn(nColumn, &lvc); nColumn++)
	{		
		if((m_pColumn[nColumn].m_dwStyle & TC_HIDE) && nColumn >= m_nColumn -1)
			continue;

		if(!pDC->IsPrinting())
			GetSubItemRect(nItem, nColumn, LVIR_LABEL, rcItem);
		else
		{
			rcItem.left = rcItem.right;
			rcItem.right += DI(lvc.cx, fXRate);
		}
		
		if(bSelected && (m_ptCurpos.x == nColumn || (dwExStyle & LVS_EX_SELECTALL)))
		{
			clrTextSave = pDC->SetTextColor(::GetSysColor(COLOR_HIGHLIGHTTEXT));
			clrBkSave   = pDC->SetBkColor(::GetSysColor(COLOR_HIGHLIGHT));
			
			pDC->FillRect(rcItem, &CBrush(::GetSysColor(COLOR_HIGHLIGHT)));
		}
		else
		{
			clrTextSave = pDC->SetTextColor(clrText);
			clrBkSave   = pDC->SetBkColor(m_clrTextBk);
			
			if(m_bSepItem)
			{
				if(nItem % 2 == 0)
					pDC->FillRect(rcItem, &CBrush(m_clrTextBk));
				else
					pDC->FillRect(rcItem, &CBrush(m_clrSepColor));
			}
			else
				pDC->FillRect(rcItem, &CBrush(m_clrTextBk));
		}
		int nRetLen = CListCtrl::GetItemText(nItem, nColumn, szBuff, sizeof(szBuff));
		if (nRetLen > 0)
		{
			if(m_pColumn[nColumn].m_dwStyle & TC_MEMO)
			{
				strcpy(szBuff, szDefaultMemo);
			}
			pszText = MakeShortString(pDC, szBuff, rcItem.right - rcItem.left, 
				           DI(2*OFFSET_OTHER, fXRate));

			UINT nJustify = DT_LEFT;
			if(pszText == szBuff)
			{
				switch(lvc.fmt & LVCFMT_JUSTIFYMASK)
				{
					case LVCFMT_RIGHT:
						nJustify = DT_RIGHT;
						break;
					case LVCFMT_CENTER:
						nJustify = DT_CENTER;
						break;
					default:
						break;
				}
			}

			rcLabel = rcItem;
			rcLabel.left  += nOffset;
			rcLabel.right -= nOffset;

			pDC->DrawText(pszText, -1, rcLabel,
						nJustify | DT_SINGLELINE | DT_NOPREFIX | DT_NOCLIP | DT_VCENTER);
		}
		
		if(m_bWithGrid)
		{
			pDC->MoveTo(rcItem.left,  rcItem.bottom - DI(1, fYRate));
			pDC->LineTo(rcItem.right, rcItem.bottom - DI(1, fYRate));
			pDC->MoveTo(rcItem.right - DI(1, fXRate), rcItem.top);
			pDC->LineTo(rcItem.right - DI(1, fXRate), rcItem.bottom - DI(1, fXRate));
		}
		else
		{
			pDC->MoveTo(rcItem.right - DI(1, fXRate), rcItem.top);
			pDC->LineTo(rcItem.right - DI(1, fXRate), rcItem.bottom);
		}
		
		pDC->SetTextColor(clrTextSave);
		pDC->SetBkColor(clrBkSave);
	}
	pDC->SelectObject(pOldPen);
}

int CTableCtrl::GetDefaultColumnWidth(int nCol, int cx, const TCHAR* pszColName/* = NULL*/)
{
	if(m_pColumn == NULL || m_nColumn <= 0 || nCol >= m_nColumn || cx <= 0)
	{
		return 0;
	}
	int nWidth = 0;
	if(m_pColumn[nCol].m_dwStyle & TC_WD_SCALE)
	{
		nWidth = cx * (int)(m_pColumn[nCol].m_dwStyle & 0xFFF) / 100;
	}
	else if(m_pColumn[nCol].m_dwStyle & TC_WD_AVERAGE)
	{
		nWidth = cx / m_nColumn;
	}
	else if(m_pColumn[nCol].m_dwStyle & TC_WD_FIXED)
	{
		nWidth = (int)(m_pColumn[nCol].m_dwStyle & 0xFFF);
	}
	int nChar = m_pColumn[nCol].m_cInteger + (m_pColumn[nCol].m_cDecimal == 0 ? 0 : (m_pColumn[nCol].m_cDecimal + 1));
	if(nCol == 0 && (GetExtendedStyle() &LVS_EX_CHECKBOXES))
	{
		nChar += 2;
	}
	CString strText(_T('X'), nChar);
	
	TCHAR szText[256];
	if(pszColName == NULL || pszColName[0] == _T('\0'))
	{
		LV_COLUMN lvc;
		lvc.mask = LVCF_TEXT;
		lvc.pszText = szText;
		lvc.cchTextMax = sizeof(szText);
		if(GetColumn(nCol, &lvc))
		{
			pszColName = lvc.pszText;
		}
	}
	if(pszColName != NULL && pszColName[0] != _T('\0'))
	{
		if((int)_tcslen(pszColName) > strText.GetLength())
		{
			strText = pszColName;
		}
	}

	// 2005-12-02, 修改xp下使用xiadan.exe.manifest文件中的风格后，表头显示不全的问题。
	return max(nWidth, GetStringWidth(strText) + 2 * OFFSET_OTHER);
//	return max(nWidth, GetStringWidth(strText) + 4 * OFFSET_OTHER);
}

LPCTSTR CTableCtrl::MakeShortString(CDC* pDC, LPCTSTR lpszLong, int nColumnLen, int nOffset)
{
	static const TCHAR szThreeDots[] = _T("...");

	int nStringLen = lstrlen(lpszLong);

	if(nStringLen == 0 || pDC->IsPrinting() || 
		(pDC->GetTextExtent(lpszLong, nStringLen).cx + nOffset) <= nColumnLen)
	{
		return(lpszLong);
	}

	static TCHAR szShort[MAX_PATH];

	lstrcpy(szShort,lpszLong);
	int nAddLen = pDC->GetTextExtent(szThreeDots,sizeof(szThreeDots)).cx;

	for(int i = nStringLen-1; i > 0; i--)
	{
		szShort[i] = 0;
		if((pDC->GetTextExtent(szShort, i).cx + nOffset + nAddLen)
			<= nColumnLen)
		{
			break;
		}
	}

	lstrcat(szShort, szThreeDots);
	return(szShort);
}

BOOL CTableCtrl::SetItemState(int nItem, UINT nState, UINT nStateMask)
{
	LVITEM lvi;
	lvi.stateMask = nStateMask;
	lvi.state = nState;
	return SetItemState(nItem, &lvi);
}

BOOL CTableCtrl::SetItemState(int nItem, LVITEM* pItem)
{
	if(!::IsWindow(m_hWnd))
	{
		return FALSE;
	}
	CWnd* pParent = GetParent();
	if(pParent != NULL)
	{
		NMLVODSTATECHANGE nm;
		memset(&nm, 0, sizeof(nm));
		nm.hdr.hwndFrom = m_hWnd;
		nm.hdr.idFrom   = GetDlgCtrlID();
		nm.hdr.code     = LVN_ODSTATECHANGED;
		nm.iFrom        = nItem;
		nm.iTo          = 0;
		nm.uNewState    = pItem->state;
		nm.uOldState    = pItem->stateMask;
	
		LRESULT lRet = pParent->SendMessage(WM_NOTIFY, nm.hdr.idFrom, (LPARAM)&nm);
		if(lRet != 0)
		{
			return FALSE;
		}
	}
	return (BOOL) ::SendMessage(m_hWnd, LVM_SETITEMSTATE, nItem, (LPARAM)pItem);
}

void CTableCtrl::MoveTo(int cx, int cy)
{
	if((m_ptCurpos.x == cx) && (m_ptCurpos.y == cy))
	{
		return;
	}
	CPoint ptOld = m_ptCurpos;
	m_ptCurpos.x = -1;
	if((ptOld.x >= 0) && (ptOld.y >= 0))
	{
		ControlToCell(ptOld.x, ptOld.y);
		if(cy != -2 && ptOld.y != cy && !SetItemState(ptOld.y, 0, LVIS_SELECTED))
		{
			cx = ptOld.x;
			cy = ptOld.y;
		}
	}
	// Scroll Client
	m_ptCurpos.x = cx;
	m_ptCurpos.y = cy;
	if((cx >= 0) && (cy >= 0))
	{
		if(ptOld.y != cy && !SetItemState(cy, LVIS_SELECTED, LVIS_SELECTED))
		//if(!SetItemState(cy, LVIS_SELECTED, LVIS_SELECTED))
		{
			cx = ptOld.x;
			cy = ptOld.y;
			m_ptCurpos = ptOld;
		}
		CellToControl(cx, cy);
	}
}

void CTableCtrl::InitControlWnd()
{
	for(int i = 0;i < m_nColumn;i++)
	{
		if(m_pColumn[i].m_pWnd == NULL)
		{
			if(m_pColumn[i].m_dwStyle & TC_COMBO)
			{
				CTableCtrlCellCombo* pCombo = new CTableCtrlCellCombo;
				if(!pCombo->Create(WS_CHILD | WS_VISIBLE, CRect(0,0,0,200), this, -1))
				{
					delete pCombo;
					pCombo = NULL;
				}
				m_pColumn[i].m_pWnd = pCombo;
			}
			else if(m_pColumn[i].m_dwStyle & TC_EDIT)
			{
				CTableCtrlCellEdit* pEdit = new CTableCtrlCellEdit;
				if(!pEdit->Create(WS_CHILD | WS_VISIBLE | WS_BORDER, 
					               CRect(0,0,0,0), this, -1))
				{
					delete pEdit;
					pEdit = NULL;
				}
				pEdit->SetLimitText(m_pColumn[i].m_cInteger);
				m_pColumn[i].m_pWnd = pEdit;
			}
			else if(m_pColumn[i].m_dwStyle & TC_MEMO)
			{
				CTableCtrlCellEdit* pEdit = new CTableCtrlCellEdit;
				if(!pEdit->Create(WS_CHILD | WS_VISIBLE | WS_BORDER | ES_MULTILINE | ES_AUTOVSCROLL | WS_HSCROLL | WS_VSCROLL, 
					               CRect(0,0,0,0), this, -1))
				{
					delete pEdit;
					pEdit = NULL;
				}
				m_pColumn[i].m_pWnd = pEdit;
			}
		}
		if(m_pColumn[i].m_pWnd != NULL)
		{
			CFont* pFont = GetFont();
			if(pFont != NULL)
			{
				m_pColumn[i].m_pWnd->SetFont(pFont, FALSE);
			}
			m_pColumn[i].m_pWnd->EnableWindow(TRUE);
			m_pColumn[i].m_pWnd->ShowWindow(SW_HIDE);
		}
	}
	return;
}

int CTableCtrl::OnCreate(LPCREATESTRUCT lpCreateStruct) 
{
	if (CListCtrl::OnCreate(lpCreateStruct) == -1)
		return -1;
	InitColumn();
	return 0;
}

BOOL CTableCtrl::SubclassDlgItem(UINT nID, CWnd* pParent)
{
	if(!CListCtrl::SubclassDlgItem(nID, pParent))
	{
		return FALSE;
	}
	DWORD dwStyle = ::GetWindowLong(m_hWnd, GWL_STYLE);
	dwStyle &= ~LVS_TYPEMASK;
	dwStyle |= LVS_REPORT | LVS_OWNERDRAWFIXED | LVS_SHOWSELALWAYS;
	::SetWindowLong(m_hWnd, GWL_STYLE, dwStyle);

	InitColumn();
	return TRUE;
}

void CTableCtrl::InitColumn(LVCOLUMN* plvc, TableColumn* pcol, int ncol, BOOL bIsAdd)
{
	if(plvc == NULL || pcol == NULL || ncol <= 0)
	{
		return;
	}

	if(!bIsAdd && (m_pColumn != NULL || m_nColumn > 0))
		return;
	
	int* pIndex = new int[ncol];
	if(pIndex == NULL)
		return;

	int  nCount = 0;
	if(!bIsAdd)
	{
		nCount = ncol;
		for(int i = 0;i < ncol; i++)
			pIndex[i] = i;

		m_pColumn = new TableColumn[ncol];
//		m_nColumn = ncol;
		memcpy(m_pColumn, pcol, sizeof(TableColumn) * ncol);
	}
	else
	{		
		for(int i = 0; i < ncol; i++)
		{
			BOOL bExsist = FALSE;
			for(int j = 0; j < m_nColumn; j++)
			{
				if(m_pColumn[j].m_nID == pcol[i].m_nID)
				{
					bExsist = TRUE;
					break;
				}
			}
			if(!bExsist)
				pIndex[nCount++] = i;
		}
		if(nCount > 0)
		{
			TableColumn* pTemp = new TableColumn[m_nColumn + nCount];
			if(pTemp == NULL)
				return;

			memcpy(pTemp, m_pColumn, sizeof(TableColumn) * m_nColumn);
			memcpy(pTemp + sizeof(TableColumn) * m_nColumn, pcol, sizeof(TableColumn) * nCount);

			delete []m_pColumn;
			m_pColumn = pTemp;
		}
	}

	m_nColumn += nCount;
	CRect rect;
	GetClientRect(&rect);
	int cx = abs(rect.right - rect.left);
	int nWidth = 0, nUsed = 0;

//	for(int i = 0; i < ncol; i++)
	for(int i = m_nColumn - nCount; i < m_nColumn; i++)
	{
		plvc[pIndex[i]].iSubItem = i;
		plvc[pIndex[i]].mask = LVCF_FMT | LVCF_WIDTH | LVCF_TEXT | LVCF_SUBITEM;
		if(pcol[pIndex[i]].m_dwStyle & TC_HIDE)
		{
			plvc[pIndex[i]].cx = 0;
			pcol[pIndex[i]].m_dwStyle |= TC_WD_FIXED;
		}
		else if(m_bDefaultWidth)
			plvc[pIndex[i]].cx = GetDefaultColumnWidth(i, cx, plvc[pIndex[i]].pszText);
		
		nUsed += plvc[pIndex[i]].cx;		

		InsertColumn(i, &plvc[pIndex[i]]);			
	}

//	m_nColumn += nCount;
/*	if(pcol[0].m_dwStyle & TC_WD_STRETCH)
	{
		nWidth = max(cx - nUsed, plvc[0].cx);
		SetColumnWidth(0, nWidth);
	}
	else if(pcol[ncol - 1].m_dwStyle & TC_WD_STRETCH)
	{
		nWidth = max(cx - nUsed, plvc[ncol - 1].cx);
		SetColumnWidth(ncol - 1, nWidth);
	}
*/
	InitControlWnd();
	delete [] pIndex;
}

int CTableCtrl::InsertItem( int nItem, LPCTSTR lpszItem )
{
	
	return CListCtrl::InsertItem(nItem, lpszItem);
}

int CTableCtrl::InsertItem(int nItem, long lData)
{
	return InsertItem(nItem, (double)lData);
}


CString CTableCtrl::GetItemText( int nItem, int nSubItem)
{
	if(m_ptCurpos.x == nSubItem && m_ptCurpos.y == nItem && nSubItem >= 0 && nSubItem < m_nColumn)
	{
		if(m_pColumn[nSubItem].m_pWnd != NULL && m_pColumn[nSubItem].m_pWnd->IsWindowVisible())
		{
			ControlToCell(nSubItem, nItem, FALSE);
		}
	}
	return CListCtrl::GetItemText(nItem, nSubItem);
}

int CTableCtrl::GetItemText(int nItem, int nSubItem, long* lData)
{
	double dTemp;
	int nRet = GetItemText(nItem, nSubItem, &dTemp);
	*lData = (long)dTemp;
	return nRet;
}

BOOL CTableCtrl::SetItemText( int nItem, int nSubItem, const TCHAR* lpszText)
{
	int nlen = strlen(lpszText);
	if(nItem < 0 || nSubItem < 0)
		return FALSE;
	BOOL bRet = CListCtrl::SetItemText(nItem, nSubItem, lpszText);

	if(bRet && m_pColumn[nSubItem].m_pWnd != NULL && m_pColumn[nSubItem].m_pWnd->IsWindowVisible())
	{
		m_pColumn[nSubItem].m_pWnd->SetWindowText(lpszText);
	}
	return bRet;
}

BOOL CTableCtrl::SetItemText(int nItem, int nSubItem, long lData)
{
	return SetItemText(nItem, nSubItem, (double)lData);
}

int CTableCtrl::DataToString(int nCol, double fData, TCHAR* pBuffer, int nLen)
{
	if(m_pColumn == NULL || m_nColumn <= 0 || nCol >= m_nColumn)
	{
		return -1;
	}
	CString strFormat;
	strFormat.Format(_T("%d.%dlf"), m_pColumn[nCol].m_cInteger, m_pColumn[nCol].m_cDecimal);
	if(m_pColumn[nCol].m_dwStyle & TC_FILLZERO)
	{
		strFormat = "0" + strFormat;
	}
	strFormat = "%" + strFormat;
	if(m_pColumn[nCol].m_nScale != 0)
	{
		fData /= m_pColumn[nCol].m_nScale;
	}
	TCHAR szItem[256];
	_stprintf(szItem, strFormat, fData);
	AllTrim(szItem);
	if(m_pColumn[nCol].m_dwStyle & TC_SPACE)
	{
		InsertNumberSpace(szItem);
	}
	strcpyn(pBuffer, nLen, szItem);
	return _tcslen(szItem);
}

double CTableCtrl::StringToData(int nCol, const TCHAR* pszText) const
{
	if(m_pColumn == NULL || m_nColumn <= 0 || nCol >= m_nColumn || nCol < 0 || pszText == NULL ||
		       !(m_pColumn[nCol].m_dwStyle & TC_NUMBER))
	{
		return 0.0;
	}
	CString strNumber;
	TCHAR* str = (TCHAR*)pszText;
	while(*str != '\0' && !(*str & 0x80))
	{
		if(_istdigit(*str) || *str == '.' || *str == '-')
		{
			strNumber += *str;
		}
		str++;
	}
	TCHAR* pTemp = NULL;
	double fData = _tcstod(strNumber, &pTemp);
	if(m_pColumn[nCol].m_nScale != 0)
	{
		fData *= m_pColumn[nCol].m_nScale;
	}
	return fData;
}

int CTableCtrl::InsertItem(int nItem, double fData)
{
	TCHAR szItem[256];
	if(DataToString(0, fData, szItem, 255) <= 0)
	{
		return -1;
	}
	LV_ITEM lvi;
	memset(&lvi, 0, sizeof(lvi));
	lvi.mask = LVIF_TEXT;
	lvi.pszText = szItem;
	lvi.iItem = nItem;
	lvi.iSubItem = 0;
	return CListCtrl::InsertItem(&lvi);
}

int CTableCtrl::GetItemText(int nItem, int nSubItem, double* fData)
{
	CString strText = GetItemText(nItem, nSubItem);

	*fData = StringToData(nSubItem, strText);
	return TRUE;
}

BOOL CTableCtrl::SetItemText(int nItem, int nSubItem, double fData)
{
	TCHAR szItem[256];
	if(DataToString(nSubItem, fData, szItem, 255) <= 0)
	{
		return FALSE;
	}
	return SetItemText(nItem, nSubItem, szItem);
}

LRESULT CTableCtrl::OnSetFont(WPARAM wParam, LPARAM lParam)
{
	for(int i = 0;i < m_nColumn;i++)
	{
		if(m_pColumn[i].m_pWnd != NULL)
		{
			::SendMessage(m_pColumn[i].m_pWnd->m_hWnd, WM_SETFONT, wParam, lParam);
		}
	}
	return 0;
}

void CTableCtrl::OnSetFocus(CWnd* pOldWnd) 
{
	CListCtrl::OnSetFocus(pOldWnd);
	
	// TODO: Add your message handler code here
	if(pOldWnd != NULL && m_ptCurpos.x >= 0 && m_ptCurpos.x < m_nColumn &&
		m_pColumn[m_ptCurpos.x].m_pWnd != NULL &&
		pOldWnd->m_hWnd == m_pColumn[m_ptCurpos.x].m_pWnd->m_hWnd)
	{
		CRect rect;
		GetSubItemRect(m_ptCurpos.y, m_ptCurpos.x, LVIR_LABEL, rect);
		InvalidateRect(&rect);
	}
}

void CTableCtrl::BeforeDeleteAllItems()
{
	SetCurSel(-1);
	SetModify(FALSE);
}

BOOL CTableCtrl::DeleteAllItems()
{	
	BeforeDeleteAllItems();
	BOOL bRet = CListCtrl::DeleteAllItems();

	return bRet;
}

DWORD CTableCtrl::GetColumnStyle(int nCol)
{
	if(m_pColumn == NULL || nCol < 0 || nCol >= m_nColumn)
	{
		return 0;
	}
	return m_pColumn[nCol].m_dwStyle;
}

DWORD CTableCtrl::GetColumnStyle(short nID)
{
	return GetColumnStyle(FindColumn(nID));
}

int CTableCtrl::AddComboColString(const TCHAR* pszText, int nCol)
{
	if(m_pColumn == NULL || nCol < 0 || nCol >= m_nColumn || !(m_pColumn[nCol].m_dwStyle & TC_COMBO))
	{
		return 0;
	}
	CTableCtrlCellCombo* pWnd = (CTableCtrlCellCombo*)m_pColumn[nCol].m_pWnd;
	if(pWnd != NULL || pWnd->IsKindOf(RUNTIME_CLASS(CTableCtrlCellCombo)))
	{
		return pWnd->AddString(pszText);
	}
	return 0;
}

int CTableCtrl::AddComboColString(const TCHAR* pszText, short nID)
{
	return AddComboColString(pszText, FindColumn(nID));
}

int CTableCtrl::AddComboColString(CStringArray* payText, int nCol)
{
	if(m_pColumn == NULL || nCol < 0 || nCol >= m_nColumn || !(m_pColumn[nCol].m_dwStyle & TC_COMBO))
	{
		return 0;
	}
	CTableCtrlCellCombo* pWnd = (CTableCtrlCellCombo*)m_pColumn[nCol].m_pWnd;
	if(pWnd != NULL || pWnd->IsKindOf(RUNTIME_CLASS(CTableCtrlCellCombo)))
	{
		for(int i = 0; i < payText->GetSize(); i++)
		{
			pWnd->AddString((*payText)[i]);
		}
	}
	return 0;
}

int CTableCtrl::AddComboColString(CStringArray* payText, short nID)
{
	return AddComboColString(payText, FindColumn(nID));
}

int CTableCtrl::CleanComboColString(short nID)
{
	return CleanComboColString(FindColumn(nID));
}

int CTableCtrl::CleanComboColString(int nCol)
{
	if(m_pColumn == NULL || nCol < 0 || nCol >= m_nColumn || !(m_pColumn[nCol].m_dwStyle & TC_COMBO))
	{
		return 0;
	}
	CTableCtrlCellCombo* pWnd = (CTableCtrlCellCombo*)m_pColumn[nCol].m_pWnd;
	if(pWnd != NULL || pWnd->IsKindOf(RUNTIME_CLASS(CTableCtrlCellCombo)))
	{
		pWnd->ResetContent();
	}
	return 0;
}
BOOL CTableCtrl::IsComboColEmpty(int nCol)
{
	if(m_pColumn == NULL || nCol < 0 || nCol >= m_nColumn || !(m_pColumn[nCol].m_dwStyle & TC_COMBO))
	{
		return TRUE;
	}
	CTableCtrlCellCombo* pWnd = (CTableCtrlCellCombo*)m_pColumn[nCol].m_pWnd;
	if(pWnd != NULL || pWnd->IsKindOf(RUNTIME_CLASS(CTableCtrlCellCombo)))
	{
		return pWnd->GetCount() > 0 ? FALSE : TRUE;
	}
	return TRUE;
}

BOOL CTableCtrl::IsComboColEmpty(short nID)
{
	return IsComboColEmpty(FindColumn(nID));
}

void CTableCtrl::EmptyComboCol(int nCol)
{
	if(m_pColumn == NULL || nCol < 0 || nCol >= m_nColumn || !(m_pColumn[nCol].m_dwStyle & TC_COMBO))
	{
		return;
	}
	CTableCtrlCellCombo* pWnd = (CTableCtrlCellCombo*)m_pColumn[nCol].m_pWnd;
	if(pWnd != NULL || pWnd->IsKindOf(RUNTIME_CLASS(CTableCtrlCellCombo)))
	{
		pWnd->ResetContent();
	}
}

void CTableCtrl::EmptyComboCol(short nID)
{
	EmptyComboCol(FindColumn(nID));
}

void CTableCtrl::SetComboText(int nCol, const TCHAR* pszText)
{
	if(m_pColumn == NULL || nCol < 0 || nCol >= m_nColumn || !(m_pColumn[nCol].m_dwStyle & TC_COMBO))
	{
		return;
	}
	CTableCtrlCellCombo* pWnd = (CTableCtrlCellCombo*)m_pColumn[nCol].m_pWnd;
	if(pWnd != NULL || pWnd->IsKindOf(RUNTIME_CLASS(CTableCtrlCellCombo)))
	{
		pWnd->SetWindowText(pszText);
		int nIndex = pWnd->FindString(-1, pszText);
		if(nIndex >= 0 )
		{
			pWnd->SetCurSel(nIndex);
		}
	}
	
}

int CTableCtrl::FindItemEx(const TCHAR* pszData, int nCol,int nBegin)
{
	if(pszData == NULL || m_pColumn == NULL || nCol < 0 || nCol >= m_nColumn)
	{
		return -1;
	}
	int i = GetCurSel();
	if(i >= 0 && nBegin == -1)
	{
		CString strText = GetItemText(i, nCol);
		if(strText == pszData)
		{
			return i;
		}
	}

	nBegin = nBegin >= 0 ? nBegin : 0;
	int nCount = GetItemCount();
	for(i = nBegin; i < nCount; i++)
	{
		CString strText = GetItemText(i, nCol);
		if(strText == pszData)
		{
			return i;
		}
	}
	return -1;
}

int CTableCtrl::FindItemEx(const TCHAR* pszData, short nID,int nBegin)
{
	return FindItemEx(pszData, FindColumn(nID), nBegin);
}

int CTableCtrl::FindItemEx(DWORD dwSign, int nBegin /* = -1 */)
{
	int dwData = 0;
	int nPos = -1;

	if(nBegin == -1)
		nBegin = 0;

	int nCount = GetItemCount();
	for(int i = nBegin; i <nCount; i++)
	{
		if(GetItemData(i) == dwSign)
		{
			nPos = i;
			break;
		}
	}

	return nPos;
}

void CTableCtrl::OnPaint() 
{
	if(m_ptCurpos.y < 0 || m_ptCurpos.x < 0 || m_ptCurpos.x >= m_nColumn || 
		m_pColumn[m_ptCurpos.x].m_pWnd == NULL)
	{
		CListCtrl::OnPaint();
		return;
	}
	
	CRect rcItem, rcClient;
	GetSubItemRect(m_ptCurpos.y, m_ptCurpos.x, LVIR_LABEL, rcItem);
	m_pColumn[m_ptCurpos.x].m_pWnd->GetWindowRect(&rcClient);
	ScreenToClient(&rcClient);
	BOOL bMemo = FALSE;
	if((m_pColumn[m_ptCurpos.x].m_dwStyle & TC_MEMO) &&
		m_pColumn[m_ptCurpos.x].m_pWnd->IsWindowVisible())
	{
		CTableCtrlCellEdit* pEdit = (CTableCtrlCellEdit*)m_pColumn[m_ptCurpos.x].m_pWnd;
		DWORD dwStyle = pEdit->GetEditExStyle();
		if(dwStyle & TC_TS_SHOWMEMO)
		{
			GetWindowRect(&rcItem);
			ScreenToClient(&rcItem);
			bMemo = TRUE;
		}
	}
	//if(rcItem != rcClient)
	if(rcItem.left != rcClient.left || rcItem.top != rcClient.top || 
		rcItem.Width() != rcClient.Width())
	{
		//m_pColumn[m_ptCurpos.x].m_pWnd->MoveWindow(rcItem.left, rcItem.top, 
		//									rcItem.Width(), rcItem.Height(), FALSE);
		m_pColumn[m_ptCurpos.x].m_pWnd->SetWindowPos(NULL, rcItem.left, rcItem.top, 
											rcItem.Width(), rcItem.Height(), 
											//SWP_NOZORDER | SWP_SHOWWINDOW);
											SWP_NOZORDER | SWP_HIDEWINDOW);
		CHeaderCtrl* pHeader = GetHeaderCtrl();
		int nHeadHeight = 0;
		if(pHeader != NULL)
		{
			pHeader->GetClientRect(&rcClient);
			nHeadHeight = rcClient.bottom;
			if(bMemo)
			{
				pHeader->EnableWindow(FALSE);
				EnableScrollBar(SB_BOTH, ESB_DISABLE_BOTH);
			}
			else
			{
				pHeader->EnableWindow(TRUE);
				EnableScrollBar(SB_BOTH, ESB_ENABLE_BOTH);
			}
		}
		GetClientRect(&rcClient);
		rcClient.top = nHeadHeight;
		BOOL bHide = (rcItem.left < rcClient.left)  || (rcItem.right > rcClient.right) ||
						 (rcItem.bottom > rcClient.bottom) || (rcItem.top < rcClient.top);
		if(bHide && !bMemo)
		{
			m_pColumn[m_ptCurpos.x].m_pWnd->ShowWindow(SW_HIDE);
		}
		else if(!m_pColumn[m_ptCurpos.x].m_pWnd->IsWindowVisible())
		{
			m_pColumn[m_ptCurpos.x].m_pWnd->ShowWindow(SW_SHOW);
			m_pColumn[m_ptCurpos.x].m_pWnd->SetFocus();
		}
		InvalidateRect(&rcItem);
	}
	else if(!m_pColumn[m_ptCurpos.x].m_pWnd->IsWindowVisible())
	{
		m_pColumn[m_ptCurpos.x].m_pWnd->ShowWindow(SW_SHOW);
		m_pColumn[m_ptCurpos.x].m_pWnd->SetFocus();
	}
	CListCtrl::OnPaint();
}

BOOL CTableCtrl::InvalidateCell(int cx, int cy, BOOL bShow/* = TRUE*/)
{
	if(cx < 0 || cx >= m_nColumn)
	{
		return FALSE;
	}
	CRect rcItem;
	GetSubItemRect(cy, cx, LVIR_LABEL, rcItem);
	CRect rcClient;
	if(cx == 0)
	{
		GetSubItemRect(cy, cx, LVIR_BOUNDS, rcClient);
		rcItem.left = rcClient.left;
	}
	if(!bShow)
	{
		InvalidateRect(rcItem, FALSE);
		return TRUE;
	}
	
	GetClientRect(&rcClient);
	CSize sz(0, 0);
	if(rcItem.right > rcClient.right)
	{
		sz.cx = rcItem.right - rcClient.right;
	}
	else if(rcItem.left < rcClient.left)
	{
		sz.cx = rcItem.left - rcClient.left;
	}
	if(sz.cx != 0)
	{
		Scroll(sz);
	}
	else
	{
		InvalidateRect(rcItem, FALSE);
	}		
	EnsureVisible(cy, FALSE);
	return TRUE;
}

void CTableCtrl::CellToControl(int cx, int cy, BOOL bShow/* = TRUE*/)
{
	if(InvalidateCell(cx, cy, bShow) && (m_pColumn[cx].m_pWnd != NULL))
	{
		if(m_pColumn[cx].m_dwStyle & TC_COMBO)
		{
			CTableCtrlCellCombo* pWnd = (CTableCtrlCellCombo*)m_pColumn[cx].m_pWnd;
			if(pWnd->IsKindOf(RUNTIME_CLASS(CTableCtrlCellCombo)))
			{
				CString strText = CListCtrl::GetItemText(cy, cx);
				pWnd->SelectString(-1, strText);
				if(bShow)
				{
					pWnd->SetFocus();
				}
			}
		}
		else if((m_pColumn[cx].m_dwStyle & TC_EDIT) || (m_pColumn[cx].m_dwStyle & TC_MEMO))
		{
			CTableCtrlCellEdit* pWnd = (CTableCtrlCellEdit*)m_pColumn[cx].m_pWnd;
			if(pWnd->IsKindOf(RUNTIME_CLASS(CTableCtrlCellEdit)))
			{
				CString strText = CListCtrl::GetItemText(cy, cx);
				pWnd->SetEditExStyle(m_pColumn[cx].m_dwStyle);
				if(m_pColumn[cx].m_dwStyle & TC_EDIT)
				{
					pWnd->SetWindowText(strText);
					pWnd->SetSel(0, -1);
				}
				else
				{
					pWnd->SetWindowText("");
					if(!strText.IsEmpty())
					{
						FILE* fp = _fsopen(strText, "rb", _SH_DENYNO);
						if(fp != NULL)
						{
							long lLength = filelength(fileno(fp));
							if(lLength > 0)
							{
								char* pBuffer = (char*)GlobalAllocPtr(GHND, lLength + 1);
								if(pBuffer != NULL)
								{
									fread(pBuffer, 1, lLength, fp);
									pWnd->SetWindowText(pBuffer);
									GlobalFreePtr(pBuffer);
								}
							}
							fclose(fp);
							remove(strText);
						}
					}
				}
				if(bShow)
				{
					//pWnd->SetFocus();
				}
			}
		}
	}
	else
	{
		SetFocus();
	}
}

void CTableCtrl::ControlToCell(int cx, int cy, BOOL bHide/* = TRUE*/)
{
	if(InvalidateCell(cx, cy, FALSE) && (m_pColumn[cx].m_pWnd != NULL))
	{
		CString strOldText = CListCtrl::GetItemText(cy, cx);
		CString strText;
		BOOL bValidText = FALSE;
		if(m_pColumn[cx].m_dwStyle & TC_COMBO)
		{
			CTableCtrlCellCombo* pWnd = (CTableCtrlCellCombo*)m_pColumn[cx].m_pWnd;
			if(pWnd->IsKindOf(RUNTIME_CLASS(CTableCtrlCellCombo)))
			{
				int nSel = pWnd->GetCurSel();
				if(nSel >= 0)
				{
					pWnd->GetLBText(nSel,strText);
					bValidText = TRUE;
				}
			}
		}
		else if(m_pColumn[cx].m_dwStyle & TC_EDIT)
		{
			CTableCtrlCellEdit* pWnd = (CTableCtrlCellEdit*)m_pColumn[cx].m_pWnd;
			if(pWnd->IsKindOf(RUNTIME_CLASS(CTableCtrlCellEdit)))
			{
				if(IsWindow(pWnd->m_hWnd) && pWnd->GetModify())
				{
					pWnd->GetWindowText(strText);
					pWnd->SetModify(FALSE);
					bValidText = TRUE;					
				}
			}
		}

		if(bValidText && strText != strOldText)
		{
			CListCtrl::SetItemText(cy, cx, strText);
			m_bModified = TRUE;
			SetModify(cy, cx, TRUE);
		
			CWnd* pParent = GetParent();

			NMLISTVIEW nm;
			memset(&nm, 0, sizeof(NMLISTVIEW));

			nm.hdr.hwndFrom = m_hWnd;
			nm.hdr.idFrom   = GetDlgCtrlID();
			nm.hdr.code     = LVN_INSERTITEM;
			nm.iItem        = cy;
			nm.iSubItem		= cx;
			nm.lParam       = LVE_CHECK;
			LRESULT lRet = pParent->SendMessage(WM_NOTIFY, nm.hdr.idFrom, (LPARAM)&nm);
		}
		if(bHide)
		{
			m_pColumn[cx].m_pWnd->ShowWindow(SW_HIDE);
		}
	}
}

int CTableCtrl::FindColumn(short nID) const
{
	if(m_pColumn != NULL && m_nColumn > 0)
	{
		for(int i = 0; i < m_nColumn; i++)
		{
			if(m_pColumn[i].m_nID == nID)
			{
				return i;
			}
		}
	}

	return -1;
}

void CTableCtrl::SetItemHeight(int Height)
{
	m_nItemHeight = Height;
}

int CALLBACK CompareFunc(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	ParamSort* pParam = (ParamSort*)lParamSort;
	 
	if(pParam == NULL || pParam->m_pCtrl == NULL)
	{
		return 0;
	}
	int nIndex1 = -1, nIndex2 = -1;
	LVFINDINFO lvFind;
	memset(&lvFind, 0, sizeof(LVFINDINFO));
	lvFind.flags  = LVFI_PARAM;
	
	lvFind.lParam = lParam1;	
	nIndex1 = pParam->m_pCtrl->FindItem(&lvFind);

	lvFind.lParam = lParam2;	
	nIndex2 = pParam->m_pCtrl->FindItem(&lvFind);

	int nRet = 0;
	int nCount = pParam->m_nColCount;
	CString str1, str2;
	for(int i = 0; i < nCount; i++)
	{
		if((pParam->m_pCtrl->GetItemData(nIndex1) == LVS_SUM_ITEM ||
		   pParam->m_pCtrl->GetItemData(nIndex2) == LVS_SUM_ITEM)&&
		   pParam->m_pCtrl->m_bOnlySumItem == FALSE)
		{
			return 0;
		}
		str1 = pParam->m_pCtrl->GetItemText(nIndex1,pParam->m_pColumn[i]);
		str2 = pParam->m_pCtrl->GetItemText(nIndex2,pParam->m_pColumn[i]);
		str1.TrimLeft();
		str1.TrimRight();
		str2.TrimLeft();
		str2.TrimRight();
		
		if(pParam->m_pCtrl->GetColumnStyle(pParam->m_pColumn[i]) & TC_NUMBER)
		{
			str1.Remove(',');
			str2.Remove(',');
			double d1 = atof(str1);
			double d2 = atof(str2);
			nRet = d1 == d2 ? 0 : (d1 < d2 ? 1 : -1);
			if(nRet != 0)
				break;
			else
				continue;
		}

		nRet = str1 == str2 ? 0 : (str1 < str2 ? 1 : -1);
		if(nRet != 0 )
			break;
		
	}

	if(!(pParam->m_dwStyle & TC_TS_DESCENDING))
	{
		nRet = -nRet;
	}
	return nRet;	
}
void CTableCtrl::MultiSort(struct ParamSort *pSort)
{

	if(pSort->m_nColCount <= 0 )
		return;
	
	SetRedraw(FALSE);
	SortItems(CompareFunc, (LPARAM)pSort);
	SetRedraw(TRUE);

}

void CTableCtrl::OnColumnclick(NMHDR* pNMHDR, LRESULT* pResult) 
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	// TODO: Add your control notification handler code here
	SetCurSel(-1);
	if(!m_bOnlySumItem && !m_bKeepColor)
		ClearSumItem();
	if(pNMListView->iSubItem < m_nColumn)
	{
		ParamSort psSort;
		psSort.m_pCtrl     = this;
		psSort.m_nColCount = 1;
		psSort.m_pColumn[0]  = (short)m_pColumn[pNMListView->iSubItem].m_nID;
		psSort.m_bNumber     = 0;
		psSort.m_dwStyle   = m_pColumn[pNMListView->iSubItem].m_dwStyle;
		m_pColumn[pNMListView->iSubItem].m_dwStyle ^= TC_TS_DESCENDING;
		MultiSort(&psSort);
//		SortItems(CompareFunc, (LPARAM)&psSort);
	}		
	*pResult = 0;
}

void CTableCtrl::OnKillFocus(CWnd* pNewWnd) 
{
	CListCtrl::OnKillFocus(pNewWnd);
	// TODO: Add your message handler code here
}

void CTableCtrl::OnDestroy() 
{
	EmptyTable();	
	CListCtrl::OnDestroy();
}

void CTableCtrl::EmptyTable()
{
	DeleteAllItems();
	if(m_pColumn != NULL)
	{
		for(int i = 0; i < m_nColumn; i++)
		{
			if(m_pColumn[i].m_pWnd != NULL)
			{
				delete m_pColumn[i].m_pWnd;
				m_pColumn[i].m_pWnd = NULL;
			}
		}
		delete[] m_pColumn;
		m_nColumn = 0;
		m_pColumn = NULL;
	}
	while(CListCtrl::DeleteColumn(0));
}

extern unsigned long GetMessageAuth(void* pBuffer, long lLength);

DWORD CTableCtrl::GetDataID(char* pBuffer, long lLength, char* pMask/* = NULL*/)
{
	DWORD dwID = 0;
	if(pBuffer == NULL || lLength <= 0)
	{
		return 0;
	}
	char* pTemp = new char[lLength];
	memset(pTemp, 0, lLength);
	for(long i = 0; i < lLength; i++)
	{
		if(pMask == NULL || pMask[i] != '\0')
		{
			pTemp[i] = pBuffer[i];
		}
	}
	dwID = GetMessageAuth(pTemp, lLength);
	delete[] pTemp;
	return dwID;
}

int CTableCtrl::GetCurSel()
{
/*
	POSITION pos = GetFirstSelectedItemPosition();
	int nSel = -1;
	if (pos != NULL)
	{
		nSel = GetNextSelectedItem(pos);
	}
	if(nSel != m_ptCurpos.y)
	{
		nSel = -1;
	}
*/
	return m_ptCurpos.y;
}

int CTableCtrl::SetCurSel(int nIndex)
{
	if(nIndex >= GetItemCount())
	{
		nIndex = -1;
	}
	MoveTo(m_nDefalutCol, nIndex);
	return nIndex;
}

BOOL CTableCtrl::GetItemText(int nItem, short nID, long* lData)
{
	return GetItemText(nItem, FindColumn(nID), lData);
}

BOOL CTableCtrl::GetItemText(int nItem, short nID, double* fData)
{
	return GetItemText(nItem, FindColumn(nID), fData);
}

CString CTableCtrl::GetItemText( int nItem, short nID)
{
	return GetItemText(nItem, FindColumn(nID));
}

BOOL CTableCtrl::SetItemText(int nItem, short nID, long lData)
{
	return SetItemText(nItem, FindColumn(nID), lData);
}

BOOL CTableCtrl::SetItemText(int nItem, short nID, double fData)
{
	return SetItemText(nItem, FindColumn(nID), fData);
}

BOOL CTableCtrl::SetItemText( int nItem, short nID, const TCHAR* lpszText )
{
	return SetItemText(nItem, FindColumn(nID), lpszText);
}

#if defined(_WIN32_WCE)
BOOL CTableCtrl::GetSubItemRect(int iItem, int iSubItem, int nArea, CRect& ref)
{
	ASSERT(::IsWindow(m_hWnd));
	ASSERT(nArea == LVIR_BOUNDS || nArea == LVIR_ICON || nArea == LVIR_LABEL);

	RECT rect;
	rect.top = iSubItem;
	rect.left = nArea;
	BOOL bRet = (BOOL) ::SendMessage(m_hWnd, LVM_GETSUBITEMRECT,
		iItem, (LPARAM) &rect);

	if (bRet)
		ref = rect;
	return bRet;
}

CHeaderCtrl* CTableCtrl::GetHeaderCtrl()
{
	ASSERT(::IsWindow(m_hWnd));

	HWND hWnd = (HWND) ::SendMessage(m_hWnd, LVM_GETHEADER, 0, 0);
	if (hWnd == NULL)
		return NULL;
	else
		return (CHeaderCtrl*) CHeaderCtrl::FromHandle(hWnd);
}

#endif

//return next item need to print. 
//if -1 , end print.
int CTableCtrl::PrintItemTo(CDC* pDC, LPCRECT lpRect, int nBegin, int nEnd)
{
	if(nBegin < 0)
	{
		nBegin = 0;
	}
	int nTotal = GetItemCount();
	if(nEnd == -1 || nEnd > nTotal)
	{
		nEnd = nTotal;
	}
	if(pDC == NULL || nBegin >= nTotal || lpRect == NULL)
	{
		return -1;
	}
	
	double fXRate = 1.0, fYRate = 1.0;
	POINT pt;
	pt.x = 100;
	pt.y = 100;
	
	HDC hDCFrom = ::GetDC(NULL);
	::DPtoLP(hDCFrom, &pt, 1);
	//fXRate = (double)::MulDiv(pt.x, pDC->GetDeviceCaps(LOGPIXELSX), ::GetDeviceCaps(hDCFrom, LOGPIXELSX)) / 100;
	//fYRate = (double)::MulDiv(pt.y, pDC->GetDeviceCaps(LOGPIXELSY), ::GetDeviceCaps(hDCFrom, LOGPIXELSY)) / 100;
	fXRate = (double)pDC->GetDeviceCaps(LOGPIXELSX) / GetDeviceCaps(hDCFrom, LOGPIXELSX);
	fYRate = (double)pDC->GetDeviceCaps(LOGPIXELSY) / GetDeviceCaps(hDCFrom, LOGPIXELSY);
	if(fXRate <= 0)
	{
		fXRate = 1.0;
	}
	if(fYRate <= 0)
	{
		fYRate = 1.0;
	}
	::ReleaseDC(NULL, hDCFrom);
	
	TEXTMETRIC tm;
	pDC->GetTextMetrics(&tm);	
	COLORREF clrBkSave = pDC->SetBkColor(m_clrTextBk);
	
	CRect rect(lpRect);

	rect.DeflateRect(DI(2, fXRate), DI(2, fYRate));
	CBrush brush;
	brush.CreateStockObject(m_clrTextBk);
	
	CBrush* pOldBrush = pDC->SelectObject(&brush);
	pDC->Rectangle(&rect);
	pDC->SelectObject(pOldBrush);
	
	int itemHeight = tm.tmHeight + tm.tmExternalLeading;
	CRect rcItem = rect;
	rcItem.bottom = rcItem.top + itemHeight + DI(6, fXRate);
	
	TCHAR szText[256];
	LV_COLUMN lvc;
	lvc.mask = LVCF_TEXT | LVCF_FMT | LVCF_WIDTH;
	lvc.pszText = szText;
	lvc.cchTextMax = sizeof(szText);
	
	
	COLORREF clrBtnFace    = ::GetSysColor(COLOR_BTNFACE);
	
	brush.DeleteObject();
	brush.CreateSolidBrush(clrBtnFace);
	pOldBrush = pDC->SelectObject(&brush);

	int nOffset = DI(OFFSET_OTHER, fXRate);
	int nRight;

	rcItem.DeflateRect(DI(1, fXRate), DI(1, fYRate));
	for(int nColumn = 0; GetColumn(nColumn, &lvc); nColumn++)
	{
		UINT nJustify = DT_LEFT;
		switch(lvc.fmt & LVCFMT_JUSTIFYMASK)
		{
			case LVCFMT_RIGHT:
				nJustify = DT_RIGHT;
				break;
			case LVCFMT_CENTER:
				nJustify = DT_CENTER;
				break;
		}
		nRight = rcItem.left + DI(lvc.cx, fXRate);
		rcItem.right = nRight;// - DI(2, fXRate);
		
		pDC->Rectangle(&rcItem);
		pDC->PatBlt(rcItem.left, rcItem.top, rcItem.Width() - DI(1, fXRate), DI(1, fYRate), WHITENESS);
		pDC->PatBlt(rcItem.left, rcItem.top, DI(1, fXRate), rcItem.Height() - DI(1, fYRate), WHITENESS);
		rcItem.left  += nOffset;
		rcItem.right -= nOffset;
		pDC->DrawText(szText, -1, rcItem, nJustify | DT_SINGLELINE | DT_NOPREFIX | DT_NOCLIP | DT_VCENTER);
		
		rcItem.left = nRight;
	}
	pDC->SelectObject(pOldBrush);
	pDC->SetBkColor(clrBkSave);
	
	rcItem.left  = rect.left;
	rcItem.right = rect.right;
	rcItem.top   = rcItem.bottom + OFFSET_OTHER;
	rcItem.DeflateRect(DI(1, fXRate), DI(1, fYRate));

	for(int i = nBegin; i < nEnd; i++)
	{
		rcItem.bottom = rcItem.top + itemHeight;
		if(rcItem.bottom > rect.bottom)
		{
			break;
		}
		OwnerDrawItem(pDC, &rcItem, i, fXRate, fYRate);
		rcItem.top = rcItem.bottom;
	}
	return i < nTotal ? i : -1;
}

#define ST_LEFT		0
#define ST_RIGHT	1
#define ST_CENTER	2

static CString FormatColumnString(const TCHAR* pszText, DWORD dwFormat)
{
	WORD wJustify = LOWORD(dwFormat);
	int nColLen = (HIWORD(dwFormat) + 5) / 6;
	if(nColLen <= 0)
	{
		return "  ";
	}
	CString strText(' ', nColLen);
	if(pszText == NULL || pszText[0] == '\0')
	{
		return strText;
	}
	int nTextLen = strlen(pszText);
	if(nTextLen >= nColLen)
	{
		strText = pszText;
		if(wJustify == ST_RIGHT)
		{
			return strText.Right(nColLen);
		}
		return strText.Left(nColLen);
	}
	int nBegin = 0;
	if(wJustify == ST_RIGHT)
	{
		nBegin = nColLen - nTextLen;
	}
	else if(wJustify == ST_CENTER)
	{
		nBegin = (nColLen - nTextLen) / 2;
	}
	for(int i = nBegin, j = 0; j < nTextLen; i++, j++)
	{
		strText.SetAt(i, pszText[j]);
	}
	return strText;
}

BOOL CTableCtrl::SaveItemToFile(FILE* fp, TCHAR* szSep/* = _T("\t")*/)
{
	if(fp == NULL)
	{
		return FALSE;
	}

	TCHAR szText[256];
	LV_COLUMN lvc;
	lvc.mask = LVCF_TEXT | LVCF_FMT | LVCF_WIDTH;
	lvc.pszText = szText;
	lvc.cchTextMax = sizeof(szText);
	
	CString strText;
	CDWordArray ayFormat;
	WORD wJustify;
	for(int nColumn = 0; GetColumn(nColumn, &lvc); nColumn++)
	{
		wJustify = ST_LEFT;
		switch(lvc.fmt & LVCFMT_JUSTIFYMASK)
		{
			case LVCFMT_RIGHT:
				wJustify = ST_RIGHT;
				break;
			case LVCFMT_CENTER:
				wJustify = ST_CENTER;
				break;
		}
		ayFormat.Add(MAKELONG(wJustify, (WORD)lvc.cx));	
		strText += FormatColumnString(szText, ayFormat[nColumn]);
		strText += szSep;
	}
	if(strText.IsEmpty())
	{
		return FALSE;
	}
	strText += _T("\r\n");
	_ftprintf(fp, strText);
	for(int i = 0; i < GetItemCount(); i++)
	{
		strText.Empty();
		for(int j = 0; j < nColumn; j++)
		{
			strText += FormatColumnString(GetItemText(i, j), ayFormat[j]);
			strText += szSep;
		}
		strText += _T("\r\n");
		_ftprintf(fp, strText);
	}
	return TRUE;
}

BOOL CTableCtrl::IsModified(int nItem, int nSubItem)
{
	LV_ITEM lvi;
	memset(&lvi, 0, sizeof(lvi));
	lvi.mask = LVIF_STATE;
	lvi.iItem = nItem;
	lvi.iSubItem = nSubItem;
	lvi.stateMask = LVIS_MODIFIED;		// get all state flags
	if(GetItem(&lvi))
	{
		return lvi.state == LVIS_MODIFIED;
	}
	return FALSE;
}

void CTableCtrl::SetModify(int nItem, int nSubItem, BOOL bModified)
{
	LV_ITEM lvi;
	memset(&lvi, 0, sizeof(lvi));
	lvi.mask = LVIF_STATE;
	lvi.iItem = nItem;
	lvi.iSubItem = nSubItem;
	lvi.stateMask = LVIS_MODIFIED;		// get all state flags
	if(bModified)
	{
		lvi.state = LVIS_MODIFIED;
	}
	SetItem(&lvi);
}

BOOL CTableCtrl::IsModified(int nItem, short nID)
{
	return IsModified(nItem, FindColumn(nID));
}

void CTableCtrl::SetModify(int nItem, short nID, BOOL bModified)
{
	SetModify(nItem, FindColumn(nID), bModified);
}

void CTableCtrl::ClearSumItem()
{
	if(m_bOnlySumItem)
	{
		CListCtrl::DeleteAllItems();
		return;
	}

	int nCount = GetItemCount();
	for(int i = nCount -1; i >= 0; i--)
	{
		DWORD lStatus = LVS_SUM_ITEM;
		DWORD lItem   = GetItemData(i);
		if(lStatus == lItem)
			DeleteItem(i);
	}
}
BOOL CTableCtrl::CollectItem(ParamSort *pSort,CTableCtrl* pCtrl,UINT uSumtipID, BOOL bSign)
{
	CString strTip;
	strTip.LoadString(uSumtipID);
	return CollectItem(pSort,pCtrl,strTip, bSign);
}
BOOL CTableCtrl::CollectItem(ParamSort *pSort,CTableCtrl* pCtrl,LPCSTR lpszSumTip,BOOL bSign)
{
	if(pSort->m_nCollectNumber <= 0 || pSort->m_nCollect <= 0)
		return FALSE;

	if(pSort->m_nCollect > pSort->m_nColCount)
		return FALSE;

	if(pCtrl == NULL || !pCtrl->GetSafeHwnd())
		return FALSE;

	CString *pItemText = NULL;
	pItemText = new CString[pSort->m_nCollect];
	if(pItemText == NULL)
		return FALSE;
	
	double *pCollectData = NULL;
	pCollectData = new double[pSort->m_nCollectNumber];
	if(pCollectData == NULL)
	{
		delete []pItemText;
		return FALSE;
	}

	int n,m;
	for(n = 0; n < pSort->m_nCollect; n++)
		pItemText[n].Empty();
	for(n = 0; n < pSort->m_nCollectNumber; n++)
		pCollectData[n] = 0.0;

	bool bSame = true;
	int i = 0;
	while(i < GetItemCount())
	{
		bSame = true;
		for(int j = 0; j < pSort->m_nCollect; j++)
		{			
			if(pSort->m_pColumn[j] == -1)
				continue;
		
			CString strTemp;
			strTemp = GetItemText(i,pSort->m_pColumn[j]);
			if(pItemText[j].IsEmpty())
			{
				pItemText[j] = strTemp;
			}
			else if(pItemText[j] != strTemp)
			{
				pItemText[j] = strTemp;
				bSame = false;
			}
		}
		
		if(bSame) //前后两列相同，则求和
		{
			double fData;
			for(m = 0; m < pSort->m_nCollectNumber; m++)
			{
				if(pSort->m_pCollectColumn[m] == -1)
					continue;

//				if(GetColumnStyle((int)pSort->m_pCollectColumn[m]) & TC_NUMBER)
				{
					CString strTemp;
					strTemp = GetItemText(i,pSort->m_pCollectColumn[m]);
					strTemp.Remove(',');
					fData = atof(strTemp);
//					GetItemText(i,(int)pSort->m_pCollectColumn[m],&fData);
					pCollectData[m]+=fData;
				}
			}
			if(i == GetItemCount()-1)
			{
				
				i++;
				bSame = false;
			}
		}
		if(!bSame)   //前后两列不同，显示合计数
		{
			BOOL bDisplaySum = FALSE;
			int nIndex;
			if(pCtrl == this)
				nIndex = pCtrl->InsertItem(i,"");
			else
			{			
				int nCC = pCtrl->GetItemCount();
				nIndex = pCtrl->InsertItem(nCC,"");				
				i--;
			}
			pCtrl->SetItemData(nIndex,LVS_SUM_ITEM);
			CString strItemText;
			for(m = 0; m < pSort->m_nCollect; m++)
			{
				if(pSort->m_pColumn[m] == -1)
					continue;
		
				CString strTemp;
				
				if(pCtrl == this)
					strTemp = GetItemText(i-1,pSort->m_pColumn[m]);
				else
					strTemp = GetItemText(i,pSort->m_pColumn[m]);

				pCtrl->SetItemText(nIndex,pSort->m_pColumn[m],strTemp);
				
				if(!(GetColumnStyle(pSort->m_pColumn[m]) & TC_NUMBER) && !bDisplaySum)
				{
					if(pCtrl == this)
						pCtrl->SetItemText(nIndex,pSort->m_pColumn[m],lpszSumTip);
					bDisplaySum = TRUE;
				}
				strItemText += strTemp;
			}
			if(!bSign)
			{
				DWORD dwID = GetDataID(strItemText.GetBuffer(0), strItemText.GetLength(), NULL);
 				pCtrl->SetItemData(nIndex, dwID);			
			}
			for(m = 0; m < pSort->m_nCollectNumber; m++)
			{
				if(pSort->m_pCollectColumn[m] == -1)
					continue;

				pCtrl->SetItemText(nIndex,pSort->m_pCollectColumn[m],pCollectData[m]);
				pCollectData[m] = 0.0;
			}
			
		}

		i++;
	}

	delete []pCollectData;
	delete []pItemText;
	return TRUE;
}

BOOL CTableCtrl::DeleteColumn(short uID)
{
	int nCol = FindColumn(uID);
	return DeleteColumn(nCol);
}

BOOL CTableCtrl::DeleteColumn(int nCol)
{
	if(nCol < 0) return FALSE;

	if(CListCtrl::DeleteColumn(nCol))
	{
		m_nColumn--;
		int nColumn = m_nColumn;
		TableColumn* pTemp = NULL;
		LVCOLUMN*    plvc = NULL;
		pTemp = new TableColumn[m_nColumn];
		if(pTemp == NULL)
			return FALSE;

		plvc = new LVCOLUMN[m_nColumn];
		if(plvc == NULL)
		{
			delete []pTemp;
			return FALSE;
		}

		char* pszText[30];
		int j = 0;
		for(int i = 0; i < m_nColumn; i++)
		{
			pszText[i] = new char[20];
			plvc[i].mask = LVCF_FMT | LVCF_WIDTH | LVCF_TEXT|LVCF_SUBITEM ;
			plvc[i].pszText = pszText[i];
			plvc[i].cchTextMax = 20;
			plvc[i].iSubItem   = i;
			GetColumn(i,&plvc[i]);
			if(j == nCol)
				j++;
			memcpy((void*)&pTemp[i],(void*)&m_pColumn[j],10);
			j++;
		}
		EmptyTable();
		InitColumn(plvc,pTemp,nColumn);
		for(i = 0; i < nColumn; i++)
			delete pszText[i];
		delete []plvc;
		delete []pTemp;
		return TRUE;
	}
	return FALSE;
}

DWORD CTableCtrl::GetColumnID(int nCol)
{
	if(nCol >= 0 && nCol < m_nColumn)
		return m_pColumn[nCol].m_nID;
	return -1;
}

int CTableCtrl::GetColumnCount()
{
	return m_nColumn;
}

void CTableCtrl::SetSupportDelKey(BOOL bSupportDelKey)
{
	m_bSupportDelKey = bSupportDelKey;
}

BOOL CTableCtrl::SetDefalutCol(int nDefaultCol)
{
	if(nDefaultCol < 0 || nDefaultCol > (GetColumnCount() - 1))
		return FALSE;

	m_nDefalutCol = nDefaultCol;

	return TRUE;
}

int CTableCtrl::GetCheckedCount()
{
	DWORD dwStyleEx = GetExStyle();
	ASSERT(dwStyleEx & LVS_EX_CHECKBOXES);

	int nCount = 0;
	for(int i = 0; i < GetItemCount(); i++)
	{
		if(GetCheck(i))
		{
			nCount++;
		}
	}

	return nCount;
}

int CTableCtrl::FindColumn(char* pszCaption)
{
	int nCol = -1;

	CString strCaption = pszCaption;
	CString strText;
	LVCOLUMN col;
	memset(&col, 0, sizeof(col));
	col.mask = LVCF_TEXT;
	col.cchTextMax = 100;
	col.pszText = new char[col.cchTextMax];
	int nColCount = GetColumnCount();
	for(int i = 0; i < nColCount; i++)
	{
		if(GetColumn(i, &col))
		{
			strText = col.pszText;
			if(strCaption.Compare(strText) == 0)
			{
				nCol = i;
				break;
			}
		}
	}
	delete [] col.pszText;

	return nCol;
}

void CTableCtrl::SetSupportSepColor(BOOL bSupport)
{
	m_bSepItem = bSupport;
}
