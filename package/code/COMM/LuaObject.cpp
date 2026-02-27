
#include "stdafx.h"
#ifndef _NO_SUPPORT_LUA
#include "LuaObject.h"
#include "lfs.h"
#include "libhttp.h"

const char CLuaHexinPacket::className[] = "HexinPacket";
Lunar<CLuaHexinPacket>::RegType CLuaHexinPacket::methods[] =
{
	method(CLuaHexinPacket, empty),
	method(CLuaHexinPacket, setdata),
	method(CLuaHexinPacket, getdata),
	method(CLuaHexinPacket, packet),
	method(CLuaHexinPacket, unpacket),
	method(CLuaHexinPacket, clone),
	{0, 0}
};

#ifdef __PARAM_H__
const char CLuaParam::className[] = "PARAM";

Lunar<CLuaParam>::RegType CLuaParam::methods[] =
{

	method(CLuaParam, parse_string),
	method(CLuaParam, set_opt),
	method(CLuaParam, get_opt),
	method(CLuaParam, get_string),
	{0, 0}
};
#endif

const char CLuaIniFile::className[] = "INIFILE";

Lunar<CLuaIniFile>::RegType CLuaIniFile::methods[] =
{
	method(CLuaIniFile, get_data),
	{0, 0}
};


const char CLuaHDFile::className[] = "HDFILE";

Lunar<CLuaHDFile>::RegType CLuaHDFile::methods[] =
{		
	method(CLuaHDFile, release),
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
	method(CLuaHDFile, get_table),

	
	{0, 0}
};


const char CLuaHDTable::className[] = "HDTABLE";

Lunar<CLuaHDTable>::RegType CLuaHDTable::methods[] =
{		
	
	method(CLuaHDTable, add_row),	
	method(CLuaHDTable, insert_item),
	method(CLuaHDTable, delete_item),
	method(CLuaHDTable, DeleteAllItems),
	method(CLuaHDTable, get_table_info),
	method(CLuaHDTable, set_table_info),	
	method(CLuaHDTable, get_table_item_text),
	method(CLuaHDTable, set_table_item_text),
	method(CLuaHDTable, get_table_item_prop),
	method(CLuaHDTable, set_table_item_prop),
	
	
	method(CLuaHDTable, get_table_header),
	method(CLuaHDTable, set_table_header),
			
	{0, 0}
};
#ifndef _NO_SUPPORT_LUA

#ifdef _SUPPORT_ADOLIB
const char CLuaAdoLib::className[] = "LuaAdo";
Lunar<CLuaAdoLib>::RegType CLuaAdoLib::methods[] = 
{
	method(CLuaAdoLib, open),
		method(CLuaAdoLib, isopen),
		method(CLuaAdoLib, close),
		method(CLuaAdoLib, exec),
		method(CLuaAdoLib, getLastError),
	{0, 0}
};
#endif

#ifdef RSAKEY
/*****************rsa 加解密函数导出***********************************/
#include "security.h"
/** rsa 加密数据
  * p1 需要加密的数据
  * p2 加密用的RSA公钥
  * r1 成功返回加密后的数据，否则返回nil
  */
static int lua_rsa_encrypt(lua_State* L)
{
	const char* pszData = PAS(L, 1);
	size_t len = lua_strlen(L, 1);
	const char* pszKey  = PAS(L, 2);
	size_t keylen = lua_strlen(L, 2);
	unsigned char szOut[4096] = {0};
	size_t outLen = sizeof(szOut);
	if(Rx_EncryptPacket((unsigned char*)pszData, len, szOut, &outLen, (void *)pszKey) == S_OK)
	{
		lua_pushlstring(L, (const char *)szOut, outLen);
	}
	else
	{
		lua_pushnil(L);
	}
	return 1;
}

/** rsa 解密数据
  * p1 需要解密的数据
  * p2 加密用的RSA私钥
  * r1 成功返回加密后的数据，否则返回nil
  */
static int lua_rsa_decrypt(lua_State* L)
{
	const char* pszData = PAS(L, 1);
	size_t len = lua_strlen(L, 1);
	const char* pszKey  = PAS(L, 2);
	size_t keylen = lua_strlen(L, 2);
	unsigned char szOut[4096] = {0};
	size_t outLen = sizeof(szOut);
	if(Rx_DecryptPacket((unsigned char*)pszData, len, szOut, &outLen, (void *)pszKey) == S_OK)
	{
		lua_pushlstring(L, (const char *)szOut, outLen);
	}
	else
	{
		lua_pushnil(L);
	}
	return 1;
}

