// StatData.h: interface for the CStatData class.
//
//////////////////////////////////////////////////////////////////////

#ifndef __STATDATA_H__
#define __STATDATA_H__

/**
 * @class CStatData 
 * @brief 用来保存统计值的类
 * 提供都各种统计值的保存
 */
class CStatData  
{
public:
	enum STAT_TYPE
	{
		ST_LASTONE = 0,	///< 只保留最后一次的值
		ST_SUM,			///< 累加值
		ST_AVERAGE,		///< 平均值
		ST_SPEED,		///< 速度统计，p/s
		
	};


	CStatData(STAT_TYPE type = ST_LASTONE)
		:m_fValue(0),m_lCount(0),m_type(type)
	{
	}

	virtual ~CStatData()
	{

	}

	
protected:
	double		m_fValue;		///< 对外的返回值
	long		m_lCount;		///< 记录的次数
	STAT_TYPE	m_type;			///< 当前数据的类型
	long		m_lBeginTime;	///< 开始时间

public:
	/// 初始化一个统计数据
	void        Init(STAT_TYPE type)
	{
		Empty();
		m_type = type;

	}
	/**
	 * @brief  对统计数据赋新值
	 * @param  fValue 新值
	 * @return 返回当前的值
	 */
	double		SetValue(double fValue)
	{
		m_lCount++;
		if(m_type == ST_LASTONE)
			m_fValue = fValue;
		else
			m_fValue += fValue;

		if(m_lBeginTime == 0)
			m_lBeginTime = GetTickCount();

		return GetValue();
	}

	/**
	 * @brief 返回当前的值
	 * @return 返回当前的值
	 */
	double		GetValue()
	{
		if(m_type == ST_LASTONE || m_type == ST_SUM)
		{
			return m_fValue;
		}
		else if(m_type == ST_AVERAGE)
		{
			if(m_lCount > 0)
				return m_fValue / m_lCount;

			return m_fValue;
		}
		else if(m_type == ST_SPEED)
		{
			if(m_lBeginTime == 0)
				return 0.0f;
			
			if(GetTickCount() - m_lBeginTime == 0)
				return m_lCount;

			return m_lCount * 1000 / (GetTickCount() - m_lBeginTime);
		}
		return 0.0f;		
	}

	/**
	 * @brief 清空当前的数据
	 * @return 返回清空前的值
	 */
	double      Empty()
	{
		double fValue = GetValue();
		m_fValue = 0.0f;
		m_lCount = 0;
		m_lBeginTime = 0;
		return fValue;
	}
};

#endif // !defined(__STATDATA_H__)
