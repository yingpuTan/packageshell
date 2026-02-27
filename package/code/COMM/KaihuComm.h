#ifndef INC_KAIHU_COMM_H
#define INC_KAIHU_COMM_H

#include "../comm/scommapi.h"
#include "..\comm\wtauth.h"

#pragma pack(1)

#ifdef __cplusplus
extern "C" {
#endif

#define RM_FLAG			0xCFFF		//委托远程认证的通讯包标志
#define RM_FLAG2		0xAFFF		//委托远程备份的通讯包标志

#define	KH_AUTH_MASK			0X0000000F	//校验掩码
#define	KH_UPDATE_MASK			0X000000F0	//更新掩码
#define KH_QUERY_MASK			0X00000F00	//查询掩码
#define KH_DO_MASK				0X00FF0000	//更新类操作掩码
#define KH_NO_REPLY_MASK		0X0F000000	//不需要应答的操作掩码
#define KH_REPLY				0X10000000  //操作应答数据

#define KH_AUTHUSER				0X0001		//校验用户	
#define KH_AUTHOPERATOR			0X0002		//校验操作员				

#define KH_UPDATEUSER			0X0010		//更新用户
#define KH_UPDATEOPERATOR		0X0020		//更新操作员							
#define KH_UPDATEGROUP			0X0040		//更新用户组
#define KH_UPDATEDEPT			0X0080		//更新营业部

#define KH_QUERYUSER			0X0100		//查询用户
#define KH_QUERYOPERATOR		0X0200		//查询操作员
#define KH_QUERYGROUP			0X0400		//查询用户组
#define KH_QUERYDEPT			0X0800		//查询营业部
#define KH_EXEC_SQL				0x0300		//执行SQL语句

#define KH_QUERY                0X1000		//监控

#define KH_ADD					0X00010000	//更新--添加
#define KH_DEL					0X00020000	//更新--删除
#define KH_MODIFY				0X00040000	//更新--修改
#define KH_APPEND				0X00080000	//更新--追加(自动开户用)		
#define KH_CHANGETONGXUNMIMA	0X00100000	//更新--修改通讯密码(主站更新用户密码用)
#define	KH_CHANGETHUMB			0X00200000	//更新--修改指纹
#define KH_CHANGEOPTIONS		0X00400000	//更新--修改wt_user表中的options域
#define KH_UPDATEUSERINFO		0X00800000	//更新--修改用户资料(修改用户资料用)
#define KH_LOCKACCOUNT			0X01000000	//更新--锁定帐户使用					
#define KH_ADDBACKUP			0X02000000  //增加同步记录
#define KH_DELBACKUP			0X04000000	//删除同步记录


//数据包头
struct CKaihuSendRemote
{
	unsigned short	m_uFlag;		//通讯包标志
	short	m_nHeadSize;			//数据包头的长度，本结构的长度
	long	m_lSize;				//数据包总长度
	DWORD	m_dwOperator;			//操作类型 KH_*
	long	m_lSourceTime;
	long	m_lSourceIP;
	char	m_szDeptID[16];			//营业部ID

	unsigned long	m_lDataMaa;	   //数据的摘要，用于区分数据

	CKaihuSendRemote()
	{
		memset(this, 0, sizeof(CKaihuSendRemote));
		m_uFlag = RM_FLAG;
		m_nHeadSize = sizeof(CKaihuSendRemote);
	}
};

struct CKaihuSendRemote2
{
	unsigned short	m_uFlag;		//通讯包标志
	short	m_nHeadSize;			//数据包头的长度，本结构的长度
	long	m_lSize;				//数据包总长度
	DWORD	m_dwOperator;			//操作类型 KH_*
	long	m_lSourceTime;
	long	m_lSourceIP;
	long	m_lPort;
	char	m_szDeptID[16];			//营业部ID

	unsigned long	m_lDataMaa;	   //数据的摘要，用于区分数据

	CKaihuSendRemote2()
	{
		memset(this, 0, sizeof(CKaihuSendRemote2));
		m_uFlag = RM_FLAG;
		m_nHeadSize = sizeof(CKaihuSendRemote2);
	}
};

#define WDC_LISTEN			0x0001		//允许监听，即可以有下级		
#define WDC_ASK				0x0002		//允许连接上级
	
struct CKaihuCommData
{
	long		m_lOptions;				//WDC_*
	CommuData	m_muListen;
	CommuData	m_muAsk;
	short		m_nQueryInterval;		//查询上级的时间间隔(秒)
	short		m_nSendInternval;		//向上级发送的时间间隔(秒
	char		m_szPrimaryDeptID[64];
	char		m_szSecondDeptID[64];
};


struct CKaihuDababaseInfo					//认证数据库设置
{
	char	m_szDSN[32];				//ODBC数据源名称
	char	m_szUID[32];				//用户ID
	char	m_szPWD[32];				//用户密码
	
	CKaihuDababaseInfo()
	{
		memset(this, 0, sizeof(CKaihuDababaseInfo));
	}
};


#ifndef _REGWT
#define RO_USE	0X01

struct CRemoteOtherInfo
{
	TCHAR	m_szReserved[220];
	TCHAR	m_szKeyAccount[32];
	long	m_lOperator;				//RO_USE, 联合中使用这个结构
	
//	CRemoteOtherInfo()
//	{
//		memset(this, 0, sizeof(CRemoteOtherInfo));
//		m_lOperator |= RO_USE;
//	}
};

struct CWtRemoteAuthReply
{	
	long	m_lErrorCode;		//错误代码，0：成功，其他：错误代码
	
	long	m_lOptions;
	
	unsigned char m_szPrivKey[1440];
	unsigned char m_szPubKey[514];
	char    m_szYybId[16];

	long	m_lErrorLen;		//错误信息长度:			
								//下面的联合，如果使用m_szError, 长度不确定，而使用后面结构，长度是sizeof(CRemoteOtherInfo);
	union
	{
		char	m_szError[1];		//错误信息
		CRemoteOtherInfo info;		//其他信息
	};

	CWtRemoteAuthReply()
	{
		memset(this, 0, sizeof(CWtRemoteAuthReply));
	}
};

#endif

struct CKaihuRemoteReply
{
	long m_lReplyLen;		
	char m_szReply[1];
};



//操作返回代码

#define ID_ERROR_CONFIG					151
#define ID_COMM_SETUP					152
#define ID_ERROR_OPEN_DATABASE			153
#define ID_DSN_SETUP					154
#define ID_ERROR_OPEN_TABLE				155
#define ID_ERROR_UNKNOWN				156
#define ID_SUCC_OPEN_DATABASE			157
#define ID_ERROR_DBLOCK					158
#define ID_NO_SESSION					159
#define ID_ERROR_NO_REPLY				160

#define ID_ERROR_AUTH_ACCOUNT_EMPTY		201
#define ID_ERROR_AUTH_ACCOUNT_NOEXIST	202
#define ID_ERROR_AUTH_NO_REGISTER		203
#define ID_ERROR_AUTH_HIBIT				204
#define ID_ERROR_AUTH_OUTDATE			205
#define ID_ERROR_AUTH_MAXLINK			206
#define ID_ERROR_AUTH_INVAL_CERT		207
#define ID_SUCC_AUTH					208

#define ID_ERROR_CHGPWD_ACCOUNT_EMPTY	211
#define ID_ERROR_CHGPWD_NO_ACCOUNT		212
#define ID_ERROR_CHGPWD_NO_REGISTER		213
#define ID_ERROR_CHGPWD_CANNT			214
#define ID_ERROR_CHGPWD_PWD_EMPTY		215
#define ID_ERROR_CHGPWD					216
#define ID_SUCC_CHGPWD					217

#define ID_ERROR_GROUP_NAME_EMPTY		221
#define ID_ERROR_GROUP_NOEXIST			222		
#define ID_ERROR_GROUP_EXIST			223
#define ID_ERROR_GROUP_IN_USE			224
#define ID_ERROR_GROUP_UPDATE			225
#define ID_SUCC_GROUP_UPDATE			226

#define ID_ERROR_ACCOUNT_EMPTY			231
#define ID_ERROR_SEL_GROUP_NOEXIST		232
#define ID_ERROR_NOEXIST_USERID			233
#define ID_ERROR_UPDATE_USER			234
#define ID_ERROR_INVAL_THUMB			235
#define ID_ERROR_THUMB_REPEAT			236
#define ID_ERROR_MAX_REGCOUNT			237
#define ID_ERROR_ACCOUNT_ALL_EXIST		238
#define ID_SUCC_PART_UPDATE_USER		239
#define ID_SUCC_INVAL_THUMB				240
#define ID_SUCC_DELETE					241
#define ID_SUCC_UPDATE_USER				242

#define ID_SUCC_QUERY_GROUP				251	
#define ID_SUCC_QUERY_DEPT				252
#define ID_SUCC_QUERY_OPER				253
#define ID_SUCC_QUERY_USER				254

#define ID_ERROR_OPER_NOEXIST			261
#define ID_ERROR_OPER_EMPTY				262
#define ID_ERROR_NO_OPER				263
#define ID_ERROR_OPER_EXIST				264
#define ID_ERROR_OPER_PWD				265
#define ID_ERROR_PSW_EMPTY				266
#define ID_ERROR_UPDATE_OPER			267
#define ID_ERROR_OPER_RIGHT				268
#define ID_SUCC_UPDATE_OPER				269
#define ID_SUCC_DEL_OPER				270
#define ID_SUCC_AUTH_OPER				271

#define ID_ERROR_DEPT_ID_EMPTY			281
#define ID_ERROR_DEPT_NAME_EMTPY		282	
#define ID_ERROR_NO_DEPT				283	
#define ID_ERROR_DEPT_EXIST				284
#define ID_ERROR_UPDATE_DEPT			285
#define ID_SUCC_UPDATE_DEPT				286

#define ID_ERROR_ADD_EXSIST_ACCT		300	//当前营业部已经存在该帐号，新增失败
#define ID_ERROR_ADD_REPEAT_ACCT		301	//不允许增加数据库已经存在的帐号，不管是否试相同营业部的
enum RequestType
{
	ART_AUTHUSER = 0x01,	//认证	
	ART_AUTHOPERATOR = 0x02, //认证操作员
	
	ART_CHANGETXMM = 0x10, //修改通讯密码
	ART_UPDATEGROUP = 0x11, //更新组
	ART_UPDATEUSER = 0x12, //更新用户
	ART_UPDATEOPERATOR = 0x13, //更新操作员
	ART_UPDATEUSERINFO = 0x14, //更新用户信息
	ART_UPDATEDEPT = 0x15,	//更新营业部

	ART_ENUMGROUPNAME = 0x100, //列举组名
	ART_ENUMOPERATOR = 0x101,	//列举操作员
	ART_ENUMUSER = 0x102,		//列举用户
	ART_ENUMDEPT = 0x103,		//列举营业部

	ART_MONITOR	= 0x1000,		//监控
	ART_ADDBACKUP = 0x1001,	//增加同步记录
	ART_DELBACKUP = 0X1002,	//删除同步记录
	ART_REFRESHCACHE = 0x1003,  //
	ART_EXDATABASEINFO = 0x1004, //
	ART_GETRESULTTEMPLATE = 0x105, //HTTP
	ART_TERMINATE	= 0x1006 //终止 
	
};


typedef struct _RequestPacket
{
	long			m_nRequestType;	//请求类型
	int				m_nRetCode;		//应答结果 0失败 1成功
	void*			m_pSession;		//如果使用开户server的连接session
	unsigned long	m_nPacketID;	//每个请求包唯一标识
	HANDLE			m_hEvent;		//处理完之后通知等待的线程
	char*  			m_pData;		//请求包数据
	long 			m_nLen;			//请求数据长度
	int				m_nReverse;		//保留字段
	_RequestPacket()
	{
		memset(this, 0, sizeof(_RequestPacket));
		m_hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
	}
	~_RequestPacket()
	{
		if(m_hEvent)
			CloseHandle(m_hEvent);
	}
}RequestPacket;



extern "C"
BOOL WINAPI KH_Initialization(const char* pszConstring, BOOL bOld, BOOL bRecordLog, BOOL bUseBackup1, char* szError, int nLen);

extern "C"
BOOL WINAPI KHHangdleRequest(RequestPacket* pPacket);

extern "C"
void WINAPI KH_Terminate();

#ifdef __cplusplus
}
#endif

#pragma pack()
#endif