#ifdef _HXUI
#ifndef __LUA_CONTROL_MAN_H__
#define __LUA_CONTROL_MAN_H__

#include "LuaControlInter.h"
#include "ControlsMan.h"
#include "param.h"
#include "..\odlib\skinscrollwnd.h"

#pragma pack(1)

class CLuaDataTable : public CDataTable
{
public:
	static const char className[];				//类名
	static Lunar<CLuaDataTable>::RegType methods[];	//需要导出的函数

public:
	CLuaDataTable(lua_State* L){};
	
	CLuaDataTable(){};
	void SetDataTable(CDataTable& table){m_HDTable = table.GetHDTable();CopyExtraData(table);};
    virtual int get_rows(lua_State* L)
	{
		int rows = GetItemCount();
		lua_pushnumber(L, rows);
		return 1;
	}
	virtual int get_itemtext(lua_State* L)
	{
		int rows = PAI(L, 1);
		CString strText="";
		if(lua_isnumber(L,2))
			strText = GetItemText(rows, (short)PAI(L,2));
		else if(lua_isstring(L, 2))
			strText = GetItemText(rows, PAS(L,2));

		lua_pushstring(L, strText);
		return 1;
	}

	virtual int find_itemex(lua_State* L)
	{
		CString strCoin = PAS(L,1);
		int index = -1;
		if(lua_isnumber(L,2))
			index = FindItemEx(strCoin, (short)PAI(L,2), -1);
		else if(lua_isstring(L, 2))
			index = FindItemEx(strCoin, PAS(L,2), -1);

		lua_pushnumber(L, index);
		return 1;
	}

	virtual int set_itemtext(lua_State* L)
	{
		int row = PAI(L,1);
		short colId = (short)PAI(L,2);
		if(lua_isnumber(L,3))
			SetItemText(row, colId, PAI(L, 3));
		else if(lua_isstring(L,3))
			SetItemText(row, colId, PAS(L, 3));
		return 0;
	}

	virtual int find_column(lua_State* L)
	{
		short colId = (short)PAI(L,1);
		int col = FindColumn(colId);
		lua_pushnumber(L, col);
		return 1;
	}

	virtual int get_opt(lua_State* L)
	{
		CString strKey = PAS(L, 1);
		CString strValue = GetExtraData(strKey);
		lua_pushstring(L, strValue);
		return 1;
	}

	virtual int set_opt(lua_State* L)
	{
		CString strKey = PAS(L,1);
		CString strValue = PAS(L,2);
		SetExtraData(strKey, strValue);
		return 0;
	}
};


class CLuaParam : public CParam
{
public:
	static const char className[];				//类名
	static Lunar<CLuaParam>::RegType methods[];	//需要导出的函数
	
public:
	CLuaParam(lua_State* L){};

	CLuaParam(){};	

	CLuaParam(const char* pszData)
		:CParam(pszData)
	{}

	virtual int empty(lua_State* L)
	{
		Empty();
		return 0;
	}
	virtual int parse_string(lua_State* L)
	{
		Empty();
		SplitString(m_data, PAS(L, 1));
		return 0;
	}

	virtual int set_opt(lua_State* L)
	{
		int nLen = lua_strlen(L, 2);
		if(nLen <= 0)
		{
			SetOpt(PAS(L, 1), "");
		}
		else
		{
			SetOpt(PAS(L, 1), PAS(L, 2), nLen);
		}
		return 0;
	}

	virtual int get_opt(lua_State* L)
	{
		lua_pushstring(L, GetData(PAS(L, 1), PAS(L, 2)));
		return 1;
	}

	virtual int get_string(lua_State* L)
	{
		lua_pushstring(L, GetCombineString().c_str());
		return 1;
	}
};

//class  CLuaHDFile : public HDFileInter
class  CLuaHDFile
{
public:	
	static const char className[];					//类名
	static Lunar<CLuaHDFile>::RegType methods[];	//需要导出的函数

public:	
	CLuaHDFile(lua_State* L)
	{
		m_pHDFile = new CHDFile;
		m_bNeedDelete = true;
	}

	CLuaHDFile()
	{
		m_pHDFile = NULL;
		m_bNeedDelete = FALSE;
	}
	
	CLuaHDFile(CHDFile* pHDFile, bool bNeedDel = false)
		:m_bNeedDelete(bNeedDel)
	{		
		m_pHDFile = pHDFile;
	}
	virtual ~CLuaHDFile()
	{
		if(m_bNeedDelete)
			delete m_pHDFile;
		m_pHDFile = NULL;
	}

