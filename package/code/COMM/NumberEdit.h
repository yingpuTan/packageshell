#if !defined(AFX_NUMBEREDIT_H__2AC6A49E_16E3_452B_8FB5_FA7A8E9079BA__INCLUDED_)
#define AFX_NUMBEREDIT_H__2AC6A49E_16E3_452B_8FB5_FA7A8E9079BA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// NumberEdit.h : header file
//
#define		WM_CHANGEALIGN		WM_USER+990
/////////////////////////////////////////////////////////////////////////////
// CNumberEdit window

class CNumberEdit : public CEdit
{
// Construction
public:
	CNumberEdit();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CNumberEdit)
	//}}AFX_VIRTUAL

// Implementation
public:
	void SetSelfWnd(HWND& hWnd){m_pSelfWnd = &hWnd;}
	void EnableSpace(BOOL bEnable = TRUE);
	virtual ~CNumberEdit();

	// Generated message map functions
protected:
	BOOL    IsChangeToNextWindow(CWnd* pOtherWnd);
	BOOL	m_bIsFillZero;	//是否自动补0
	BOOL	m_bSpace;	//是否用千分位表示
	HWND*	m_pSelfWnd;
	//{{AFX_MSG(CNumberEdit)
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	//}}AFX_MSG
	afx_msg LRESULT OnChangeAlign(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_NUMBEREDIT_H__2AC6A49E_16E3_452B_8FB5_FA7A8E9079BA__INCLUDED_)
