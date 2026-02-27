//主站数据库管理DLL的结构和调用接口
#ifndef _DBSTRUCT_H
#define _DBSTRUCT_H
//
#pragma	pack(1)
#define UP_JINJI		0x0001
#define UP_NOCHANGEPWD	0x0002
#define UP_NOPASSWORD	0x0004

struct SendUserInfo
{
	CString Uid;
    CString Password;
	CString IP;
	BOOL IsInJy;
	BOOL IsChangePwd;
	int nConnected;
	SendUserInfo()
	{nConnected=0;}
};

//---------------
struct UserTraceInfo
{
	CString		Uid;
	CString		Request;
	CTime		Time_s;
	CTime		Time_e;
	CString		Result;
	CString		Com;
	BOOL		IsInJy;
};
//------------------
struct  RequestUserInfo
{
	BOOL	IsLegal;   //TRUE表示用户合法
	float 	Jy_Time;
	float 	NJy_Time;
	BOOL	Jy_Stop;
	BOOL	NJy_Stop;
	long	m_lSupper;
	char	IllegalInfo[64];  //用户不合法的原因
	RequestUserInfo()
	{
		IsLegal=FALSE;
	}
};

//------------------
struct CUserInfo
{
	CString		m_strUID;
	CString		m_strPwd;
	CString		m_strResult;
	CString		m_strRequest;
	float		m_fJyTime;
	float		m_fNjyTime;
	BOOL		m_bJyStop;
	BOOL		m_bNJyStop;
	long		m_lSupper;
	DWORD		m_dwAuthID;
};
//----------------------
void WINAPI UserManager(BOOL bShowNet = TRUE);
void WINAPI AskUserInfo(RequestUserInfo &UserInfoWant,SendUserInfo& UserInfoSend);
void WINAPI WriteUserTrace(UserTraceInfo &UserInfo );

//log file struct
struct LoginTraceInfo
{
	char	m_szUid[24];
	char	m_szRequest[16];
	char	m_szResult[32];
	char	m_szCom[16];
	long	m_lTime_s;
	long	m_lTime_e;
	LoginTraceInfo()
	{
		memset(this, 0, sizeof(LoginTraceInfo));
	}
};

#define LS_TOTAL_COUNT		"totalcount\r\n"		//总的登录人数
#define LS_TODAY_COUNT		"todaycount\r\n"		//今天的登录人数			

struct LoginStat
{
	char	m_szUid[24];
	long	m_lJyCount;
	long	m_lNJyCount;
	
	LoginStat()
	{
		memset(this, 0, sizeof(LoginStat));
	}
};

