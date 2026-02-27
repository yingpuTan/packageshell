#include "stdafx.h"
#include "Utilities.h"

static std::string g_strCurrentDir;
UserConfig CUtility::GetLocalConfig(std::string strFileName /*= CONFIG_PATH*/)
{
	//获取配置文件的绝对路径
	if (g_strCurrentDir.empty())
	{
		char szCurrentDir[MAX_PATH];
		::GetModuleFileNameA(NULL, szCurrentDir, MAX_PATH);
		strrchr(szCurrentDir, '\\')[1] = 0;
		g_strCurrentDir = szCurrentDir;
	}

	strFileName.insert(0, g_strCurrentDir.c_str());
	
	//按输入流的方式打开配置文件
	std::locale::global(std::locale(""));
	std::ifstream fs(strFileName.c_str());
	std::locale::global(std::locale("C"));

	UserConfig config;
	if (!fs.is_open())
	{
		return config;
	}

	//读取文件，文件内容按行存储在buffers里面
	std::vector<std::string> buffers;
	
	std::string line;
	while(std::getline(fs, line))
	{
		buffers.push_back(line);
	}

	//关闭文件
	fs.close();

	//整理buffers，构造map
	for(std::vector<std::string>::iterator iter = buffers.begin(); iter!= buffers.end(); ++iter)
	{
		std::string::size_type pos = iter->find_first_of('=');

		if(pos == std::string::npos)
			continue;

		UserConfigPair pair;
		pair.first = iter->substr(0, pos);
		pair.second = iter->substr(pos + 1);

		config.insert(pair);
	}

	return config;
}

void CUtility::SetLocalConfig(const UserConfig& userConfig, std::string strFileName /*= CONFIG_PATH*/)
{
	//获取配置文件的绝对路径
	if (g_strCurrentDir.empty())
	{
		char szCurrentDir[MAX_PATH];
		::GetModuleFileNameA(NULL, szCurrentDir, MAX_PATH);
		strrchr(szCurrentDir, '\\')[1] = 0;
		g_strCurrentDir = szCurrentDir;
	}

	strFileName.insert(0, g_strCurrentDir.c_str());

	// 若文件夹不存在，创建文件夹
	std::string strDirPath = strFileName;
	int npos = strDirPath.rfind('\\');
	if (npos != std::string::npos)
	{
		strDirPath = strDirPath.substr(0, npos);
		CreateDirectoryA(strDirPath.c_str(), NULL);
	}

	//将map里面的键值对合成行，存储在buffer里面
	std::vector<std::string> buffer(userConfig.size());
	size_t iPos = 0;
	UserConfig::const_iterator i = userConfig.begin();
	for(;i!=userConfig.end();i++, iPos++)
	{
		buffer[iPos] = i->first + "=" + i->second;
	}

	//以输出的方式打开文件，并清空
	std::locale::global(std::locale(""));
	std::ofstream ofs(strFileName.c_str(), std::ios::trunc);
	std::locale::global(std::locale("C"));

	if (!ofs.is_open())
	{
		return;
	}
	//向配置文件写配置
	std::copy(
		buffer.begin(), 
		buffer.end(), 
		std::ostream_iterator<std::string>(ofs, "\n"));
	
	//关闭文件
	ofs.close();
}
