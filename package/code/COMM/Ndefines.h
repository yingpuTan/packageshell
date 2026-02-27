#ifndef _INC_NDEFINES_H
#define _INC_NDEFINES_H

#pragma pack(1)
/////////////////////////////////////////////////////////////////////////////
//所有数据项的定义值用 short 表示，其中高四位代表数据类型
//最高位表示是否计算项目
//数据类型

////////期货数据定义
enum SM_GGWT
{
//////////公共委托数据定义(外汇，期货，股票，基金)

	SM_GGWT_BEGIN=2301,     //公共委托数据定义开始，2001
   
	//////头定义
	GGWT_FLAG=2302,	            //股票/期货数据包标识
	GGWT_LOGIN_ID=2303,         //股票/期货主站分配连接的ID
	GGWT_REQUEST_WND=2304,		//股票/期货发送消息的窗口ID
	GGWT_JIAOYAN_TIME=2305,    	//股票/期货客户端的校验时间
	GGWT_SEQUENCE=2306,    	    //股票/期货请求序列号
	GGWT_LOGIN_ACCOUNT=2307,	//股票/期货登陆帐户
	GGWT_REQUEST=2308,		    //股票/期货请求类型(详细类型在下面)
	GGWT_ANSWER=2309,		    //股票/期货应答标志
	GGWT_CWXX=2310,    	        //股票/期货错误信息

    /////客户端信息
	GGWT_CLIENT_VER=2311,		//客户端程序类型和版本号	
	GGWT_CLIENT_SYS=2312,	    //客户端的操作系统
	GGWT_CLIENT_OPTVER=2313,    //客户端配置文件版本号
	GGWT_CLIENT_IP=2314,       	//用户登陆的原始IP
	GGWT_CLIENT_ZHLX=2315,    	//登陆时选择的帐户类型
	GGWT_CLIENT_CARDID=2316,	//用户身份证号码
    GGWT_CLIENT_ZJZH=2317,    	//资金帐号

	/////主站信息
	GGWT_SERVER_NAME=2318,		//主站名称
	GGWT_SERVER_VER=2319,     	//主站版本号
	GGWT_SERVER_GTID=2320,    	//柜台用来区分用户的ID
	GGWT_SERVER_IP=2321,    	//委托主站的IP
	GGWT_SERVER_PORT=2322,    	//委托主站的端口

	/////基本操作
	GGWT_GT_PSW=2323,    	    //柜台密码
	GGWT_GT_NEWPSW=2324,    	//新柜台密码
	GGWT_TX_PSW=2325,    	    //通讯密码
	GGWT_TX_NEWPSW=2326,   	    //新通讯密码
	GGWT_STAT_DATA=2327,        //委托统计
	GGWT_STAT_DETAIL=2328,    	//委托明晰统计
	GGWT_UPDATE_FILENAME=2329,	//升级文件名
	GGWT_UPDATE_SEEK=2330,      //升级文件偏移量
	GGWT_DELIVER=2331,    	    //转发标志
	GGWT_ZSBIANHAO=2332,     	//证书编号
	GGWT_OPTIONS=2333,    	    //某些选项
	GGWT_CertDigest=2334,    	//证书指纹
	GGWT_HQ_LIMIT=2335,       	//涨跌幅限制