//新版行情认证数据结构
#ifdef __cplusplus
extern "C" {
#endif

#define HA_OPTIONS_NO			'0'		//无此属性选择，其值亦可为其他值
#define HA_OPTIONS_HAS			'1'		//有此属性选择
#define HA_OPTIONS_USE_GROUP	'9'		//使用组属性

#define HA_PROP_NOCHECK_PWD			0	//不校验密码
#define HA_PROP_NOCHG_PWD			1	//不能修改密码
#define HA_PROP_EMPTY_PWD			2	//密码可以为空
#define HA_PROP_CHGPWD_FIRST		3	//第一次登录时必须修改密码
#define HA_PROP_USER_DISABLE		4	//该用户被禁用
#define HA_PROP_NOTICE_ENABLE		5	//允许发紧急公告
#define HA_PROP_JYOVERTIME_ENABLE	6	//允许交易时间超时
#define HA_PROP_NJYOVERTIME_ENABLE	7	//允许非交易时间超时
#define HA_PROP_JY_CONTROL			8	//交易时间必须通过委托认证
#define HA_PROP_NJY_CONTROL			9	//非交易时间必须通过委托认证

#define HA_FIELD_BeginDate		0	//有效起始日期
#define HA_FIELD_EndDate		1	//有效终止日期
#define HA_FIELD_JY_Link		2	//交易时间连接数
#define HA_FIELD_NJY_Link		3	//非交易时间连接数
#define HA_FIELD_JY_Duration	4	//交易时间连接时间
#define HA_FIELD_NJY_Duration	5	//非交易时间连接时间
#define HA_FIELD_JY_Times		6	//交易时间连接次数
#define HA_FIELD_NJY_Times		7	//非交易时间连接次数
#define HA_FIELD_Granted_IP		8	//允许登录的网段
#define HA_FIELD_Denied_IP		9	//禁止登录的网段
#define HA_FIELD_AreaID			10	//所属地区ID
#define HA_FIELD_DeptIP			11	//可信任的委托主站IP
#define HA_FIELD_Message		12	//用户信息

struct CHqGroupProperty
{
	short	m_nSize;
	CString	m_strGroupName;
	long	m_lBeginDate;
	long	m_lEndDate;
	long	m_lJY_Link;
	long	m_lNJY_Link;
	long	m_lJY_Duration;
	long	m_lNJY_Duration;
	long	m_lJY_Times;
	long	m_lNJY_Times;
	long	m_lGranted_IP[5];
	long	m_lGranted_MK[5];
	long	m_lDenied_IP[5];
	long	m_lDenied_MK[5];
	CString	m_strOptions;
	CString	m_strAreaID;
	CString	m_strDeptIP;

	TCHAR	m_szError[256];
	
	CHqGroupProperty()
	{
		m_nSize = sizeof(CHqGroupProperty);
		memset(&m_lBeginDate, 0, sizeof(long) * 28);
		memset(m_szError, 0, sizeof(m_szError));
	}
};

struct CHqUserProperty
{
	short	m_nSize;
	long	m_lUserNumber;
	CString	m_strUserID;
	CString	m_strUserName;
	CString	m_strUserPwd;
	CString	m_strGroupName;
	long	m_lBeginDate;
	long	m_lEndDate;
	long	m_lJY_Link;
	long	m_lNJY_Link;
	long	m_lJY_Duration;
	long	m_lNJY_Duration;
	long	m_lJY_Times;
	long	m_lNJY_Times;
	long	m_lGranted_IP[5];
	long	m_lGranted_MK[5];
	long	m_lDenied_IP[5];
	long	m_lDenied_MK[5];
	CString	m_strOptions;
	CString	m_strGroupProp;
	CString	m_strAreaID;
	long	m_lRegDate;
	CString	m_strDeptID;
	CString	m_strMessage;
	
	TCHAR	m_szError[256];
	
	CHqUserProperty()
	{
		m_nSize = sizeof(CHqUserProperty);
		
		m_lUserNumber = 0;
		m_lRegDate    = 0;
		
		memset(&m_lBeginDate, 0, sizeof(long) * 28);
		memset(m_szError, 0, sizeof(m_szError));
	}
};

#define HIO_NOCHECK_PWD			0x0001	//不校验密码
#define HIO_NOCHG_PWD			0x0002	//不能修改密码
#define HIO_EMPTY_PWD			0x0004	//密码可以为空
#define HIO_CHGPWD_FIRST		0x0008	//第一次登录时必须修改密码
#define HIO_USER_DISABLE		0x0010	//该用户被禁用
#define HIO_NOTICE_ENABLE		0x0020	//允许发紧急公告
#define HIO_JYOVERTIME_ENABLE	0x0040	//允许交易时间超时
#define HIO_NJYOVERTIME_ENABLE	0x0080	//允许非交易时间超时
#define HIO_JY_CONTROL			0x0100	//交易时间必须通过委托认证
#define HIO_NJY_CONTROL			0x0200	//非交易时间必须通过委托认证
#define HIO_INTERNAL_UID		0x0400	//内部的用户，不需要认证
#define HIO_MAX_LINK			0x0800	//超出了最大用户数，需要断开当前的用户
#define HIO_RECONNECT			0x1000	//通过备份列表上来的用户

struct CHqOtherInfo
{
	long	m_lConnected;			//本用户在线个数
	long	m_lTotalReceived;		//接收的总字节数
	long	m_lTotalSend;			//发送的总字节数
	long	m_lRequest;				//请求总次数
	long	m_lTimePassed;			//在线时间(秒)
	long	m_lIsJiaoYi;			//是否交易时间(1 是 0 否)

	long	m_lOptions;				//用户属性
	long	m_lJY_Duration;			//交易时间连接时间
	long	m_lNJY_Duration;		//非交易时间连接时间
	long	m_lReserved[8];			//保留的字段
	char	m_szGroupName[32];		//用户所属的组名
	char	m_szAreaID[16];			//用户所在的地区ID
	char	m_szMessage[128];		//用户信息
};

struct CHqStatInfo
{
	short	m_nSize;
	long	m_lDate;				//日期(YYYYMMDD)
	long	m_lTotalLogin;			//总登录次数
	long	m_lTodayLogin;			//今日登录次数
	long	m_lTodaySuccLogin;		//今日成功登录次数
	long	m_lOnline;				//在线人数
	long	m_lMaxOnline;			//今日最大在线

	CHqStatInfo()
	{
		memset(this, 0, sizeof(CHqStatInfo));
		m_nSize = sizeof(CHqStatInfo);
	}
};
//m_lMethod 输入
#define HIM_AUTH			1	//用户认证
#define HIM_CHG_PWD			2	//修改密码
#define HIM_DEPTIP			3	//委托主站IP认证

#define HIM_ERROR			-1	//认证失败或用户不合法

//m_lMethod 输出
#define HIM_SUCCESS			0	//操作成功

struct CHqUserInfo
{
	short	m_nSize;			//
	long	m_lUserNumber;		//用户号码			
	
	char	m_szUserID[32];		//用户ID
	char	m_szUserName[32];	//用户姓名
	char	m_szUserPwd[32];	//用户密码
	char	m_szIP[16];			//用户登录的IP地址
	
	long	m_lMethod;			//操作
	union
	{
		CHqOtherInfo	m_hqInfo;
		TCHAR			m_szError[256];
	};
	CString	m_strMessage;

	CHqUserInfo()
	{
		m_nSize = sizeof(CHqUserInfo);
		m_lUserNumber = 0;
		m_lMethod     = HIM_ERROR;
		memset(m_szError, 0, sizeof(m_szError));
		
		memset(m_szUserID, 0, sizeof(m_szUserID));
		memset(m_szUserName, 0, sizeof(m_szUserName));
		memset(m_szUserPwd, 0, sizeof(m_szUserPwd));
		memset(m_szIP, 0, sizeof(m_szIP));
	}
};

struct CHqUserTrace
{
	short	m_nSize;
	char	m_szUserID[16];
	char	m_szIP[16];	
	long	m_lTotalReceived;	//接收的总字节数
	long	m_lTotalSend;		//发送的总字节数
	long	m_lRequest;			//请求总次数
	long	m_lTime_S;			//上线时间
	long	m_lTime_E;			//离线时间
	char	m_szError[32];		//错误信息

	CHqUserTrace()
	{
		memset(this, 0, sizeof(CHqUserTrace));
		m_nSize = sizeof(CHqUserTrace);
	}
};

extern "C"
BOOL WINAPI HQ_Initialize(const TCHAR* pszConfigFile, TCHAR* pszError, int nLen);

extern "C"
BOOL WINAPI HQ_AuthUser(CHqUserInfo* pUserInfo);

extern "C"
BOOL WINAPI HQ_WriteUserTrace(CHqUserInfo* pUserInfo);

extern "C"
BOOL WINAPI HQ_SetConfig();

extern "C"
BOOL WINAPI HQ_GetTodayStatInfo(CHqStatInfo* pStat);

typedef BOOL (WINAPI *HA_Initialize)(const TCHAR* pszConfigFile, TCHAR* pszError, int nLen);
typedef BOOL (WINAPI *HA_AuthUser)(CHqUserInfo* pUserInfo);
typedef BOOL (WINAPI *HA_WriteUserTrace)(CHqUserInfo* pUserInfo);
typedef BOOL (WINAPI *HA_SetConfig)();
typedef BOOL (WINAPI *HA_GetTodayStatInfo)(CHqStatInfo* pStat);
typedef BOOL (WINAPI *HA_GetHqLogFile)(TCHAR* pBuffer, int nLength);

#ifdef __cplusplus
}
#endif

#pragma pack()
#endif