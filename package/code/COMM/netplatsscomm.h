//////////////////////////////////////////////////////////////////
//netplatsscomm.h

//用于网络管理平台和监控等程序使用，主站程序一些文件要用到此文件
//NP_: 为仅仅只在管理平台的相关代码中使用, 
const TCHAR	NP_SplitKey	= '|';					//多项数据用于分开的符号

#define	UT_TotalPhyMem			_T("TotalPhyMem")	//总物理内存(M),
#define	UT_AvailPhyMem			_T("AvailPhyMem")	//剩余物理内存(M)
#define	UT_UseMemSize			_T("UseMemSize")	//使用内存(M)
#define	UT_CpuUsage				_T("CpuUsage")		//CPU使用率(%)，多个CPU为平均值
#define	UT_CpuUsageTime			_T("CpuUsageTime")	//CPU使用率的测试时间 (ms)
#define	UT_TodayHqNormal		_T("TodalHqNormal")	//今天的行情数据有没有断开的情况，确定要不要补数据
#define	UT_S_MaxLinks			_T("S-MaxLinks")	//最大连接人数
#define UT_S_Online				_T("S-Online")

#define NP_PrevRegKey			_T("PrevRegKey")	//上一层主站的注册码

#define	NP_DetectFunc			_T("DetectFunc")	//检测包功能定义
//各种功能定义 
#define	UT_Func_NetPlat			_T("NetPlatFunc")	//网络管理平台，取当前主站内容
#define	NP_Func_LdBalance		_T("LdBalanceFunc")	//广域均衡地址
#define	NP_Func_DetectRet		_T("DetectRetFunc")	//如向下一层请求数据，此层只做一个回应，表示收到数据
#define NP_Func_DetectNext		_T("DetNextFunc")	//客户端边接上后发送来的要求探测下一层的数据包，此包一直传到不能传为此

//请求包优先处理
#define NP_ReqType				_T("ReqType")		//请求类型
//NP_ReqType功能，取数据项在主站项做了缓存，
//第一次传过来要取项目信息，主站缓存，改变时，传 NP_ReqType = NP_GetConfig 
#define	NP_SetConfig			_T("SetConfig")		//设置主站信息
#define	NP_GetConfig			_T("GetConfig")		//取数据信息，默认为取

#define	NP_ReqItems				_T("ReqItems")		//请求的数据项目，用 NP_SplitKey 格开的项目
