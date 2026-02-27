#ifndef INC_COMMAPI_H
#define INC_COMMAPI_H

#pragma pack(1)

#ifdef __cplusplus
extern "C" {
#endif

////////////////////////////////////////////////////////////////////////////////////////////
//Notify Message : DLL ==> User
#define CLX_NOTIFY_MSG	_T("Clx Notify")

// OnThisMessage(WPARAM wParam, LPARAM lParam)
// wParam : not used
// lParam : pointer to struct CNI_General or derived struct
// DLL uses SendMessage(not PostMessage) to send the message.

#define CEV_START_CONNECT	0x0001
#define CEV_CONNECT_FAIL	0x0002
#define CEV_SESSION_DELETE	0x0003
#define CEV_CONNECT_SUCC	0x0004
#define CEV_DISCONNECTED	0x0008
#define CEV_ALLCLOSED		0x0010
#define CEV_RECEIVE_DATA	0x0020
#define CEV_SEND_DATA		0x0040
#define CEV_SPEED_TEST		0x0080		// 测速消息
#define CEV_CONNECT_PROMPT	0x0100
#define CEV_IDLE			0x0200
#define CEV_ASK_DATA		0x0400		//DLL ask User for some data.
#define CEV_KEY_PWD			0x0800
#define CEV_RECONNECT		0x1000
#define CEV_CERT            0x2000
#define CEV_NOCERT          0x4000
#define CEV_LOGIN_ACCOUNT	0x8000
#define CEV_OPEN_CONNECT	0x0011
//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-20 10:49]
#define CEV_SUPPORT_FLAG_GM	0x14444    //主站是否支持国密算法通知消息
//__Add_by_lirenbo_SEC_VER_<[53402]>END


#define CERT_REBIND         0x1
#define CERT_NORMAL         0x2

//CEV_KEY_PWD	取一些特殊信息失的wParam参数定义
#define KEY_CERTPWD			0   //证书密码
#define KEY_ACCOUNT			1	//登录帐号
#define KEY_CERTNAME		2	//证书名称

struct CNI_General
{
	int m_nSize; // size of structure
	long m_lCommID;
	int m_nEvent; // CEV_...
};

struct CNI_ConnectPrompt
{
	struct CNI_General m_hd;
	const TCHAR *m_pszPrompt;
};

#define CLX_CF_CONTACT			0x0001		//主站已经连上
#define CLX_CF_NOPROMPT			0x0002		//不显示提示
#define CLX_CF_PROXYSUCC		0x0004		//代理已经连接成功

struct CNI_ConnectFail
{
	struct CNI_General m_hd;

	int		m_nErrorCode;		//CLX_CF_*	
	int		m_nReturnCode;		//主站返回的错误代码

	BOOL m_bServerContacted;
	const TCHAR FAR *m_pszErrorText;

	CNI_ConnectFail()
	{
		memset(this, 0, sizeof(CNI_ConnectFail));
		m_hd.m_nSize = sizeof(CNI_ConnectFail);
	}
};

#define CLX_CP_SSL		0		//SSL加密
#define CLX_CP_HEXIN	1		//核新加密
#define CLX_CP_PLAIN	2		//明文
#define	CLX_CP_CERT		3		//需要证书的SSL协议

struct CNI_ConnectSucc
{
	struct CNI_General m_hd;
	int m_nMaxConnectTime;	// unit: minute
	int m_nCryptProtocol;	// 加密协议 CLX_CP_...
	BOOL m_bMakeSignature;
	int m_nInSigOffset;
	int m_nOutSigOffset;
	
	BOOL m_bIsNeedCert;		//是否是带证书的SSL通讯加密方式
	CNI_ConnectSucc()
	{
		memset(this, 0, sizeof(CNI_ConnectSucc));
	}
};

struct CNI_Disconnected
{
	struct CNI_General m_hd;
	int m_nLocalOrRemote; // local : 0; remote : 1
};

#define CLX_TS_START	0x0001
#define CLX_TS_MIDDLE   0x0002
#define CLX_TS_END      0x0004
#define CLX_TS_ERROR    0x0008
#define CLX_TS_CANCEL	0x0010

struct CNI_ReceiveData
{
	struct CNI_General m_hd;
	int m_nStatus; // CLX_TS_...
	BOOL m_bFile;
	long m_lDataTotal;
	long m_lDataTransmited;    // bytes already received or sended
	const char* m_pszData; // if m_bFile is TRUE, m_pszData points to file name
};

struct CNI_SpeedTest
{
	struct CNI_General m_hd;
	DWORD m_dwClientSpeedTest;
	long m_lResult;
	short m_nPort;
	CString m_strAddress;
	CString m_strData;
};

#define CNI_SendData CNI_ReceiveData

#define CLX_AD_INIT		0x0001		//ask for init data.
struct CNI_AskData
{
	struct CNI_General	m_hd;
	short				m_nType;	//CLX_AD_...
};

struct CNI_KeyPwd
{
	struct CNI_General m_hd;
	TCHAR m_szKeyPwd[32];	
};

struct CNI_LoginAccount
{
	struct CNI_General m_hd;
	int   m_nControl;
	TCHAR m_szLoginAccount[32];	
};

struct CNI_Reconnect
{
	struct CNI_General m_hd;
	long	m_lReconnect;
	
	CNI_Reconnect()
	{
		memset(this, 0, sizeof(CNI_Reconnect));
	}
};

struct CNI_OpenConnect
{
	struct CNI_General m_hd;
	BOOL	m_bOpenConnect;

	CNI_OpenConnect()
	{
		memset(this, 0, sizeof(CNI_OpenConnect));
	}
};

///////////////////////////////////////////////////////////////////////////////////////////
// API : User ==> DLL
//当前的主站设置

#define CLX_ERR_NO_MEMORY			_T("内存不足")
#define CLX_ERR_GENERAL				_T("一般性错误")
#define CLX_ERR_INVALID_HANDLE		_T("非法的通讯句柄")
#define CLX_ERR_NOT_CONNECTED		_T("连接断开")
#define CLX_ERR_NOT_SUPPORT			_T("本版本不支持此功能")
#define CLX_ERR_INVALID_ADDRESS		_T("主站不存在或地址非法")

#define CC_SERVERNAME			0x0001		//主站名称
#define CC_USERID				0x0002		//用户ID(可有多个,用 ; 分开)
#define CC_USERPWD				0x0003		//用户密码(可有多个,用 ; 分开)
#define CC_WRITE_USERID			0x0004		//设置用户ID(可有多个,用 ; 分开)
#define CC_ALL_SERVER			0x0005		//取所有的主站信息，格式：名称(IP)。(多个 ; 分开)
#define CC_WRITE_CURSERVER		0x0006		//设置当前选择的主站索引值
#define CC_PORT					0x0007		//用户PORT(可有多个,用 ; 分开)
#define CC_DEPT_ID				0x0008		//营业部ID
#define CC_DYNAMIC_IP			0x0009		//设置主站的动态IP地址
#define CC_CRYPTPROTOCOL		0x000A		//营业部的加密协议
#define CC_WRITE_CRYPT			0x000B		//设置当前主站的加密协议
#define CC_GET_DEPTLIST			0x000C		//取主站下面的营业部列表
#define CC_SET_DEPTLIST			0x000D		//设置主站下面的营业部列表
#define CC_CONNECT_NEXT			0x000E		//Connect超时，连下一个
#define CC_GET_PEERIP			0x000F		//取主站IP
#define	CC_GET_VSUNSIGN			0x0012		//取营业部是否需要尉深签名 0不需要 1需要
#define CC_CHANGE_SSL			0X0013      //把SSL修改成CERT
#define CC_MANAGE_CERT			0X0014      //证书管理
#define CC_MANAGE_COMM			0X0015      //管理通讯配置
#define CC_SERVER_INFO			0X0016      //所有通讯信息
#define CC_GET_DYNAMIC_IP		0x0017		//读入主站的动态IP地址(主站测试速度用)
#define CC_SET_DYNAMIC_IP		0x0018		//写主站的动态IP地址(主站测试速度用)
#define CC_CONNECT_FAST			0x0019		//按照测试结果优化列表
#define CC_UPDATE_OVERWRITE		0x001A		//更新配置是否覆盖本地
#define CC_GET_CURPROXY			0x001B		//得到当前代理标志
//#define CC_SET_PROXY			0x001C		//设置代理
#define CC_GET_SERVER_INFO		0x001D		//取主站信息
#define CC_SET_SERVER_INFO		0x001E		//设置主站信息
#define CC_GET_SERVER_NOTICE	0x001F		//取得服务器公告信息
#define CC_GET_ACCOUNT_TYPE		0x0020		//取得营业部自己的账号类型
#define CC_GET_WTSET_INFO		0x0021		//取得委托营业部名称段下的数据项目
#define CC_DOWN_WT_SET			0x0022		//到数据中心下载委托配置
#define CC_SHOW_DOWN_DLG		0x0023		//显示配置下载对话框
#define CC_UPDATE_WT_CONFIG		0x0024		//更新委托营业部配置
#define CC_SET_VERIFY_CT		0x0025		//向认证中心回写
#define CC_AFLUSH_VERSION		0x0026		//同花顺版本
#define CC_SET_DEPT_ID			0x0027		//设置营业部ID，如用户手工选择营业部后保存下来
#define CC_WRITE_CURPROXY		0x0028		//设置当前代理
#define CC_GET_PEERPORT			0x0029		//取主站端口
#define CC_IS_USE_HXGC			0x002A		//判断是否使用绿色通道
#define CC_SET_SUPPORT_FLAG		0x002B		//设置与主站握手时用的客户端标志串
#define CC_DYNPWD_CHALLENGE		0x002C		//获取动态口令坐标
#define CC_SET_ALL_PROTOCOL		0x002D		//设置所有站点的协议
#define CC_SET_LOW_LEVEL		0x002E		//设置低安全级别标志
#define CC_SET_WTSET_INFO		0x002F		//设置委托营业部名称段下的数据项目
#define CC_SET_PARENT_WND		0x0030		//设置父窗口句柄
#define CC_SET_MEM_INIFILE		0x0031		//设置内存配置文件
#define CC_GET_SERVER_SUPPORT	0x0032		//取服务器功能标志位
#define CC_SET_DEPT_NAME		0x0033		//设置营业部名称，如用户手工选择营业部后保存下来
#define CC_DEPT_NAME			0x0034		//营业部名称
#define CC_GET_UKEY_INFO		0x0035		//获取ukey信息
#define CC_DLG_UKEY_INFO		0x0036		//查看ukey信息
#define CC_NEW_USER_INFO		0x0037		//使用新用户信息格式
#define CC_WRITE_CURSITE		0x0038		//保存当前站点信息
#define CC_LOGIN_SUPPORT_ZIP	0x0039		//主站是否支持登录压缩
//__Add_by_lirenbo_SEC_VER_<[15594]>[财富证券-委托需求]委托登入框改造 from 2014财富证券手机&PC项目1期_BEGIN  [2015-2-13 13:33]
#define CC_LOGIN_ACCOUNT_TYPE	0x0040		//取得登录账号类型
//__Add_by_lirenbo_SEC_VER_<[15594]>END
//__Add_by_lirenbo_SEC_VER_<[53402]>[中信证券-交易需求]国密客户端开发_BEGIN  [2017-1-20 10:47]
#define CC_GET_SERVER_SUPPORT_LENGTH	0x0041		//取服务器功
//__Add_by_lirenbo_SEC_VER_<[53402]>END

#define CP_ADDRESS			_T("Address")		// 主站地址
#define CP_PORT				_T("Port")			// 主站端口
#define CP_COMMTYPE			_T("CommType")		// 通讯类型（扩展）HEXIN/SSL/CERT/DN/DNC/UKS/UK等
#define CP_PROTOCOL			_T("Protocol")		// 通讯协议，HEXIN/SSL/CERT
#define CP_SERVERNAME		_T("ServerName")	// 主站名称
#define CP_USERNAME			_T("UserName")		// 用户名
#define CP_PASSWORD			_T("Password")		// 密码
#define CP_HWNDNOTIFY		_T("HwndNotify")	// 响应窗口句柄
#define CP_LINKTYPE			_T("LinkType")		// 连接类型
#define CP_PROXYSOCKET		_T("ProxySocket")	// 代理句柄
#define CP_SERVERINDEX		_T("ServerIndex")	// 主站序号
#define CP_RESERVED			_T("Reserved")		// 保留字段
#define CP_BACKUP			_T("Backup")		// 备份地址
#define CP_CERTKEY			_T("CertKey")		// 证书密码
#define CP_ACCOUNT			_T("Account")		// 登录帐户
#define CP_CERTNAME			_T("CertName")		// 证书ID

struct ClxConnectParam
{
	CString	m_strServerID;
	CString m_strCommType;
	CString	m_strCommProtocol;
	CString	m_strID;
	CString	m_strPwd;
	CString	m_strServerIP;
	CString m_strBackup;	// 备份主站列表
	CString m_strCertKey;
	CString m_strAccount;
	CString m_strCertName;
	CString m_strServerIndex;
	
	short	m_nTransType;
	HWND	m_hwndNotify;
	long*	m_plCommID;
	long	m_lReserved;
	short	m_nPort;
	BOOL	m_bHandleMessage;
	void*	m_pProxySocket;
	void*	m_pfnCallBack;
	BOOL	m_bNoCheckToken;
	
	ClxConnectParam()
	{
		m_nTransType	 = 0;
		m_hwndNotify	 = NULL;
		m_plCommID		 = NULL;
		m_lReserved		 = 0;
		m_nPort			 = 0;
		m_bHandleMessage = FALSE;
		m_pProxySocket	 = NULL;
		m_pfnCallBack	 = NULL;
		m_bNoCheckToken	 = FALSE;
	}
};

void WINAPI ClxSSLInit();
void WINAPI ClxSSLUnit();
int  WINAPI ClxCheckUserCert(HWND hWnd);

#define	CO_ONETON		0x0001		//可建立一对多连接
#define	CO_NINONE		0x0002		//可有多条连接
#define	CO_LOCAL		0x0004		//本地通讯
#define	CO_INTERNAL		0x0008		//内部使用

typedef struct tagClxCaps
{
	const TCHAR*	m_pszClass;
	const TCHAR*	m_pszID;
	const TCHAR*	m_pszName;
	long		m_lOptions;	
	long		m_lReserved;
} ClxCaps;

#define CLX_MAX_UKEY_CERT 8
typedef struct tagClxUkeyInfo
{
    char m_szTokenId[256];        ///< 硬件证书标识
	char m_szAccount[32];
	char m_szAccountType[4];
	char m_szCompany[64];
	char m_szDeptment[32];
	char m_szUserName[256];
	char m_szDateBegin[32];
	char m_szDateEnd[32];
	char m_szIssuser[32];
	char m_szLevelRSA[16];
	char m_szStatus[16];
	char m_szCertPwd[32];
	char m_szTokenType[4];		///UKEY类型标识	聂斌滨
} ClxUkeyInfo;

#define PI_NULL		-1		//不使用代理
#define PI_SOCKS	0		//使用SOCKS代理协议
#define PI_HTTP		1		//使用HTTP代理协议
#define PI_SOCKS5	2		//使用HTTP代理协议

class ProxyInfo
{
public:
	CString	m_strUser;
	CString	m_strPwd;
	CString	m_strProxyIP;
	int		m_nPort;
	int		m_nOptions;
	BOOL	m_bUseProxy;
	BOOL	m_bUseHXGC;
	int		m_nPortHXGC;
	
	void FixOptions();
	
	ProxyInfo()
	{
		m_bUseProxy = FALSE;
		m_bUseHXGC = FALSE;
		m_nPort = 0;
		m_nPortHXGC = 8800;
		m_nOptions = PI_SOCKS;
	}
	
    ProxyInfo& operator=(const ProxyInfo& proxy)
	{
		m_strUser = proxy.m_strUser;
		m_strPwd = proxy.m_strPwd;
		m_strProxyIP = proxy.m_strProxyIP;
		m_nPort = proxy.m_nPort;
		m_nOptions = proxy.m_nOptions;
		m_bUseProxy = proxy.m_bUseProxy;
		m_bUseHXGC = proxy.m_bUseHXGC;
		m_nPortHXGC = proxy.m_nPortHXGC;
		return *this;
	}
};

typedef void (WINAPI *SessionCloseHook)(long lCommID);
typedef DWORD (WINAPI* HCERT_DOWORK_CALLBACK)(int sID, LPCTSTR lpszData, int cbData);		// 客户端层次的回调函数(在session中回调) [2/21/2013 niebinbin]

//用户端使用的函数
BOOL WINAPI ClxCommInit(const TCHAR* pszProfile, SessionCloseHook pHook = NULL);
BOOL WINAPI ClxGetLastError(TCHAR* szBuf, int nLen);

void WINAPI ClxOtherInit();
int  WINAPI ClxStartSSL(BOOL bForceCert);
int  WINAPI ClxFindCert(LPCTSTR pszFilter, LPCTSTR pszPass); //-1没有SSL客户端 -2没有符合条件的证书，－3证书密码错误，大于等于0成功
BOOL WINAPI ClxConnect(ClxConnectParam *pConnectParam);
BOOL WINAPI ClxIsConnect(long lCommID);
BOOL WINAPI ClxDisconnect(long lCommID);
BOOL WINAPI ClxSendData(long lCommID, const char* pszBuffer, int cbBuffer);
BOOL WINAPI ClxSendFile(long lCommID, const TCHAR* pszFileName);
BOOL WINAPI ClxConnectNext(long lCommID);   //  用于当通讯Connect超时后，请求通讯层连下一个主站
int	 WINAPI ClxGetCertNameList(char* pszCertNameList, int nSize);			//获取证书列表

void WINAPI ClxCloseAll(HWND hWnd);

BOOL WINAPI ClxSetCommOptions(const TCHAR* pszParam, const TCHAR* pszCommProtocol, HWND hwndParent, BOOL bCaifuVersion = FALSE);
int  WINAPI ClxOperator(const TCHAR* pszCommProtocol, const TCHAR* pszOperator, void* pData, int nLen);
int  WINAPI ClxGetCurSetting(const TCHAR* pszCommProtocol, long lOperator, const TCHAR* pszParam, TCHAR* pBuf, int nLen);

BOOL WINAPI ClxHardTokenCheck(CString& strCertName, CString& strAccount, CString& strCertPwd);
BOOL WINAPI ClxHardTokenSign(long lCommID, CString& strSignIn, CString& strSignOut, CString& strCertData);
BOOL WINAPI ClxHardTokenSign2(long lCommID, CString& strSignIn, CString& strSignOut, CString& strCertData, CString strAlg);	//niebinbin #4387#增加一个签名算法的参数
BOOL WINAPI ClxHardTokenCertReq(long lCommID, CString& strCertP10, CString& strCertDn, CString& strCertData, CString& strSerialNum);	// 增加获取证书序列号 [9/11/2012 niebinbin]
BOOL WINAPI ClxHardTokenCertReq_MT(long lCommID, HCERT_DOWORK_CALLBACK callBack, CString strOperate = _T(""));	// 不卡死界面方式证书更新#7308# [2/21/2013 niebinbin]
BOOL WINAPI ClxHardTokenCertUpdate(long lCommID, CString& strCertData);

BOOL WINAPI ClxHardTokenGetCert(long lCommID, CString& strCertData);		// 获取证书数据的接口 [2/19/2013 niebinbin]

typedef BOOL (WINAPI* TcpipCallBack)(WPARAM wParam, LPARAM lParam);
BOOL WINAPI ClxConnectEx(long& lCommID, LPCTSTR lpszCommParam, TcpipCallBack pfnCallBack);

//动态调用的函数(各通讯动态库的输出函数)
typedef BOOL (WINAPI *Clx_CommInit)(const TCHAR* pszProfile, SessionCloseHook pHook);
typedef BOOL (WINAPI *Clx_Connect)(ClxConnectParam* pConnectParam);
typedef BOOL (WINAPI *Clx_IsConnect)(long lCommID);
typedef BOOL (WINAPI *Clx_Disconnect)(long lCommID);
typedef BOOL (WINAPI *Clx_SendData)(long lCommID, const char* pszBuffer, int cbBuffer);
typedef BOOL (WINAPI *Clx_SendFile)(long lCommID, const TCHAR* pszFileName);
typedef BOOL (WINAPI *Clx_GetLastError)(TCHAR* szBuf, int nLen);

typedef void (WINAPI *Clx_CloseAll)();

typedef BOOL (WINAPI *Clx_SetCommOptions)(const TCHAR* pszParam, const TCHAR* pszProfile, HWND hwndParent);
typedef int  (WINAPI *Clx_Operator)(const TCHAR* pszProfile, const TCHAR* pszOperator, void* pData, int nLen);
typedef int  (WINAPI *Clx_GetCurSetting)(const TCHAR* pszProfile, long lOperator, const TCHAR* pszParam, TCHAR* pBuf, int nLen);
typedef int  (WINAPI *Clx_StartSSL)(BOOL bForceCert);
typedef int  (WINAPI *Clx_FindCert)(LPCTSTR pszFilter, LPCTSTR pszPass);
typedef int  (WINAPI *Clx_GetCertNameList)(char* pszCertNameList, int nSize);

#ifdef __cplusplus
}
#endif

#pragma pack()
#endif