/* rsa做数字签名
 * p1 需要签名档数据
 * p2 需要签名的长度
 * p3 签名用的私钥
 * r1 签名后的数据，失败返回nil
 */
static int lua_signdata(lua_State* L)
{
	unsigned char szSign[512] = {0};
	unsigned int nSignLen = 0;
	if(Rx_SignPacket((BYTE*)PAS(L, 1), PAI(L, 2), szSign, &nSignLen, (void *)PAS(L, 3)) != S_OK)
		return 0;
	if(nSignLen == 0)
		return 0;
	lua_pushlstring(L, (const char *)szSign, nSignLen);
	return 1;
}

/* 取数据的md5
* p1 需要做md5的字符串
* r1 返回md5值，原始数据
*/
static int lua_md5sum(lua_State* L)
{
	unsigned char szDigest[32];
	if(DigestPacket_MD5((unsigned char *)PAS(L, 1), lua_strlen(L, 1), szDigest))
	{
		lua_pushlstring(L, (const char *)szDigest, 16);
		return 1;
	}
	
	return 0;
}

#endif //RSAKEY


/**********************base64 编码函数导出**********************************************/
#include "base64.h"
int lua_base64encode(lua_State* L)
{
	CBase64 base;
	CString strEncode = base.Encode((BYTE*)PAS(L, 1), lua_strlen(L, 1));
	lua_pushstring(L, strEncode);
	return 1;
}

int lua_base64decode(lua_State* L)
{
	CBase64 base;
	int     nRetLen = 0;
	PBYTE pdata = base.Decode((LPCTSTR)PAS(L, 1), lua_strlen(L, 1), nRetLen);
	if(pdata)
	{
		lua_pushlstring(L, (const char *)pdata, nRetLen);
		return 1;
	}
	return 0;
}
int lua_base64encode_ex(lua_State* L)
{
	CBase64Ex base;
	CString strEncode = base.Encode((BYTE*)PAS(L, 1), lua_strlen(L, 1));
	lua_pushstring(L, strEncode);
	return 1;
}

int lua_base64decode_ex(lua_State* L)
{
	CBase64Ex base;
	int     nRetLen = 0;
	PBYTE pdata = base.Decode((LPCTSTR)PAS(L, 1), lua_strlen(L, 1), nRetLen);
	if(pdata)
	{
		lua_pushlstring(L, (const char *)pdata, nRetLen);
		return 1;
	}
	return 0;
}
extern unsigned long GetMessageAuth(void* pBuffer, long lLength);
int lua_getmaa(lua_State* L)
{
	const char* pData = lua_tostring(L, 1);
	size_t len = lua_strlen(L, 1);

	lua_pushnumber(L, GetMessageAuth((void *)pData, len));
	return 1;
}


/**********************base64 编码函数导出**********************************************/
#include "tools.h"
static int lua_encodestr(lua_State* L)
{
	lua_pushstring(L, EncodeString(PAS(L, 1)));
	return 1;
}

static  int lua_decodestr(lua_State* L)
{
	lua_pushstring(L, DecodeString(PAS(L, 1)));
	return 1;
}

/* 将16进制字符串转换成二进制字符串
 *	输出缩短一半
 */
static int lua_converthex2string(lua_State* L)
{
	int    nLen = lua_strlen(L, 1);
	TCHAR* pOut = new TCHAR[nLen];
	memset(pOut, 0, nLen);
	ConvertHexToString(PAS(L, 1), nLen, pOut, nLen / 2);
	lua_pushlstring(L, pOut, nLen / 2);
	delete[] pOut;
	return 1;
}
/*
 *	将二进制字符串转换成用16禁止字符组成的字符串
 *  输出是输入字符串的2倍长度
 */
static int lua_convertstring2hex(lua_State* L)
{
	int nLen = lua_strlen(L, 1);
	TCHAR* pOut = new TCHAR[nLen * 2 + 1];
	ConvertStringToHex(PAS(L, 1), nLen, pOut, nLen * 2 + 1);
	lua_pushlstring(L, pOut, nLen * 2);
	delete[] pOut;
	return 1;
}

/*
 * zlib压缩
 */

#include "zlib.h"

static int lua_compress(lua_State* L)
{	
	if(lua_isnoneornil(L, 1))
		return 0;

	long lOffset = 2 * sizeof(long);
	long lLen = lua_objlen(L, 1);
	unsigned long uDestLen  = compressBound(lLen) + lOffset;
	CSmartBuffer buf(uDestLen, false);
	if(Z_OK != compress((Bytef *)buf.GetBuffer() + lOffset, (uLongf *)&uDestLen,  (const Bytef *)PAS(L, 1), lLen))
	{
		return 0;
	}

	memcpy(buf.GetBuffer(), &lLen, sizeof(long));
	memcpy(buf.GetBuffer() + sizeof(long), &uDestLen, sizeof(long));

	lua_pushlstring(L, buf.GetBuffer(), uDestLen + lOffset);
	return 1;
}

