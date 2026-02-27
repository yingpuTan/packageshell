
#ifndef INC_USER_AUTH_H
#define INC_USER_AUTH_H

#pragma pack(1)

#ifdef __cplusplus
extern "C"
{
#endif

// error codes
#define UAE_USER_NOT_EXIST		0x0001	 //用户不存在
#define UAE_INVALID_PWD			0x0002	 //无效口令
#define UAE_USER_OUT_DATE		0x0004	 //帐号已过期
#define UAE_EXCEED_MAX_COUNT	0x0008	 //该帐号超过当天允许的最多登录次数
#define UAE_EXCEED_PAR_CONN		0x0010	 //该帐号超过允许的最大并发连接数
#define UAE_INVALID_IP_RANGE	0x0020   //无效的IP网段
#define UAE_NO_RIGHT			0x0040	 //用户无此种权限
#define UAE_USER_DISABLE		0x0080	 //用户被禁用
#define UAE_COMM_FAILED			0x0100	 //通讯失败
#define UAE_ALREADY_EXIST		0x0200
#define UAE_NOT_FOUND			0x0400

//request types
#define UA_REQUEST_SHISHI	0x0001	//实时行情

#define UA_REQUEST_HQ		0x0001	//行情
#define UA_REQUEST_BROWSE	0x0002	//浏览

struct CUserAuthRequest
{
	unsigned short	m_nSize;		// = sizeof(CUserAuthRequest), 用于区分版本
	char			m_szUID[33];	// 用户ID
	char			m_szPwd[21];	// 用户口令
	char			m_szAddr[16];	// 用户IP地址
	unsigned short	m_nServerPort;  // 服务器端口号
	unsigned short	m_bInJiaoYi;	// 当前处于交易时间: 1; 非交易时间: 0
	DWORD			m_nRequestType; // 请求类型，目前仅为实时行情
	DWORD			m_dwReserved;	//保留，为0
};

struct CUserAuthReply
{
	DWORD	m_dwErrorCode;		  // 若认证通过，m_dwErrorCode = 0; 否则
								  // m_dwErrorCode 为错误代码。
	DWORD	m_dwAuthID;			  // 若m_dwErrorCode = 0, m_dwAuthID 为该用户的标识，
								  // 在以后的函数调用中用它作为用户的标识。
	DWORD	m_dwMaxTime;		  // 允许的最大连接时间(单位为秒), 0表示无时间限制
	BOOL	m_bStop;			  // 超过最大连接时间时，是否强行断开连接
								  // 以下4项仅供行情服务器参考
	DWORD	m_dwJyMaxTime;		  // 交易时允许的最大连接时间
	BOOL	m_bJyStop;			  // 交易时超过最大连接时间时，是否强行断开连接
	DWORD	m_dwNjyMaxTime;		  // 非交易时允许的最大连接时间
	BOOL	m_bNjyStop;			  // 非交易时超过最大连接时间时，是否强行断开连接
	DWORD	m_dwTotalVisitCount;
	DWORD	m_dwTodayVisitCount;
	DWORD	m_dwNowVisitCount;
	DWORD	m_dwSupAttrib;		  // 特权用户属性
	char	m_szErrorText[64];	  // 若m_dwErrorCode != 0，m_szErrorText为错误信息
};

struct CUserAccessInfo
{
	unsigned short	m_nSize;		// = sizeof(CUserAccessInfo), 用于区分版本
	DWORD			m_dwAuthID;		// 用户标识，该标识由前面的UserLogin调用得到
	DWORD			m_dwDataAmount; // 通讯数据量(bytes)
};

struct CUserChgPwdRequest
{
	unsigned short	m_nSize;		// = sizeof(CUserChgPwdRequest), 用于区分版本
	DWORD			m_dwAuthID;		// 用户标识，该标识由前面的UserLogin调用得到
	char			m_szNewPwd[21]; // 新的用户口令
};

struct CUserChgPwdReply
{
	DWORD			m_dwErrorCode;		//若修改口令成功，为0; 否则为错误代码
	char			m_szErrorText[64];	// 若m_dwErrorCode != 0，m_szErrorText为错误信息
};


struct CAccessTrace
{								//	明细数据			综合数据
	char	m_szUID[33];		//	用户ID				用户ID
	char	m_szTime_s[20];		//	起始时间			不用
	char	m_szTime_e[20];		//	结束时间			不用
	char	m_user_addr[16];	//	用户IP地址			不用
	char	m_server_addr[16];	//	行情服务器IP地址	不用
	long	m_request;			//	请求类型			请求次数
	long	m_result;			//	请求结果			成功次数
	long	m_data_amount;		//	数据流量（字节）	数据流量（字节）
	long	m_lConnectTime;		//	连接时间（秒）		连接时间（秒）
	CAccessTrace()
	{
		memset(this, 0, sizeof(CAccessTrace));
	}
};
//BOOL WINAPI InitUserAuth();

//void WINAPI EndUserAuth();

//void WINAPI UserLogin(CUserAuthRequest *pRequest /*[in]*/, CUserAuthReply *pReply /*[out]*/);

//void WINAPI UserLogout(CUserAccessInfo *pInfo /*[in]*/);

//void WINAPI UserChangePwd(CUserChgPwdRequest *pRequest /*[in]*/, CUserChgPwdReply *pReply /*[out]*/);


#ifdef __cplusplus
}
#endif

#pragma pack()

#endif
