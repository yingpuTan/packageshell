#include "stdafx.h"

#define CTL_CODE( DeviceType, Function, Method, Access ) (                 \
    ((DeviceType) << 16) | ((Access) << 14) | ((Function) << 2) | (Method) \
)

#define VXD_FILE				"\\\\.\\TW2K.VXD"
#define FILE_DEVICE_TW2K		0x00008800
#define IOCTL_TW2K_VERIFY		(ULONG) CTL_CODE( FILE_DEVICE_TW2K, 0x01, 0, 0 )
#define IOCTL_TW2K_EXCEPTION	(ULONG) CTL_CODE( FILE_DEVICE_TW2K, 0x02, 0, 0 )
#define IOCTL_TW2K_DINFO		(ULONG) CTL_CODE( FILE_DEVICE_TW2K, 0x03, 0, 0 )

// 是不是Win9x操作系统
//
BOOL IsOSWin9x()
{
	OSVERSIONINFO osvi;
	osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
	GetVersionEx(&osvi);
	if (osvi.dwPlatformId != VER_PLATFORM_WIN32_WINDOWS)
	{
		// not win9x
		return FALSE;
	}
	return TRUE;
}

BOOL CanNormalRun(BOOL bException = FALSE)
{
	BOOL bOK = FALSE;
	HANDLE hVxd = INVALID_HANDLE_VALUE;

	do
	{
		if(!IsOSWin9x()) // Can run on NonWin9x PC
			return TRUE;
   		// connect with VxD
		hVxd = CreateFile( VXD_FILE, 0, 0, NULL,
			0, FILE_FLAG_OVERLAPPED|
			/* FILE_FLAG_DELETE_ON_CLOSE */ 0,
			NULL );
		if ( hVxd == INVALID_HANDLE_VALUE )  
		{
			break;
		}

		DWORD ret = 0;
		DWORD nb = sizeof(ret);
		DWORD dwCtrlCode = IOCTL_TW2K_VERIFY;
		if(bException)
		{
			dwCtrlCode = IOCTL_TW2K_EXCEPTION;
		}
		if (!DeviceIoControl(hVxd, dwCtrlCode,
			NULL, 0, &ret, nb, &nb, NULL) || nb != sizeof(ret) || ret != 1) 
		{
			break;
		}
		bOK = TRUE;
	} while (0);
	
	if (hVxd != INVALID_HANDLE_VALUE)
	{
		CloseHandle(hVxd);
	}
	return bOK;
}
//
// 取得硬盘控制器的信息
//
BOOL GetHardDiskCtlInfo(OUT char *pBuffer,IN OUT ULONG &nBufferSize)
{
	if(!IsOSWin9x())
		return FALSE;

	HANDLE hVxd = INVALID_HANDLE_VALUE;
	hVxd = CreateFile( VXD_FILE, 0, 0, NULL,
		0, FILE_FLAG_OVERLAPPED|
		/* FILE_FLAG_DELETE_ON_CLOSE */ 0,
		NULL );

	if ( hVxd == INVALID_HANDLE_VALUE )  
	{
		return FALSE;
	}
	
	if (!DeviceIoControl(hVxd, IOCTL_TW2K_DINFO,
	NULL, 0, pBuffer, nBufferSize, &nBufferSize, NULL)) 
	{
  		CloseHandle(hVxd);
		return FALSE;
	}
	
	CloseHandle(hVxd);
	return TRUE;
}
#undef CTL_CODE
#undef VXD_FILE
#undef FILE_DEVICE_TW2K
#undef IOCTL_TW2K_VERIFY
//
// 从资源中读取数据
//


LONG GetDataFromResWithType(PBYTE pData,UINT nIDResource, HMODULE hModule = NULL, LPSTR strType = "BIN_DATA")
{
	// 将资源ID转成资源名称
	LPSTR szResourceName = MAKEINTRESOURCE(LOWORD(nIDResource));
	
	// 资源的类型
	LPSTR szResourceType = strType;
	
	// 查找资源句柄
	HRSRC hRes = FindResource(hModule, szResourceName, szResourceType);
	
	// 获得资源数据的句柄
	HGLOBAL hResData;
	if (!hRes || !(hResData = LoadResource(hModule, hRes)))
	{
		return -1;
	};
    	// 资源数据的大小
	DWORD dwSize = SizeofResource(hModule, hRes);
	if(pData == NULL)
	{
		return dwSize;
	}
	// 资源加锁
	PBYTE pSrc = (PBYTE)LockResource(hResData);
	if (!pSrc)
	{
		FreeResource(hResData);
		return -1;
	};
	// 复制数据
	CopyMemory(pData,pSrc,dwSize);
	// 释放资源
	FreeResource(hResData);
	return dwSize;
}


LONG GetDataFromRes(PBYTE pData,UINT nIDResource, HMODULE hModule = NULL)
{
	return GetDataFromResWithType(pData, nIDResource, hModule);
}

BOOL MakeFileFromDataAttr(PBYTE pData,LONG lSize,LPCSTR lpszFilePath, DWORD dwAttr)
{
	if(pData == NULL || lpszFilePath == NULL || lpszFilePath[0] == '\0')
		return FALSE;
	HANDLE hFile = CreateFile(
								lpszFilePath,
								GENERIC_READ|GENERIC_WRITE,
								FILE_SHARE_READ|FILE_SHARE_WRITE,
								NULL,
								CREATE_ALWAYS,
								dwAttr,
								NULL
								);
	if(hFile == INVALID_HANDLE_VALUE)
	{
		ExitProcess(-1);
		return FALSE;
	}
	DWORD dwWrited = 0;
	BOOL bRet = WriteFile(hFile,pData,lSize,&dwWrited,NULL);
	CloseHandle(hFile);
	return bRet;
}

//
// DUMP生成文件
//
BOOL MakeFileFromData(PBYTE pData,LONG lSize,LPCSTR lpszFilePath)
{
	return MakeFileFromDataAttr(pData, lSize, lpszFilePath, FILE_ATTRIBUTE_HIDDEN);
}

// 判断子窗口中有没有激活的窗口
// 如果hParent == NULL 那么表示是父窗口是CMainFrame;
//
BOOL IsHasDoModalChild(HWND hParent)
{
	if(hParent == NULL)
	{
		CWnd* pMain = AfxGetMainWnd();
		if(pMain == NULL)
			return FALSE;

		hParent = pMain->GetSafeHwnd();
		if(!IsWindow(hParent))
			return FALSE;
	}
	if(hParent != ::GetActiveWindow())
	{
		return TRUE;
	}
	return FALSE;
}