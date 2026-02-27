#ifndef __LIBTRANS__H
#define __LIBTRANS__H
#pragma  pack(1)
#include "libutil.h"
#include <afxmt.h>
 /**
 * \file   libtrans.h
 * \brief  核新理财上传、下载数据模块
 * \author 王建
 * \date   2004-08-25 
 */

void WINAPI Http_CallBack(long nCode, LPVOID pData, long lLen, long lReserved);

/** \mainpage 主页面 
 * \section feature 简要说明
 * http通讯封装实现
 * 可以同时接收多个请求包，在发送请求的事情根据请求包的先后顺序进行发送<br>
 * 只有前一个包回来之后才会发下一个包，保证了请求时间关系上的先后顺序
 * \section class 封装类
 *  - CFormData     http请求参数组织类
 *  - CTransData	数据上传管理类
 *  - ReserverInfo  http请求包
 *
 * \link maco 宏定义 \endlink
 * 
 * \link change_log 修改记录 \endlik
 */

/// \addtogroup maco    需要使用到的宏定义
/// @{

/** \addtogroup xmldata 上传和应答的数据id
 * @{
 */

#define REQ_ITEM_UNMAE		_T("uname")		///< 数据上传的用户名
#define REQ_ITEM_PWD		_T("passwd")	///< 数据上传的用户密码
#define REQ_ITEM_FUNC		_T("func")		///< 调用数据库的函数名
#define REQ_ITEM_PARAM		_T("param")		///< 调用数据库函数、存储过程需要的参数列表，用分号隔开
#define REQ_ITEM_SID		_T("sid")		///< 除了登陆之外每次请求都需要的session id
#define REQ_ITEM_UID		_T("usrid")		///< 除了登陆之外每次请求都需要的user id
#define REQ_ITEM_PASSPORT	_T("passport")  ///< 通行证
#define REQ_ITEM_BINARY		_T("data")		///< 上传文件
#define REQ_ITEM_URL		_T("url")		///< 请求url，如果为空，则使用CTransData的LD_URL中的值
#define REQ_ITEM_GTLX		_T("gtlx")		///< 柜台类型
#define REQ_ITEM_GTVER		_T("gtver")		///< 脚本版柜台版本
#define	REQ_ITEM_XDATE		_T("xdate")		///< xiadan文件日期
#define	REQ_ITEM_LC_BFSJ	_T("lc_bfsj")	///< 理财传递数据
#define	REQ_ITEM_LC_OTHER	_T("lc_other")	///< 理财传递数据


/// 从返回的数据包请求结果
#define  REPLY_CODE      _T("/page/xsql-error/@code")
#define  REPLY_MSG      _T("/page/xsql-error/@msg")

#define HTTP_ERROR_DATA		(-5)		///< 收到错误的xml数据
#define ERROR_NO_ACCOUNT	(-6)		///< 改请求没有帐号
#define WEB_ERROR_RETURN	(-2)		///< 网站返回错误信息

/// 从返回的数据包请求结果2
#define  REPLY_CODE2      _T("/page/ROWSET/ROW/ERRORCODE")

/// 从返回的数据包里取得用户sid
#define  REPLY_SID       _T("/page/xsql-error/@sid")
/// 从返回的数据包里取得用户id
#define  REPLY_USERID    _T("/page/xsql-error/@userid")
/// 从返回的数据包里取得用户权限
#define  REPLY_RIGHT    _T("/page/xsql-error/@right")


#define	 RET_SUCCESS			 _T("0")	///< 请求成功
#define  RET_FAILED_CREATE_SID	 _T("1")	///< 创建sid失败
#define  RET_SID_EXPIRE			 _T("2")	///< SESSION 已经过期
#define  RET_INVALID_PASSPORT	 _T("3")	///< 通行证无效
#define  RET_NO_USER			 _T("4")	///< 用户不匹配
#define  RET_AUTH_ERROR			 _T("5")	///< 用户认证失败
#define	 RET_FINANCE_ERROR		 _T("6")	///< 连接理财服务器失败
#define	 RET_NOT_PROCESSED		 _T("7")	///< 数据尚未处理
#define  RET_PROCESSING			 _T("8")	///< 数据正在处理
#define  RET_PROCESS_ERROR		 _T("9")	///< 数据处理过程中发生错误
#define  RET_PARAM_ERROR		 _T("10")	///< 参数错误
/// @}

