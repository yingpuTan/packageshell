#include "stdafx.h"
#include "defines.h"
#include "datafile.h"


//资金帐户表
ListColInfo ZJZHB_listCol[]=
{
		{WT_ZJZH,		"资金帐号",		FDT_STRING | FDT_KEY,	32,	0},
		{WT_MK_CODE,	"帐户类型",		FDT_STRING | FDT_KEY,	32,	0},
		{WT_JYPWD,		"交易密码",		FDT_STRING,	20,	0},
		{WT_TXPWD,		"通信密码",		FDT_STRING,	20,	0},
		{WT_COMMID,		"连接ID",		FDT_DWORD  | FDT_KEY,	0,	0},
		{WT_ZJZH_STATUS,"资金帐户的状态",FDT_DWORD,	0,	0},
		{WT_CZLB,		"资金帐户选项",	FDT_DWORD, 0, 0},
		{WT_NOTE,		"其它信息",		FDT_STRING,	40,	0},
		{WT_GDXM,		"股东姓名",		FDT_STRING,	20,	0},

		{WT_SERIAL_NO,	"营业部编号",	FDT_DWORD | FDT_KEY,	0,	0},	//通讯设置在YYBPZB_ID表
		{WT_DEPTNAME,	"营业部名称",	FDT_STRING | FDT_KEY,	32,	0},				//冗余字段，程序内部要用，需要和WT_SERIAL_NO保持一致
																		//参加JXiadan的CDataCenter::VerifyUser()
//		{WT_DEPT_ID,	"营业部ID",		FDT_STRING,	6,	0},
//		{WT_IP,			"IP地址",		FDT_STRING,	20,	0},
//		{WT_PORT,		"端口号",		FDT_DWORD,	0,	0},
//		{WT_CRYPT,		"加密方式",		FDT_STRING,	20,	0},
		{WT_CERT_NAME,	"证书名称",		FDT_STRING, 80, 0},
};

DataListHead ZJZHB_listHead=
{
		FTABLE_FLAG, ZJZHB_ID, FDT1_VERSION, sizeof(DataListHead)+sizeof(ZJZHB_listCol), 0, sizeof(ZJZHB_listCol)/sizeof(ListColInfo), 0
};

//资金余额表
ListColInfo ZJYEB_listCol[]=
{
		{WT_DEPTNAME,	"营业部名称",	FDT_STRING | FDT_KEY,	32,	0, 0, 12, 0, 0, LVCFMT_LEFT},
		{WT_ZJZH,		"资金帐号",		FDT_STRING | FDT_KEY,	32,	0, 0, 12, 0, 1, LVCFMT_LEFT},
		{WT_CURRENCY,	"币种",			FDT_STRING | FDT_KEY,	12,	0, 0,  6, 0, 2, LVCFMT_LEFT},
		{WT_ZJ_YE,		"资金余额",		FDT_DOUBLE,	0,	0, 3, 12, 0, 3, LVCFMT_RIGHT},
		{WT_ZJ_KYYE,	"可用余额",		FDT_DOUBLE,	0,	0, 3, 12, 0, 4, LVCFMT_RIGHT},
//		{WT_ZJ_DJJE,	"冻结金额",		FDT_DOUBLE,	0,	0, 3, 12, 0, 5, LVCFMT_RIGHT},
		{WT_ZJ_CXJE,	"可取金额",		FDT_DOUBLE,	0,	0, 3, 12, 0, 5, LVCFMT_RIGHT},
		{WT_ZJ_ZCC,		"总资产",		FDT_DOUBLE,	0,	0, 3, 12, 0, 6, LVCFMT_RIGHT},
};

DataListHead ZJYEB_listHead=
{
		FTABLE_FLAG, ZJYEB_ID, FDT1_VERSION, sizeof(DataListHead)+sizeof(ZJYEB_listCol), 0, 7, 0
};

