#ifndef __BASE_WND_HANDLE_H__
#define __BASE_WND_HANDLE_H__

#include "Param.h"
#include "..\odlib\skinscrollwnd.h"
#pragma pack(1)
#define  PROP_TRUE		_T("1")
#define  PROP_FALSE		_T("0")

#define  PROP_VISIBLE		_T("visible")		//显示或隐藏空间， 0隐藏，其他显示
#define  PROP_SHOW_MIN		_T("showmin")		//最小化窗口
#define  PROP_SHOW_MAX		_T("showmax")		//最大化窗口
#define  PROP_RESTORE		_T("restore")		//restore窗口
#define  PROP_POS			_T("pos")			//移动控件位置
#define  PROP_ENABLE		_T("enable")		//Enable/Disable 控件 0 disable, 其他 ENABLE
#define  PROP_SETSEL		_T("setsel")		//设置选中的文本 start,end
#define  PROP_SETFOCUS		_T("focus")			//设置当前控件为焦点
#define  PROP_SETSTYLE		_T("style")			//设置窗口属性
#define  PROP_SETSTYLEEX	_T("styleex")		//设置扩展属性
#define  PROP_INVALIDATE	_T("invalidate")	//使控件无效，强制刷新

#define  PROP_CHG_VIEW		_T("chgview")		//改变控件的相对位置 win:set_prop('t', 'chgview=oldctrl, newctrl')

#define  PROP_BK_COLOR		_T("bkcolor")		//背景色
#define  PROP_BK_COLOR_IN   _T("bkclr_in")		//鼠标在上面的背景色
#define  PROP_BK_COLOR_OUT  _T("bkclr_out")		//正常的鼠标颜色
#define  PROP_BK_COLOR_FOCUS _T("bkcol_focus")	//有焦点时候的背景色

#define  PROP_TEXT_COLOR	_T("textcolor")		//文本颜色
#define  PROP_TEXT_BK_COLOR	_T("textbkcolor")	//文本部分背景色
#define  PROP_TEXT_COLOR_IN	_T("textclr_in")		//文本颜色
#define  PROP_TEXT_COLOR_OUT _T("textclr_out")		//文本颜色
#define  PROP_TEXT_COLOR_FOCUS	_T("textclr_focus")	//获得焦点状态文本颜色

#define  PROP_BTN_SET_ICON  _T("icon")
#define  PROP_BTN_SET_BMP   _T("bmp")			//设定按钮图片ID

#define  PROP_BOLD_TEXT		_T("boldtext")		//是否粗体显示
#define  PROP_FONT_SIZE		_T("fontsize")		//label的字体大小
#define  PROP_FONT_FACE		_T("fontface")		//设置字体
#define  PROP_DYN_BORDER	_T("dynborder")		//label特殊的动态border
#define  PROP_BORDER		_T("border")		//设置边框颜色,大小,格式: color, width, height
#define  PROP_FRAMERATE		_T("framerate")		//设置html drawer的时间循环
#define  PROP_WRAPTEXT		_T("wraptext")		//设置是否使用wraptext
#define  PROP_FLAT			_T("flat")			//是否平面控件

#define  PROP_NUMBER_EDIT	_T("numedit")		//是否是数字输入框，只对EDIT有效
#define  PROP_RIGHT_EDIT	_T("rightedit")		//是否自动有对齐输入框，只对EDIT有效
#define  PROP_SPACE_EDIT	_T("spaceedit")		//是否有千分位的输入框，只对EDIT有效

//Table专用属性
#define  PROP_TABLE_HEADER		_T("headtb")		//设置列表的表头设置
#define  PROP_TABLE_FIXCOUNT	_T("fixcount")		//设置固定列的数量
#define  PROP_TABLE_CHECKBOX	_T("tbcheck")		//设置表格是否有checkbox
#define  PROP_AUTO_SCROLL_END	_T("autoscend")		//自动滚动到结尾
#define	 PROP_TABLE_SET_IMAGE	_T("setimage")		//设置全局的图标列表
#define  PROP_TABLE_AUTOSIZE	_T("autosizecol")	//显示数据的时候自动调整列的宽度
#define  PROP_TABLE_ROW_HEIGHT  _T("row_height")	//设置列表的行高
#define	 PROP_TABLE_EXTEND_ROW  _T("row_extend")	//行扩展模式，一行有两个数据
#define  PROP_TABLE_EXTEND_NAME _T("extend_name")	//扩展数据列名
#define  PROP_TABLE_LINE_STYLE  _T("line_style")	//列表线的属性

