
#ifndef INC_UA_COMM_H
#define INC_UA_COMM_H

#include "UserAuth.h"

#pragma pack(1)

#define UAT_AdmLogin		0x0001
#define UAT_AdmQuery		0x0002
#define UAT_AdmUpdateAdm	0x0004
#define UAT_AdmUpdateUser	0x0008
#define UAT_AdmUpdateGroup	0x0010
#define UAT_AdmDelAdm		0x0020
#define UAT_AdmDelUser		0x0040
#define UAT_AdmDelGroup		0x0080
#define UAT_AdmQueryTrace	0x0100
#define UAT_AdmChgPwd		0x0200
#define UAT_AdmUpdateArea	0x0400
#define UAT_AdmUpdateServer	0x0800
#define UAT_UserLogin		0x1000
#define UAT_UserLogout		0x2000
#define UAT_UserChgPwd		0x4000
#define UAT_UserLogin2		0x8000
#define UAT_UserLogin3		0x10000
#define UAT_ConnectServer	0x10000000

struct CUARequestHead
{
	char m_szFlag[2];
	unsigned long m_nType;
	unsigned char m_szDigest[32];
	long m_lReserved;	
	CUARequestHead()
	{
		memcpy(m_szFlag, "UA", 2);
		m_nType = 0;
		m_lReserved = 0;
	}
};

struct CUAReplyHead
{
	char m_szFlag[2];
	unsigned long m_nType;
	unsigned char m_szDigest[32];
	CUAReplyHead()
	{
		memcpy(m_szFlag, "UA", 2);
		m_nType = 0x80000000;
	}
};

///////////////////////////////////////////////////////////////////////
// basic structure corresponding to DB

#define UP_JINJI		0x0001
#define UP_NOCHANGEPWD	0x0002

struct CUAUserInfo
{
	char m_szUID[33];
	char m_szPwd[21];
	char m_szName[21];
	BOOL m_bEnable;
	char m_szArea[5];
	long m_lGroup;
	char m_szStartDate[11];
	char m_szEndDate[11];
	short m_nJyMax;
	short m_nNjyMax;
	short m_nJyTime;
	short m_nNjyTime;
	short m_nJyCount;
	short m_nNjyCount;
	short	m_bJyStop;
	short	m_bNjyStop;
	char	m_szIPAddrs[10][16];
	char	m_nAddrMode;
	long	m_lSuper;
	long	m_lReserved;
};

struct CUAGroupInfo
{
	long m_nGID;	
	char m_szName[21];
	BOOL m_bEnable;
	char m_szArea[5];
	char m_szStartDate[11];
	char m_szEndDate[11];
	unsigned short m_nJyMax;
	unsigned short m_nNjyMax;
	unsigned short m_nJyTime;
	unsigned short m_nNjyTime;
	unsigned short m_nJyCount;
	unsigned short m_nNjyCount;
	BOOL	m_bJyStop;
	BOOL	m_bNjyStop;
	char	m_szIPAddrs[10][16];
	char	m_nAddrMode;
	long	m_lSuper;
	long	m_lReserved;
};

struct CUAAreaCode
{
	char m_szCode[5];
	char m_szName[21];
};

#define RIGHT_ADD		0x0001
#define RIGHT_DELETE	0x0002
#define RIGHT_MODIFY	0x0004

struct CAdmAreaRight
{
	char m_szAreaCode[5];
	unsigned short m_nRight;
};

struct CHqTrace
{
	char m_szUID[33];
	time_t m_lStartTime;
	time_t m_lEndTime;
	long m_nResultCode;
	char m_szUserAddr[16];
	char m_szServerAddr[16];
	long m_nDataAmount;
	long m_lReserved;
};

struct CAuthTrace
{
	char m_szUID[33];
	time_t m_lStartTime;
	time_t m_lEndTime;
	long m_nRequest;
	long m_nResultCode;
	char m_szUserAddr[16];
	long m_lReserved;
};

