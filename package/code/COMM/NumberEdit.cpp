// NumberEdit.cpp : implementation file
//

#include "stdafx.h"
#include "NumberEdit.h"
#include "tools.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


/////////////////////////////////////////////////////////////////////////////
// CNumberEdit

CNumberEdit::CNumberEdit()
{
	m_bIsFillZero = FALSE;
	m_bSpace = FALSE;
	m_pSelfWnd = NULL;
}

CNumberEdit::~CNumberEdit()
{
}


BEGIN_MESSAGE_MAP(CNumberEdit, CEdit)
	//{{AFX_MSG_MAP(CNumberEdit)
	ON_WM_SETFOCUS()
	ON_WM_KILLFOCUS()
	ON_WM_CHAR()
	ON_WM_KEYDOWN()
	//}}AFX_MSG_MAP	
	ON_MESSAGE(WM_CHANGEALIGN, OnChangeAlign)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CNumberEdit message handlers

void CNumberEdit::OnSetFocus(CWnd* pOldWnd) 
{
	CEdit::OnSetFocus(pOldWnd);

	DWORD dwWord = GetStyle();

	if(dwWord & ES_READONLY)
		return;

	if((dwWord & 0x3) != ES_LEFT)
		PostMessage(WM_CHANGEALIGN, (WPARAM)WM_SETFOCUS, (LPARAM)pOldWnd);			
}

void CNumberEdit::OnKillFocus(CWnd* pNewWnd) 
{	
	CEdit::OnKillFocus(pNewWnd);
	DWORD dwWord = GetStyle();

	if(dwWord & ES_READONLY)
		return;

	if((dwWord & 0x3) != ES_RIGHT)
		PostMessage(WM_CHANGEALIGN, (WPARAM)WM_KILLFOCUS, (LPARAM)pNewWnd);	
}

BOOL CNumberEdit::IsChangeToNextWindow(CWnd* pOtherWnd)
{
	CWnd* pParent = GetParent();
	ASSERT(pParent);

	if(pOtherWnd && ::IsWindow(pOtherWnd->GetSafeHwnd()))
	{
		CWnd* pOtherParent = pOtherWnd->GetParent();
		if(pParent && pOtherParent->GetSafeHwnd() == pParent->GetSafeHwnd())
			return FALSE;		

		if(pParent && pParent->GetSafeHwnd() == pOtherWnd->GetSafeHwnd())
			return FALSE;
	}
	return TRUE;
}
LRESULT CNumberEdit::OnChangeAlign(WPARAM wParam, LPARAM lParam)
{
	CRect rect;

	DWORD dwStyle = GetStyle();
	DWORD dwExStyle = GetExStyle();

	GetWindowRect(rect);

	int   nLimitText = GetLimitText();
	CWnd* pParent = GetParent();
	pParent->ScreenToClient(rect);

	BOOL bChangeParent = TRUE;
	CWnd* pOther = (CWnd *)lParam;	

	bChangeParent = IsChangeToNextWindow(pOther);

	dwStyle &= ~0x3F;
	if(wParam == WM_SETFOCUS)
	{
		dwStyle |= ES_LEFT;
	}
	else
		dwStyle |= ES_RIGHT;

	if(!bChangeParent)
		pParent->SetRedraw(FALSE);
		
	LOGFONT logFont;
	CFont*  pFont = pParent->GetFont();
	if(pFont)
		pFont->GetLogFont(&logFont);
	
	DWORD dwID = this->GetDlgCtrlID();

	CString strText;
	GetWindowText(strText);

	HWND hPrev = ::GetWindow(m_hWnd, GW_HWNDPREV);
	HWND hNext = ::GetWindow(m_hWnd, GW_HWNDNEXT);
	
	ShowWindow(SW_HIDE);
	DestroyWindow();
	
	dwStyle &= ~WS_VISIBLE;
	CWnd* pWnd = this;
	pWnd->CreateEx(dwExStyle, _T("EDIT"), NULL, dwStyle, rect, pParent, dwID);

	logFont.lfWeight = (int)(2 * logFont.lfWeight);
	logFont.lfHeight = (int)(1.3 * logFont.lfHeight);

	CFont font;
	font.CreateFontIndirect(&logFont);
	SetFont(&font);

	if(m_pSelfWnd)
		*m_pSelfWnd = m_hWnd;

	SetLimitText(nLimitText);
	
	strText.Remove(_T(','));	

	if(m_bIsFillZero && nLimitText > 0 && nLimitText < 256
		&& nLimitText > strText.GetLength())
	{
		CString strTmp;
		CString strFormat;
		strFormat.Format(_T("%%0%ds"), nLimitText);

		strTmp.Format(strFormat, strText);
		strText = strTmp;
	}
	SetWindowText(strText);	

	if(wParam == WM_SETFOCUS)
	{		
		SetFocus();
		SetSel(0, -1);
	}
	else if(m_bSpace)
	{
		TCHAR szBuf[256];
		strcpy(szBuf, strText);
		InsertNumberSpace(szBuf);
		SetWindowText(szBuf);
	}
	

	if(hPrev != NULL)
	{
		HDWP hPos = BeginDeferWindowPos(1);
			
		DWORD dwDefault = SWP_NOSIZE | SWP_NOMOVE;

		DeferWindowPos(hPos, m_hWnd, hPrev, 0, 0, 0, 0, dwDefault);
		
		EndDeferWindowPos(hPos);
	}	

	if(!bChangeParent)
		pParent->SetRedraw(TRUE);
	
	ShowWindow(SW_SHOW);

	
	CRect preRect;
	if(pOther != NULL && !bChangeParent)
	{
		pOther->Invalidate(FALSE);
	}
	
	pParent->InvalidateRect(rect);	

	return 0L;
}

void CNumberEdit::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	int nStart = 0, nEnd = 0;
	CEdit::GetSel(nStart, nEnd);

	CString strText;
	GetWindowText(strText);

	if(nChar == '.' && !(nFlags & 0x100)&& strText.Find(_T('.')) >= 0)
		return;

	if((nChar >= '0' && nChar <= '9') || nChar == '.' || nChar == VK_BACK ||
  	  nChar == VK_DELETE || ((nChar >= VK_LEFT && nChar <= VK_DOWN)) ||
	  (nChar == '-' && (CEdit::LineLength() == 0 || CEdit::LineLength() == nEnd - nStart)))
  	{  
		CEdit::OnChar(nChar,nRepCnt,nFlags);
	}

	if(GetLimitText() > 0 && GetLimitText() == LineLength())
		SetSel(0, -1);
}

void CNumberEdit::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) 
{
	int nStart = 0, nEnd = 0;
	CEdit::GetSel(nStart, nEnd);

	CString strText;
	GetWindowText(strText);
	
	if(nChar == '.' && !(nFlags & 0x100)&& strText.Find(_T('.')) >= 0)
		return;
	
	if((nChar >= '0' && nChar <= '9') || nChar == '.' || nChar == VK_BACK ||
  	  nChar == VK_DELETE || ((nChar >= VK_LEFT && nChar <= VK_DOWN)) ||
	  (nChar == '-' && (CEdit::LineLength() == 0 || CEdit::LineLength() == nEnd - nStart)))
  	{  
		CEdit::OnChar(nChar,nRepCnt,nFlags);
	}
	if(GetLimitText() > 0 && GetLimitText() == LineLength())
		SetSel(0, -1);
}

void CNumberEdit::EnableSpace(BOOL bEnable)
{
	m_bSpace = bEnable;
}