//股东帐户表
ListColInfo GDZHB_listCol[]=
{ 
		{WT_DEPTNAME,	"营业部名称",	FDT_STRING | FDT_KEY,	32,	0},
		{WT_ZJZH,		"资金帐号",		FDT_STRING | FDT_KEY,	32,	0},
		{WT_GDZH,		"股东帐号",		FDT_STRING | FDT_KEY,	32,	0},
		{WT_GDXM,		"股东姓名",		FDT_STRING,	32,	0},
		{WT_SCMC,		"市场名称",		FDT_STRING, 20, 0},
		{WT_MK_CODE,	"市场代码",		FDT_STRING |FDT_KEY,	4,	0},
		{WT_GDZHSIGN,	"股东标志",		FDT_DWORD,	0,	0}
};

DataListHead GDZHB_listHead=
{
		FTABLE_FLAG, GDZHB_ID, FDT1_VERSION, sizeof(DataListHead)+sizeof(GDZHB_listCol), 0, 7, 0
};

//股东帐户分组表
ListColInfo GDZHFZB_listCol[]=
{ 
		{WT_GDZH,		"股东帐号",		FDT_STRING | FDT_KEY,	32,	0},
		{WT_GROUPNAME,	"用户组名称",	FDT_STRING,	32,	0}
};

DataListHead GDZHFZB_listHead=
{
		FTABLE_FLAG, GDZHFZB_ID, FDT1_VERSION, sizeof(DataListHead)+sizeof(GDZHFZB_listCol), 0, 2, 0
};

//帐户组信息表
ListColInfo ZHZXXB_listCol[]=
{ 
		{WT_GROUPNAME,	"用户组名称",	FDT_STRING	| FDT_KEY,	32,	0},
		{WT_QX,			"用户权限",		FDT_STRING,	64,	0},
		{WT_MAXBUY,		"最大买入金额",	FDT_DOUBLE,	0,	0},
		{WT_MAXSAIL,	"最大卖出金额",	FDT_DOUBLE,	0,	0},
		{WT_MAXTRADE,	"最大交易金额",	FDT_DOUBLE,	0,  0},
};

DataListHead ZHZXXB_listHead=
{
		FTABLE_FLAG, ZHZXXB_ID, FDT1_VERSION, sizeof(DataListHead)+sizeof(ZHZXXB_listCol), 0, 6, 0
};


//委托请求列表(埋单也用这个结构)
ListColInfo REQUEST_listCol[]=
{
		{WT_REQUEST_ID,	"请求ID",	FDT_DWORD | FDT_KEY, 0,	0}, 
		{WT_NUMBER,		"请求序号",	FDT_DWORD | FDT_KEY, 0,	0}, 
		{WT_DEPTNAME,	"营业部名称",FDT_STRING,32,	0},
		{WT_ZJZH,		"资金帐号",	FDT_STRING,	32,	0}, 
		{WT_COMMID,		"通讯ID",	FDT_DWORD, 0,	0}, 
		{WT_GDZH,		"股东帐号",	FDT_STRING,	32,	0}, 
		{WT_SCMC,		"市场名称",	FDT_STRING, 20, 0}, 
		{WT_MK_CODE,	"市场代码",	FDT_STRING, 4, 0}, 
		{WT_ZQDM,		"证券代码",	FDT_STRING,	12,	0}, 		
		{WT_ZQMC,		"证券名称",	FDT_STRING,	16,	0}, 		
		{WT_GP_WTJG,	"委托价格",	FDT_DOUBLE,	0,	0}, 		
		{WT_GP_WTSL,	"委托数量",	FDT_DWORD,	0,	0}, 		
		{WT_CZLB,		"操作",		FDT_DWORD,	0,	0}, 						
		{WT_REQUESTSIGN,"请求状态",	FDT_DWORD,	0,	0}, 	
		{WT_RE_TIME,	"请求时间",	FDT_DWORD,	0,	0}, 	
		{WT_AN_TIME,	"应答时间",	FDT_DWORD,	0,	0}, 	
		{WT_NOTE,	    "备注",		FDT_STRING,	100,0},		//自动交易用来传送客户姓名
		{WT_DATE_BEGIN,	"起始日期",		FDT_STRING,	9,	0},
		{WT_DATE_END,	"结束日期",		FDT_STRING,	9,	0},
		{WT_PWDOLD,		"旧密码",		FDT_STRING,	16,	0},//20个
		{WT_PWDNEW,		"新密码",		FDT_STRING,	16,	0},
		{WT_PWDTYPE,	"密码类型",		FDT_STRING,	10,	0},
		{WT_PL_START,	"起始帐号数",	FDT_DWORD,	0,	0},
		{WT_PL_AMOUNT,	"使用帐号数",	FDT_DWORD,	0,	0},

//		{WT_HTBH,		"合同编号",		FDT_DWORD,	0,	0}, 
		{WT_HTBH,		"合同编号",		FDT_STRING,	16,	0}, 
		{WT_MDSL,		"每单最大数量",	FDT_DWORD,	0,	0}, 
		{WT_PAGE_NUM,	"查询页码",		FDT_DWORD,	0,	0}, 
		{WT_BK_CODE,	"银行代码",		FDT_STRING,	16,	0}, 
		{WT_BK_NAME,	"银行名称",		FDT_STRING,	16,	0}, 
		{WT_BK_ZZJE,	"转帐金额",		FDT_DOUBLE,	0,	0}, 
		{WT_BK_ZZMM,	"转帐密码",		FDT_STRING,	16,	0}, 
		{WT_YWBZ,		"业务标志",		FDT_STRING,	16,	0}, 
		
		{WT_MAIDAN_OPTION,"埋单选项",	FDT_STRING,10,	0},
		{WT_MAIDAN_CF,  "埋单是否触发", FDT_DWORD,	0,	0},
};