	///////其余信息
    GGWT_JYS=2336,	        //股票/期货交易市场
    GGWT_ZJ_YE=2337,		//股票/期货资金余额
    GGWT_MRJG=2338,	     	//股票/期货买入价格（平均）
    GGWT_ZXJG=2339,			//股票/期货最新价格
    GGWT_WTSL=2340,			//股票委托数量/期货申报量
    GGWT_CJSL=2341,			//股票/期货成交数量
    GGWT_SXF=2342,			//股票/期货手续费
    GGWT_WTSJ=2343,			//股票/期货委托时间
	GGWT_CJRQ=2344,			//股票/期货成交日期
    GGWT_QSRQ=2345,			//股票/期货查询起始日期
	GGWT_ZZRQ=2346,   		//股票/期货查询终止日期
    GGWT_KYYE=2347,			//股票/期货资金可用余额
    GGWT_WTJG=2348,			//股票/期货委托价格
	GGWT_CJJG=2349,			//股票/期货成交价格
	GGWT_HTBH=2350,         //股票/期货合同编号
	GGWT_CJJE=2351,         //股票/期货成交金额
	GGWT_GDZH=2352,         //股东帐号（登陆以后的帐号都用这个）
	GGWT_WTRQ=2353,         //股票/期货委托日期
	GGWT_CJSJ=2354,         //股票/期货成交时间
    
	GGWT_JMFS=2355,         //加密方式 
	GGWT_FHSJ = 2356,       //返回的多行记录
	GGWT_CZLB = 2357,       //操作
	GGWT_PROFIT = 2358,     //浮动盈亏
	GGWT_GDXM = 2359,       //股东姓名
	GGWT_NOTE = 2360,       //备注

	GGWT_DEPT_ID = 2361,     //营业部编号
	GGWT_DES_KEY_LEN = 2362, // DES
	GGWT_PUBLIC_KEY	= 2363,	 //公钥
	GGWT_PRIVATE_KEY = 2364, //私钥
	GGWT_DES_KEY = 2365,     //des钥
	GGWT_SHZH = 2366,		//上海帐户
	GGWT_SZZH = 2367,		//深圳帐户

	GGWT_JYDM = 2368,		//证券--证券代码；外汇--交易代码
	GGWT_PACKET_ID = 2369,  //主站处理时的包ID，每一个包的ID不相同

	/////公共定义结束       
	SM_GGWT_END=2400,       //公共定义结束

};
enum SM_QH
{
 ///////期货数据开始
	SM_QH_BEGIN=2401,           //期货数据开始

	//期货公用数据项
	QH_MEMBER_NUM=2402,         //交易员号
	QH_CLIENT_NUM=2403,         //客户号
	QH_VARIETY_NUM=2404,        //合约代码
	QH_SYS_NUM=2405,            //系统号
	QH_PZ=2406,                 //品种
	QH_BEGIN_PZ=2407,           //开始品种
	QH_END_PZ=2408,             //结束品种
	QH_FLAG=2409,               //标志位（具体标志看下面类型定义）
	QH_OLDCJ_SUC=2410,          //原成交序列号
	QH_CJ_SUC=2411,             //成交序列号
	QH_PC_SUC=2412,             //PC序列号
	QH_BJD_SUC=2413,            //报价单序列号
    QH_BEGIN_CLIENT_NUM=2414,   //开始用户号
	QH_END_CLIENT_NUM=2415,     //结束用户号
    
	//期货日期/时间类
	QH_JIAOGE_DATE=2416,        //交割期
	QH_KC_DATE=2417,            //开仓日期
 
	//期货数量类
	QH_SYSL=2418,               //剩余量
	QH_KS_RECORD=2419,          //开始记录
	QH_RECORE_NUM=2420,         //记录数
	QH_BPSS=2421,               //被平手数
	QH_BUY_HAND=2422,           //买手
	QH_SELL_HAND=2423,          //卖手
	QH_BUY_CC=2424,             //买持仓
	QH_SELL_CC=2425,            //卖持仓

	//期货价格类
    QH_BUY_AVGPRICE=2426,       //买均价
	QH_SELL_AVGPRICE=2427,      //卖均价
	QH_BUY_PRICE=2428,          //买入价格
	QH_SELL_PRICE=2429,         //卖出价格
    QH_BP_PRICE=2430,           //被平价格
	QH_HIS_LOW=2431,            //历史最低价
	QH_HIS_HIGH=2432,           //历史最高价
	QH_OPEN_PRICE=2433,         //开盘价
	QH_CLOSE_PRICE=2434,        //收盘价
	QH_TODAY_CLOSE_PRICE=2435,  //今日收盘价
	QH_SC_PRICE=2436,           //市场价
    QH_RISE_LIMIT=2437,         //涨停版
	QH_DECENT_LIMIT=2438,       //跌停版
	QH_CLEAR_PRICE=2439,        //昨日结算价

