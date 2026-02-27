/**
 * @brief hexin bugreport library
 *
 * @author pangenfu@myhexin.com
 * @version 1.0.0.0
 */

#ifndef _HEXIN_BUGREPORT_H
#define _HEXIN_BUGREPORT_H

#ifdef __cplusplus
extern "C" {
#endif

#define BUGREPORT_API __stdcall

#if _MSC_VER > 1200
	typedef wchar_t BR_WCHAR_T;
#else 
	typedef unsigned short BR_WCHAR_T;
#endif

typedef LONG (WINAPI* myExceptionCallBack)(PEXCEPTION_POINTERS pExceptionInfo);

	enum BUGREPORT_RESULT
	{
		BUGREPORT_RESULT_SUCCESS = 0,
		BUGREPORT_RESULT_FAIL,
		BUGREPORT_RESULT_INVALID_PARAM,
		BUGREPORT_RESULT_BUGREPORT_EXE_NOT_EXSITS,
		BUGREPORT_RESULT_BUFFER_OVERFLOW,
	};

	enum _HANDLE_TYPE 
	{
		HANDLE_DO_NOTHING                       = 0x00000000,
		HANDLE_WRITE_MINIDUMP                   = 0x00000001,
		//after 0x00000001's bit is not used yet
	};

	typedef struct _BUGREPORT_INSTALL_PARAMA
	{
		const char* lpszProductName;
		const char* lpszProductVersion;
		const char* lpszProductBuild;
		const char* lpszMailVersion;
		const char* lpszMailServer;
		const char* lpszMailFrom;
		const char* lpszMailTo;
		const char* lpszUserId;

		//handle Type 额外异常处理类型，类型为_HANDLE_TYPE枚举出的类型：
		//1）初始值为0，表示不做额外异常处理;
		//2）值为0x00000001，表示写本地保存的MiniDump;
		//3)，预留0x00000001之后的位，给后面需要添加额外处理的需求使用
		DWORD dwHandleType;

		//dump Type dwHandleType值为0x00000001时有效，为0时表示没有指定类型，不生成本地MiniDump文件。
		//具体取值请参考MINIDUMP_TYPE的定义
		DWORD dwDumpType;
		
		//重启时传入的命令行
		const char * lpszCmdLine;

		_BUGREPORT_INSTALL_PARAMA():lpszProductName(0),lpszProductVersion(0),lpszProductBuild(0),lpszMailVersion(0),lpszMailServer(0),lpszMailFrom(0),lpszMailTo(0),
			lpszUserId(0),dwHandleType(HANDLE_DO_NOTHING),dwDumpType(0),lpszCmdLine(0){};
	} BUGREPORT_INSTALL_PARAMA, *PBUGREPORT_INSTALL_PARAMA;

	typedef struct _BUGREPORT_INSTALL_PARAMW
	{
		const BR_WCHAR_T* lpszProductName;
		const BR_WCHAR_T* lpszProductVersion;
		const BR_WCHAR_T* lpszProductBuild;
		const BR_WCHAR_T* lpszMailVersion;
		const BR_WCHAR_T* lpszMailServer;
		const BR_WCHAR_T* lpszMailFrom;
		const BR_WCHAR_T* lpszMailTo;
		const BR_WCHAR_T* lpszUserId;

		//handle Type
		DWORD dwHandleType;
		//dump Type
		DWORD dwDumpType;

		const char * lpszCmdLine;
		_BUGREPORT_INSTALL_PARAMW():lpszProductName(0),lpszProductVersion(0),lpszProductBuild(0),lpszMailVersion(0),lpszMailServer(0),lpszMailFrom(0),lpszMailTo(0),
			lpszUserId(0),dwHandleType(HANDLE_DO_NOTHING),dwDumpType(0),lpszCmdLine(0){};
	} BUGREPORT_INSTALL_PARAMW, *PBUGREPORT_INSTALL_PARAMW;

	/**
	 * @brief 安装 bugreport
	 * @param param 安装参数
	 * @return 见 BUGREPORT_RESULT
	 */
	BUGREPORT_RESULT BUGREPORT_API BugreportInstallA(const PBUGREPORT_INSTALL_PARAMA pInstallParam,myExceptionCallBack pfnMyCallBack=NULL);
	
	BUGREPORT_RESULT BUGREPORT_API BugreportInstallW(const PBUGREPORT_INSTALL_PARAMW pInstallParam,myExceptionCallBack pfnMyCallBack=NULL);

	BUGREPORT_RESULT BUGREPORT_API BugreportAddAdditionalDataA(const char* lpszName, const char* lpszValue);

	BUGREPORT_RESULT BUGREPORT_API BugreportAddAdditionalDataW(const BR_WCHAR_T* lpszName, const BR_WCHAR_T* lpszValue);

	void BUGREPORT_API UploadSpecifiedDump(const CString& strDumpFile, BOOL bDelete);
#ifdef _UNICODE
	#define BugreportInstall BugreportInstallW
	#define BugreportAddAdditionalData BugreportAddAdditionalDataW
	typedef BUGREPORT_INSTALL_PARAMW BUGREPORT_INSTALL_PARAM;
	typedef PBUGREPORT_INSTALL_PARAMW PBUGREPORT_INSTALL_PARAM;
#else
	#define BugreportInstall BugreportInstallA
	#define BugreportAddAdditionalData BugreportAddAdditionalDataA
	typedef BUGREPORT_INSTALL_PARAMA BUGREPORT_INSTALL_PARAM;
	typedef PBUGREPORT_INSTALL_PARAMA PBUGREPORT_INSTALL_PARAM;
#endif

#ifdef __cplusplus
}
#endif

#endif