#define WEB_RET_FULLVERTION		_T("100")		///< 优惠期，所有功能开放
#define WEB_RET_LOWVERSION		_T("101")		///< 版本已经无法使用

#define NCODE_FULLVERTION			100				///< 优惠期，所有功能开放
#define NCODE_RET_LOWVERSION		101				///< 版本已经无法使用


/** \addtogroup localdata 本地保存的数据ID 
 * @{
 */
#define	LD_UNAME		_T("uname")			///< 用户名称
#define LD_PASSWORD		_T("password")		///< 用户密码
#define LD_PASSPORT		_T("passport")		///< 通行证
#define LD_UID			_T("uid")			///< 用户id
#define LD_SID			_T("sid")			///< session id
#define LD_URL			_T("url")			///< url
#define LD_ZJZH			_T("zjzh")			///< 用户的真实资金帐号
#define LD_HBDM			_T("hbdm")			///< 货币代码
#define LD_ZHMC			_T("zhmc")			///< 用户的真实名字，和uname有区别
#define LD_ZHLX			_T("zhlx")			///< 帐号类型 1－真实 2－模拟
#define LD_WTID			_T("wtid")			///< 委托ID，即当前营业部代码
#define LD_ZJYE			_T("zjye")			///< 资金余额
#define LD_SJYE			_T("sjye")			///< 实际余额
#define LD_KHRQ			_T("khrq")			///< 开户日期
#define LD_TBSJ			_T("tbsj")			///< 同步时间
#define LD_RIGHT		_T("right")			///< 权限
#define LD_GTLX			_T("gtlx")			///< 柜台类型
#define LD_GTVER		_T("gtver")			///< 脚本版柜台版本
#define	LD_XDATE		_T("xdate")			///< xiadan文件日期
#define	LD_LC_BFSJ		_T("lc_bfsj")		///< 理财传递数据
#define LD_LC_OTHER		_T("lc_other")		///< 理财其他数据
#define LD_FIN_SRVLIST	_T("fin_srvlist")	///< 理财服务器列表
/// @}

///@}

#define  TD_REPLACE      _T("@@@@")			///< 用来做占位符
#define  TD_IDFORMAT     _T("@%X,")			///< 当需要保存多个ID为字符串时，用

#define  GetPID(lPID, lpszData) ((lPID) != 0 ? (lPID) : GetMessageAuth((void *)(lpszData), strlen((lpszData))))
/**
 * \class CFormData
 * \brief url提交的数据处理，主要是方便管理和url的编码实现
 */
class CFormData
{
public:
	CFormData(){};
	virtual ~CFormData(){};

protected:
	/// 存放提交form的id与值的对应表
	CMapStringToString m_data;

public:
	/**
	 * 增加一个新的项目，保存值的时候将对其进行url编码
	 * \param lpszName  项目名称
	 * \param lpszValue 项目的值,
	 * \return 成功增加返回true,否则返回false
	 * \warning 项目名称是区分大小写的
	 */
	bool AddField(LPCTSTR lpszName, LPCTSTR lpszValue, BOOL bBase64Ex = TRUE);

	
	/**
	 * 删除一个已有项目
	 * \param lpszName  要删除的项目名称
	 * \return 删除成功返回true,否则返回false
	 * \warning 项目名称是区分大小写的
	 */
	bool DelFiled(LPCTSTR lpszName);


	/**
	 * 得到形如 id1=value1&id2=value2...的字符串
	 * \return 返回所有项目组成的url字符串
	 */
	CString GetAllData();
};

//////////////////////////////////////////////////////////////////////////
/**
 *	\class CTransData
 *  \brief 数据上传或下载控制类
 */
