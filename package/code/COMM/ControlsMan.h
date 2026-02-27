// ControlsMan.h: interface for the CControlsMan class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(__CONTROLSMAN_H__)
#define __CONTROLSMAN_H__

#pragma warning(disable: 4786)
#pragma pack(1)
#include <map>

#include "SmartBuffer.h"
#include "anchor.h"

#define CONTROL_CLASS(class_name)		(CWnd *)RUNTIME_CLASS(class_name)

#define CONTROL_NAME(class_name)		(#class_name)
#define CONTROL_OBJECT(class_name)		RUNTIME_CLASS(class_name)

//自定义控件的类名，保证系统不能识别
#define  CUSTOM_CLASS_NAME          _T("__ControlsMan_CUS_CLASS__")

#define  WM_CTRL_GET_VAL			WM_USER+1001		/// 取控件的值
#define  WM_CTRL_SET_VAL			WM_USER+1002		/// 设置控件的值
#define  WM_CTRL_SET_TEXT			WM_USER+1003		/// 设置控件的显示
#define  WM_CTRL_SET_PROP			WM_USER+1004		/// 设置控件的属性
#define  WM_CTRL_GET_DATA			WM_USER+1005		/// 取控件的详细信息
#define  WM_CTRL_GET_PROP			WM_USER+1006		/// 取控件的属性

#define  DT_TEXT		0			///纯文本的数据类型
#define  DT_HDFILE		1			///CHDFile的数据类型
#define  DT_USERDATA    1			///用户自定义的类型，是个指针

#define  NO_CONTROL		-1			///当初始化没有控件的值使用

#define  HANDLED_MSG		1		///处理了消息的控件的返回值
#define  NO_IMPLEMENT   0		///向控件发消息返回该值，那么使用默认的方法

#define  MAX_TEXT_LEN		1024 * 400
struct ControlInfo
{	
	UINT			m_uID;				//控件ID，不能重复
	CWnd*			m_pControl;			//用来子类化控件的对象
	std::string		m_name;				//控件内部名称，不能重复，和m_uID相对应
	std::string		m_defval;			//当m_uID == NO_CONTROL时有效	
	std::string     m_othInfo;			//初始化控件的其他信息
	bool		    m_bDynCreate;		//是否动态创建的
	ControlInfo()
	{
		m_uID = 0;
		m_pControl = NULL;
		m_bDynCreate = true;
	}
	~ControlInfo()
	{
		if(m_bDynCreate && m_pControl)
		{
			delete m_pControl;
			m_pControl = NULL;
		}
	}
};

class CControlsMan  : public CDlgAnchor
{
public:
	CControlsMan();	
	virtual ~CControlsMan();

protected:


public:
	void SetParentWnd(CWnd* pParent) {m_pParent = pParent;}

	CWnd* GetParentWnd() {return m_pParent;}

	//初始化一个已经存在的窗口,将其加入管理队列中
	bool AddWndCtrl(const char* pszName, CWnd* pWnd, bool bAutoDelete = false, UINT uCtrlID = 0);
	
	int InitControls(const char* pszData);

	//获得子类化过的控件指针
	CWnd*	GetControl(const char* pszName);

	//只要是有效控件，均可以得到指针，可能会是临时指针，请谨慎使用返回值
	CWnd*  GetControlWnd(const char* pszName);

	UINT	GetControlID(const char* pszName);

	const char*	GetControlName(UINT uID);
	
	const char* GetControlName(HWND hWnd);
	
	/// 将字符串中的 ${控件名称} 替换为控件的值
	CString ReplaceValue(const char* pszString);

	//控件改名
	BOOL	ChangeControlName(const char* pszName, const char* pszNewName);
	/*
	 *	设置控件的值
	 */
	virtual bool	SetControlVal(const char* pszName, const char* pszVal);

	/*
	 *	
	 */
	virtual bool	SetControlText(const char* pszName, const char* pszText);

	/*
	 *	
	 */
	virtual bool	SetControlText(const char* pszName, void* pHDFile);

	/*
	 *	设置控件属性，属性分共有属性和专有属性
	 */
	virtual bool     SetControlProperty(const char* pszName, const char* pszProperty);	
	
	/*
	 * 取控件的属性，返回由param生成的字符串
	 */
	virtual const char* GetControlProperty(const char* pszName);	

	/*
	 * 取控件特定名称的属性值
	 */
	virtual const char* GetControlProperty(const char* pszName, const char* pszPropName);
	/*
	 *	 取控件的值
	 */
	virtual const char* GetControlVal(const char* pszName);	

	//取控件的显示值
	virtual const char* GetControlText(const char* pszName);

	virtual void*   GetControlData(const char* pszName, const char* pszParam = "");

	CRuntimeClass* CreateObjectByName(const char* pszType)
	{
		RuntimeInterator iter = m_type.find(pszType);
 		if(iter != m_type.end())
 			return iter->second;
		
		return NULL;
	}
	
	virtual bool CreateControl(const char* pszName, const char* pszCtrlType, const char* pszCtrlClass);

protected:
	ControlInfo* GetControlInfo(const char* pszName);
	ControlInfo* GetControlInfo(UINT uID);
	ControlInfo* GetControlInfo(HWND hWnd);