	//期货资金/余额/盈亏
	QH_MARGIN_RATE=2440,        //保证金率
	QH_BUY_FREEZE=2441,         //委买冻结
	QH_SELL_FREEZE=2442,        //委卖冻结
	QH_BUY_MARGUN=2443,         //买保证金
	QH_SELL_MARGUN=2444,        //卖保证金
	QH_JRCJ=2445,               //今日出金
	QH_JRRJ=2446,               //今日入金
	QH_JRCQ=2447,               //今日存取
	QH_SRQY=2448,               //上日权益
	QH_KHQY=2449,               //客户权益
	QH_SRJC=2450,               //上日结存
	QH_SRKY=2451,               //上日可用
	QH_PROFIT=2452,             //今日盈亏
	QH_LOSE=2453,               //亏损

	//期货交易费用类
	QH_JYF=2454,                //交易费
	QH_CDZY=2455,               //仓单质压
	QH_FXJJ=2456,               //风险基金
    
//////补充
	
	//委托标志
	QH_WT_STATUS=2457,          //委托状态
    QH_WTBZ_BUY=2458,           // (买/卖)
    QH_WTBZ_ESTABLISH=2459,     // (开/平)
    QH_WTBZ_HEDGE=2460,         // (投机/保值)
    QH_WTBZ_PC=2461,            // (平今仓/平昨仓)

	QH_KHLB=2462,               // 客户类
	QH_FB=2463,                 //分部
	QH_FXD=2464,                //风险度
    
	QH_BUY_VOLUMN=2465,         //买量
	QH_SELL_VOLUMN=2466,        //卖量
	QH_CCSL=2467,               //持仓数量
	QH_HIGH_PRICE=2468,         //最高价
	QH_LOW_PRICE=2469,          //最低价
	QH_AVG_PRICE=2470,          //均价
	QH_VARIETY_NAME=2471,       //合约名称
	QH_MIN_HAND=2472,           //期货和约最小手数
	QH_MAX_HAND=2473,           //期货和约最大手数
	QH_WT_SJSXF=2474,           //上缴手续费
	QH_JRCRJ=2475,              //今日出入金
	QH_BZJ=2476,                //保证金
	QH_JCBZJ=2477,              //基础保证金
	QH_JYBZJ=2478,              //交易保证金
	QH_PCYK=2479,               //平仓盈亏
	QH_FDYK=2480,               //浮动盈亏
	
	QH_ZZS=2481,                 //增值税
	QH_JRJC=2482,                //今日结存
	QH_ZDCC=2483,                //最大持仓
	QH_KSRQ=2484,                //开始日期
	QH_JSRQ=2485,                //结束日期
	QH_ZDWTSL=2486,              //最大可委托手数
	QH_USE_NUM=2487,             //用户号
	QH_PCFK=2488,                //平仓浮亏
	QH_CCBZJ=2489,               //持仓保证金
	QH_JYSBZJ=2490,              //交易所保证金
	QH_ZJBZJ=2491,               //追加保证金
	QH_CLIENT_ZJ=2492,           //客户资金
	QH_JYBM=2493,                //交易编码
	QH_JSJG=2494,                //结算价
    QH_FXJB=2495,                //风险级别
 ///////期货数据结束
	SM_QH_END=2600           //期货数据结束
	
};

