// PipeWnd.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CPipeNotifyWnd window

#define WM_PIPE_NOTIFY (WM_USER + 888)

#define SB_EMPTY	1	
#define RB_READY	2

class CDataPipeInst;
class CPipeNotifyWnd : public CWnd
{
// Construction
public:
	CPipeNotifyWnd(CDataPipeInst *pPipeInst);
	BOOL Create();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPipeNotifyWnd)
	protected:
	virtual void PostNcDestroy();
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CPipeNotifyWnd();

	// Generated message map functions
protected:
	//{{AFX_MSG(CPipeNotifyWnd)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	afx_msg LRESULT OnPipeNotify(WPARAM, LPARAM);
	DECLARE_MESSAGE_MAP()
protected:
	CDataPipeInst *m_pPipeInst;
};

/////////////////////////////////////////////////////////////////////////////
