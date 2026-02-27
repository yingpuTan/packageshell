// SelfExtractPacketDlg.h : header file
//

#if !defined(AFX_SELFEXTRACTPACKETDLG_H__4CD6ADBF_F736_4751_ABE2_7EE5490A078D__INCLUDED_)
#define AFX_SELFEXTRACTPACKETDLG_H__4CD6ADBF_F736_4751_ABE2_7EE5490A078D__INCLUDED_

#include "multilang.h"

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CSelfExtractPacketDlg dialog

class CPPHtmlStatic;
class CSelfExtractPacketDlg : public CDialog
{
// Construction
public:
	CSelfExtractPacketDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CSelfExtractPacketDlg)
	enum { IDD = IDD_SXP_DIALOG };
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSelfExtractPacketDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	//}}AFX_VIRTUAL

// Implementation
public:
	CString m_strTmpLocalDir;
	//CPPHtmlStatic	m_ctlStatic; // 增加html支持
protected:
	HICON m_hIcon;
	Inifile m_profile;
	Inifile m_profileHaitong;

	CString m_strModulePath;
	CString m_strPrompt; //要显示文本
	int			m_nStaticMarginX;
	int			m_nStaticMarginY;

public:
	BOOL ExtractFile(CString strID, CString strFileName,CString strNewFolder = "");
	BOOL IsDirExist(const CString &csDir);
protected:
	int FindProcess(CString strPath);
	
	void EndAllRelateProcess(CString strPath);
	BOOL IsPathExist(const CString &csPath);
	BOOL RebackFiles();
	BOOL GetTipInfo(CString &strOutTips);
/*
	void InitPPHtmlControl(); //初始化html控件
	void ReSetPPAlign();
	void InitPPhtmlOption();
	void InitPPHtmlText(CSize size);
	void ResizeWindow(int nWidth = 0 , int nHeight = 0);*/

protected:
	// Generated message map functions
	//{{AFX_MSG(CSelfExtractPacketDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnDoubleclickedCancel();
	afx_msg void OnClickedOk();
	afx_msg void OnSetFocusEdit();
	afx_msg void OnKillFocusEdit();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SELFEXTRACTPACKETDLG_H__4CD6ADBF_F736_4751_ABE2_7EE5490A078D__INCLUDED_)