enum SM_WH
{
/*外汇表*/
	SM_WH_BEGIN=2601,           //期货数据开始
	WH_HBDM=SM_WH_BEGIN+1,      // 货币代码;
	WH_HBMC=SM_WH_BEGIN+2,      // 货币名称;
	WH_HBLX=SM_WH_BEGIN+3,      // 货币类型;
	WH_KYJE=SM_WH_BEGIN+4,      // 可用金额;
	WH_DJJE=SM_WH_BEGIN+5,      // 冻结金额;
	WH_CDXH=SM_WH_BEGIN+6,      // 存单序号;
	WH_CDLX=SM_WH_BEGIN+7,      // 存单类型;

	WH_YHZH=SM_WH_BEGIN+8,      // 银行帐号;
	WH_ZHLX=SM_WH_BEGIN+9,      // 帐户类型;
	WH_FSRQ=SM_WH_BEGIN+10,      // 发生日期;
	WH_FSSJ=SM_WH_BEGIN+11,      // 发生时间;
	WH_GDXH=SM_WH_BEGIN+12,      // 挂单序号;
	WH_MCHB=SM_WH_BEGIN+13,      // 卖出货币;
	WH_MCJE=SM_WH_BEGIN+14,      // 卖出金额;
	WH_MCSL=SM_WH_BEGIN+15,      // 卖出数量;
	WH_MRHB=SM_WH_BEGIN+16,      // 买入货币;
	WH_MRJE=SM_WH_BEGIN+17,      // 买入金额;
	WH_MRSL=SM_WH_BEGIN+18,      // 买入数量;
	WH_WTHL=SM_WH_BEGIN+19,      // 委托汇率;
	WH_CJHL=SM_WH_BEGIN+20,      // 成交汇率;

	WH_JYJE=SM_WH_BEGIN+21,        // 交易金额;
	WH_JYSM=SM_WH_BEGIN+22,        // 交易说明;
	WH_HBDH=SM_WH_BEGIN+23,        // 货币;		//格式为 美元/日元
	WH_H_BUY=SM_WH_BEGIN+24,       // 汇买价;
	WH_H_SELL=SM_WH_BEGIN+25,      // 汇卖价;
	WH_C_BUY=SM_WH_BEGIN+26,       // 钞买价;
	WH_C_SELL=SM_WH_BEGIN+27,      // 钞卖价;
	WH_KPJ=SM_WH_BEGIN+28,      // 开盘价;
	WH_ZGJ=SM_WH_BEGIN+29,      // 最高价;
	WH_ZDJ=SM_WH_BEGIN+30,      // 最低价;
	WH_ZSP=SM_WH_BEGIN+31,      // 昨收盘;
	WH_ZDF=SM_WH_BEGIN+32,      // 涨跌幅;

	WH_CKRQ=SM_WH_BEGIN+33,      // 存款日期;
	WH_QKRQ=SM_WH_BEGIN+34,      // 取款日期;
	WH_GDZT=SM_WH_BEGIN+35,      // 状态;

	WH_CJXH=SM_WH_BEGIN+36,      // 成交序号;
	WH_JYLX=SM_WH_BEGIN+37,      // 交易类型;
	WH_ZMYE=SM_WH_BEGIN+38,      // 帐面余额;
	SM_WH_END=3000           //期货数据结束
};

/*******************************************************************************/
// 期货数据定义（类型）
//*******************************************************************************/
//账号类型
#define QH_ZHLX_SHJS        0x0006   //上海金属期货
#define QH_ZHLX_ZZSP        0x0007   //郑州商品期货
#define QH_ZHLX_DLSP        0x0008   //大连商品期货