	bool	HaveSameNameCtrl(const char* pszName, const char* pszCtrlType = NULL);
	bool	DeleteControl(const char* pszName);

	//对于没有的常量值，新生成一个
	bool CreateConstVarib(const char* pszName, const char* pszVal);	

	void Empty();

	/// 初始化单个控件, 完成控件的子类化
	virtual bool InitDlgItemControl(ControlInfo* pParam) {
		if(pParam->m_pControl == NULL)
			return false;

		CWnd* pWnd = (CWnd *)((CRuntimeClass*)pParam->m_pControl)->CreateObject();
		pParam->m_pControl = NULL;
		if(pWnd == NULL)
		{			
			return false;
		}

		if(pWnd->Create(CUSTOM_CLASS_NAME, pParam->m_othInfo.c_str(), 0, CRect(0, 0, 0, 0), m_pParent, pParam->m_uID))
		{
			//如果返回成功，那么就不需要其他的处理了
		}
		else if(pWnd->GetSafeHwnd() || !pWnd->SubclassDlgItem(pParam->m_uID, m_pParent))
		{
			delete pWnd;
			return false;	
		}

		ASSERT(pWnd->GetSafeHwnd());
		pParam->m_pControl = pWnd;
		return true;		
	}
	
	bool   InitOneControl(ControlInfo* pCtrl);	

	virtual bool  DefSetControlVal(ControlInfo* pInfo, const char* pszVal);
	virtual bool  DefSetControlText(ControlInfo* pInfo, const char* pszText);
	virtual bool  DefSetControlText(ControlInfo* pInfo, void* pHDFile);
	virtual bool  DefSetControlProp(ControlInfo* pInfo, const char* pszProp);	
	
	
	virtual const char* DefGetControlVal(ControlInfo* pInfo);
	virtual void* DefGetControlData(ControlInfo* pInfo, const char* pszParam = "");
public:
		//静态变量，需要派生类自己写静态的初始化函数
	typedef std::map<std::string, CRuntimeClass*> CControlType;
	typedef std::map<std::string, CRuntimeClass*>::iterator RuntimeInterator;
	static CControlType    m_type;

protected:		
	typedef std::map<std::string, ControlInfo*> CControlInfos;
	CControlInfos	m_controls;

	CWnd*           m_pParent;
	CSmartBuffer	m_tmpBuf;
	UINT			m_nStartID;
};


#define   DECALRE_CTRL_MAN(class_name, memname)	\
	class_name  memname;		\
	bool SetValue(const char* pszName, std::string& val) {	\
		return SetValue(pszName, val.c_str());		\
	}		\
	const char* GetValue(const char* pszName)	{	\
		return memname.GetControlVal(pszName);	\
	}		\
	int InitControls(const char* pszData) {	\
		return memname.InitControls(pszData); \
	}		\
	const char* GetControlName(UINT uID) {	\
		return memname.GetControlName(uID);	\
	}		\
	UINT GetControlID(const char* pszName) {	\
		return memname.GetControlID(pszName);	\
	}		\
	template<typename T>		\
	bool SetValue(const char* pszName, T val) \
	{		\
		return memname.SetControlVal(pszName, (LPCTSTR)CDataField(val));	\
	}		\
	bool	SetControlText(const char* pszName, void* pHDFile) \
	{		\
		return memname.SetControlText(pszName, pHDFile); \
	}		\
	CString ReplaceValue(const char* pszString) \
	{		\
		return memname.ReplaceValue(pszString); \
	}		\
	bool     SetControlProperty(const char* pszName, const char* pszProperty) \
	{		\
		return memname.SetControlProperty(pszName, pszProperty); \
	}		\
	class_name* GetCtrlMans() \
	{		\
		return &memname;	\
	}		\
	void     InitCtrlsMan(CWnd* pParent) \
	{		\
		ASSERT(pParent && pParent->GetSafeHwnd()); \
		memname.Init(pParent->GetSafeHwnd()); \
		memname.SetParentWnd(pParent);	\
	}		\
	CWnd*	GetControl(const char* pszName) \
	{		\
		return memname.GetControl(pszName); \
	}		\
	CWnd*	GetControlWnd(const char* pszName) \
	{		\
		return memname.GetControlWnd(pszName); \
	}		\
	bool AddWndCtrl(const char* pszName, CWnd* pWnd) \
	{		\
		return memname.AddWndCtrl(pszName, pWnd); \
	}		\
	CRuntimeClass* CreateObjectByName(const char* pszType) \
	{		\
		return memname.CreateObjectByName(pszType); \
	}\
	void OnSize(BOOL bRepaint = TRUE) \
	{	\
		memname.OnSize(bRepaint);	\
	}\
	BOOL ChangeControlName(const char* pszName, const char* pszNewName) \
	{\
		return memname.ChangeControlName(pszName, pszNewName);\
	}

/*
	\
	const char* GetControlName(HWND hWnd) \ 
	{		\
		return memname.GetControlName(hWnd);	\
	}
*/

#pragma pack()
#endif // !defined(__CONTROLSMAN_H__)

