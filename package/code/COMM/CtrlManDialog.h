#ifndef __LUA_CTRL_MAN_PAGE_H__
#define __LUA_CTRL_MAN_PAGE_H__

#include "LuaControlsMan.h"
#include "memdc.h"
#include <winuser.h>
#include "..\odlib\odlib.h"
#include "..\ODLib\SkinScrollWnd.h"
#include "..\gcomm\PPHtmlStatic.h"

#include <mfcui/mfc.h>
#pragma pack(1)
#ifndef lengthof
  #define lengthof(a) (sizeof(a)/sizeof(a[0]))
#endif

#if   (_SUPPORT_TOOTIP) && (defined(baseToolTip))
#define  HAVE_TOOLTIP 1  
#endif

//#define BKCOLOR  ::GetSysColor(COLOR_3DFACE)
#define BKCOLOR  RGB(236, 243, 246)
//#define BKCOLOR  RGB(0xEc, 0xF3, 0xF6)

#if 1
class    CMyLuaControlsMan : public CLuaControlsMan
{
public:
	CMyLuaControlsMan():CLuaControlsMan() {}
protected:
	virtual bool InitDlgItemControl(ControlInfo* pParam) {
		CRuntimeClass* pRunTime = (CRuntimeClass *)(pParam->m_pControl);
		if(!CLuaControlsMan::InitDlgItemControl(pParam))
			return false;
		
		
		if(pParam->m_pControl != NULL && 
			(strcmp(pRunTime->m_lpszClassName, CONTROL_NAME(CJX_TableCtrl)) == 0 || 
			 strcmp(pRunTime->m_lpszClassName, CONTROL_NAME(CJX_ListBox)) == 0
			)
			)
		{
			SkinWndScroll(pParam->m_pControl, 666);
		}
		else 
			if(strcmp(pRunTime->m_lpszClassName, CONTROL_NAME(CJX_HtmlStatic)) == 0
				&& pParam->m_pControl != NULL)
		{
			((CPPHtmlStatic *)pParam->m_pControl)->SetCallbackHyperlink(WM_COMMAND, (LPARAM)this->m_pParent);
		}
		return true;		
	}

public:
	virtual bool CreateControl(const char* pszName, const char* pszCtrlType, const char* pszCtrlClass)
	{
		if(!CLuaControlsMan::CreateControl(pszName, pszCtrlType, pszCtrlClass))
			return false;

		CWnd* pWnd = this->GetControl(pszName);
		if(strcmp(pszCtrlType, CONTROL_NAME(CJX_HtmlStatic)) == 0)
		{
			((CPPHtmlStatic *)pWnd)->SetCallbackHyperlink(WM_COMMAND, (LPARAM)this->m_pParent);
		}
		return true;
	}
};
#endif

#define  baseLuaControlsMan  CMyLuaControlsMan

//不需要擦除背景返回TRUE
static  BOOL IsNeedErase(CWnd* pWnd)
{
	if(pWnd == NULL)
		return FALSE;

	TCHAR sClassName[32];
	memset(sClassName, 0, sizeof(sClassName));
    int Count = ::GetClassName (pWnd->GetSafeHwnd(), sClassName, sizeof(sClassName) / sizeof(TCHAR));	
	
	if(_tcsicmp(sClassName, _T("#32770")) == 0)
		return FALSE;
	
	DWORD dwStyle = pWnd->GetStyle();

	if(_tcsicmp(sClassName, _T("STATIC")) == 0 && (dwStyle & 0x0F) == SS_BLACKFRAME)
		return TRUE;

	if(_tcsicmp(sClassName, _T("BUTTON")) == 0 && (dwStyle & 0x0F) == BS_GROUPBOX)
		return TRUE;
	
	return FALSE;
}

static BOOL IsNeedTransparent(CWnd* pWnd)
{
	if(pWnd == NULL)
		return FALSE;
	
	TCHAR sClassName[32];
	memset(sClassName, 0, sizeof(sClassName));
    int Count = ::GetClassName (pWnd->GetSafeHwnd(), sClassName, sizeof(sClassName) / sizeof(TCHAR));	
	
	if(_tcsicmp(sClassName, _T("EDIT")) == 0)
		return TRUE;
	
	return FALSE;
}



