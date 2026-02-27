
// ThsOnlineSetupDlg.h : header file
//

#pragma once
#include "afxcmn.h"
#include "afxwin.h"
#include "windows.h"
#include "winbase.h"
#include <afxinet.h>


// CThsOnlineSetupDlg dialog
class CThsOnlineSetupDlg : public CDialog
{
// Construction
public:
	CThsOnlineSetupDlg(CWnd* pParent = NULL);	// standard constructor
	
// Dialog Data
	enum { IDD = IDD_THSONLINESETUP_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support

// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnBnClickedCancel();
	afx_msg void OnNMCustomdrawProgressDownload(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedOk();
	afx_msg void OnStnClickedStaticProcess();
	static int ThreadFunc(HWND hwnd);
	void RetryDownload(CString msg);
	void initMyDialog();
private:
	CProgressCtrl m_Prodownload;
	CStatic m_staticProcess;
	CStatic m_staticInfo;
	HANDLE hThread;
	unsigned int ThreadID;
};