class   CTransData
{
public:
	CTransData()
	{
		m_RequestMethod = HTTP_METHOD_GET;
		m_bIsBusy = false;
	}

	/**
	  类初始化
	  \param lpszName 用户名
	  \param lpszPwd  用户密码的md5值
	 */
	CTransData(LPCTSTR lpszName, LPCTSTR lpszPwd)		
	{		
		SaveData(LD_UNAME,	  lpszName);
		SaveData(LD_PASSWORD, lpszPwd);
		SaveData(LD_URL,      _T("http://hexin.10jqka.com.cn/ia2/import.php?"));

		m_RequestMethod = HTTP_METHOD_GET;
		m_bIsBusy = false;
	}

	virtual ~CTransData(){};

public:
	/**
	 * \enum REQ_TYPE
	 * 请求类型定义，为了在返回时能区分不同的请求
	 */
	enum REQ_TYPE
	{
		REQ_TYPE_UNKNOW = 0, ///< 不可识别的请求类型
		REQ_TYPE_LOGIN,		 ///< 用户登陆请求
		REQ_TYPE_YHXX,		 ///< 上传用户信息
		REQ_TYPE_CJHB,		 ///< 上传成交回报
		REQ_TYPE_ZJLS,		 ///< 上传资金流水
		REQ_TYPE_ZQCC,		 ///< 上传证券持仓
		REQ_TYPE_DNCJ,		 ///< 下载成交记录
		REQ_TYPE_CALC,		 ///< 开始计算相关项目
		REQ_TYPE_SCSJ,		 ///< 上传数据
		REQ_TYPE_CXZT,		 ///< 查询状态

		REQ_LCTYPE_QUERYACC = 100,	///< 查询账号
		REQ_LCTYPE_ADDACC,			///< 新增账号
		REQ_LCTYPE_DELACC,			///< 删除账号
		REQ_LCTYPE_QUERYCC,			///< 查询持仓
		REQ_LCTYPE_QUERYZC,			///< 查询历史资产
		REQ_LCTYPE_QUERYCJ,			///< 查询成交
		REQ_LCTYPE_DELCJ,			///< 删除资金流水和成交
		REQ_LCTYPE_ADDLSCJJL,		///< 新增历史成交纪录
		REQ_LCTYPE_ADDLSZJLS,		///< 新增历史资金流水
		REQ_LCTYPE_QUERYYKJL,		///< 查询盈亏纪录
		REQ_LCTYPE_QUERYZQTZ,		///< 查询证券投资
		REQ_LCTYPE_QUERYSJWC,		///< 查询数据误差
		REQ_LCTYPE_JISUAN,			///< 计算
		REQ_LCTYPE_QCSD,			///< 期初设定
		REQ_LCTYPE_SETHXYW,			///< 修改业务类型
		REQ_LCTYPE_QUERYCURACC,		///< 查询一个账号
		REQ_LCTYPE_EDITLSCJJL,		///< 编辑历史成交纪录
		REQ_LCTYPE_EDITLSZJLS,		///< 编辑历史资金流水
		REQ_LCTYPE_ADDOLDACC,		///< 增加帐户，为导入旧用户数据
		REQ_LCTYPE_QUERYOLDACC,		///< 查询帐户，为导入旧用户数据
		REQ_LCTYPE_ADDOLDLSCJJL,	///< 新增历史成交纪录
		REQ_LCTYPE_ADDOLDLSZJLS,	///< 新增历史资金流水
		REQ_LCTYPE_ENDLSCJJL,		///< 新增历史成交记录结束
		REQ_LCTYPE_ENDLSZJLS,		///< 新增历史资金流水结束
		REQ_LCTYPE_DPFX,			///< 查询大盘分析
		REQ_LCTYPE_ZCFX,			///< 查询资产分析
		REQ_LCTYPE_CCFX,			///< 查询持仓分析
		REQ_LCTYPE_TZZH,			///< 查询投资组合
		REQ_LCTYPE_ZHZTFX,			///< 查询帐户总体分析
		REQ_LCTYPE_YLFBFX,			///< 查询盈利分布分析
		REQ_LCTYPE_CCBDFX,			///< 查询持仓变动分析
		REQ_LCTYPE_VINFO,			///< 查询版本信息
		REQ_LCTYPE_CCGPFX,			///< 查询持仓股票分析