static int lua_uncompress(lua_State* L)
{	
	if(lua_isnoneornil(L, 1))
		return 0;
	
	long lOffset = 2 * sizeof(long);
	long lLen = lua_objlen(L, 1);
	const char* source = PAS(L, 1);

	unsigned long lDataLen = *(long *)source;
	unsigned long lZipDataLen = *(long *)(source + sizeof(long));

	if(lZipDataLen + 2 * sizeof(long) != lLen)	//长度错误直接返回失败
		return 0;
	
	CSmartBuffer buf(lDataLen, false);	
	unsigned char* buf2 = (unsigned char*)buf.GetBuffer();
	if (Z_OK != uncompress(buf2, &lDataLen, (const unsigned char*)(source + lOffset), lLen - lOffset))
	{
		return 0;
	}
	
	lua_pushlstring(L, buf.GetBuffer(), lDataLen);
	return 1;
}
#if 0
#include "hcrypt.h"
//AES加解密
static int lua_aes_convdata(lua_State* L)
{
	int nConvAlg = PAI(L, 1); //算法：128、192、256 字节
	int nEncodeFlag = PAI(L, 2); //非0加密，其他解密
	CONVContext* pContext = NULL;
	if (convCreate(nConvAlg, &pContext) != 0)
	{
		return 0;
	}
	
	const unsigned char* pKey = (const unsigned char*)PAS(L, 3); //密钥
	const unsigned char* pPainText = (const unsigned char*)PAS(L, 4); //原文
	int nPainTextlen = lua_strlen(L, 4);	
	
	int nOut = 0;
	unsigned char* pOut = new unsigned char[nPainTextlen + lua_strlen(L, 3) * 2];
	int nRet = convData(pContext, pKey, NULL, nEncodeFlag, pPainText, nPainTextlen, pOut, &nOut);
	convDestroy(pContext);
	if (nRet == 0)
	{
		lua_pushlstring(L, (const char *)pOut, nOut);		
	}
	else
	{
		lua_pushnumber(L, nRet);
	}

	if (pOut != NULL)
	{
		delete[] pOut;
	}
	return 1;
}

#endif
/*
 *	发送HTTP请求并返回数据给脚本处理
 */
static int lua_requestHttp(lua_State *L)
{
	CSmartBuffer buffer;
	buffer.AllocBuffer(1024);
	int nRet = SyncRequestHttp(PAS(L, 1), strcmp(PAS(L, 2), "post") ? HTTP_METHOD_POST : HTTP_METHOD_GET, PAS(L, 3), buffer);
	if (!nRet)
	{
		const char* recvData = buffer.GetBuffer();
		lua_pushstring(L, recvData);
	}
	else
	{
		lua_pushnumber(L, nRet);
	}
	return 1;
}

#endif
//全局函数注册
int  RegistGlobalFunc(lua_State* L)
{
#ifndef _NO_SUPPORT_LUA

#ifdef RSAKEY
	lua_register(L, "rsa_encrypt",       lua_rsa_encrypt);
	lua_register(L, "rsa_decrypt",       lua_rsa_decrypt);
	lua_register(L, "signdata",			 lua_signdata);
	lua_register(L, "md5sum",			 lua_md5sum);
#endif //RSAKEY
	lua_register(L, "base64encode",		 lua_base64encode);
	lua_register(L, "base64decode",		 lua_base64decode);
	lua_register(L, "base64encode_ex",   lua_base64encode_ex);
	lua_register(L, "base64decode_ex",   lua_base64decode_ex);
	lua_register(L, "getmaa",            lua_getmaa);
	lua_register(L, "encode",            lua_encodestr);
	lua_register(L, "decode",            lua_decodestr);		
	lua_register(L, "compress",          lua_compress);
	lua_register(L, "uncompress",        lua_uncompress);

	lua_register(L, "hex2string",        lua_converthex2string);
	lua_register(L, "string2hex",        lua_convertstring2hex);

//	lua_register(L, "aes_convdata",		 lua_aes_convdata);

	lua_register(L, "requestHttp",		 lua_requestHttp);
	
	luaopen_lfs(L);
#ifdef _SUPPORT_ADOLIB
	Lunar<CLuaAdoLib>::Register(L);
#endif

#endif
	return 0;
}

#endif