struct CUAAdmInfo
{
	char m_szUID[33];
	char m_szPwd[21];
	char m_szName[21];
	BOOL m_bEnable;
	BOOL m_bSuper;
	int	m_nAreas;
	CAdmAreaRight m_right[1];
};

struct CUAServerInfo
{
	char m_szName[21];
	char m_szAddr[16];
	unsigned short m_nPort;
	unsigned short m_nAuthPort;
	char m_szArea[5];
	char m_szVendor[21];
};

//////////////////////////////////////////////////////////////////////
// message from/to hq server

struct CUAUserLogin
{
	CUARequestHead m_head;
	CUserAuthRequest m_LogInfo;
};

struct CUAUserLoginReply
{
	CUAReplyHead m_head;
	CUserAuthReply m_LogInfo;
};

struct CUAUserLogout
{
	CUARequestHead m_head;
	CUserAccessInfo m_AccessInfo;
};

struct CUAUserChgPwd
{
	CUARequestHead m_head;
	CUserChgPwdRequest m_request;
};								   

struct CUAUserChgPwdReply
{
	CUAReplyHead m_head;
	CUserChgPwdReply m_reply;
};

////////////////////////////////////////////////////////////////////////////
// message from/to adm

struct CUAAdmLogin
{
	CUARequestHead m_head;
	char m_szUID[33];
	char m_szPwd[21];
};

struct CUAAdmLoginReply
{
	CUAReplyHead m_head;
	BOOL m_bValidAdm;
	BOOL m_bSuperAdm;
	BOOL m_bFirstRun;
	unsigned short m_nAreas;
	unsigned  short m_nUsers;
	unsigned short m_nGroups;
	unsigned short m_nServers;
	unsigned short m_nAdms;	// the first is the adm himself
};

#define MASK_AREA	0x0001
#define MASK_GROUP	0x0002
#define MASK_UID	0x0004
#define MASK_DATE	0x0008
#define MASK_HQ_SERVER_ADDR	0x0010

struct CUAAdmQuery
{
	CUARequestHead m_head;
	unsigned char m_nMask;
	BOOL m_bUserOnly;
	char m_szUID[33];
	long m_nGID;
	unsigned short m_nAreas;
	char m_szAreaCode[1][5];		
};

struct CUAAdmQueryReply
{
	CUAReplyHead m_head;
	unsigned char m_nMask;
	unsigned short m_nAreas;
	unsigned short m_nUsers;
	unsigned short m_nGroups;
};

struct CUAAdmUpdateAdm
{
	CUARequestHead m_head;
	BOOL m_bAdd;
	CUAAdmInfo m_AdmInfo;	
};

struct CUAAdmUpdateAdmReply
{
	CUAReplyHead m_head;
	char m_szUID[33];
	unsigned short m_nErrorCode;
};

struct CUAAdmUpdateUser
{
	CUARequestHead m_head;
	BOOL m_bAdd;
	CUAUserInfo m_UserInfo;
};

struct CUAAdmUpdateUserReply
{
	CUAReplyHead m_head;
	char m_szUID[33];
	unsigned short m_nErrorCode;
};

struct CUAAdmUpdateGroup
{
	CUARequestHead m_head;
	BOOL m_bAdd;
	CUAGroupInfo m_GroupInfo;
};

struct CUAAdmUpdateGroupReply
{
	CUAReplyHead m_head;
	long m_nGID;	
	char m_szArea[5];
	char m_szName[21];
	unsigned short m_nErrorCode;
};

struct CUAAdmUpdateArea
{
	CUARequestHead m_head;
	int m_nAreas;
	CUAAreaCode m_AreaCode[1];
};

struct CUAAdmUpdateAreaReply
{
	CUAReplyHead m_head;
	unsigned short m_nErrorCode;
};

struct CUAAdmUpdateServer
{
	CUARequestHead m_head;
	int m_nServers;
	CUAServerInfo m_ServerInfo[1];
};

struct CUAAdmUpdateServerReply
{
	CUAReplyHead m_head;
	unsigned short m_nErrorCode;
};