		REQ_LCJYJH_QUERY,			///< 查询交易计划
		REQ_LCJYJH_MODIFY,			///< 新增或修改交易计划
		REQ_LCJYJH_DELETE,			///< 删除交易计划
		REQ_LCJYJH_JYZSJ,			///< 取建议止损价
		REQ_LCJYJH_JYMRSL,			///< 取建议买入数量
		REQ_LCJYJH_FXKZSX,			///< 风险控制属性
		REQ_LCJYJH_SET_ZHCL,		///< 设置帐号策略
		REQ_LCJYJH_QRY_ZHCL,		///< 取帐户策略
		REQ_LCJYJH_QRY_STOCK,		///< 查询股票信息
		REQ_LCJYJH_DPXX,			///< 查询大盘信息

		REQ_TYPE_USER  = 1000///< 用户自定义类型从此开始

	};
protected:	
	/**
	 * \var m_SaveData
	 * \brief 用来存储需要用到的数据，根据字段名进行访问
	 * \see \link localdata ID定义\endlink
	 */
	CHexinPacket m_SaveData; 

	/// http请求使用的方法，可选\a HTTP_METHOD_GET 和 \a HTTP_METHOD_POST
	HTTP_METHOD  m_RequestMethod;

	/// 请求队列，格式为 类型:数据包ID@@@@数据
	CStringArray m_RequestList; 
	
	/// 用户请求队列的加锁
	CMutex		 m_ListMutex; 

	/// 当前是否已经发送了请求，如果为TRUE,那么下一个请求等待
	bool         m_bIsBusy;

	/// 需要过虑重复请求的请求类型列表，格式为 type1,type2,...
	CString		 m_strCheckRepeat;

	/// 保留需要过虑重复请求的类型所有已发送的数据，存放的是请求包散列值，格式为 type:p1,p2,p3,....
	CStringArray m_HaveRequest;

	/// 保留当前请求的类型
	REQ_TYPE	 m_CurrentReqType;

	/// 是否使用通行证
	bool		 m_bUsePassport;

protected:
	/**
	 * 根据请求类型，得到请求的URL
	 */
	virtual CString GetURL(REQ_TYPE type);

	/**
	 * \brief 当收到返回数据时调用
	 * \param type 请求类型代码
	 * \param lPID 请求包的ID
	 * \param nCode  请求的错误代码<br>
	 *               - 0    成功
	 *               - 其他 失败
	 * \param pData  返回的数据指针
	 * \param lLen   返回的数据长度
	 * \return 无
	 */

	virtual void OnReceiveData(REQ_TYPE type, unsigned long lPID, unsigned long lReserved, long nCode, LPVOID pData, long lLen);

	/**
	 *	\brief 请求url内容	 
	 *  \param type 当前请求的请求类型，在处理应答数据的时候可用
	 *  \param lPID 请求包ID 
	 *  \param lpszReqData 请求内容
	 *  \return 请求的状态
	 *               - 0    成功
	 *               - 其他 失败
	 */
	int     RequestData(REQ_TYPE type, unsigned long lPID, unsigned long lReserved, LPCTSTR lpszReqData);
	
	/**
	 *	处理用户登录时的返回信息
	 * \param pXml 解析过的xml格式数据
	 */
	virtual bool OnLoginReply(CXMLElement* pXml);	

	/**
	 * 将请求先保存在请求队列里
	 * \param type 请求类型
	 * \param lPID 当前包ID，如果为0， 那么程序自动去请求包的散列值为包ID
	 * \param lpszData 组织好的请求数据
	 * \return 成功保存返回true，否则false
	 */
	bool AddRequest2List(REQ_TYPE type, unsigned long lReserved, LPCTSTR lpszData);