DataListHead REQUEST_listHead=
{
		FTABLE_FLAG, REQUEST_ID, FDT1_VERSION, sizeof(DataListHead)+sizeof(REQUEST_listCol), 0, sizeof(REQUEST_listCol)/sizeof(ListColInfo), 0
};

//埋单触发条件表(埋单表用请求表结构，不过uid不过WT_REQUEST_ID为零，WT_NUMBER只增不减)
ListColInfo MAIDAN_CFTJB_listCol[]=
{
		{WT_NUMBER,		"埋单序号",		FDT_DWORD  | FDT_KEY, 0,	0},
		{WT_MAIDAN_CFLX,"埋单触发类型", FDT_STRING | FDT_KEY,10,	0},
		{WT_MAIDAN_CFTJ,"埋单触发条件",	FDT_STRING,	40,0},
};

DataListHead MAIDAN_CFTJB_listHead=
{
	FTABLE_FLAG, MAIDAN_CFTJB_ID, FDT1_VERSION, sizeof(DataListHead)+sizeof(MAIDAN_CFTJB_listCol), 0, 3, 0
};

//操作员可用帐号表
ListColInfo KYGDZHB_listCol[]=
{
	{WT_OPER,		"操作员",		FDT_STRING,	32,	0},
	{WT_ZJZH,		"资金帐号",		FDT_STRING | FDT_KEY,	32,	0},
	{WT_DEPTNAME,	"营业部名称",	FDT_STRING | FDT_KEY,	32,	0},
	{WT_GDZH,		"股东帐号",		FDT_STRING | FDT_KEY,	32, 0},
};

DataListHead KYGDZHB_listHead=
{
	FTABLE_FLAG, KYGDZHB_ID, FDT1_VERSION, sizeof(DataListHead)+sizeof(KYGDZHB_listCol), 0, 4, 0
};


ListColInfo YHQXB_listCol[]=
{
	{WT_OPER,		"用户名",		FDT_STRING | FDT_KEY,	32,	0},
	{WT_QX,			"用户权限",		FDT_STRING,	64,	0},
	{WT_MAXBUY,		"最大买入金额",	FDT_DOUBLE,	0,	0},
	{WT_MAXSAIL,	"最大卖出金额",	FDT_DOUBLE,	0,	0},
	{WT_MAXTRADE,	"最大交易金额",	FDT_DOUBLE,	0, 0},
};

DataListHead YHQXB_listHead=
{
	FTABLE_FLAG, YHQXB_ID, FDT1_VERSION, sizeof(DataListHead)+sizeof(YHQXB_listCol), 0, 5, 0
};

