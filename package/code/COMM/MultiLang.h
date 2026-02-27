/**
 * 多语言支持头文件
 */
#ifndef  __MULTI_LANG_H__
#define  __MULTI_LANG_H__

#include "CRegExp.h"
#include <map>
#include <string>
#include <algorithm>

#define		INI_FILE		"ini_file"
#define		SEP_SIGN		"@@"
#define  READ_BUFFER 128

inline void Upper(char& c)
{
	c = toupper(c);
}

inline void Lower(char& c)
{
	c = tolower(c);
}

#define   UPPER(str) \
		std::for_each(str.begin(), str.end(), Upper)

#define   LOWER(str) \
		std::for_each(str.begin(), str.end(), Lower)

inline int read_line(FILE* f, std::string& bf)
{
	int l = 0;
	if(f == NULL)
		return -1;

	char p[READ_BUFFER];
	bf.erase(bf.begin(), bf.end());
	for (;;) 
	{
	    size_t l;
		memset(p, 0, READ_BUFFER);
		if (fgets(p, READ_BUFFER, f) == NULL) {  /* eof? */
			if(bf.size() <= 0)
				return -1;
			break;		
		}
		l = strlen(p);
		if (p[l-1] != '\n')
		  bf.append(p, l);
		else {
			if(l >= 2 && p[l - 2] == '\r')
				bf.append(p, l -2);
			else
				bf.append(p, l-1);		  		  
			break;
		}
	}	

	bf.append("\0", 1);
	return bf.size() - 1;
}

inline int read_line(char*& pszdata, std::string& bf, int length = 0)
{
	bf.erase(bf.begin(), bf.end());
	char* pstart = pszdata;
	length = length > 0 ? length : strlen(pszdata);	
	while(*(pszdata ++) != '\n' && (pszdata - pstart) < length)
	{
	}

	int nlen = 0;
	if(pszdata - pstart > 1)
	{
		if(*(pszdata - 2) == '\r')
			nlen = pszdata - pstart - 2;
		else if(*(pszdata - 1) == '\n')
			nlen = pszdata - pstart - 1;
		else
			nlen = pszdata - pstart;
	}
	bf.append(pstart, nlen);
	return nlen;
}

class Language 
{
public:
	Language(){};
	Language(LPCTSTR lpszFileName){
		init_dic_from_file(lpszFileName);
	}
	virtual ~Language(){};
		
protected:
	typedef std::map<std::string, std::string> Dict;
	

