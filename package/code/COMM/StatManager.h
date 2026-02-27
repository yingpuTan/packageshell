
#ifndef  __STATMANAGER_H__
#define  __STATMANAGER_H__

#pragma warning(disable: 4786)
#include <string>
#include <map>
#include "StatData.h"

typedef std::map<std::string, CStatData> MapStat;
class CStatManager
{
public:
	CStatManager()
	{
	}
	virtual ~CStatManager()
	{

	}


protected:
	MapStat m_stat;

public:
	bool	InitStatItem(const char* szName, CStatData::STAT_TYPE type)
	{
		m_stat[szName].Init(type);
		return true;
	}

	bool	SetValue(const char* szName, double fValue)
	{
		MapStat::iterator iter = m_stat.find(szName);
		if(iter != m_stat.end())
		{
			(*iter).second.SetValue(fValue);
			return true;
		}
		return false;
	}

	double	GetValue(const char* szName)
	{
		MapStat::iterator iter = m_stat.find(szName);
		if(iter != m_stat.end())
		{
			return (*iter).second.GetValue();			
		}
		return 0.0f;
	}

	void	Reset(const char* szName = NULL)
	{
		if(szName != NULL)
		{
			MapStat::iterator iter = m_stat.find(szName);
			if(iter != m_stat.end())
				(*iter).second.Empty();
		}
		else
		{
			for(MapStat::iterator iter = m_stat.begin(); iter != m_stat.end(); iter++)
			{
				(*iter).second.Empty();
			}
		}
	}
};
#endif //#ifndef  __STATMANAGER_H__
