#ifndef INC_WEITUO_AUTH_H
#define INC_WEITUO_AUTH_H

#include "scommapi.h"

#pragma pack(1)

#ifdef __cplusplus
extern "C" {
#endif

//操作
#define WA_UPDATE				0
#define WA_ADD					1
#define WA_CHANGE_PWD			2
#define WA_AUTH					3
#define WA_DELETE				10
#define WA_CHANGE_THUMB			11
#define WA_CHANGE_OPTIONS		12		//修改用户属性
#define WA_ADDUPDATE            20		//如果不存在增加，存在则更新


//操作权限
#define WA_USER				0x0000		//用户表
#define WA_GROUP			0x0001		//用户组表
#define WA_OPERATOR			0x0002		//操作员表

#define WA_RREAD			0x1000		//读操作
#define WA_WRITE			0x2000		//写操作

#define WA_OPTIONS_NO			'0'		//无此属性选择，其值亦可为其他值
#define WA_OPTIONS_HAS			'1'		//有此属性选择
#define WA_OPTIONS_USE_GROUP	'9'		//使用组属性
	
#define WA_PROP_NOCHG_THUMB			0	//不能改变证书指纹
#define WA_PROP_NOCHG_RSA			1	//不能修改RSA密码
#define WA_PROP_INVAL_THUMB			2	//证书指纹无效
#define WA_PROP_CHGRSA_FIRST		3	//第一次登录时必须修改RSA密码
#define WA_PROP_USER_DISABLE		4	//该用户被禁用

#define WA_PROP_USER_TX_DISABLE		5	//用户因多次输错‘通讯密码’被禁用
#define WA_PROP_USER_TX_ENABLE		6	//‘通讯密码’禁用被外部启用
#define WA_PROP_USER_JY_DISABLE		7	//用户因多次输错‘交易密码’被禁用
#define WA_PROP_USER_JY_ENABLE		8	//‘交易密码’禁用被外部启用

#define WA_FIELD_BEGINDATE		0	//有效起始日期
#define WA_FIELD_ENDDATE		1	//有效终止日期
#define WA_FIELD_YJ_LINK		2	//交易时间连接数
#define WA_FIELD_NYJ_LINK		3	//非交易时间连接数
#define WA_FIELD_THUMB			4	//证书指纹
#define WA_FIELD_RSA			5	//RSA公私钥对

#define WA_OPTIONS_NEWUSER_DISABLE	0x0001	//新开帐户禁用标志
#define WA_OPTIONS_UPDATE_ONLY_PROP	0x0002	//只是更新用户属性，而不更新用户的帐户
#define WA_OPTIONS_AUTO_REGISTER	0x0004	//自动开户的标志
	
struct CWtGroupProperty
{
	int	m_nOperation;

	CString	m_strGroupName;
	long	m_BeginDate;
	long	m_EndDate;
	long	m_lJY_Link;
	long	m_lNJY_Link;
	CString	m_strOptions;
	CString	m_strThumb;
	CString	m_strMima;
	
	CString	m_strOperator;
	
	TCHAR	m_szError[256];
	
	CWtGroupProperty()
	{
		m_nOperation = WA_ADD;
		
		m_lJY_Link  = 0;
		m_lNJY_Link = 0;
		m_BeginDate = 0;
		m_EndDate   = 0;

		memset(m_szError, 0, sizeof(m_szError));
	}
};
	
struct CWtUserProperty
{
	int	m_nOperation;
	
	long	m_lUID;				//
	CString	m_strAccount;		//'K' 主帐号 '1' 上海  '2' 深圳
	CString	m_strGroupName;
	long	m_BeginDate;
	long	m_EndDate;
	long	m_lJY_Link;
	long	m_lNJY_Link;
	CString	m_strOptions;
	CString	m_strThumb;
	CString	m_strGroupProp;
	CString	m_strMima;
	CString	m_strDeptID;
	
	CString	m_strOperator;
	
	TCHAR	m_szError[248];
	long	m_lmsgcode;					//qq号码
	long	m_lOperationOptions;		//操作参数
	
	CWtUserProperty()
	{
		m_nOperation = WA_ADD;
		
		m_lJY_Link  = 0;
		m_lNJY_Link = 0;
		m_lUID      = 0;
		m_BeginDate = 0;
		m_EndDate   = 0;
		memset(m_szError, 0, sizeof(m_szError));
		m_lmsgcode = 0;
		m_lOperationOptions = 0;
	}
};

struct CWtUserInfoData
{
	int	m_nOperation;
	long	m_lUID;	
	CString	m_strAccount;
	CString m_strName;
	CString m_strIDCard;
	CString m_strEmail;
	CString m_strTel;
	CString	m_strDeptID;
	CString m_strPostCode;  
	CString m_strAddress;	
	CString m_strRemark;	
	
	CString	m_strOperator;
	
	TCHAR	m_szError[256];
	CWtUserInfoData()
	{
		m_nOperation = WA_ADD;
		m_lUID = 0;
		memset(m_szError,0,sizeof(m_szError));
	}

};

struct CWTOperatorProperty

{
	int	m_nOperation;
	
	CString	m_strOpName;
	CString	m_strOpPassword;
	CString	m_strDeptID;
	CString	m_strRight;
	
	CString	m_strOperator;
	
	TCHAR	m_szError[256];
	
	CWTOperatorProperty()
	{
		m_nOperation = WA_ADD;
		
		memset(m_szError, 0, sizeof(m_szError));
	}
};

//输入
#define WA_NJiaoYi			0x0001		//在非交易时间内
#define WA_INVAL_THUMB		0x0002		//证书指纹无效
#define WA_NEW_THUMB		0x0004		//新证书指纹
#define WA_NO_REMOTE		0x0008		//不进行远程认证
#define WA_CAN_KICK			0x0010		//检查是否到底用户连接最大数，踢人
#define WA_HEXIN			0x0020		//核新加密
#define WA_CERT				0x0040		//证书方式

//输出
#define WA_NOCHG_THUMB		0x80000000	//不能改变证书指纹
#define WA_NOCHG_RSA		0x40000000	//不能修改RSA密码
#define WA_CHGRSA_FIRST		0x20000000	//第一次登录时必须修改RSA密码
#define WA_NOREGISTER		0x10000000	//未开户，做为自动开户的标志
#define WA_INVALTHUMB		0x08000000	//证书指纹无效
#define WA_TX_ENABLE		0x04000000	//‘通讯密码’禁用被外部启用
#define WA_JY_ENABLE		0x02000000	//‘交易密码’禁用被外部启用
#define WA_MULTI_ACCOUNT	0x01000000	//重复账号
#define WA_REMOTE			0x00800000	//这个用户是不是本地用户
#define WA_KICK_IT			0x00400000	//需要踢人
#define WA_NEED_RECONNECT	0x00200000	//需要重连
#define WA_NEED_KEYACCOUNT	0x00100000	//需要返回主帐户

struct CWtOtherInfo
{
	TCHAR	m_szReserved[204];
	TCHAR	m_szKeyAccount[32];
	long	m_lOperator;
	TCHAR	m_szYybID[16];
};

struct CWtAuthData
{
	CString	m_strAccount;
	long	m_lConnected;

	unsigned char m_szThumb[16];
	unsigned char m_szPrivKey[1440];
	unsigned char m_szPubKey[514];
	long	m_lOptions;
	
	union
	{
		CWtOtherInfo	m_wtInfo;
		TCHAR			m_szError[256];
	};

	CWtAuthData()
	{
		m_lConnected = 0;
		m_lOptions   = 0;
		memset(m_szThumb, 0, sizeof(m_szThumb));
		memset(m_szPrivKey, 0, sizeof(m_szPrivKey));
		memset(m_szPubKey, 0, sizeof(m_szPubKey));

		memset(m_szError, 0, sizeof(m_szError));
	}
};

struct CWtAuthCacheData
{
	TCHAR	m_szAccount[32];
	long	m_lConnected;
	long	m_lModifyTime;
	unsigned char m_szThumb[16];
	unsigned char m_szPrivKey[1440];
	unsigned char m_szPubKey[514];
	long	m_lOptions;
	TCHAR	m_szYybID[16];
	
	
	CWtAuthCacheData()
	{
		m_lConnected = 0;
		m_lOptions   = 0;
		m_lModifyTime = 0;
		memset(m_szAccount,0,sizeof(m_szAccount));
		memset(m_szThumb, 0, sizeof(m_szThumb));
		memset(m_szPrivKey, 0, sizeof(m_szPrivKey));
		memset(m_szPubKey, 0, sizeof(m_szPubKey));
		memset(m_szYybID, 0, sizeof(m_szYybID));
	}
};

struct CWtOpAuthData
{
	CString	m_strOperator;
	CString	m_strOperatorPwd;
	CString	m_strDeptID;
	
	TCHAR	m_szError[256];

	CWtOpAuthData()
	{
		memset(m_szError, 0, sizeof(m_szError));
	}
};

struct CWtChangeTxData
{
	CString m_strAccount;
	char	m_szPassword[32];
	BOOL	m_bRaw;
	union
	{
		CWtOtherInfo	m_wtInfo;
		TCHAR			m_szError[256];
	};
	
	CWtChangeTxData()
	{
		m_bRaw = FALSE;
		memset(m_szError, 0, sizeof(m_szError));
		memset(m_szPassword, 0, sizeof(m_szPassword));
	}
};

struct CWtStatList
{
	double m_fSHAMoney;
	double m_fSHBMoney;
	double m_fSZAMoney;
	double m_fSZBMoney;	
	double m_fSHGMoney;
	double m_fSZGMoney;
	double m_fSHJMoney;
	double m_fSZJMoney;
};


struct CWtStatData						//委托统计信息
{
	long	m_lDate;					//日期 YYYYMMDD
	char	m_szDeptID[16];				//营业部ID
	char	m_szDeptName[32];			//营业部名称
	long	m_lRequest;					//当日请求次数
	long	m_lReqSuccess;				//当日请求成功次数
	long	m_lLogin;					//当日登录次数
	long	m_lLoginSuccess;			//当日登录成功次数
	long	m_lTrade;					//当日委托次数
	long	m_lTraSuccess;				//当日委托成功次数
	double	m_fTraMoney;				//当日委托总金额
	double	m_fBusMoney;				//当日成交总金额
	short	m_nOnline;					//在线人数
	short	m_nMaxOnline;				//最大在线
	short	m_nThread;					//并发请求数
	short	m_nMaxThread;				//最大并发请求数
	
	union 
	{
		CWtStatList m_statList;
		TCHAR	m_szError[256];
	};
	CWtStatData()
	{
		memset(this, 0, sizeof(CWtStatData));
	}
};


struct CWtStatDataLog
{
	CWtStatData m_statData;
	char		m_szTime[8];
};

#define	WD_READ		0					//读数据库设置信息
#define	WD_WRITE	1					//写数据库设置信息

#define WDC_LISTEN			0x0001		//允许监听，即可以有下级		
#define WDC_ASK				0x0002		//允许连接上级

struct CWtDatabaseComm
{
	long		m_lOptions;				//WDC_*
	CommuData	m_muListen;
	CommuData	m_muAsk;
	short		m_nQueryInterval;		//查询上级的时间间隔(秒)
	short		m_nSendInternval;		//向上级发送的时间间隔(秒)
	long		m_lQueryOperator;		//查询时，需要查询的操作
	long		m_lSendOperator;		//向上级发送时，需要发送的操作
	short		m_nAllSend;				//全部同步的时间(据午夜的分钟数)
	long		m_lAllOperator;			//全部同步时，需要发送和查询的操作
};

struct CWtDatabaseInfo					//认证数据库设置
{
	char	m_szConfigFile[128];		//配置文件名
	char	m_szDSN[32];				//ODBC数据源名称
	char	m_szUID[32];				//用户ID
	char	m_szPWD[32];				//用户密码
	char	m_szServerID[20];
	int		m_nMaxMemory;
	int		m_nSaveLimit;

	TCHAR	m_szError[256];

	CWtDatabaseInfo()
	{
		memset(this, 0, sizeof(CWtDatabaseInfo));
	}
};

struct CStDatabaseInfo				//统计数据库设置
{
	char	m_szConfigFile[128];		//配置文件名
	char	m_szDSN[32];				//ODBC数据源名称
	char	m_szUID[32];				//用户ID
	char	m_szPWD[32];				//用户密码
	BOOL	m_bSplit;					//是否需要分别统计深A,沪A,深B,沪B,基金和国债
	
	TCHAR	m_szError[256];

	CStDatabaseInfo()
	{
		memset(this, 0, sizeof(CStDatabaseInfo));
	}
};


struct CWtDetailStatData		//明细统计数据
{
	int		m_nSize;
	long	m_lMaa;				//记录的唯一标志
	long	m_st_date;
	CString	m_deptID;
	CString	m_deptName;
	long	m_reqTime;
	char	m_reqType;
	char	m_ansType;
	CString	m_dlzh;
	CString	m_zjzh;
	CString	m_shzh;
	CString	m_szzh;
	CString	m_gdxm;
	CString	m_zqdm;
	char	m_setcode;
	char	m_mmlb;
	double	m_wtjg;
	long	m_wtsl;
	CString	m_htbh;
	long	m_cjsl;
	double	m_cjje;
	CString	m_gdzh;
	CString	m_dlip;
	CString	m_yhid;
	CString	m_cwxx;
	
	TCHAR	m_szError[256];
	CWtDetailStatData()
	{
		m_nSize   = sizeof(CWtDetailStatData);
		
		m_lMaa    = 0;
		m_st_date = 0;
		m_reqTime = 0;
		m_reqType = 0;
		m_ansType = 0;
		m_setcode = 0;
		m_mmlb    = 0;
		m_wtjg    = 0.0;
		m_wtsl    = 0;
		m_cjsl    = 0;
		m_cjje    = 0.0;
	}
};

struct CWtDetailStatDataNew		//明细统计数据
{
	int		m_nSize;
	long	m_lMaa;				//记录的唯一标志
	long	m_st_date;
	char	m_szdeptID[16];
	char	m_szdeptName[16];
	long	m_reqTime;
	char	m_reqType;
	char	m_ansType;
	char	m_szdlzh[16];
	char	m_szzjzh[16];
	char	m_szshzh[16];
	char	m_szszzh[16];
	char	m_szgdxm[16];
	char	m_szzqdm[8];
	char	m_setcode;
	char	m_mmlb;
	double	m_wtjg;
	long	m_wtsl;
	char	m_szhtbh[16];
	long	m_cjsl;
	double	m_cjje;
	char	m_szgdzh[16];
	char	m_szdlip[16];
	char	m_szyhid[16];
	char	m_szcwxx[40];
	
	TCHAR	m_szError[256];
	CWtDetailStatDataNew()
	{
		memset(this, 0, sizeof(CWtDetailStatDataNew));
		m_nSize   = sizeof(CWtDetailStatDataNew);
	}
};

extern "C"
BOOL WINAPI WT_Initialize(const TCHAR* pszConfigFile, TCHAR* pszError, int nLen);

extern "C"
BOOL WINAPI WT_UpdateGroup(CWtGroupProperty* pGroup);

extern "C"
BOOL WINAPI WT_UpdateUser(CWtUserProperty* pUser);

extern "C"
BOOL WINAPI WT_UpdateOperator(CWTOperatorProperty* pOper);

extern "C"
BOOL WINAPI WT_AuthUser(CWtAuthData* pData);

extern "C"
BOOL WINAPI WT_AuthOperator(CWtOpAuthData* pData, int nOperation);

extern "C"
BOOL WINAPI WT_ChangeTongXunMima(CWtChangeTxData* pChangeTx);

extern "C"
BOOL WINAPI WT_ExDatabaseInfo(CWtDatabaseInfo* pDbInfo, int nMode);

extern "C"
int WINAPI WT_EnumGroupName(TCHAR* pBuffer, int nLen);

extern "C"
int WINAPI WT_Terminate();

extern "C"
int WINAPI WT_UpdateUserInfo(CWtUserInfoData* pUserInfo);

extern "C"
BOOL WINAPI WT_RefreshCache();

extern "C"
BOOL WINAPI ST_Initialize(const TCHAR* pszConfigFile, TCHAR* pszError, int nLen);

extern "C"
int WINAPI ST_UpdateUserInfo(CWtUserInfoData* pUserInfo);

extern "C"
BOOL WINAPI ST_WriteStatData(CWtStatData* pStat);

extern "C"
BOOL WINAPI ST_WriteDetailStatData(CWtDetailStatData* pStat);

extern "C"
int WINAPI ST_Terminate();

extern "C"
int WINAPI WT_GetResultTemplate(const TCHAR* pszSection, const TCHAR* pszKey, char*& pszResult);

typedef BOOL (WINAPI *WA_Initialize)(const TCHAR* pszConfigFile, TCHAR* pszError, int nLen);
typedef BOOL (WINAPI *WA_UpdateGroup)(CWtGroupProperty* pGroup);
typedef BOOL (WINAPI *WA_UpdateUser)(CWtUserProperty* pUser);
typedef BOOL (WINAPI *WA_UpdateOperator)(CWTOperatorProperty* pOper);
typedef BOOL (WINAPI *WA_AuthUser)(CWtAuthData* pData);
typedef BOOL (WINAPI *WA_AuthOperator)(CWTOperatorProperty* pData, int nOperation);
typedef BOOL (WINAPI *WA_ChangeTongXunMima)(CWtChangeTxData* pChangeTx);
typedef BOOL (WINAPI *WA_ExDatabaseInfo)(CWtDatabaseInfo* pDbInfo, int nMode);
typedef int  (WINAPI *WA_EnumGroupName)(TCHAR* pBuffer, int nLen);
typedef int  (WINAPI *WA_Terminate)();
typedef BOOL (WINAPI *WA_UpdateUserInfo)(CWtUserInfoData* pUserInfo);
typedef BOOL (WINAPI *WA_RefreshCache)();

typedef BOOL (WINAPI *SA_Initialize)(const TCHAR* pszConfigFile, TCHAR* pszError, int nLen);
typedef int  (WINAPI *SA_Terminate)();
typedef BOOL (WINAPI *SA_ExDatabaseInfo)(CStDatabaseInfo* pDbInfo, int nMode);
typedef BOOL (WINAPI *SA_WriteStatData)(CWtStatData* pStat);
typedef BOOL (WINAPI *SA_WriteDetailStatData)(CWtDetailStatData* pStat);

#ifdef __cplusplus
}
#endif

#pragma pack()
#endif