struct CUAAdmDelAdm
{
	CUARequestHead m_head;
	char m_szUID[33];
};

struct CUAAdmDelAdmReply
{
	CUAReplyHead m_head;
	char m_szUID[33];
	unsigned short m_nErrorCode;
};

struct CUAAdmDelUser
{
	CUARequestHead m_head;
	char m_szUID[33];
};

struct CUAAdmDelUserReply
{
	CUAReplyHead m_head;
	char m_szUID[33];
	unsigned short m_nErrorCode;
};

struct CUAAdmDelGroup
{
	CUARequestHead m_head;
	long m_nGID;
};

struct CUAAdmDelGroupReply
{
	CUAReplyHead m_head;
	long m_nGID;
	unsigned short m_nErrorCode;
};

struct CUAAdmChgPwd
{
	CUARequestHead m_head;
	char m_szNewPwd[21];
};

struct CUAAdmChgPwdReply
{
	CUAReplyHead m_head;
	unsigned short m_nErrorCode;
};

#define TRACE_TYPE_AUTH		0x0001
#define TRACE_TYPE_HQ		0x0002
#define TRACE_DISP_DETAIL   0x0004
#define TRACE_DISP_SUMMARY	0x0008

struct CUAAdmQueryTrace
{
	CUARequestHead m_head;
	unsigned short m_nType; // 认证记录/行情记录 1,2
	unsigned short m_nMask;
	char m_szUID[33];
	char m_szStartDate[11];
	char m_szEndDate[11];
	char m_szHqServerAddr[16];
	unsigned short m_nAreas;
	char m_szAreas[1][5];
	CUAAdmQueryTrace()
	{
		m_head.m_nType |= UAT_AdmQueryTrace;
		m_nType = TRACE_TYPE_AUTH | TRACE_DISP_DETAIL;
		m_nMask = 0;
		m_nAreas = 0;
	}
};

struct CUAAdmQueryTraceReply
{
	CUAReplyHead m_head;
	unsigned short m_nType; // 认证记录/行情记录
	long m_nRecords;
	CAccessTrace m_atTrace[1];
};

//////////////////////////////////////////////////////////////////////////////
//

#define UA_EXINFO_TYPE_HQSERVER	0x0001

struct CUAUserLogin2
{
	CUARequestHead m_head;
	char m_szUID[33];
	char m_szPwd[21];
	char m_szSysVendor[21];
};

struct CUAUserLogin2Reply
{
	CUAReplyHead m_head;
	BOOL m_bValidUser;
	unsigned short m_nErrorCode;
	char m_szErrorText[64];
	unsigned short m_nExtraInfoType;
	unsigned short m_nExtraInfoSize;
};

struct CUAUserLogin3
{
	CUARequestHead m_head;
	WCHAR m_szUID[33];
	WCHAR m_szPwd[21];
};

struct CUAUserLogin3Reply
{
	CUAReplyHead m_head;
	unsigned short m_nErrorCode;
	WCHAR m_szErrorText[64];
	WCHAR m_szURL[80];
};

///////////////////////////////////////////////////////////////////////////////
//

struct CUAConnectServer
{
	CUARequestHead m_head;
	unsigned char m_szData[10];
};

#define SN_NEW			0x0001
#define SN_CLOSE		0x0002
#define SN_TYPE			0x0004
#define SN_CANEXIT		0x0008

struct SN_NewSession
{
	DWORD m_dwID;
	char m_szUID[33];
	char m_szAddr[16];
};

struct SN_SessionType
{
	DWORD m_dwID;
	int m_nType;
	char m_szServerAddr[30];
};

extern "C" BOOL WINAPI UAInit(int nListenPort, const char *pszDataSource, const char *pszUID, const char *pszPwd);

extern "C" void WINAPI UAEnd();

extern "C" void WINAPI UASetNotifyWnd(HWND hWnd, UINT nMsg);

extern "C" void WINAPI UAGetLastErrorMessage(char* pszError, int nLen);

#pragma pack()
#endif
