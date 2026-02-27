// ControlsMan.cpp: implementation of the CControlsMan class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "ControlsMan.h"
#include <algorithm>
#include "BaseWndHandle.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CControlsMan::CControlType CControlsMan::m_type;

CControlsMan::CControlsMan()
{
	m_nStartID = 20000;
	m_pParent  = NULL;
}


CControlsMan::~CControlsMan()
{
	Empty();
}

bool CControlsMan::InitOneControl(ControlInfo* pCtrl)
{
	if(pCtrl == NULL)
		return false;

	m_controls[pCtrl->m_name] = pCtrl;		
	if(!InitDlgItemControl(pCtrl))
	{									
		pCtrl->m_pControl = NULL;
	}
	return true;
}

int CControlsMan::InitControls(const char* pszData)
{
	CRegExp exObj("[^\r\n]+");
	CRegExp exSep("\\s*([^, ]+)\\s*,\\s*([^, ]+)\\s*,\\s*([^,]*),\\s*([^#, \t]*),*\\s*([^#, \t]*)");
	int   nCount = 0;
	BOOL  bMatch = exObj.Exec(pszData);
	while(bMatch)
	{
		if(exSep.Exec(exObj.GetMatch(0)))
		{
			ControlInfo* pInfo = new ControlInfo;

			pInfo->m_uID = ChangeDigital(exSep.GetMatch(1));
			pInfo->m_name   = (LPCTSTR)exSep.GetMatch(2);
			CString strDefVal = exSep.GetMatch(3);
			pInfo->m_defval = (LPCTSTR)exSep.GetMatch(3);

			pInfo->m_pControl = (CWnd *)CreateObjectByName(exSep.GetMatch(4));
			pInfo->m_othInfo  = exSep.GetMatch(5);
			
			if(InitOneControl(pInfo))
				nCount++;			
		}
		bMatch = exObj.Exec();
	}
	return nCount;
}

bool CControlsMan::CreateConstVarib(const char* pszName, const char* pszVal)
{
	m_tmpBuf.Empty();
	//如果在pszVal出现了逗号，那么新增回出现问题
	m_tmpBuf << (long)NO_CONTROL << "," << pszName << "," << "NULL" << "," << "NULL";	
	if(InitControls(m_tmpBuf) <= 0)
		return false;

	return this->SetControlVal(pszName, pszVal);
}

bool CControlsMan::AddWndCtrl(const char* pszName, CWnd* pWnd, bool bAutoDelete/* = false*/, UINT uCtrlID/* = 0*/)
{
	if(pszName == NULL || strlen(pszName) <= 0 || pWnd == NULL || !pWnd->GetSafeHwnd())
		return false;

	ControlInfo* pInfo = new ControlInfo;	
	pInfo->m_name = pszName;
	pInfo->m_pControl  = pWnd;
	pInfo->m_uID       = uCtrlID;
	pInfo->m_bDynCreate= bAutoDelete;
	
	m_controls[pszName]= pInfo;
	return true;
}
bool CControlsMan::HaveSameNameCtrl(const char* pszName, const char* pszCtrlType)
{
	ControlInfo* pInfo = GetControlInfo(pszName);
	if(pszCtrlType == NULL)
		return pInfo ? true : false;

	if(pInfo == NULL)
		return false;

	return pInfo->m_pControl->IsKindOf(this->CreateObjectByName(pszCtrlType));
}

bool CControlsMan::DeleteControl(const char* pszName)
{
	ControlInfo* pInfo = GetControlInfo(pszName);
	if(pInfo == NULL)
		return false;

	if(pInfo->m_bDynCreate)
	{
		delete pInfo->m_pControl;
		pInfo->m_pControl = NULL;
	}
	delete pInfo;
	m_controls.erase(m_controls.find(pszName));
	return true;
}

bool CControlsMan::CreateControl(const char* pszName, const char* pszCtrlType, const char* pszCtrlClass)
{
	//如果有名字相同，类型相同的控件，那么直接返回，不用再新建了
	if(HaveSameNameCtrl(pszName, pszCtrlType))
		return true;

	DeleteControl(pszName);	//删除原来的，防止重复的名字而造成的内存泄漏
	CRuntimeClass* pRuntime = CreateObjectByName(pszCtrlType);
	if(pRuntime == NULL)
		return false;

	CWnd* pWnd = (CWnd *)pRuntime->CreateObject();
	if(pWnd->Create(CUSTOM_CLASS_NAME, pszCtrlClass, 0, CRect(0, 0, 0, 0), m_pParent, ++m_nStartID))
	{
		//如果返回成功，那么就不需要其他的处理了
	}
	else if(!pWnd->Create(pszCtrlClass, "", WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0),this->m_pParent, ++m_nStartID))
	{
		return false;
	}
	return this->AddWndCtrl(pszName, pWnd, true, m_nStartID);	
}

