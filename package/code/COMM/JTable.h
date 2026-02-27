#ifndef _JTABLE_H
#define _JTABLE_H

//资金帐号表
extern ListColInfo  ZJZHB_listCol[];
extern DataListHead ZJZHB_listHead;

//资金余额表
extern ListColInfo  ZJYEB_listCol[];
extern DataListHead ZJYEB_listHead;

//股东帐号表
extern ListColInfo  GDZHB_listCol[];
extern DataListHead GDZHB_listHead;

//股东帐号分组表
extern ListColInfo  GDZHFZB_listCol[];
extern DataListHead GDZHFZB_listHead;

//帐号组信息表
extern ListColInfo  ZHZXXB_listCol[];
extern DataListHead ZHZXXB_listHead;

//请求表
extern ListColInfo  REQUEST_listCol[];
extern DataListHead REQUEST_listHead;

//用户表
extern ListColInfo  KYGDZHB_listCol[];
extern DataListHead KYGDZHB_listHead;

extern ListColInfo YHQXB_listCol[];
extern DataListHead YHQXB_listHead;

//资产监控表
extern ListColInfo ZCJKB_listCol[];
extern DataListHead ZCJKB_listHead;

//资产监控对应资金帐号表
extern ListColInfo ZCJK_ZJZHB_listCol[];
extern DataListHead ZCJK_ZJZHB_listHead;

//埋单触发条件表
extern ListColInfo MAIDAN_CFTJB_listCol[];
extern DataListHead MAIDAN_CFTJB_listHead;

//营业部配置表
extern ListColInfo YYBPZB_listCol[];
extern DataListHead YYBPZB_listHead;

//转帐银行列表
extern ListColInfo ZZYH_listCol[];
extern DataListHead ZZYh_listHead;

#define JQX_MR	1
#define JQX_MC	2
#define JQX_CD	3
#define JQX_TX	4
#define JQX_JY	5
#define JQX_CX	6

#endif