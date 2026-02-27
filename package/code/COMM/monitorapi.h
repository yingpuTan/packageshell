#ifndef INC_MONITORAPI_H
#define INC_MONITORAPI_H

///////////////////////////////////////////////////////////////////////////////////////
//监控动态库与应用程序之间的接口定义
//
#pragma pack(1)

#ifdef __cplusplus
extern "C" {
#endif

//动态库和应用程序之间通过消息交换数据
//wParam：传递数据种类
//lParam：传递数据
//返回值：传递处理结果

#define MT_MONITOR		0x0001		//收集监控信息
#define MT_CONFIG		0x0002		//配置应用程序

//MT_MONITOR     无返回值
struct CMtMonitorData
{
	short	m_nSize;			//本结构的长度
	DWORD	m_dwAppIndex;		//应用程序变量索引值
	short	m_nDataSize;		//m_pData 的长度
	void*	m_pData;			//数据
	CMtMonitorData()
	{
		memset(this, 0, sizeof(CMtMonitorData));
		m_nSize = sizeof(CMtMonitorData);
	}
};

//MT_CONFIG     返回值：0－成功 其他－错误代码

#define MT_CONFIG_GET			0		//取设置
#define MT_CONFIG_SET			1		//设置
#define MT_CONFIG_HANDLED		2		//已经处理过

struct CMtConfigData
{
	short	m_nSize;				//本结构的长度
	DWORD	m_dwOpertor;			//操作代码
	CString	m_strData;				//请求数据，返回数据
	
	CMtConfigData()
	{
		m_nSize = sizeof(CMtConfigData);
		m_dwOpertor = MT_CONFIG_GET; 
	}
};

extern "C"
BOOL WINAPI MT_InitMonitor(HWND hNotifyWnd, UINT uNotifyMessage, 
						UINT uElapse, LPCTSTR lpszAppName);
extern "C"
DWORD WINAPI MT_RegisterObject(LPCTSTR lpszObjectName, LPCTSTR lpszHelpName, 
							BOOL bInstance);

extern "C"
DWORD WINAPI MT_RegisterCounter(DWORD dwObject, LPCTSTR lpszCounterName, 
							 LPCTSTR lpszHelpName, DWORD dwCounterType, 
							 DWORD dwCounterSize);

extern "C"
DWORD WINAPI MT_AddInstance(DWORD dwObject, LPCTSTR lpszInstaceName, 
							 DWORD dwInstance, DWORD dwParentObject, 
							 DWORD dwParentInstance);

extern "C"
BOOL WINAPI MT_EndRegister();

extern "C"
BOOL WINAPI MT_BuildRelationship(DWORD dwObject, DWORD dwCounter, 
							DWORD dwInstance, DWORD dwAppIndex);


typedef BOOL  (WINAPI *MA_InitMonitor)(HWND hNotifyWnd, UINT uNotifyMessage, 
						UINT uElapse, LPCTSTR lpszAppName);
typedef DWORD (WINAPI *MA_RegisterObject)(LPCTSTR lpszObjectName, LPCTSTR lpszHelpName, 
							BOOL bInstance);
typedef DWORD (WINAPI *MA_RegisterCounter)(DWORD dwObject, LPCTSTR lpszCounterName, 
							 LPCTSTR lpszHelpName, DWORD dwCounterType, 
							 DWORD dwCounterSize);
typedef DWORD (WINAPI *MA_AddInstance)(DWORD dwObject, LPCTSTR lpszInstaceName, 
							 DWORD dwInstance, DWORD dwParentObject, 
							 DWORD dwParentInstance);
typedef BOOL  (WINAPI *MA_EndRegister)();

typedef BOOL  (WINAPI *MA_BuildRelationship)(DWORD dwObject, DWORD dwCounter, 
							DWORD dwInstance, DWORD dwAppIndex);

#ifdef __cplusplus
}
#endif

#pragma pack()
#endif
