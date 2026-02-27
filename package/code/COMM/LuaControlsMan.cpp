
#include "stdafx.h"
#ifdef _HXUI
#include "LuaControlsMan.h"

const char CLuaDataTable::className[] = "DATATABLE";

Lunar<CLuaDataTable>::RegType CLuaDataTable::methods[] =
{
	method(CLuaDataTable, get_rows),
	method(CLuaDataTable, get_itemtext),
	method(CLuaDataTable, find_itemex),
	method(CLuaDataTable, set_itemtext),
	method(CLuaDataTable, find_column),
	method(CLuaDataTable, get_opt),
	method(CLuaDataTable, set_opt),
	{0, 0}
};

const char CLuaParam::className[] = "PARAM";

Lunar<CLuaParam>::RegType CLuaParam::methods[] =
{
	method(CLuaParam, empty),
	method(CLuaParam, parse_string),
	method(CLuaParam, set_opt),
	method(CLuaParam, get_opt),
	method(CLuaParam, get_string),
	{0, 0}
};



const char CLuaHDFile::className[] = "HDFILE";

Lunar<CLuaHDFile>::RegType CLuaHDFile::methods[] =
{		
	method(CLuaHDFile, clone),
	method(CLuaHDFile, get_rawdata),
	method(CLuaHDFile, set_rawdata),

	method(CLuaHDFile, set_globalval),
	method(CLuaHDFile, get_globalval),
	
	
	method(CLuaHDFile, add_table),
	method(CLuaHDFile, add_row),
	method(CLuaHDFile, have_table),
	method(CLuaHDFile, create_table),
	method(CLuaHDFile, insert_item),
	method(CLuaHDFile, delete_item),
	method(CLuaHDFile, DeleteAllItems),
	

	method(CLuaHDFile, get_table_info),
	method(CLuaHDFile, set_table_info),	
	method(CLuaHDFile, get_table_item_text),
	method(CLuaHDFile, set_table_item_text),
	method(CLuaHDFile, get_table_item_prop),
	method(CLuaHDFile, set_table_item_prop),
	

	method(CLuaHDFile, get_table_header),
	method(CLuaHDFile, set_table_header),
	{0, 0}
};

#ifdef _SUPPORT_ADOLIB
const char CLuaAdoLib::className[] = "LuaAdo";
Lunar<CLuaAdoLib>::RegType CLuaAdoLib::methods[] = 
{
	method(CLuaAdoLib, open),
	method(CLuaAdoLib, isopen),
	method(CLuaAdoLib, close),
	method(CLuaAdoLib, exec),
	{0, 0}
};
#endif

//////////////////////////////////////////////////////////////////////////
BOOL RegisterFunc(lua_State* L, void* pUpData, lua_CFunction pfn, LPCTSTR lpszName)
{
	if(L == NULL)
		return FALSE;
	
	if(pfn == NULL)
	{
		lua_pushnil(L);
	}
	else
	{
		lua_pushlightuserdata(L, pUpData);
		lua_pushcclosure(L, pfn, 1);		
	}
	lua_setglobal(L, lpszName);
	return TRUE;
}

//返回两个参数
//return1 请求字符串，超时情况返回nil
//return2 true/false  true 正常情况，false，线程即将关闭
//////////////////////////////////////////////////////////////////////////
#endif