	/**
	 * \brief 从发送队列里取一个请求包发送
	 */
	bool SendOneRequest();
	
	/**
	 * 检查类型是否需要过虑重复请求包
	 * \param type 需要检查的类型
	 * \return 如果设置要检查，那么返回true，否则返回false
	 */
	bool IsNeedCheckRepeat(REQ_TYPE type);

	/**
	 * 取得请求类型为type的所有已发送请求包列表
	 * \param type 类型
	 * \return type类型已发送的数据包ID列表
	 */
	CString GetSendList(REQ_TYPE type);

	/**
	 * 判断一个请求包是否已经发送过了，
	 * \param type 包请求类型
	 * \param lpszData 请求包内容
	 * \param lPID 请求包ID，如果为空，那么取请求包内容散列为其值
	 * \return 如果以前有相同类型和包ID的请求发送过，那么返回true，否则false
	 * \warning 如果type不在需要过虑重复请求的列表中，那么始终返回false
	 *          \see m_strCheckRepeat
	 */
	bool HaveSended(REQ_TYPE type, LPCTSTR lpszData, unsigned long lPID = 0);

	/**
	 * 改变类型type的已发送列表
	 * \param type 请求类型
	 * \param lpszNewList 新值
	 * \return 成功返回true，否则返回false
	 */
	bool ChangeTypeSendList(REQ_TYPE type, LPCTSTR lpszNewList);

	/**
	 * 将已经发送的数据包保存到已发送队列中，以备以后防止重复发送请求之用
	 * \param type 包请求类型
	 * \param lpszData 请求包内容
	 * \param lPID 请求包ID，如果为空，那么取请求包内容散列为其值
	 * \return 成功返回true，否则false	 
	 */
	bool AddToSendedList(REQ_TYPE type, LPCTSTR lpszData, unsigned long lPID = 0);

	/// 删除已经返回的请求包
	bool DeleteRequest(REQ_TYPE type, unsigned long lPID, unsigned long lReserved);

	/// 接收http返回信息的回调函数
	friend void WINAPI Http_CallBack(long nCode, LPVOID pData, long lLen, long lReserved);
public:
	/**
	 *	判断当前用户是否已经登陆过
	 */
	BOOL    IsLogin()
	{
		CString strSID  = GetData(LD_SID);
		return !strSID.IsEmpty() && strSID != _T("@@@@");
	}
	/// 删除所有的请求
	void DeleteAllRequest();

	/**  
	 * \brief 更新本地数据
	 * \param lpszName 数据名称（区分大小写)
	 * \param lpsaValue 数据值
	 * \return 成功返回TRUE,失败返回FALSE
	 */
	BOOL SaveData(LPCTSTR lpszName, LPCTSTR lpszValue)
	{
		return m_SaveData.SetFieldValue(lpszName, lpszValue);
	}

	/** 
	 * \brief 取本地数据值
	 * \param lpszName 数据名称
	 * \return 返回数据值，如果该项目不存在，那么返回一个空字符串
	 */
	CString GetData(LPCTSTR lpszName)
	{
		return m_SaveData.GetFieldValueString(lpszName);
	}

	/**
	 * \brief 登陆到web服务器上，取回通讯需要的sid
	 * \return 无
	 */
	void	 Login();

	/*
	 *	返回当前缓冲区是否还有待发送的请求
	 */
	bool     HaveRequest()
	{
		return m_RequestList.GetSize() > 0;
	}

	/*
	 *	返回当前正在处理的请求类型
	 */
	REQ_TYPE GetCurrentReqType() const
	{
		return m_CurrentReqType;
	}