//请求类型
#define XT_QH_MAIRU			    (unsigned short)0x0800		//买入
#define XT_QH_MAICHU			(unsigned short)0x0801		//卖出
#define XT_QH_CHEXIAO			(unsigned short)0x0802		//撤消
#define XT_QH_QUE_WT			(unsigned short)0x0803		//查委托
#define XT_QH_QUE_ZJ			(unsigned short)0x0804		//查资金
#define XT_QH_QUE_POSION		(unsigned short)0x0805		//查当日持仓明晰
#define XT_QH_HIS_WT			(unsigned short)0x0806		//查历史委托
#define XT_QH_QUE_CJ			(unsigned short)0x0807		//当日成交
#define XT_QH_HIS_CJ			(unsigned short)0x0808		//历史成交
#define XT_QH_HIS_POSION		(unsigned short)0x0809		//查历史持仓明细
#define XT_QH_ENDPOSION			(unsigned short)0x080a		//查强平仓
#define XT_QH_MONTH_BALANCE		(unsigned short)0x080b		//查月结算单
#define XT_QH_QUE_BALANCE		(unsigned short)0x080c		//查盈亏
#define XT_QH_QUE_HQ			(unsigned short)0x080d		//查行情
#define XT_QH_QUBAOZHENG		(unsigned short)0x080e		//查结算保证金
#define XT_QH_QUHY		        (unsigned short)0x080f		//查和约
#define XT_QH_CC		        (unsigned short)0x0810		//查持仓
#define XT_QH_PCMX              (unsigned short)0x0811      //查询平仓明晰
#define XT_QH_RJD_ZJ            (unsigned short)0x0812      //查询日结算资金(逐日盯式)
#define XT_QH_RJD_CJJL          (unsigned short)0x0813      //查询日结算成交记录(逐日盯式)
#define XT_QH_RJD_CC            (unsigned short)0x0814      //查询日结算持仓(逐日盯式)
#define XT_QH_YJD_ZJ            (unsigned short)0x0815      //查询月结算资金(逐日盯式)
#define XT_QH_YJD_CJJL          (unsigned short)0x0816      //查询月结算成交记录(逐日盯式)
#define XT_QH_YJD_CC            (unsigned short)0x0817      //查询月结算持仓(逐日盯式)
#define XT_QH_JYBM              (unsigned short)0x0818      //查询交易编码
#define XT_QH_RJD_ZB_ZJ               (unsigned short)0x0819      //查询日结算资金(逐笔对冲)
#define XT_QH_RJD_ZB_CJJL             (unsigned short)0x081a      //查询日结算成交记录(逐笔对冲)
#define XT_QH_RJD_ZB_CC               (unsigned short)0x081b      //查询日结算持仓(逐笔对冲)
#define XT_QH_YJD_ZB_ZJ               (unsigned short)0x081c      //查询月结算资金(逐笔对冲)
#define XT_QH_YJD_ZB_CJJL             (unsigned short)0x081d      //查询月结算成交记录(逐笔对冲)
#define XT_QH_YJD_ZB_CC               (unsigned short)0x081e      //查询月结算持仓(逐笔对冲)
#define XT_QH_QUE_MAXHAND             (unsigned short)0x081f      //查询最大可开仓手数
#define XT_QH_QUE_MAXHAND_BUYPC       (unsigned short)0x0820      //查询最大可买平仓手数
#define XT_QH_QUE_MAXHAND_SELLPC      (unsigned short)0x0821      //查询最大可卖平仓手数
#define XT_QH_CX_WT                   (unsigned short)0x0822      //查询撤单的委托查询
#define XT_QH_CLIENT_INFO             (unsigned short)0x0823      //查询客户信息
#define XT_QH_LOGIN                   (unsigned short)0x0824      //校验客户
#define XT_QH_QU_CXWT                 (unsigned short)0x0825      //查询撤消委托


#define XT_CHG_TONGXUN		(unsigned short)0x000F		//修改通讯密码
#define XT_CHG_PWD			(unsigned short)0x0001		//改变柜台密码
#define XT_CHG_ZJPWD		(unsigned short)0x0026		//修改资金密码
//返回值
#define XD_SECCESS					0
#define XD_ERROR_INVALID			-1	//m_szReturnText中返回错误信息
#define XD_ERROR_RECONNECT			-2	//m_szReturnText中返回错误信息
#define XD_ERROR					1  //错误
#define XD_RUNNING					2  //正在处理


