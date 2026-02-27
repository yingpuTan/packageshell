#ifndef __LUA_CONTROL_MAN_H__
#define __LUA_CONTROL_MAN_H__

//#include "param.h"
#include "HDFile.h"
#include "HexinPacket.h"
#include "MultiLang.h"
#include "Luna.h"

#if 0

#define method(class, name) {#name, &class::name}
#define DECLARE_INTER(name) \
	virtual int name(lua_State* L) {return 0;}

#define PAI(L, n) (long)(lua_gettop(L) >= abs(n) && lua_isnumber(L, n) \
									? luaL_checknumber((L), (n)) : 0)	//取整数的参数

#define PAS(L, n) (lua_gettop(L) >= abs(n) && lua_isstring(L, n) \
									? luaL_checkstring((L), (n)) : "")		//取字符串参数

#define PASL(L, n) (lua_gettop(L) >= abs(n) && lua_isstring(L, n) \
									? lua_strlen(L, n) : 0)		//取字符串的长度

#define PAD(L, n) (double)(lua_gettop(L) >= abs(n)  && lua_isnumber(L, n) \
									? luaL_checknumber((L), (n)) : 0.0f) //取浮点型参数
#endif
//注册需要的全局函数
int  RegistGlobalFunc(lua_State* L);

class CLuaHexinPacket : public CHexinPacket
{
public:
	static const char className[];				//类名
	static Lunar<CLuaHexinPacket>::RegType methods[];	//需要导出的函数

public:
	CLuaHexinPacket() {};
	CLuaHexinPacket(lua_State* L) {};
	virtual ~CLuaHexinPacket()
	{

	}

	int empty(lua_State* L)
	{
		this->Empty();
		return 0;
	}

	int setdata(lua_State* L)
	{
		int nType = lua_type(L, 2);
		if(nType == LUA_TUSERDATA || nType == LUA_TTABLE)	//这两种数据的长度不能用lua_strlen取，有问题
		{
			lua_pushboolean(L, 0);
			return 1;
		}
		if(lua_isnumber(L, 1))
		{
			lua_pushboolean(L, SetFieldValue((DWORD)PAI(L, 1), PAS(L, 2), lua_strlen(L, 2)));
			return 1;
		}

		lua_pushboolean(L, SetFieldValue(PAS(L, 1), PAS(L, 2), lua_strlen(L, 2)));
		return 1;
	}


	int getdata(lua_State* L)
	{
		if(lua_isnumber(L, 1))
		{
			return getdata_n(L);
		}

		long lLen = GetFieldLength(PAS(L, 1));
		const char* pData = GetFieldValue(PAS(L, 1));
		if(lLen <= 0 || pData == NULL)
			lua_pushnil(L);
		else
			lua_pushlstring(L, pData, lLen);
		return 1;
	}

	int getdata_n(lua_State* L)
	{
		long lLen = GetFieldLength((DWORD)PAI(L, 1));
		const char* pData = GetFieldValue((DWORD)PAI(L, 1));
		if(lLen <= 0 || pData == NULL)
			lua_pushnil(L);
		else
			lua_pushlstring(L, pData, lLen);
		return 1;
	}

	/*对数据打包
	 *param1 bool 是否压缩数据
	 *param2 bool 是否是transmid包
	 */
	int packet(lua_State* L)
	{		
		int bZip = 0;
		if(lua_isboolean(L, 1))
			bZip = lua_toboolean(L, 1);

		bool bIsTransmid = false;
		if(lua_isboolean(L, 2))
			bIsTransmid = lua_toboolean(L, 2);

		long lSize = this->GetBufferSize();
		CSmartBuffer bf(lSize);
		bf.AllocBuffer(lSize);

		if(bIsTransmid)
			this->PacketTransMidData(bf.GetBuffer(), lSize, bZip);
		else
			this->PacketData(bf.GetBuffer(), lSize, bZip);

		lua_pushlstring(L, bf.GetBuffer(), lSize);
		return 1;
	}