//资产监控表
ListColInfo ZCJKB_listCol[]=
{	
	{WT_ZCJK_INDEX,		"监控序号",		FDT_DWORD,  10, 0, 0, 0, 0, 0, LVCFMT_LEFT}, 
	{WT_ZCJK_NAME,		"监控名称",		FDT_STRING, 20, 0, 0, 20, 0, 1, LVCFMT_LEFT}, 
	{WT_ZCJK_JKZC,		"监控资产",		FDT_DOUBLE,	0, 0, 3, 8, 0, 2, LVCFMT_RIGHT}, 
	{WT_ZJYE,			"资金余额",		FDT_DOUBLE,	0, 0, 3, 8, 0, 3, LVCFMT_RIGHT},
	{WT_ST_ZSZ,			"总市值",		FDT_DOUBLE,	0, 0, 3, 8, 0, 4, LVCFMT_RIGHT},
	{WT_ZJZH_ZZC,		"总资产",		FDT_DOUBLE,	0, 0, 3, 8, 0, 5, LVCFMT_RIGHT},
	{WT_ZCJK_ZCBL,		"占监控比例",	FDT_DOUBLE,	0, 0, 3, 8, 0, 6, LVCFMT_RIGHT},
	{WT_ZCJK_JJZC,		"警戒线",		FDT_DOUBLE,	0, 0, 3, 8, 0, 7, LVCFMT_RIGHT},
	{WT_ZCJK_PCZC,		"平仓线",		FDT_DOUBLE,	0, 0, 3, 8, 0, 8, LVCFMT_RIGHT},
	{WT_ZCJK_DKLL,		"贷款利率",		FDT_DOUBLE,	0, 0, 3, 8, 0, 9, LVCFMT_RIGHT},
	{WT_ZCJK_LXZE,		"利息总额",		FDT_DOUBLE,	0, 0, 3, 8, 0, 10, LVCFMT_RIGHT},
	{WT_ZCJK_YFLX,		"已付利息",		FDT_DOUBLE,	0, 0, 3, 8, 0, 11, LVCFMT_RIGHT},
	{WT_ZCJK_DBF,		"担保费",		FDT_DOUBLE,	0, 0, 3, 8, 0, 12, LVCFMT_RIGHT},
	{WT_ZCJK_SXF,		"手续费",		FDT_DOUBLE,	0, 0, 3, 8, 0, 13, LVCFMT_RIGHT},
	{WT_ZCJK_BEG_DATE,	"监控起始日期",	FDT_DWORD, 0, 0, 0, 0, 0, 14, LVCFMT_RIGHT}, 
	{WT_ZCJK_END_DATE,  "监控终止日期",	FDT_DWORD, 0, 0, 0, 0, 0, 15, LVCFMT_RIGHT}, 
	{WT_ZCJK_NOTE,		"备注",			FDT_STRING,	80, 0, 0, 30, 0, 23, LVCFMT_LEFT},
	{WT_ZCJK_CURRENCY,	"监控币种",		FDT_STRING, 10, 0, 0, 0, 0, 24, LVCFMT_LEFT},

	{WT_ZCJK_ID,		"资产监控ID",	FDT_DWORD | FDT_KEY, 0, 0, 0, 0, 1, 16, LVCFMT_LEFT}, 		
	{WT_ZCJK_JKMM,		"监控密码",	    FDT_STRING,	16, 0, 0, 0, 1, 17, LVCFMT_LEFT},	
	{WT_ZCJK_DYBL,		"抵押比例",		FDT_DOUBLE,	0, 0, 3, 8, 1, 18, LVCFMT_RIGHT}, 
	{WT_ZCJK_DYZC,		"抵押资产",		FDT_DOUBLE,	0, 0, 3, 8, 1, 19, LVCFMT_RIGHT},
	{WT_ZCJK_DKZC,		"贷方资产",		FDT_DOUBLE,	0, 0, 3, 8, 1, 20, LVCFMT_RIGHT},
	{WT_ZCJK_LLQX,		"利率期限",		FDT_DWORD, 0, 0, 0, 0, 1, 21, LVCFMT_RIGHT},
	{WT_ZCJK_QFLX,		"欠付利息",		FDT_DOUBLE,	0, 0, 3, 8, 1, 22, LVCFMT_RIGHT},
	{WT_ZCJK_STATUS,	"监控状态",		FDT_DWORD, 0, 0, 0, 0, 1, 23, LVCFMT_RIGHT},
};
DataListHead ZCJKB_listHead=
{
	FTABLE_FLAG, ZCJKB_ID, FDT1_VERSION, sizeof(DataListHead)+sizeof(ZCJKB_listCol), 0, sizeof(ZCJKB_listCol)/sizeof(ListColInfo), 0
};