//对话框属性
#define  PROP_DLG_CLOSE			_T("close")			//关闭对话框，值作为返回值
#define  PROP_DLG_CTRLCHANGE	_T("dlg_msg")		//向对话框控件发送消息
#define  PROP_DLG_REAL_WIDTH	_T("dlg_real_width") //设置对话框的真实宽度，便于滚动
#define  PROP_DLG_REAL_HEIGHT	_T("dlg_real_height")//设置对话框的真实高度，便于滚动
#define  PROP_DLG_NOTIFY_PARENT _T("dlg_notify_parent") //向父窗口发送消息
#define  PROP_DLG_MASK_OK_CANCEL _T("dlg_mask_ok_cancel")	//设置是否屏蔽掉回车和ESC按键
#define  PROP_DLG_MASK_OK		 _T("dlg_mask_ok")			//设置是否屏蔽掉回车
#define  PROP_DLG_MASK_CANCEL	 _T("dlg_mask_cancel")		//设置是否屏蔽掉ESC按键
#define  PROP_DLG_BKBMP			 _T("bkbmp")				//对话框背景图片，格式是bmp资源的值
#define  PROP_DLG_NOTIFY		 _T("dlg_notify")			//父窗口向子窗口发送消息

//taskbarnotifier 属性
#define  TN_SKIN				_T("skin")			//设置背景图片,使用bitmap格式的资源
#define  TN_SKIN_FN				_T("skin_fn")		//设置背景，指定一个文件
#define  TN_TEXTPOS				_T("textpos")		//文本位置
#define  TN_STAYTIME			_T("staytime")		//停留时间（ms）
#define  TN_SHOWSPEED			_T("showspeed")		//显示速度
#define  TN_FONT				_T("font")			//设置字体

//CluaCtrl属性
#define  PROP_LUA_CTRL_SCRIPT	_T("lc_script")		//指定控件的处理脚本

//功能菜单设置
#define  PROP_TREE_MENU_ID		_T("tree_menu_id")	//只对功能栏有效
//combox专用属性
#define  PROP_DROPPED_WIDTH     _T("dpwidth")		//下拉列表的宽度

//SplitterContainer使用的属性
#define  PROP_CREATE	_T("create")				//创建控件

		
#define  POS_LEFT		_T("left")
#define  POS_RIGHT		_T("right")
#define  POS_TOP		_T("top")
#define  POS_BOTTOM		_T("bottom")

class CBaseWndHandle
{
public:
	static  void SetProperty(CWnd* pParent, CWnd* pWnd, const char* pszProp)
	{
		if(pParent == NULL || pWnd == NULL)
			return;
		
		CWnd *pOldWnd = pWnd;
		CWnd *p2 = pWnd->GetParent();
		if(p2)
		{
			CSkinScrollWnd *pFrmWnd = (CSkinScrollWnd *)p2->GetParent();
			if(pFrmWnd && pFrmWnd->IsKindOf(RUNTIME_CLASS(CSkinScrollWnd)))
			{
				pWnd = pFrmWnd;
			}
		}
		
		int nCount = 0;
		std::string  cmd;
		std::string  val;	
		CParam pm(pszProp);

		CStringMap& md = pm.GetData();
		CStringMap::iterator iter = md.begin();
		while(iter != md.end())
		{
			cmd = iter->first;
			val = iter->second;

			if(cmd == PROP_VISIBLE)
				pWnd->ShowWindow(val == PROP_FALSE ? SW_HIDE : SW_SHOW);
			else if(cmd == PROP_SHOW_MIN)
				pWnd->ShowWindow(SW_SHOWMINIMIZED);
			else if(cmd == PROP_SHOW_MAX)
				pWnd->ShowWindow(SW_SHOWMAXIMIZED);
			else if(cmd == PROP_RESTORE)
				pWnd->ShowWindow(SW_RESTORE);
			else if(cmd == PROP_ENABLE)
				pWnd->EnableWindow(val != PROP_FALSE);
			else if(cmd == PROP_POS)
				SetWndPos(pParent, pWnd, val.c_str());
			else if(cmd == PROP_SETSEL)
				SetCurSel(pParent, pWnd, val.c_str());
			else if(cmd == PROP_SETFOCUS)
			{
				pOldWnd->SetFocus();
			}
			else if(cmd == PROP_CHG_VIEW)
			{
				ChangeView(pParent, pWnd, val.c_str());
			}
			else if(cmd == PROP_SETSTYLE)
			{
				pWnd->ModifyStyle(0xFFFFFFFF, (DWORD)atol(val.c_str()));
			}
			else if(cmd == PROP_SETSTYLEEX)
			{
				pWnd->ModifyStyleEx(0, (DWORD)atol(val.c_str()));
			}
			else if(cmd == PROP_INVALIDATE)
			{
				pWnd->Invalidate();
			}
			iter++;
			nCount ++;
		}

		return;
	}

