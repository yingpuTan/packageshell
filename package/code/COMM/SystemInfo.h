// SystemInfo.h: interface for the CSystemInfo class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SYSTEMINFO_H__68FF708C_4F69_4311_8AE1_C2ADC3712913__INCLUDED_)
#define AFX_SYSTEMINFO_H__68FF708C_4F69_4311_8AE1_C2ADC3712913__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define SystemBasicInformation       0
#define SystemPerformanceInformation 2
#define SystemTimeInformation        3

#define Li2Double(x) ((double)((x).HighPart) * 4.294967296E9 + (double)((x).LowPart))

class CSystemInfo  
{
public:
	CSystemInfo();
	virtual ~CSystemInfo();

public:
	void GetMemoryInfo(DWORD &dwTotal, DWORD &dwTotalUse, DWORD &dwAvailPhys);
	BOOL GetCpuUsage(double& dUsage, DWORD& dwTimes);	//得到CPU使用率
	
protected:
	//取系统性能信息和系统时钟信息放到 m_SysPerfInfo和m_SysTimeInfo中
	BOOL QuerySysAndPerfInfo();		
	
	//structs
	typedef struct
	{
		DWORD   dwUnknown1;
		ULONG   uKeMaximumIncrement;
		ULONG   uPageSize;
		ULONG   uMmNumberOfPhysicalPages;
		ULONG   uMmLowestPhysicalPage;
		ULONG   uMmHighestPhysicalPage;
		ULONG   uAllocationGranularity;
		PVOID   pLowestUserAddress;
		PVOID   pMmHighestUserAddress;
		ULONG   uKeActiveProcessors;
		BYTE    bKeNumberProcessors;
		BYTE    bUnknown2;
		WORD    wUnknown3;
	} SYSTEM_BASIC_INFORMATION;
	
	typedef struct
	{
		LARGE_INTEGER   liIdleTime;
		DWORD           dwSpare[76];
	} SYSTEM_PERFORMANCE_INFORMATION;
	
	typedef struct
	{
		LARGE_INTEGER liKeBootTime;
		LARGE_INTEGER liKeSystemTime;
		LARGE_INTEGER liExpTimeZoneBias;
		ULONG         uCurrentTimeZoneId;
		DWORD         dwReserved;
	} SYSTEM_TIME_INFORMATION;

protected:
	typedef LONG (WINAPI *PROCNTQSI)(UINT,PVOID,ULONG,PULONG);
	
	PROCNTQSI NtQuerySystemInformation;
//value
	SYSTEM_PERFORMANCE_INFORMATION m_SysPerfInfo;	//系统性能信息
    SYSTEM_TIME_INFORMATION        m_SysTimeInfo;	//系统时钟信息
    SYSTEM_BASIC_INFORMATION       m_SysBaseInfo;	//系统基本信息
    LONG                           m_lStatus;
	//用于CPU使用率测试变量
    LARGE_INTEGER	m_liOldIdleTime;
    LARGE_INTEGER	m_liOldSystemTime;
	DWORD			m_dwOldTime;
	DWORD			m_dwUseTimes;
	//以后扩展为读具体一个进程的信息时用于指定进程
	//	CString			m_strProcName;
	//	long			m_lProcID;
//option;
	BOOL	m_bSupport;
	
};

#endif // !defined(AFX_SYSTEMINFO_H__68FF708C_4F69_4311_8AE1_C2ADC3712913__INCLUDED_)