	void     SetHDFile(CHDFile* pHDFile, bool bNeedDel = false) 
	{
		m_pHDFile = pHDFile;
		m_bNeedDelete = bNeedDel;
	}

	CHDFile* GetHDFile()
	{
		return m_pHDFile;
	}
	
	void  Empty()
	{
		if(m_bNeedDelete)
			delete m_pHDFile;
		m_pHDFile = NULL;		
	}

	//克隆数据，将原来的数据复制一份
	virtual int clone(lua_State* L)
	{
		if(m_pHDFile == NULL && !lua_isuserdata(L, 1))
			return 0;
		
		*m_pHDFile = *(CHDFile *)lua_touserdata(L, 1);
		return 0;
	}

	virtual int release(lua_State* L)
	{
		Empty();
		return 0;
	}
	virtual int get_rawdata(lua_State* L)
	{
		lua_pushlightuserdata(L, m_pHDFile);
		return 1;
	}

	//将一个CLuaHDFIle中的HDFile对象保存在另外一CLuaHDFile中
	virtual int set_rawdata(lua_State* L)
	{
		if(!lua_isuserdata(L, 1))
			return 0;

		if(m_bNeedDelete && m_pHDFile)
			delete m_pHDFile;

		m_pHDFile = (CHDFile *)lua_touserdata(L, 1);
		m_bNeedDelete = false;
		return 0;
	}

	virtual int get_globalval(lua_State* L) 
	{				
		//lua_pushstring(L, m_pHDFile->GetGlobalValue(PAS(L, 1), PAS(L, 2)));
		lua_pushlstring(L, m_pHDFile->GetGlobalValue(PAS(L, 1), PAS(L, 2)), 
						m_pHDFile->GetGlobalValueLength(PAS(L, 1)));
		return 1;
	}

	virtual int set_globalval(lua_State* L)
	{
		m_pHDFile->SetGlobalValue(PAS(L, 1), PAS(L, 2), lua_strlen(L, 2));
		return 0;
	}

	virtual int have_table(lua_State* L)
	{
		lua_pushboolean(L, m_pHDFile->HaveTable(PAS(L, 1)));
		return 1;
	}
	
	virtual int create_table(lua_State* L)
	{
		if(!m_pHDFile->HaveTable(PAS(L, 1)))
		{
			m_pHDFile->GetHDTable(PAS(L, 1));
		}
		lua_pushboolean(L, true);
		return 1;
	}

	virtual int insert_item(lua_State* L)
	{
		if(!m_pHDFile->HaveTable(PAS(L, 1)))
			return 0;

		lua_pushnumber(L, m_pHDFile->GetHDTable(PAS(L, 1)).InsertItem());
		return 1;
	}

	virtual int delete_item(lua_State* L)
	{
		if(!m_pHDFile->HaveTable(PAS(L, 1)))
			return 0;

		lua_pushboolean(L, m_pHDFile->GetHDTable(PAS(L, 1)).DeleteItem(PAI(L, 2)));
		return 1;
	}

	virtual int DeleteAllItems(lua_State* L)
	{
		if(!m_pHDFile->HaveTable(PAS(L, 1)))
			return 0;

		m_pHDFile->GetHDTable(PAS(L, 1)).DeleteAllItems();
		return 0;
	}

	virtual int get_table_info(lua_State* L)
	{
		if(!m_pHDFile->HaveTable(PAS(L, 1)))
			return 0;

		lua_pushnumber(L, m_pHDFile->GetHDTable(PAS(L, 1)).GetColumnNumber());
		lua_pushnumber(L, m_pHDFile->GetHDTable(PAS(L, 1)).GetItemCount());
		return 2;
	}

	//设置表的列数和行数，如果行数参数为nil，那么保持当前的，否则扩大或缩小到指定的行数
	//如果表不存在，那么新建一个
	virtual int set_table_info(lua_State* L)
	{
		if(lua_isnoneornil(L, 1))
			return 0;

		CHDTable& table = m_pHDFile->GetHDTable(PAS(L, 1));
		table.SetColumnNumber(PAI(L, 2));		
		if(!lua_isnoneornil(L, 3))
		{
			int olditem = table.GetItemCount();
			int newitem = PAI(L, 3);
			if(newitem > olditem)
			{
				for(int i = 0; i < newitem - olditem; i ++)
					table.InsertItem();
			}
			else 
			{
				for(int i = 0; i < olditem - newitem; i ++)
				{
					table.DeleteItem(olditem - 1 - i);
				}
			}
		}
		lua_pushboolean(L, true);
		return 1;
	}