	int unpacket(lua_State* L)
	{
		if(CHexinPacket::IsHexinPacket((char *)PAS(L, 1), lua_strlen(L, 1)))
			lua_pushboolean(L, UnpacketData((char *)PAS(L, 1), lua_strlen(L, 1)));
		else
			lua_pushboolean(L, UnpacketTransMidData((char *)PAS(L, 1), lua_strlen(L, 1)));
			
		return 1;
	}
	int clone(lua_State* L)
	{
		CLuaHexinPacket *pNew = new CLuaHexinPacket;
		pNew->dup(this);
		Lunar<CLuaHexinPacket>::push(L, pNew, TRUE);
		return 1;
	}
};

#ifdef __PARAM_H__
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

	virtual int parse_string(lua_State* L)
	{
		Empty();
		SplitString(m_data, PAS(L, 1));
		return 0;
	}

	virtual int set_opt(lua_State* L)
	{
		SetOpt(PAS(L, 1), PAS(L, 2), lua_strlen(L, 2));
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
#endif

class CLuaIniFile
{
protected:
	bool		m_bNeedDelete;
	Inifile*	m_pIniFile;
public:
	static const char className[];					//类名
	static Lunar<CLuaIniFile>::RegType methods[];	//需要导出的函数

	CLuaIniFile(lua_State* L) {	// 不允许从脚本创建对象
		ASSERT(0);	
	}
	CLuaIniFile(Inifile* pIniFile, bool bNeedDel = false)
		:m_bNeedDelete(bNeedDel)
	{
		ASSERT(pIniFile);
		m_pIniFile = pIniFile;	
	}
	virtual ~CLuaIniFile()
	{
		if(m_bNeedDelete && m_pIniFile)
			delete m_pIniFile;

	}
	int get_data(lua_State* L)
	{
		lua_pushstring(L, m_pIniFile->get_data(PAS(L, 1), PAS(L, 2), PAS(L, 3)));
		return 1;
	}	
};


class  CLuaHDTable
{
public:	
	static const char className[];					//类名
	static Lunar<CLuaHDTable>::RegType methods[];	//需要导出的函数

protected:
	CHDTable* m_pTable;
public:	
	CLuaHDTable(lua_State* L)
		:m_pTable(NULL)
	{
	}

	CLuaHDTable(CHDTable* pTable)
		:m_pTable(pTable)
	{		
	}
	
	virtual ~CLuaHDTable()
	{
		
	}

	virtual int insert_item(lua_State* L)
	{
		if(m_pTable == NULL)
			return 0;

		lua_pushnumber(L, m_pTable->InsertItem());
		return 1;
	}

	virtual int delete_item(lua_State* L)
	{
		if(m_pTable == NULL)
			return 0;

		lua_pushboolean(L, m_pTable->DeleteItem(PAI(L, 1)));
		return 1;
	}

	virtual int DeleteAllItems(lua_State* L)
	{
		if(m_pTable == NULL)
			return 0;

		m_pTable->DeleteAllItems();
		return 0;
	}

	virtual int get_table_info(lua_State* L)
	{
		if(m_pTable == NULL)
			return 0;

		lua_pushnumber(L, m_pTable->GetColumnNumber());
		lua_pushnumber(L, m_pTable->GetItemCount());
		return 2;
	}

	//设置表的列数和行数，如果行数参数为nil，那么保持当前的，否则扩大或缩小到指定的行数
	//如果表不存在，那么新建一个
	virtual int set_table_info(lua_State* L)
	{
		if(m_pTable == NULL)
			return 0;

		CHDTable& table = *m_pTable;
		table.SetColumnNumber(PAI(L, 1));		
		if(!lua_isnoneornil(L, 2))
		{
			int olditem = table.GetItemCount();
			int newitem = PAI(L, 2);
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
		if(m_pTable == NULL)
			return 0;
		
		int nItem = PAI(L, 1);
		const char* pszColName = PAS(L, 2);
		CHDTable& table = *m_pTable;
		if(PAI(L, 3) == 1)
		{
			CString strText = table.GetItemText(nItem, pszColName);
			lua_pushlstring(L, strText, strText.GetLength());
		}		
		else
		{
			lua_pushstring(L, table.GetItemText(nItem, pszColName));	
		}
		return 1;
	}

	virtual int set_table_item_text(lua_State* L)
	{
		if(m_pTable == NULL)
			return 0;

		lua_pushboolean(L, m_pTable->SetItemText(PAI(L, 1), PAS(L, 2), PAS(L, 3)));
		return 1;
	}

	virtual int get_table_item_prop(lua_State* L)
	{
		if(m_pTable == NULL)
			return 0;

		if(PAI(L, 1) < 0 || PAI(L, 1) >= m_pTable->GetItemCount())
			return 0;
#ifdef STD_WORK
		lua_pushstring(L, m_pTable->GetItemProperty(PAI(L, 1), PAS(L, 2)).c_str());	
#else
		lua_pushstring(L, m_pTable->GetItemProperty(PAI(L, 1), PAS(L, 2)));
#endif
		return 1;
	}

	virtual int set_table_item_prop(lua_State* L)
	{
		if(m_pTable == NULL)
			return 0;

		if(PAI(L, 1) < 0 || PAI(L, 1) >= m_pTable->GetItemCount())
			return 0;

		lua_pushboolean(L, m_pTable->SetItemProperty(PAI(L, 1), PAS(L, 2), PAS(L, 3)));
		return 1;
	}

	//lua用法:  _data:set_table_header(tb, cn, pn, val);
	virtual int set_table_header(lua_State* L)
	{
		if(m_pTable == NULL)
			return 0;

		lua_pushboolean(L, m_pTable->SetColumnProperty(PAI(L, 1), PAS(L, 2), PAS(L, 3)));
		return 1;
	}

	//lua用法:  val = _data:get_table_header(tb, cn, pn);
	virtual int get_table_header(lua_State* L)
	{
		if(m_pTable == NULL)
			return 0;
#ifdef STD_WORK
		lua_pushstring(L, m_pTable->GetColumnProperty(PAI(L, 1), PAS(L, 2)).c_str());
#else
		lua_pushstring(L, m_pTable->GetColumnProperty(PAI(L, 1), PAS(L, 2)));
#endif
		
		return 1;
	}


	virtual int add_row(lua_State* L)
	{
		if(m_pTable == NULL)
			return 0;
		CHDTable& table = *m_pTable;
			
		int t = lua_gettop(L);
		int nIndex = table.InsertItem();
		lua_pushnil(L);  /* first key */
		while (lua_next(L, 1) != 0) {     			
			table.SetItemText(nIndex, luaL_checkstring(L, -2), luaL_checkstring(L, -1));
			lua_pop(L, 1);  /* removes `value'; keeps `key' for next iteration */
		}
		lua_pop(L, 1);
		t = lua_gettop(L);
		return 0;
	}
};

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
	
	virtual int get_table(lua_State* L)
	{
		CHDTable& table = m_pHDFile->GetHDTable(PAS(L, 1));
		Lunar<CLuaHDTable>::push(L, new CLuaHDTable(&table), true);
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
		
		int nItem = PAI(L, 2);
		const char* pszColName = PAS(L, 3);
		CHDTable& table = m_pHDFile->GetHDTable(PAS(L, 1));
		if(PAI(L, 4) == 1)
		{
			CString strText = table.GetItemText(nItem, pszColName);
			lua_pushlstring(L, strText, strText.GetLength());
		}		
		else
		{
			lua_pushstring(L, table.GetItemText(nItem, pszColName));	
		}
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
#ifdef STD_WORK
		lua_pushstring(L, m_pHDFile->GetHDTable(PAS(L, 1)).GetItemProperty(PAI(L, 2), PAS(L, 3)).c_str());	
#else
		lua_pushstring(L, m_pHDFile->GetHDTable(PAS(L, 1)).GetItemProperty(PAI(L, 2), PAS(L, 3)));
#endif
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
#ifdef STD_WORK
		lua_pushstring(L, m_pHDFile->GetHDTable(PAS(L, 1)).GetColumnProperty(PAI(L, 2), PAS(L, 3)).c_str());
#else
		lua_pushstring(L, m_pHDFile->GetHDTable(PAS(L, 1)).GetColumnProperty(PAI(L, 2), PAS(L, 3)));
#endif
		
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
		
		m_lDBSession = CreateDBSession(PAS(L, 1), PAI(L, 2));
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
	
	int getLastError(lua_State* L)
	{
		lua_pushstring(L, GetSessionError(m_lDBSession));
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

#endif //__LUA_CONTROL_MAN_H__

