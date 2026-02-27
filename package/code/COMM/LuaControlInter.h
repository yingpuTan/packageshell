#ifdef _HXUI
#ifndef __LUA_CONTROL_INTER_H__
#define __LUA_CONTROL_INTER_H__
#include "mfcui/lua/luna.h"
extern "C" {
#include "mfcui/lua/lualib.h"
}

class LuaControlInter
{
public:
	static const char className[];					//类名
	static Lunar<LuaControlInter>::RegType methods[];	//需要导出的函数

public:
	LuaControlInter(lua_State *L){};
	LuaControlInter(){};

	//设置控件的值
	DECLARE_INTER(set_value);	
	
	//取控件的值
	DECLARE_INTER(get_value);

	//取控件详细数据
	DECLARE_INTER(get_data);
	
	//设置控件的显示文本，很多控件调用该函数的效果可能和set_value相同
	DECLARE_INTER(set_text);
	
	//取控件的文本值
	DECLARE_INTER(get_text);
	//设置控件的属性
	DECLARE_INTER(set_prop);

	//取控件属性
	DECLARE_INTER(get_prop);

	//初始化控件
	DECLARE_INTER(init_controls);

	//用控件的值替换字符串中的占位符
	DECLARE_INTER(replace_value);

	//用控件的值替换字符串中的占位符
	DECLARE_INTER(get_control_hwnd);
	
	//message_box
	DECLARE_INTER(message_box)

	//生成弹出菜单
	DECLARE_INTER(track_popup_menu)
	
	//动态生成控件
	DECLARE_INTER(create_control)

	//删除一个控件
	DECLARE_INTER(delete_control)

	DECLARE_INTER(filedialog)

	DECLARE_INTER(CheckRadioButton)

	//设置控件的停靠位置
	DECLARE_INTER(set_ctrl_anchor)

	//取到当前焦点的控件名
	DECLARE_INTER(get_focus_ctrl)

	//控件改名
	DECLARE_INTER(change_ctrl_name)

	//控件改名
	DECLARE_INTER(get_root_element)

	//绑定消息处理
	DECLARE_INTER(element_bind_event)

	//判断一个点是否在指定的控件中
	DECLARE_INTER(is_point_in_ctrl)
	
};


//HDFile 类的lua导出
class HDFileInter
{
public:
	static const char className[];					//类名
	static Lunar<HDFileInter>::RegType methods[];	//需要导出的函数

public:
	HDFileInter(lua_State *L){};
	HDFileInter(){};

	DECLARE_INTER(get_rawdata)		//得到原始数据

	DECLARE_INTER(set_globalval)	//给全局变量赋值
	DECLARE_INTER(get_globalval)	//取全局变量的值

	DECLARE_INTER(have_table)		//判断一个表是否存在
	DECLARE_INTER(get_table_info)	//取得一个表的行、列数
	DECLARE_INTER(get_table_item)	//取单元格的值
	DECLARE_INTER(set_table_item)	//设置单元格的值

	DECLARE_INTER(get_table_header)	//取表格列头的信息
	DECLARE_INTER(set_table_header)	//设置表格列头的信息
};


#endif //__LUA_CONTROL_INTER_H__
#endif