	/// 数据字典映射表
	Dict  m_dic;	
	std::string  m_file;		
public:
	typedef std::vector<std::string>  KEYLIST;
	typedef  Dict::iterator  POS;
	KEYLIST		 m_readkeylist;	//保存读取时的关键之顺序，对于其后的新增、删除不处理
public:
void empty()
{
	m_dic.erase(m_dic.begin(), m_dic.end());
	m_readkeylist.erase(m_readkeylist.begin(), m_readkeylist.end());
}
POS get_start()
{
	return m_dic.begin();
}

bool get_next(POS& pos, std::string& key, std::string& value)
{
	if(pos  == m_dic.end())
		return false;

	key = pos->first;
	value = pos->second;
	pos ++;
	return true;
}

bool get_next(POS& pos, std::string& sec, std::string& key, std::string& value)
{
	if(pos  == m_dic.end())
		return false;

	CRegExp exObj("(.*)@@(.+)");			
	sec = "";
	key = pos->first;

	if(exObj.Exec(pos->first.c_str()))
	{
		sec = exObj.GetMatch(1);
		key = exObj.GetMatch(2);
	}

	value = pos->second;
	pos ++;
	return true;
}

KEYLIST& get_keylist() {
	return m_readkeylist;
}

Language& operator = (Language& data)
{
	m_dic = data.m_dic;
	m_file = data.m_file;
	return *this;
}

void set_data(std::string key, const char* value)
{
	UPPER(key);
	if(value == 0)
	{
		Dict::iterator iter = m_dic.find(key);
		if(iter != m_dic.end())
		{
			m_dic.erase(iter);
		}
		return;
	}
	m_dic[key] = value;
}

void set_data(const char* key1, const char* key2, const char* value)
{
	if(key1 == 0 || key2 == 0)
		return;

	std::string key = key1;
	key += SEP_SIGN;	
	key += key2;

	set_data(key, value);
}

//清空一个段
void empty_section(const char* section)
{
	if(section == NULL)
		return;

	CString strSection;
	strSection.Format(_T("^%s@@"), section);
	strSection.MakeUpper();
	CRegExp exObj(strSection);
	Dict::iterator iter = m_dic.begin();
	Dict::iterator temp;
	while(iter != m_dic.end()) {				
		if(exObj.Exec(iter->first.c_str()))
		{
			iter = m_dic.erase(iter);
		}
		else
			++iter;
	}
}

/// 初始化数据字典
int	init_dic(const char* data, size_t size)
{
	char* pszData = (char *)data;
	std::string cur_sec("");
	std::string key;

	//不要删除原来的内容，这样可以实现同时使用两个ini，第一个作为默认值的功能
	//m_dic.erase(m_dic.begin(), m_dic.end());

	CRegExp exObj("(^[^\r\n=# ]+) *= *([^\r\n]+)");
	CRegExp exSec("^\\[(.+)\\]");

	std::string bf;
	while(pszData < (data + size) && read_line(pszData, bf) >= 0)
	{
		if(exSec.Exec(bf.c_str()))
		{
			cur_sec = (LPCTSTR)exSec.GetMatch(1);						
		}
		else if(exObj.Exec(bf.c_str()))
		{
			key = cur_sec;
			key += SEP_SIGN;
			key += (LPCTSTR)exObj.GetMatch(1);					
		
			UPPER(key);
			m_dic[key] = exObj.GetMatch(2);
			m_readkeylist.push_back(key);
		}
	}

	return m_dic.size();
}

/// 从数据文件初始化数据字典
int init_dic_from_file(const char* filename)
{
	m_file = filename;
	FILE* file = fopen(filename, "rb");
	if(file == NULL)
		return -1;

	fseek(file, 0, SEEK_END);
	long lSize = ftell(file);
	fseek(file, 0, SEEK_SET);

	std::vector<char>  bf;
	bf.resize(lSize+1, '\0');
	fread(&bf[0], 1, lSize, file);
	fclose(file);

	return init_dic(&bf[0], lSize);		
}

long  get_data_long(std::string key1, std::string key2, const TCHAR* defval = "")
{
	return atoi(get_data(key1, key2, defval));
}

const char* get_data(std::string key1, std::string key2, const TCHAR* defval = "")
{
	return get_data(key1 + SEP_SIGN + key2, defval);
}

/// 取得某一个Key的值
const char* get_data(std::string& key, const TCHAR* defval = "")
{
	UPPER(key);
	Dict::iterator iter =  m_dic.find(key);
	if(iter != m_dic.end())
	{
		return iter->second.c_str();
	}
	return defval;
}

const char* get_filename()
{
	return m_file.c_str();
}

void set_filename(const char* filename)
{
	m_file = filename;
}		

bool   write_to_file(const char* filename = NULL)
{
	if(filename == NULL)
		filename = m_file.c_str();

	FILE* fp = fopen(filename, "w");
	if(fp == NULL)
		return false;
	CRegExp exObj("(.*)@@(.+)");

	std::vector<std::string>  sv;
	Dict::iterator iter = m_dic.begin();
	while(iter != m_dic.end())
	{
		sv.push_back(iter->first);
		iter ++;
	}

	CString strLastSection;
	CString strText;
	std::sort(sv.begin(), sv.end());
	std::vector<std::string>::iterator si = sv.begin();
	while(si != sv.end())
	{
		if(exObj.Exec(si->c_str()))
		{
			if(strLastSection != exObj.GetMatch(1))
			{
				strLastSection = exObj.GetMatch(1);
				fprintf(fp, "\n[%s]\n", strLastSection);						
				
			}					
			fprintf(fp, "%s=%s\n", exObj.GetMatch(2), get_data(*si));
		}
		si ++;
	}
	fclose(fp);
	return true;
}
};

/**@class LanguageMan
  *@brief 多语言管理类
  */


class LanguageMan
{
public:
	LanguageMan(){};
	virtual ~LanguageMan(){};
		
protected:
	typedef std::map<std::string, Language> LangMap;		
	LangMap m_languages;

public:
		
	void empty()
	{
		m_languages.erase(m_languages.begin(), m_languages.end());
	}

	Language&   get_language(std::string lang = INI_FILE)
	{
		return m_languages[lang];
	}
	
	/// 从数据初始化一个语言包
	int  init_from_data(std::string lang, const char* data, size_t size)
	{
		if(lang.size() <= 0)
			return -1;
		return m_languages[lang].init_dic(data, size);
	}
	
	/// 从文件初始化一个语言包
	int	 init_from_file(std::string lang, const char* filename)
	{
		if(lang.size() <= 0)
			return -1;
		return m_languages[lang].init_dic_from_file(filename);
	}
	

	/// 取某个语言包的某个KEY的值
	const char* get_data(std::string lang, std::string key)
	{
		LangMap::iterator iter = m_languages.find(lang);
		if(iter != m_languages.end())
		{
			return iter->second.get_data(key);
		}
		return _T("");
	}

	const char* get_data(const char* lang, const char* key)
	{
		return get_data(std::string(lang), std::string(key));
	}

	const char* get_data(std::string lang, std::string kp1, std::string kp2)
	{
		return get_data(lang, kp1 + SEP_SIGN + kp2);
	}

	int  read_ini_file(const char* filename)
	{
		return init_from_file(INI_FILE, filename);
	}

	const char*  get_ini_value(std::string kp1, std::string kp2)
	{
		return get_data(INI_FILE, kp1, kp2);
	}

	std::string get_languages()
	{		
		std::string lang;
		LangMap::iterator iter = m_languages.begin();
		while(iter != m_languages.end())
		{
			lang += iter->first;
			lang += "|";
			lang += iter->first;
			lang += "|";
			iter ++;
		}
		return lang;
	}
};


typedef LanguageMan   IniMan;
typedef Language	  Inifile; 
#endif  //__MULTI_LANG_H__
