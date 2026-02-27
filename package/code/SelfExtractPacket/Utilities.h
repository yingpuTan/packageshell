/************************************************************************/
/*                                                                      */
/*  					同花顺客户端实用工具库							*/
/*																		*/
/*                 【请不要在这里包含对第三方库的依赖】					*/
/*																		*/
/************************************************************************/


#ifndef __THS_UTILITIES_H__
#define __THS_UTILITIES_H__

//Win32头文件
#include <Windows.h>
#include <crtdbg.h>
#include <tchar.h>

//C、C++标准库头文件
#include <stdio.h>

#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <locale>
#include <iterator>

//using namespace std;	请不要使用，尽量使用std名称空间限定

typedef std::map<std::string, std::string>		UserConfig;
typedef std::pair<std::string, std::string>		UserConfigPair;
#define EXT_PATH						"\\ext.cfg"
#define CONFIG_PATH						"\\qsclient\\users\\user.cfg"
#define LOCAL_CONFIG_SYSTEM				"\\qsclient\\system\\systemset.cfg"
#define TEST_MULTI_USER_LOGIN_CONFIG	"\\qsclient\\system\\loginuser.cfg"
#define LOCAL_CONFIG_ACCOUNT			"\\qsclient\\system\\account.cfg"

class CUtility
{
public:
	// 新的配置文件API
	static UserConfig GetLocalConfig(std::string strFileName = CONFIG_PATH);
	static void	SetLocalConfig(const UserConfig& userConfig, std::string strFileName = CONFIG_PATH);

};

#endif
