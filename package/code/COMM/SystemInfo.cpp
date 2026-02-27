// SystemInfo.cpp: implementation of the CSystemInfo class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SystemInfo.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSystemInfo::CSystemInfo()
{
	m_bSupport = FALSE;
    NtQuerySystemInformation = (PROCNTQSI)GetProcAddress(
		GetModuleHandle("ntdll"),
		"NtQuerySystemInformation"
		);
	
    if (!NtQuerySystemInformation)
	{
        return;
	}
	m_lStatus = NtQuerySystemInformation(SystemBasicInformation, 
		&m_SysBaseInfo, sizeof(m_SysBaseInfo), NULL);
    if (m_lStatus != NO_ERROR)
	{
        return;
	}

	//第一次得到此时系统相关信息
	if( !QuerySysAndPerfInfo() )
	{
		return;
	}
	m_liOldIdleTime = m_SysPerfInfo.liIdleTime;
	m_liOldSystemTime = m_SysTimeInfo.liKeSystemTime; //第一次时间;
	m_bSupport = TRUE;
	m_dwUseTimes = 0;
}

CSystemInfo::~CSystemInfo()
{

}

BOOL CSystemInfo::QuerySysAndPerfInfo()
{
	m_lStatus = NtQuerySystemInformation(SystemTimeInformation, &m_SysTimeInfo, sizeof(m_SysTimeInfo), NULL);
	if (m_lStatus!=NO_ERROR)
		return FALSE;

	m_lStatus = NtQuerySystemInformation(SystemPerformanceInformation,&m_SysPerfInfo,sizeof(m_SysPerfInfo),NULL);
	if (m_lStatus != NO_ERROR)
		return FALSE;
	
	DWORD dwCurTime = GetTickCount();
	m_dwUseTimes = dwCurTime- m_dwOldTime;
	m_dwOldTime = dwCurTime;
	return TRUE;
}
//
//得到CPU使用率		dUsage,（使用率，百分比），多长时间；
//
BOOL CSystemInfo::GetCpuUsage(double &dUsage, DWORD& dwTimes)
{
	if( !m_bSupport )
	{
		return FALSE;
	}

	static double	s_dPrevUsage = 0;
	if ((GetTickCount() - m_dwOldTime) <= 5000)
	{//两次取的时间间隔小于1s时，用前一时刻取的值
		dUsage = s_dPrevUsage;
		dwTimes = m_dwUseTimes;
		return TRUE;
	}
	if (!QuerySysAndPerfInfo())
	{
		return FALSE;
	}
	double dIdleTime	= 0;
	double dSystemTime	= 0;
	if (m_liOldIdleTime.QuadPart != 0)
	{
		dIdleTime = Li2Double(m_SysPerfInfo.liIdleTime) - Li2Double(m_liOldIdleTime);
		dSystemTime = Li2Double(m_SysTimeInfo.liKeSystemTime) - Li2Double(m_liOldSystemTime);
		
		dIdleTime = dIdleTime / dSystemTime;
		//使用率 = 空闲时间的总数，再加上不同的程序
		dUsage = 100.0 - dIdleTime * 100.0 / (double)m_SysBaseInfo.bKeNumberProcessors;
		s_dPrevUsage = dUsage;
	}
	m_liOldIdleTime = m_SysPerfInfo.liIdleTime;
	m_liOldSystemTime = m_SysTimeInfo.liKeSystemTime;
	dwTimes = m_dwUseTimes;
	return TRUE;
}

//
//内存信息， 总物理内存，总使用内存，可用物理内存
//
void CSystemInfo::GetMemoryInfo(DWORD &dwTotal, DWORD &dwTotalUse, DWORD &dwAvailPhys)
{//
	MEMORYSTATUS MemoryStatus = { 0 }; 
	MemoryStatus.dwLength = sizeof(MEMORYSTATUS); 
	::GlobalMemoryStatus(&MemoryStatus);
	dwTotal		= MemoryStatus.dwTotalPhys;
	dwTotalUse	= MemoryStatus.dwTotalPageFile - MemoryStatus.dwAvailPageFile;
	dwAvailPhys = MemoryStatus.dwAvailPhys;
}