//资产监控对应资金帐号表
ListColInfo ZCJK_ZJZHB_listCol[]=
{
	{WT_ZCJK_ID,	"资产监控ID",	FDT_DWORD | FDT_KEY, 0, 0},
	{WT_ZJZH,		"资金帐号",		FDT_STRING | FDT_KEY,	32,	0},
	{WT_DEPTNAME,	"营业部名称",	FDT_STRING | FDT_KEY,	32,	0},
};
DataListHead ZCJK_ZJZHB_listHead=
{
	FTABLE_FLAG, ZCJK_ZJZHB_ID, FDT1_VERSION, sizeof(DataListHead)+sizeof(ZCJK_ZJZHB_listCol), 0, sizeof(ZCJK_ZJZHB_listCol)/sizeof(ListColInfo), 0
};

//营业部配置表
ListColInfo YYBPZB_listCol[]=
{
	{WT_SERIAL_NO,	"营业部编号",	FDT_DWORD | FDT_KEY,	0,	0},		//递增值，记录的唯一ID。代表这条记录。
	{WT_DEPTNAME,	"营业部名称",	FDT_STRING,	32,	0},		//出于应用的考虑，也必须唯一，在应用层保证。这个字段的值可能发生变化，因此不能代表这条记录。
	{WT_DEPT_ID,	"营业部ID",		FDT_STRING, 8, 0},
	{WT_IP,			"IP地址",		FDT_STRING,	20,	0},
	{WT_PORT,		"端口号",		FDT_DWORD,	0,	0},
	{WT_CRYPT,		"加密方式",		FDT_STRING,	20,	0},
	{WT_NOTE,		"其它信息",		FDT_STRING,	40,	0},		//证券公司
	{WT_OPTION,		"营业部选项",	FDT_STRING,	40,	0},		//是否补零|补足几位|是否补营业部ID|是否发送ID
};
DataListHead YYBPZB_listHead=
{
	FTABLE_FLAG, YYBPZB_ID, FDT1_VERSION, sizeof(DataListHead)+sizeof(YYBPZB_listCol), 0, sizeof(YYBPZB_listCol)/sizeof(ListColInfo), 0
};


//银行
ListColInfo ZZYH_listCol[]=
{
	{WT_SERIAL_NO,	"银行编号",		FDT_DWORD | FDT_KEY,	0,	0},		//递增值，记录的唯一ID。代表这条记录。
	{WT_BK_NAME,	"银行名称",		FDT_STRING,	32,	0},		//出于应用的考虑，也必须唯一，在应用层保证。这个字段的值可能发生变化，因此不能代表这条记录。
	{WT_BK_CODE,	"银行代码",		FDT_STRING, 8, 0},
	{WT_BK_ACCOUNT,	"银行帐户",		FDT_STRING,	20,	0},
	{WT_XX_ZT,		"转帐密码",		FDT_STRING,	20,	0},
	{WT_CURRENCY,	"币种",			FDT_STRING | FDT_KEY,	12,	0, 0,  6, 0, 2, LVCFMT_LEFT},
	{WT_ZJ_YE,		"资金余额",		FDT_DOUBLE,	0,	0, 3, 12, 0, 3, LVCFMT_RIGHT},
	{WT_ZJZH,		"资金帐号",		FDT_STRING | FDT_KEY,	32,	0},
};
DataListHead ZZYh_listHead=
{
	FTABLE_FLAG, BankB_ID, FDT1_VERSION, sizeof(DataListHead)+sizeof(ZZYH_listCol), 0, sizeof(ZZYH_listCol)/sizeof(ListColInfo), 0
};
