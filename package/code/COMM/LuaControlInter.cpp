
#include "stdafx.h"
#ifdef _HXUI
#include "LuaControlInter.h"

const char LuaControlInter::className[] = "LucControlMan";

Lunar<LuaControlInter>::RegType LuaControlInter::methods[] =
{

	method(LuaControlInter, set_value),
	method(LuaControlInter, get_value),
	method(LuaControlInter, get_data),
	method(LuaControlInter, set_text),
	method(LuaControlInter, get_text),
	method(LuaControlInter, set_prop),
	method(LuaControlInter, get_prop),
	method(LuaControlInter, init_controls),
	method(LuaControlInter, replace_value),
	method(LuaControlInter, message_box),	
	method(LuaControlInter, track_popup_menu),		
	method(LuaControlInter, get_control_hwnd),		
	method(LuaControlInter, create_control),			
	method(LuaControlInter, delete_control),			
	method(LuaControlInter, filedialog),	
	method(LuaControlInter, CheckRadioButton),	
	method(LuaControlInter, set_ctrl_anchor),
	method(LuaControlInter, get_focus_ctrl),	
	method(LuaControlInter, change_ctrl_name),	
	method(LuaControlInter, get_root_element),	
	method(LuaControlInter, element_bind_event),	
	method(LuaControlInter, is_point_in_ctrl),	
	{0, 0}
};



const char HDFileInter::className[] = "HDFileInter";

Lunar<HDFileInter>::RegType HDFileInter::methods[] =
{		
	method(HDFileInter, get_rawdata),

	method(HDFileInter, set_globalval),
	method(HDFileInter, get_globalval),
	
	method(HDFileInter, have_table),
	method(HDFileInter, get_table_info),
	method(HDFileInter, get_table_item),
	method(HDFileInter, set_table_item),

	method(HDFileInter, get_table_header),
	method(HDFileInter, set_table_header),
	{0, 0}
};

#endif