// PipeWnd.cpp : implementation file
//

#include "stdafx.h"
#include "PipeWnd.h"
#include "hppipe.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPipeNotifyWnd

CPipeNotifyWnd::CPipeNotifyWnd(CDataPipeInst *pPipeInst)
{
	m_pPipeInst = pPipeInst;
}

CPipeNotifyWnd::~CPipeNotifyWnd()
{
}


BEGIN_MESSAGE_MAP(CPipeNotifyWnd, CWnd)
	//{{AFX_MSG_MAP(CPipeNotifyWnd)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
	ON_MESSAGE(WM_PIPE_NOTIFY, OnPipeNotify)
END_MESSAGE_MAP()


/////////////////////////////////////////////////////////////////////////////
// CPipeNotifyWnd message handlers

BOOL CPipeNotifyWnd::Create()
{
	const char *pszClass = AfxRegisterWndClass(0);
	return CWnd::CreateEx(0, pszClass, "", WS_POPUP, 0, 0, 0, 0, NULL, 0, NULL);
}

LRESULT CPipeNotifyWnd::OnPipeNotify(WPARAM wParam, LPARAM lParam)
{
	if (m_pPipeInst == NULL)
	{
		return 0;
	}
	if (wParam == SB_EMPTY)
	{
		m_pPipeInst->OnSend();
	}
	else if (wParam == RB_READY)
	{
		m_pPipeInst->OnReceive();
	}

	return 0;
}

void CPipeNotifyWnd::PostNcDestroy() 
{
	// TODO: Add your specialized code here and/or call the base class
	
	CWnd::PostNcDestroy();
	//
	//delete this;
}
