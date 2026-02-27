// ProcessKiller.h: interface for the CProcessKiller class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PROCESSKILLER_H__228636D0_2133_4C1A_9214_77E86EA1D534__INCLUDED_)
#define AFX_PROCESSKILLER_H__228636D0_2133_4C1A_9214_77E86EA1D534__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

typedef HANDLE (WINAPI * PFNOPENTHREAD)(
										DWORD dwDesiredAccess,
										BOOL bInheritHandle,
										DWORD dwThreadId
										);

typedef BOOL  (WINAPI * PFNISDEBUGGERPRESENT)(VOID);


class CProcessKiller  
{
public:
	void Kill(DWORD dwProcessID);
	CProcessKiller();
	virtual ~CProcessKiller();
protected:
	void KillThread(HANDLE hThread);
	static PFNOPENTHREAD			m_pfnOpenThread;
#ifdef NDEBUG
	static PFNISDEBUGGERPRESENT		m_pfnIsDebuggerPresent;
#endif
};

#endif // !defined(AFX_PROCESSKILLER_H__228636D0_2133_4C1A_9214_77E86EA1D534__INCLUDED_)