	virtual int get_table_item_text(lua_State* L)
	{
		if(!m_pHDFile->HaveTable(PAS(L, 1)))
			return 0;

		lua_pushstring(L, m_pHDFile->GetHDTable(PAS(L, 1)).GetItemText(PAI(L, 2), PAS(L, 3)));
		return 1;
	}

	virtual int set_table_item_text(lua_State* L)
	{
		if(!m_pHDFile->HaveTable(PAS(L, 1)))
			return 0;

		lua_pushboolean(L, m_pHDFile->GetHDTable(PAS(L, 1)).SetItemText(PAI(L, 2), PAS(L, 3), PAS(L, 4)));
		return 1;
	}

	virtual int get_table_item_prop(lua_State* L)
	{
		if(!m_pHDFile->HaveTable(PAS(L, 1)))
			return 0;

		if(PAI(L, 2) < 0 || PAI(L, 2) >= m_pHDFile->GetHDTable(PAS(L, 1)).GetItemCount())
			return 0;

		lua_pushstring(L, m_pHDFile->GetHDTable(PAS(L, 1)).GetItemProperty(PAI(L, 2), PAS(L, 3)));
		return 1;
	}

	virtual int set_table_item_prop(lua_State* L)
	{
		if(!m_pHDFile->HaveTable(PAS(L, 1)))
			return 0;

		if(PAI(L, 2) < 0 || PAI(L, 2) >= m_pHDFile->GetHDTable(PAS(L, 1)).GetItemCount())
			return 0;

		lua_pushboolean(L, m_pHDFile->GetHDTable(PAS(L, 1)).SetItemProperty(PAI(L, 2), PAS(L, 3), PAS(L, 4)));
		return 1;
	}

	//lua用法:  _data:set_table_header(tb, cn, pn, val);
	virtual int set_table_header(lua_State* L)
	{
		if(!m_pHDFile->HaveTable(PAS(L, 1)))
			return 0;

		lua_pushboolean(L, m_pHDFile->GetHDTable(PAS(L, 1)).SetColumnProperty(PAI(L, 2), PAS(L, 3), PAS(L, 4)));
		return 1;
	}

	//lua用法:  val = _data:get_table_header(tb, cn, pn);
	virtual int get_table_header(lua_State* L)
	{
		if(!m_pHDFile->HaveTable(PAS(L, 1)))
			return 0;

		lua_pushstring(L, m_pHDFile->GetHDTable(PAS(L, 1)).GetColumnProperty(PAI(L, 2), PAS(L, 3)));
		return 1;
	}

	virtual int add_table(lua_State* L)
	{
		if(!lua_isstring(L, 1))
			return 0;

		m_pHDFile->GetHDTable(PAS(L, 1));
		lua_pushboolean(L, true);
		return 1;
	}

	virtual int add_row(lua_State* L)
	{
		if(!m_pHDFile->HaveTable(PAS(L, 1)))
			return 0;
		CHDTable& table = m_pHDFile->GetHDTable(PAS(L, 1));
			
		int t = lua_gettop(L);
		int nIndex = table.InsertItem();
		lua_pushnil(L);  /* first key */
		while (lua_next(L, 2) != 0) {     			
			table.SetItemText(nIndex, luaL_checkstring(L, -2), luaL_checkstring(L, -1));
			lua_pop(L, 1);  /* removes `value'; keeps `key' for next iteration */
		}
		lua_pop(L, 1);
		t = lua_gettop(L);
		return 0;
	}

protected:
	CHDFile*   m_pHDFile;
	bool	   m_bNeedDelete;
};


#ifdef _SUPPORT_ADOLIB
#include "Adolib.h"
class CLuaAdoLib
{
public:
	static const char className[];				//类名
	static Lunar<CLuaAdoLib>::RegType methods[];	//需要导出的函数

protected:
	long m_lDBSession;
public:
	CLuaAdoLib()
	{
		m_lDBSession = 0;
	}
	CLuaAdoLib(lua_State* L)
	{
		m_lDBSession = 0;
	}
	~CLuaAdoLib()
	{
		FreeDBSession(m_lDBSession);
	}

	int  open(lua_State* L)
	{
		FreeDBSession(m_lDBSession);

		m_lDBSession = CreateDBSession(PAS(L, 1));
		lua_pushboolean(L, m_lDBSession != 0);
		lua_pushstring(L, GetSessionError(m_lDBSession));
		return 2;
	}