/*股票数据*/

#define XT_CHECK_ACCOUNT	(unsigned short)0x1000		//校验股东
#define XT_PLAINTEXT		(unsigned short)0x4000		//明文


#define XT_WEITUO			(unsigned short)0x0100		//买卖委托

#define XT_MAIRU			(unsigned short)0x0002		//买入
#define XT_MAICHU			(unsigned short)0x0003		//卖出
#define XT_CHEXIAO			(unsigned short)0x0004		//撤消

#define WH_MAIMAI			(unsigned short)0x0005		//外汇买卖

#define XT_WEITUO_MAIRU		(unsigned short)(XT_WEITUO | XT_MAIRU)	//委托买入
#define XT_WEITUO_MAICHU	(unsigned short)(XT_WEITUO | XT_MAICHU)	//委托卖出

#define XT_WH_WEITUO_MAIMAI	(unsigned short)(XT_WEITUO | WH_MAIMAI)	//外汇委托买卖

#define XT_QU_ZIJINYUE		(unsigned short)0x0005		//查询资金余额
#define XT_QU_CHENGJIAO		(unsigned short)0x0006		//查询成交
#define XT_QU_STOCKYUE		(unsigned short)0x0007		//查询股票余额
#define XT_QU_WEITUO		(unsigned short)0x0008		//查询委托
#define XT_QU_STOCKMXI		(unsigned short)0x0009		//查询股票明细
#define XT_QU_ZIJINMXI		(unsigned short)0x000A		//查询资金明细

#define XT_ZHUANZHANG_TOQUANSHANG	(unsigned short)0x000B	//银行转帐: 至券商
#define XT_ZHUANZHANG_TOBANK		(unsigned short)0x000C	//银行转帐: 至银行
#define XT_ZHUANZHANG_QUBANK		(unsigned short)0x000D	//银行转帐: 查询银行信息

#define XT_NEWSTOCK			(unsigned short)0x000E		//新股买卖

#define XT_SYS_LOGIN		(unsigned short)0x0010
#define XT_SYS_ECHO			(unsigned short)0x0020
#define XT_SYS_LOGOUT		(unsigned short)0x0040
#define XT_SYS_LOGIN2		(unsigned short)0x0080
#define XT_SYS_LOGIN_RSA	(unsigned short)0x0020

#define XT_SYS_ECHODES		(unsigned short)0x0021
#define XT_SYS_RELOGIN		(unsigned short)0x0022
#define XT_SYS_UPGRADE		(unsigned short)0x0024		//升级下单用文件
#define XT_SYS_PASSPORT		(unsigned short)0x0025		//升级下单用文件
#define XT_SYS_UPGRADE_RAW	(unsigned short)0x0026		//明文升级下单用文件

#define XT_SYS_WTPORT		(unsigned short)0x0030		//传输委托主站的监听端口号
//m_nWeiTuoAmount 中为端口号
//

#define XT_WEITUO_ZHUANGU	(unsigned short)0x0201		//委托转股
#define XT_WEITUO_HUISHOU	(unsigned short)0x0202		//委托回售

#define XT_EXTEND			(unsigned short)0x0203		//扩展请求，请求类型填入m_cExtend域。
														//具体分类参见‘接口文档’。

#define XT_QU_STOCKINFO		(unsigned short)0x0401		//股票实时行情
#define XT_QU_STOCKINFO2	(unsigned short)0x0402		//股票其他数据，如涨跌停板等
#define XT_QU_STOCK_QUICK	(unsigned short)0x0405		//股票实时行情(个人理财用，不校验用户)


#define XT_QU_YHZJ			(unsigned short)0x0403		//查询银行资金余额
#define XT_CHG_YHMM			(unsigned short)0x0404		//修改银行转帐密码

#define XT_NEW_QUERY		(unsigned short)0x0600		//新版查询