void CControlsMan::Empty()
{	
	CControlInfos::iterator iter = m_controls.begin();
	while(iter != m_controls.end())
	{
		delete iter->second;

		iter ++;
	}
	
	m_controls.erase(m_controls.begin(), m_controls.end());			
}

ControlInfo* CControlsMan::GetControlInfo(const char* pszName)
{
	CControlInfos::iterator iter = m_controls.find(pszName);
	if(iter != m_controls.end())
		return iter->second;

	return NULL;
}

ControlInfo* CControlsMan::GetControlInfo(UINT uID)
{
	CControlInfos::iterator iter = m_controls.begin();
	while(iter != m_controls.end())
	{
		if(iter->second->m_uID == uID)
			return iter->second;
		iter ++;
	}	
	return NULL;
}

ControlInfo* CControlsMan::GetControlInfo(HWND hWnd)
{
	CControlInfos::iterator iter = m_controls.begin();
	while(iter != m_controls.end())
	{
		if(iter->second->m_pControl &&  iter->second->m_pControl->GetSafeHwnd() == hWnd)
			return iter->second;
		iter ++;
	}

	return NULL;
}

CWnd* CControlsMan::GetControl(const char* pszName)
{
	ControlInfo* pInfo = GetControlInfo(pszName);
	if(pInfo == NULL)
		return NULL;

	return pInfo->m_pControl;	
}


CWnd*  CControlsMan::GetControlWnd(const char* pszName)
{
	ControlInfo* pInfo = GetControlInfo(pszName);
	if(pInfo == NULL)
		return NULL;

	CWnd* pWnd = pInfo->m_pControl;

	if(pWnd == NULL && m_pParent)
		pWnd = m_pParent->GetDlgItem(pInfo->m_uID);

	return pWnd;
}

UINT CControlsMan::GetControlID(const char* pszName)
{
	ControlInfo* pInfo = GetControlInfo(pszName);	
	if(pInfo == NULL)
		return NULL;

	return pInfo->m_uID;
}


const char* CControlsMan::GetControlName(UINT uID)
{
	m_tmpBuf.Empty();
	m_tmpBuf << (unsigned long)uID;

	ControlInfo* pInfo = GetControlInfo(uID);	
	if(pInfo == NULL)
		return m_tmpBuf;

	return pInfo->m_name.c_str();
}


const char* CControlsMan::GetControlName(HWND hWnd)
{
	ControlInfo* pInfo = GetControlInfo(hWnd);	
	if(pInfo == NULL)
		return NULL;

	return pInfo->m_name.c_str();
}

bool CControlsMan::SetControlVal(const char* pszName, const char* pszVal)
{
	ControlInfo* pInfo = GetControlInfo(pszName);
	if(pInfo == NULL)
		return CreateConstVarib(pszName, pszVal);

	LRESULT lRet = 0;
	if(pInfo->m_pControl == NULL || 
		(lRet = pInfo->m_pControl->SendMessage(WM_CTRL_SET_VAL, (WPARAM)DT_TEXT, (LPARAM)pszVal)) == NO_IMPLEMENT)	
	{
		return DefSetControlVal(pInfo, pszVal);
	}

	return true;	
}

bool CControlsMan::SetControlText(const char* pszName, void* pHDFile)
{
	ControlInfo* pInfo = GetControlInfo(pszName);
	if(pInfo == NULL)
		return false;

	if(pInfo->m_pControl == NULL || 
		pInfo->m_pControl->SendMessage(WM_CTRL_SET_TEXT, (WPARAM)DT_HDFILE, (LPARAM)pHDFile) == NO_IMPLEMENT)	
	{
		return DefSetControlText(pInfo, pHDFile);
	}

	return true;
}

bool CControlsMan::SetControlText(const char* pszName, const char* pszText)
{
	ControlInfo* pInfo = GetControlInfo(pszName);
	if(pInfo == NULL)
		return false;

	if(pInfo->m_pControl== NULL ||
		pInfo->m_pControl->SendMessage(WM_CTRL_SET_TEXT, (WPARAM)DT_TEXT, (LPARAM)pszText) == NO_IMPLEMENT)	
	{
		return DefSetControlText(pInfo, pszText);
	}
	return false;
}

const char* CControlsMan::GetControlVal(const char* pszName)
{
	ControlInfo* pInfo = GetControlInfo(pszName);
	if(pInfo == NULL)
		return "";

	m_tmpBuf.AllocBuffer(MAX_TEXT_LEN);

	if(pInfo->m_pControl && HANDLED_MSG == pInfo->m_pControl->SendMessage(WM_CTRL_GET_VAL, (WPARAM)MAX_TEXT_LEN, (LPARAM)m_tmpBuf.GetBuffer()))
	{		
		return m_tmpBuf;
	}	
	else
	{
		return DefGetControlVal(pInfo);
	}	
	return "";
}