	int  isopen(lua_State* L)
	{
		lua_pushboolean(L, m_lDBSession != 0);
		return 1;
	}

	int  close(lua_State* L)
	{
		lua_pushboolean(L, FreeDBSession(m_lDBSession));
		m_lDBSession = 0;
		return 1;
	}
	
	int  exec(lua_State* L)
	{
		if(m_lDBSession == 0)
		{
			lua_pushnil(L);
			lua_pushstring(L, "数据库未连接");
			return 2;
		}

		CHDFile* pdata = new CHDFile;
		if(!RunCmdHDFile(m_lDBSession, PAS(L, 1), *pdata))
		{
			delete pdata;
			lua_pushnil(L);
			lua_pushstring(L, GetSessionError(m_lDBSession));
			return 2;
		}

		CLuaHDFile* pluahdfile = new CLuaHDFile(pdata, true);
		Lunar<CLuaHDFile>::push(L, pluahdfile, true);
		lua_pushstring(L, GetSessionError(m_lDBSession));
		return 2;
	}
};
#endif

class CLuaControlsMan : public LuaControlInter, public CControlsMan
{
public:
	CLuaControlsMan(lua_State* L)
		:LuaControlInter(L)
	{

	}
	CLuaControlsMan()
		:LuaControlInter(NULL)
	{};
public:
	//设置控件的值
	virtual int  set_value(lua_State* L)
	{
		lua_pushboolean(L, SetControlVal(PAS(L, 1), PAS(L, 2)));					
		return 1;
	}

	//取控件的值
	virtual int  get_value(lua_State* L)
	{		
		lua_pushstring(L, GetControlVal(PAS(L, 1)));		
		return 1;
	}
	
	//取控件的详细数据
	virtual int get_data(lua_State* L)
	{
		CHDFile* pData = (CHDFile *)GetControlData(PAS(L, 1), PAS(L, 2));
		if(pData == NULL)
			return 0;
			
		CLuaHDFile*  pRetData = new CLuaHDFile(pData, true);		
		Lunar<CLuaHDFile>::push(L, pRetData, true);
		return 1;
	}
	
	virtual int set_text(lua_State* L)
	{
		if(lua_isuserdata(L, 2))
		{
			CHDFile* pFile = (CHDFile *)lua_touserdata(L, 2);
			lua_pushboolean(L, SetControlText(PAS(L, 1), pFile));			
		}
		else
			lua_pushboolean(L, SetControlText(PAS(L, 1), PAS(L, 2)));
		
		return 1;
	}

	virtual int get_text(lua_State* L)
	{
		lua_pushstring(L, GetControlText(PAS(L, 1)));
		return 1;
	}
	
	virtual int set_prop(lua_State* L)
	{
		if(lua_isuserdata(L, 2))
		{
			CLuaParam* pParam = Lunar<CLuaParam>::check(L, 2);
			if(pParam == NULL)
				lua_pushboolean(L, false);
			else
				lua_pushboolean(L, SetControlProperty(PAS(L, 1), pParam->GetCombineString().c_str()));
		}
		else
			lua_pushboolean(L, SetControlProperty(PAS(L, 1), PAS(L, 2)));
		
		return 1;
	}

	virtual int get_prop(lua_State* L)
	{
		lua_pushstring(L, GetControlProperty(PAS(L, 1)));
		return 1;
	}

	virtual int init_controls(lua_State* L)
	{
		lua_pushboolean(L, InitControls(PAS(L, 1)) > 0);	
		return 1;
	}
	
	virtual int  replace_value(lua_State* L)
	{
		lua_pushstring(L, ReplaceValue(PAS(L, 1)));		
		return 1;
	}

	virtual int  get_control_hwnd(lua_State* L)
	{
		CWnd* pWnd = this->GetControlWnd(PAS(L, 1));
		if(PAI(L, 2) == 1)
		{
			CWnd* p2 = NULL;
			if(pWnd)
				p2 = pWnd->GetParent();
			
			if(p2)
			{
				CSkinScrollWnd *pFrmWnd = (CSkinScrollWnd *)p2->GetParent();
				if(pFrmWnd && pFrmWnd->IsKindOf(RUNTIME_CLASS(CSkinScrollWnd)))
				{
					pWnd = pFrmWnd;
				}
			}
		}

		if(NULL == pWnd)
			lua_pushnumber(L, 0);
		else
			lua_pushnumber(L, (long)pWnd->GetSafeHwnd());

		return 1;
	}