	static  std::string GetProperty(CWnd* pParent, CWnd* pWnd)
	{
		CParam param;
		if(pWnd == NULL)
			return "";

		param.SetOpt("enable",  pWnd->IsWindowEnabled());
		param.SetOpt("visible", pWnd->IsWindowVisible());
		param.SetOpt("style",   (long)pWnd->GetStyle());
		param.SetOpt("styleex", (long)pWnd->GetExStyle());
		
		CRect rt;
		pWnd->GetWindowRect(rt);

		//如果窗口是自己，那么就不要进行坐标转换了
		if(pParent->GetSafeHwnd() != pWnd->GetSafeHwnd())
		{
			param.SetOpt("d_left", rt.left);
			param.SetOpt("d_top",  rt.top);
			param.SetOpt("d_right", rt.right);
			param.SetOpt("d_bottom", rt.bottom);
			pParent->ScreenToClient(rt);
		}
		else
		{
			CRect clientrc;
			pWnd->GetClientRect(clientrc);
			param.SetOpt("c_height", clientrc.Height());
			param.SetOpt("c_width", clientrc.Width());
		}


		param.SetOpt("left", rt.left);
		param.SetOpt("top",  rt.top);
		param.SetOpt("right", rt.right);
		param.SetOpt("bottom", rt.bottom);
		param.SetOpt("height", rt.Height());
		param.SetOpt("width",  rt.Width());

		return param.GetCombineString();		
	}

public:
	//设置控件的位置，现在可以有set_ctrl_anchor来替代
	static void SetWndPos(CWnd* pParent, CWnd* pWnd, LPCTSTR pszPos)
	{
		static CRegExp exPos1("\\(\\s*([-0-9]*)\\s*,\\s*([-0-9]*)\\s*,\\s*([-0-9]*)\\s*,\\s*([-0-9]*)\\s*\\)");
		static CRegExp exPos2("\\[\\s*([-0-9]*)\\s*,\\s*([-0-9]*)\\s*,\\s*([-0-9]*)\\s*,\\s*([-0-9]*)\\s*\\]");

	
		CRect rt;
		BOOL bMoved = FALSE;
		if(exPos1.Exec(pszPos))	//处理绝对位置的变动
		{
			pWnd->GetWindowRect(rt);
			pParent->ScreenToClient(rt);

			rt.left   = atol(exPos1.GetMatch(1));
			rt.top    = atol(exPos1.GetMatch(2));
			rt.right  = atol(exPos1.GetMatch(3));
			rt.bottom = atol(exPos1.GetMatch(4));

			bMoved = TRUE;
		}
		else if(exPos2.Exec(pszPos)) //处理相对位置
		{
			pWnd->GetWindowRect(rt);

			//如果窗口是自己，那么就不要进行坐标转换了
			if(pParent->GetSafeHwnd() != pWnd->GetSafeHwnd())
				pParent->ScreenToClient(rt);

			rt.left   += atol(exPos2.GetMatch(1));
			rt.top    += atol(exPos2.GetMatch(2));
			rt.right  += atol(exPos2.GetMatch(3));
			rt.bottom += atol(exPos2.GetMatch(4));

			bMoved = TRUE;
		}
		else 
		{
			int left(0), top(0), right(0), bottom(0);
			if(_tcsicmp(pszPos, POS_LEFT) == 0)
				left = 1;
			else if(_tcsicmp(pszPos, POS_RIGHT) == 0)
				right = 1;
			else if(_tcsicmp(pszPos, POS_TOP) == 0)
				top = 1;
			else if(_tcsicmp(pszPos, POS_BOTTOM) == 0)
				bottom = 1;

			if(left + top + right + bottom)
			{				
				CRect rcDlg;
				pWnd->GetWindowRect(rt);
				pParent->ScreenToClient(rt);				
				pParent->GetClientRect(rcDlg);
				
				rt.left = rcDlg.left * left + (1 - left) * rt.left;
				rt.top = rcDlg.top * top + (1 - top) * rt.top;
				rt.right = rcDlg.right * right + (1 - right) * rt.right;
				rt.bottom = rcDlg.bottom * bottom + (1 - bottom) * rt.bottom;
				
				bMoved = TRUE;
				
			}
		}

		

		pWnd->MoveWindow(rt);
		pWnd->Invalidate();
	}

	static void SetCurSel(CWnd* pParent, CWnd* pWnd, LPCTSTR pszSel)
	{
		static CRegExp exObj("([-0-9]+)\\s*,\\s*([-0-9]+)");
		if(pWnd && exObj.Exec(pszSel))
		{
			((CEdit *)pWnd)->SetSel(atol(exObj.GetMatch(1)), atol(exObj.GetMatch(2)));
			((CComboBox *)pWnd)->SetEditSel(atol(exObj.GetMatch(1)), atol(exObj.GetMatch(2)));
		}
	}

	//pszPos=(oldx, oldy):(newx, newy)
	static void ChangeView(CWnd* pParent, CWnd* pWnd, LPCTSTR pszPos)
	{
		static CRegExp exPos("\\(([0-9]+),([0-9]+)\\):\\(([0-9]+),([0-9]+)\\)");	
		CString strPos = pszPos;
		strPos.Remove(' ');
		if(exPos.Exec(strPos))
		{
			int nDeltX = atol(exPos.GetMatch(3)) - atol(exPos.GetMatch(1));
			int nDeltY = atol(exPos.GetMatch(4)) - atol(exPos.GetMatch(2));
			
			CRect rt;

			pWnd->GetWindowRect(rt);
			pParent->ScreenToClient(rt);

			rt.left += nDeltX;
			rt.right += nDeltX;
			rt.top += nDeltY;
			rt.bottom += nDeltY;

			pWnd->MoveWindow(rt, TRUE);
		}
	}
};
#pragma pack()
#endif //__BASE_WND_HANDLE_H__