const char* CControlsMan::GetControlText(const char* pszName)
{
	ControlInfo* pInfo = GetControlInfo(pszName);
	if(pInfo == NULL)
		return "";

	return DefGetControlVal(pInfo);
}
void* CControlsMan::GetControlData(const char* pszName, const char* pszParam)
{
	ControlInfo* pInfo = GetControlInfo(pszName);
	if(pInfo == NULL)
		return NULL;

	LPVOID lpData = NULL;
	if(pInfo->m_pControl && 
		(lpData = (LPVOID)pInfo->m_pControl->SendMessage(WM_CTRL_GET_DATA, (WPARAM)0, (LPARAM)pszParam)) == NULL)
	{		
		return DefGetControlData(pInfo, pszParam);
	}	

	return lpData;
}

bool  CControlsMan::SetControlProperty(const char* pszName, const char* pszProperty)
{
	ControlInfo* pInfo = GetControlInfo(pszName);
	if(pInfo == NULL)
		return false;

	if(pInfo->m_pControl== NULL ||
		pInfo->m_pControl->SendMessage(WM_CTRL_SET_PROP, (WPARAM)DT_TEXT, (LPARAM)pszProperty) == NO_IMPLEMENT)	
	{
		return DefSetControlProp(pInfo, pszProperty);
	}
	return false;
}

const char* CControlsMan::GetControlProperty(const char* pszName)
{
	ControlInfo* pInfo = GetControlInfo(pszName);
	if(pInfo == NULL)
		return "";

	CWnd* pWnd = GetControlWnd(pInfo->m_name.c_str());
	if(pWnd == NULL)
		return "";

	m_tmpBuf.Empty();
	std::string prop = CBaseWndHandle::GetProperty(m_pParent, pWnd);
	m_tmpBuf.Append(prop.c_str());
	return m_tmpBuf;
}

const char* CControlsMan::GetControlProperty(const char* pszName, const char* pszPropName)
{
	ControlInfo* pInfo = GetControlInfo(pszName);
	if(pInfo == NULL)
		return "";

	m_tmpBuf.AllocBuffer(MAX_TEXT_LEN);
	m_tmpBuf.Append(pszPropName);	
	if(pInfo->m_pControl->SendMessage(WM_CTRL_GET_PROP, (WPARAM)MAX_TEXT_LEN, (LPARAM)m_tmpBuf.GetBuffer()) == NO_IMPLEMENT)	
	{
		return "";
	}
	return m_tmpBuf;
}

bool  CControlsMan::DefSetControlVal(ControlInfo* pInfo, const char* pszVal)
{
	return DefSetControlText(pInfo, pszVal);
}

bool  CControlsMan::DefSetControlText(ControlInfo* pInfo, const char* pszText)
{
	if(pInfo == NULL)
		return false;

	if(pInfo->m_uID == NO_CONTROL)
	{
		//strcpyn(pInfo->m_defval, sizeof(pInfo->m_defval), pszText);
		pInfo->m_defval = pszText;
		return true;
	}
	
	if(m_pParent == pInfo->m_pControl)
		m_pParent->SetWindowText(pszText);
	else
		m_pParent->SetDlgItemText(pInfo->m_uID, pszText);
	
	return true;
}

bool  CControlsMan::DefSetControlText(ControlInfo* pInfo, void* pHDFile)
{
	return false;
}

const char* CControlsMan::DefGetControlVal(ControlInfo* pInfo)
{
	if(pInfo == NULL)
		return "";

	if(pInfo->m_uID == NO_CONTROL)
		return pInfo->m_defval.c_str();

	m_tmpBuf.AllocBuffer(MAX_TEXT_LEN);
	m_pParent->GetDlgItemText(pInfo->m_uID, m_tmpBuf.GetBuffer(), MAX_TEXT_LEN);
	return m_tmpBuf.GetBuffer();
}

void* CControlsMan::DefGetControlData(ControlInfo* pInfo, const char* pszParam)
{
	return NULL;
}

CString CControlsMan::ReplaceValue(const char* pszString)
{
	CRegExp exObj("\\${(\\w+)}");
	CString strOld = pszString;

	while(exObj.Exec(strOld))
	{
		strOld.Replace(exObj.GetMatch(0), GetControlVal(exObj.GetMatch(1)));
	}
	return strOld;
}

bool CControlsMan::DefSetControlProp(ControlInfo* pInfo, const char* pszProp)
{
	CWnd* pWnd = GetControlWnd(pInfo->m_name.c_str());
	if(pWnd == NULL)
		return false;

	CBaseWndHandle::SetProperty(m_pParent, pWnd, pszProp);	
	return true;
}

BOOL CControlsMan::ChangeControlName(const char* pszName, const char* pszNewName)
{
	CControlInfos::iterator iter = m_controls.find(pszName);
	if(iter == m_controls.end())
		return FALSE;

	m_controls[pszNewName] = iter->second;
	m_controls.erase(iter);
	return TRUE;
}