	virtual int  create_control(lua_State* L)
	{
		lua_pushnumber(L, (lua_Number)CreateControl(PAS(L, 1), PAS(L, 2), PAS(L, 3)));
		return 1;
	}

	virtual int delete_control(lua_State* L)
	{
		lua_pushnumber(L, DeleteControl(PAS(L, 1)));
		return 1;
	}

	virtual int  message_box(lua_State* L)
	{
		if(m_pParent == NULL)
			return 0;

		lua_pushnumber(L, m_pParent->MessageBox(PAS(L, 1), lua_isnoneornil(L, 2) ? NULL : PAS(L, 2), PAI(L, 3)));
		
		return 1;
	}

	virtual int CheckRadioButton(lua_State* L)
	{
		lua_pushnumber(L, 1);//CheckRadioButton(PAI(L, 1), PAI(L, 2), PAI(L, 3)));
		return 1;
	}

	//取得当前焦点控件
	virtual int get_focus_ctrl(lua_State* L)
	{
		HWND hFocus = GetFocus();			
		if(!::IsChild(m_hWnd, hFocus))
		{
			lua_pushstring(L, "");
			lua_pushnumber(L, -1000);
			return 2;
		}
		
		UINT uID = ::GetDlgCtrlID(hFocus);
		const char* pszName = GetControlName(uID);
		lua_pushstring(L, pszName ? pszName : "");
		lua_pushnumber(L, uID);
		return 2;
	}
	// set_ctrl_change('test', ANCHOR_LEFT)
	// set_ctrl_change('_self', 0);	//更新所有控件的位置
	virtual int set_ctrl_anchor(lua_State* L)
	{	
		CWnd* pWnd = GetControlWnd(PAS(L, 1));
		if(pWnd == NULL || !pWnd->GetSafeHwnd())
			return 0;
		
		if(m_pParent && m_pParent->GetSafeHwnd() == pWnd->GetSafeHwnd())
		{
			UpdateAll();
			lua_pushboolean(L, TRUE);
			return 1;
		}

		CWnd *p2 = pWnd->GetParent();
		if(p2)
		{
			CSkinScrollWnd *pFrmWnd = (CSkinScrollWnd *)p2->GetParent();
			if(pFrmWnd && pFrmWnd->IsKindOf(RUNTIME_CLASS(CSkinScrollWnd)))
			{
				pWnd = pFrmWnd;
			}
		}

		lua_pushboolean(L, this->Add(pWnd->GetSafeHwnd(), (UINT)PAI(L, 2)));
		return 1;		
	}
	//弹出菜单 调用方式 win:track_popup_menu(menuid, submenu, x, y);
	virtual int track_popup_menu(lua_State* L)
	{
		CMenu menu;
		if(!menu.LoadMenu(PAI(L, 1)))
			return 0;

		CMenu* pPop = &menu;
		if(!lua_isnoneornil(L, 2) && PAI(L, 2) >= 0)
			pPop = menu.GetSubMenu(PAI(L, 2));

		if(pPop == NULL)
			return 0;

		int x(0), y(0);
		POINT point;
		::GetCursorPos(&point);
		x = point.x;
		y = point.y;

		if(!lua_isnoneornil(L, 3))
			x = PAI(L, 3);

		if(!lua_isnoneornil(L, 4))
			y = PAI(L, 4);
		BOOL bRet = pPop->TrackPopupMenu(TPM_LEFTALIGN, x, y, this->GetParentWnd(), NULL);
		lua_pushboolean(L, bRet);
		return 1;
	}
	//调要文件窗口
	virtual int filedialog(lua_State* L)
	{
		CFileDialog dlg(TRUE);
		dlg.DoModal();
		return 0;
	}

	//控件改名
	virtual int change_ctrl_name(lua_State* L)
	{
		lua_pushnumber(L, this->ChangeControlName(PAS(L, 1), PAS(L, 2)));
		return 1;
	}

	virtual int is_point_in_ctrl(lua_State* L)
	{	
		CWnd* pCtrl = GetControl(PAS(L, 3));		
		CWnd* pParent = GetParentWnd();
		if(pCtrl == NULL || pParent == NULL)
			return 0;

		POINT point;
		point.x = PAI(L, 1);
		point.y = PAI(L, 2);
		CRect rc;
		pCtrl->GetWindowRect(&rc);
		pParent->ScreenToClient(&rc);

		lua_pushboolean(L, rc.PtInRect(point));
		return 1;
	}
};

#pragma pack()
#endif //__LUA_CONTROL_MAN_H__

#endif