	/**
	 *	设置一些必要的参数
	 *  \param lpszURL web服务器所在的url地址
	 *  \param rmethod http请求所使用的方法，可选HTTP_METHOD_GET 和 HTTP_METHOD_POST
	 *  \param lpszUname 用户名
	 *  \param lpszPwd  用户密码
	 *  \return 无
	 *  \warning 如果参数值为NULL，那么不替换以后的参数值
	 */
	void SetParam(LPCTSTR lpszURL, HTTP_METHOD rmethod = HTTP_METHOD_GET, LPCTSTR lpszUname = NULL, LPCTSTR lpszPwd = NULL)
	{
		m_bUsePassport = false;

		if(lpszURL)
			SaveData(LD_URL,  lpszURL);			
		
		m_RequestMethod = rmethod;
		
		if(lpszUname)
			SaveData(LD_UNAME,	 lpszUname);			

		if(lpszPwd)
			SaveData(LD_PASSWORD, lpszPwd);			
	}

	/**
	 *	设置一些必要的参数
	 *  \param lpszURL web服务器所在的url地址
	 *  \param rmethod http请求所使用的方法，可选HTTP_METHOD_GET 和 HTTP_METHOD_POST
	 *  \param passport 通行证
	 *  \param len  通行证长度
	 *  \return 无
	 *  \warning 如果参数值为NULL，那么不替换以后的参数值
	 */
	void SetParamPassport(LPCTSTR lpszURL, HTTP_METHOD rmethod = HTTP_METHOD_GET, LPCTSTR lpszPassport = NULL)
	{
		if(lpszURL)
			SaveData(LD_URL,  lpszURL);			
		
		m_bUsePassport = false;
		if(lpszPassport)
		{
			m_bUsePassport = true;
			SaveData(LD_PASSPORT,  lpszPassport);			
		}

		m_RequestMethod = rmethod;
	}

	/**
	 *	\brief 对外界提供的请求数据接口
	 *  \param type 类型
	 *  \param lPID 数据包ID
	 *  \param reqdata 请求数据
	 *  \return 成功返回0，其他失败
	 */
	int OnRequest(REQ_TYPE type, CFormData& reqdata, unsigned long lPID = 0);


	/*
	 *	增加需要过虑重复请求的类型
	 * \param type 需要过虑的类型
	 * \return 成功返回true，否则false
	 * \warning 如果参数为REQ_TYPE_UNKNOW(0),那么将删除所有的约束条件和以前的发送记录
	 */
	bool AddFilterRepeatType(REQ_TYPE type = REQ_TYPE_UNKNOW)
	{
		if(type == REQ_TYPE_UNKNOW)
		{
			m_strCheckRepeat.Empty();
			m_HaveRequest.RemoveAll();
			return true;
		}

		CString strItem;
		strItem.Format(TD_IDFORMAT, type);
		m_strCheckRepeat += strItem;
		return true;
	}

	/**
	 *	数据返回时调用，
	 * \param nCode 状态 0成功 其他失败
	 * \param type 请求类型 
	 * \param lPID 请求包ID
	 * \param pOriData 请求返回的原始数据
	 * \param lLen 请求返回的数据长度
	 * \param pData 解析过的xml数据
	 * \warning 如果继承类重载了该函数，那么应该首先调用基本的该函数，然后再加入自己的处理
	 * 因为该函数有一些特殊的处理
	 */
	virtual void OnDataReply(int nCode, REQ_TYPE type, unsigned long lPID, char* pOriData, long lLen, CXMLElement* pData);
};


/**
 * \struct ReserverInfo
 * \brief http请求时，用来保留一些必要的信息的结构
 */
struct ReserverInfo
{
	/// 当前请求数据的CTransData对象
	CTransData*			m_pRequest;

	/// 请求数据的类型
	CTransData::REQ_TYPE m_lReqCode; 

	/// 当前数据包的唯一ID
	unsigned long        m_lPacketID;

	/// 当前请求的保留值
	unsigned long		 m_lReserved;

	ReserverInfo(CTransData* pRequest = NULL, 
				 CTransData::REQ_TYPE lReqCode = CTransData::REQ_TYPE_UNKNOW,
				 unsigned long lPID = 0, unsigned long lReserved = 0)
				 :m_lReserved(lReserved), m_lReqCode(lReqCode), m_lPacketID(lPID)
	{
		m_pRequest = pRequest;		
	}
};


#pragma  pack()
#endif  //__LIBTRANS__H