static DWORD m_NotifyMsg[] =
{
	CBN_SELCHANGE, 
	EN_CHANGE, 
	BN_CLICKED, 
	NM_CLICK, 
	NM_DBLCLK, 
	NM_RCLICK, 
	NM_RDBLCLK, 
	NM_RETURN,
	UDN_DELTAPOS,
	CBN_EDITCHANGE,
	TCN_SELCHANGE,
	-177, //VGN_CHECKCLICK,
	-163, //VGN_EDITBUTTONPRESS,
	-172, //VGN_HEADERCLICK
	-2,   //VGN_CLICK
	-402, //TVN_SELCHANGED  树形控件选择改变时触发
};

#define   WM_TOOLTIP_NOTIFY     (WM_USER + 1000)

#define   LUA_FUNC_CTRLCHANGE	_T("onCtrlChange")
#define   LUA_FUNC_RECEIVEDATA	_T("onReceiveData")

#define   SYS_CTRL_INIT		_T("_init")		//窗口初始化
#define	  SYS_CTRL_SIZE		_T("_size")		//窗口大小变化
#define	  SYS_WIN_CLOSE		_T("_close")	//窗口关闭时发送的消息
#define   SYS_PARENT		_T("_self")		//父窗口自己的代号
#define   SYS_CTRL_TIMER	_T("_timer")	//定时器通知消息
#define	  SYS_SET_TEXT		_T("_settext")	//使用luadialog控件时，设置值
#define   SYS_TOOLTIP		_T("_tooltip")	//提示窗口的id

#define	  HTML_ELEMENT_HWND _T("_ctrl_real_hwnd")	//动态创建的元素窗口对应的窗口句柄


#include "mfcui\htmlayoutwrapper.h"
static char  g_szFmtBuffer[256];

template<class T>
class CCtrlManWnd : public T, public CODLib, public CHtmalyoutWrapper<CCtrlManWnd<T> >
{
public:
	CCtrlManWnd():m_L(NULL), m_bHaveScript(false),m_nUsedHtml(0),m_pHtmlayoutCtrl(NULL){};	
	CCtrlManWnd(LPCTSTR lpszTemplateName, CWnd* pParentWnd)
		:T(lpszTemplateName, pParentWnd), m_L(NULL),m_nUsedHtml(0),m_pHtmlayoutCtrl(NULL)
	{}

	CCtrlManWnd(UINT nIDTemplate, CWnd* pParentWnd)
		:T(nIDTemplate, pParentWnd), m_L(NULL),m_nUsedHtml(0),m_pHtmlayoutCtrl(NULL)
	{}

	CCtrlManWnd(LPCTSTR lpszTemplateName)
		:T(lpszTemplateName), m_L(NULL),m_nUsedHtml(0),m_pHtmlayoutCtrl(NULL)
	{}
	CCtrlManWnd(UINT nIDTemplate)
		:T(nIDTemplate), m_L(NULL),m_nUsedHtml(0),m_pHtmlayoutCtrl(NULL)
	{}

	~CCtrlManWnd()
	{

	}
protected:

	//做初始化工作
	/* L		lua环境变量
	 * lWinID	窗口标识，应该在整个程序运行过程中唯一,
	 * 一般可以使用窗口的指针或是其他能保证唯一的值
	 */
	void  Init(lua_State* L, long lWinID)
	{
		ASSERT(L);
		m_L = L;
 		m_nUsedHtml = -1;
		m_wMenuID = lWinID;
	}
public:

	void SetUrl(CString strHtml)
	{
		SendMessage2Control(m_pHtmlayoutCtrl, "open_url", strHtml);
		
		CString strHwnd;
		strHwnd.Format("%x", this->m_hXiadanHandle);
		CString strParam = "hwnd=" + strHwnd;
		CString strParent;
		strParent.Format("%x", m_pHtmlayoutCtrl->GetSafeHwnd());
		strParam += _T("\nsafehwnd=") +  strParent;
		CString strMenuID;
		strMenuID.Format("%d",m_wCommand);
		strParam += _T("\nmenuid=") +  strMenuID;
		SendMessage2Control(m_pHtmlayoutCtrl, "init_view", strParam);

	}
	
	void OnSize(UINT nType, int cx, int cy) 
	{
		T::OnSize(nType, cx, cy);

		if(m_pHtmlayoutCtrl)
		{
			CRect rc;
			GetClientRect(&rc);
			m_pHtmlayoutCtrl->MoveWindow(0, 0, rc.Width(), rc.Height(), TRUE);
		}
		Invalidate();
	}

protected:
	lua_State*  m_L;
	long    m_nUsedHtml;
	CWnd*   m_pHtmlayoutCtrl;	//Htmlayout控件
	DWORD	m_wMenuID;
};

#pragma pack()
#endif //__LUA_CTRL_MAN_PAGE_H__