#define XT_NEW_QU_GUPIAO		(unsigned short)0x0601		//查询股票余额
#define XT_NEW_QU_CHENGJIAO		(unsigned short)0x0602		//查询成交
#define XT_NEW_QU_WEITUO		(unsigned short)0x0603		//查询委托
#define XT_NEW_QU_BANK			(unsigned short)0x0604		//查询银行
#define XT_NEW_QU_ACCOUNT		(unsigned short)0x0605		//查询帐户
#define XT_NEW_QU_DZD			(unsigned short)0x0606		//查询对帐单
#define XT_NEW_QU_JGD			(unsigned short)0x0607		//查询交割单
#define XT_NEW_QU_ZJMX			(unsigned short)0x0608		//查询资金明细
#define XT_NEW_QU_ZQLS			(unsigned short)0x0609		//查询证券流水
#define XT_NEW_QU_GRXX			(unsigned short)0x060A		//查询个人信箱
#define XT_NEW_QU_ZZC			(unsigned short)0x060B		//查询总资产，包括所有股票和资金
#define XT_NEW_QU_XGPH			(unsigned short)0x060C		//查询新股的配号
#define XT_NEW_QU_YHLS			(unsigned short)0x060D		//查询银行流水帐
#define XT_NEW_QU_GPLS			(unsigned short)0x060E		//查询股票历史数据收盘价格
#define XT_NEW_QU_ZZBF			(unsigned short)0x060F		//查询主站并发		
#define XT_NEW_QU_SJTJ			(unsigned short)0x0610		//监控的时间统计请求	

#define XT_NEW_QU_MUTI_ZIJIN	(unsigned short)0x0622		//查询多币种资金
#define XT_NEW_QU_MUTI_GP	    (unsigned short)0x0623		//查询多币种股票
#define XT_NEW_QU_DB			(unsigned short)0x0624		

//开放基金查询
#define	XT_NEW_QU_JJ			(unsigned short)0x0611		//查询基金余额
#define	XT_NEW_QU_JJWT			(unsigned short)0x0612		//查询基金委托
#define	XT_NEW_QU_JJCJ			(unsigned short)0x0613		//查询基金成交
#define	XT_NEW_QU_JJGG			(unsigned short)0x0614		//查询基金公告信息
#define	XT_NEW_QU_JJINFO		(unsigned short)0x0615		//查询基金信息

//外汇查询
#define XT_WH_NEWQU_WH			(unsigned short)0x0631		//查询外汇帐户余额
#define XT_WH_NEWQU_GD			(unsigned short)0x0632		//查询挂单
#define XT_WH_NEWQU_CJ			(unsigned short)0x0633		//查询成交(包括历史成交)
#define XT_WH_NEWQU_SSHQ		(unsigned short)0x0634		//查询实时行情
#define XT_WH_NEWQU_RMBGP		(unsigned short)0x0635		//查询人民币挂牌
#define XT_WH_NEWQU_LVHQ		(unsigned short)0x0636		//查询利率行情
#define XT_WH_NEWQU_YHHQ		(unsigned short)0x0637		//查询用户行情


#define XT_RAW_DATA				(unsigned short)0x0700		//无格式数据

#define XT_STAT_DATA			(unsigned short)0x0710		//统计委托情况
#define XT_STAT_DETAIL			(unsigned short)0x0711		//统计明细委托情况
#define XT_REMOTE_SETUP			(unsigned short)0x0712		//远程配置
#define XT_STAT_CURRENCY		(unsigned short)0x0713		//按币种统计

#define XT_LONG_DATA			(unsigned short)0x0714		//发送带附加数据的请求包

#define XT_JIJIN			(unsigned short)0x0800		//开放基金查询

//#define XT_JIJIN_INFO		(unsigned short)0x0801		//查询基金信息
#define XT_JIJIN_RENGOU		(unsigned short)0x0802		//基金认购
#define XT_JIJIN_SHENGOU	(unsigned short)0x0803		//基金申购
#define XT_JIJIN_SHUHUI		(unsigned short)0x0804		//基金赎回
#define XT_JIJIN_CHEXIAO	(unsigned short)0x0805		//撤销委托
#define XT_JIJIN_TRANS		(unsigned short)0x0806		//基金转换
#define XT_JIJIN_INVEST		(unsigned short)0x0807		//甚至再投资

//有关机构版客户端需要用的请求
#define	XT_JIGOU			(unsigned short)0x0900		//机构版请求标识
#define XT_JIGOU_GETFL		(unsigned short)0x0901		//操作员请求用户文件
#define XT_JIGOU_RUNSQL		(unsigned short)0x0902		//运行SQL命令 

//由主站执行的主站数据库应用请求
#define XT_HXDB				(unsigned short)0x0A00		//新版主站自带数据库上的应用请求
#define XT_HXDB_MAIRU		(unsigned short)0x0A01		//由委托主站记忆并且发起的买入，详细类别在CXiaDanRequest2::m_cExtend：'2'代表多日委托，'3'代表止损委托，'4'代表止赢委托。其余同普通委托
#define XT_HXDB_MAICHU		(unsigned short)0x0A02		//由委托主站记忆并且发起的卖出，详细类别同上
#define XT_HXDB_CHEXIAO		(unsigned short)0x0A03		//由委托主站记忆并且发起的撤销，详细类别同上
#define XT_HXDB_SQGD		(unsigned short)0x0A04		//申请股东
#define XT_HXDB_QXSQGD		(unsigned short)0x0A05		//取消申请股东
#define XT_HXDB_SQZJ		(unsigned short)0x0A06		//申请资金
#define XT_HXDB_QXSQZJ		(unsigned short)0x0A07		//取消申请资金


#define XT_HXDB_QU_DUORIWT	(unsigned short)0x0A21		//查询多日委托
#define XT_HXDB_QU_ZSZYWT	(unsigned short)0x0A22		//查询止损止赢委托
#define XT_HXDB_QU_KSQGD	(unsigned short)0x0A23		//查询可申请股东
#define XT_HXDB_QU_SQGDLS	(unsigned short)0x0A24		//查询申请股东历史
#define XT_HXDB_QU_SQZJ		(unsigned short)0x0A25		//查询申请资金


//返回值
#define XD_ERROR_INVALID			-1	//m_szReturnText中返回错误信息
#define XD_ERROR_RECONNECT			-2	//m_szReturnText中返回错误信息

#define XD_ERR_AUTO_REG_URL			0x7001	//m_szReturnText中返回自动注册的URL
#define XD_ERR_UPGRADE_INFO			0x7002	//m_szReturnText中返回自动升级的信息
#define XD_ERR_SELECT_DPT			0x7003	//需要选择营业部id

#define XD_SECCESS_ALL				3	//股东校验合法
                                        //m_szReturnText中返回合法的交易所

//扩展请求类型(m_cExtend)
#define XT_EX_MRJG			'1'		//修改成本价
#define XT_EX_PLCB			'2'		//批量撤买
#define XT_EX_PLCS			'3'		//批量撤卖
#define XT_EX_QUERY         '4'     //查询扩展请求类型
#define XT_EX_QUSTOCKINFO   'Q'     //查询股票信息

#define XDCOMM_FLAG0 ((unsigned short)0xffff)
#define XDCOMM_FLAG1 ((unsigned short)0xfffe)
#define XDCOMM_FLAG2 ((unsigned short)0xfffd)
#define XDCOMM_FLAG3 ((unsigned short)0xfffc)

#define XDCOMM_FLAG ((unsigned short)0xfffe)

#define WM_CHECKACCOUNT	WM_USER	+ 221
#define WM_SHOWSTOCK	WM_USER	+ 222
#define WM_CHECKACCOUNT2 WM_USER	+ 223

#pragma pack() 
/////////////////////////////////////////////////////////////////////////////
#endif
