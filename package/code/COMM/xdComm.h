#ifndef INC_XDCOMM_H
#define INC_XDCOMM_H

#pragma pack(1)

//请求ID定义规则补充说明
//ID共16位，
//最高4位代表数据包的类型
//次4位代表一个请求大类
//最后8位代表每个请求大类中具体请求分类
#define XT_REPLY			(unsigned short)0x8000		//应答
#define XT_PLAINTEXT		(unsigned short)0x4000		//明文
#define XT_ZIP				(unsigned short)0x2000		//压缩数据包
#define	XT_ZLIB_PACK	    (unsigned short)0x1000		//ZLIB压缩数据包

#define XT_CHECK_ACCOUNT	(unsigned short)0x1000		//校验股东

#define XT_WEITUO			(unsigned short)0x0100		//买卖委托

#define XT_CHG_PWD			(unsigned short)0x0001		//改变密码
#define XT_MAIRU			(unsigned short)0x0002		//买入
#define XT_MAICHU			(unsigned short)0x0003		//卖出
#define XT_CHEXIAO			(unsigned short)0x0004		//撤消

#define XT_WEITUO_MAIRU		(unsigned short)(XT_WEITUO | XT_MAIRU)	//委托买入
#define XT_WEITUO_MAICHU	(unsigned short)(XT_WEITUO | XT_MAICHU)	//委托卖出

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
#define XT_CHG_TONGXUN		(unsigned short)0x000F		//修改通讯密码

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
#define XT_SYS_INFO			(unsigned short)0x0027		//提示用户
#define XT_SYS_KILL			(unsigned short)0x0028		//被断开
#define XT_SYS_AUTOREG		(unsigned short)0x0029      //自动注册
#define XT_SYS_WTPORT		(unsigned short)0x0030		//传输委托主站的监听端口号
//m_nWeiTuoAmount 中为端口号
//
#define XT_SYS_GET_VALUE	(unsigned short)0x0031		//从主站取特定数据
//类型由m_cExtend指定
		#define  GV_MSGCODE  0x01						//取资金帐号的QQ号码 m_szAccount放帐号

#define XT_SYS_GET_HTML_FILE		(unsigned short)0x0032	// 下载Ajax资源包
#define XT_SYS_GET_HTML_FILE_RAW	(unsigned short)0x0033	// 明文下载Ajax资源包


#define XT_WEITUO_ZHUANGU	(unsigned short)0x0201		//委托转股
#define XT_WEITUO_HUISHOU	(unsigned short)0x0202		//委托回售

#define XT_EXTEND			(unsigned short)0x0203		//扩展请求，请求类型填入m_cExtend域。
														//具体分类参见‘接口文档’。

#define XT_QU_STOCKINFO		(unsigned short)0x0401		//股票实时行情
#define XT_QU_STOCKINFO2	(unsigned short)0x0402		//股票其他数据，如涨跌停板等
#define XT_QU_STOCK_QUICK	(unsigned short)0x0405		//股票实时行情(个人理财用，不校验用户)


#define XT_QU_YHZJ			(unsigned short)0x0403		//查询银行资金余额
#define XT_CHG_YHMM			(unsigned short)0x0404		//修改银行转帐密码

#define XT_QU_KWTSL			(unsigned short)0x0406		//查询可买、可卖数量(查询可委托数量)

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

//开放基金查询
#define	XT_NEW_QU_JJ			(unsigned short)0x0611		//查询基金余额
#define	XT_NEW_QU_JJWT			(unsigned short)0x0612		//查询基金委托
#define	XT_NEW_QU_JJCJ			(unsigned short)0x0613		//查询基金成交
#define	XT_NEW_QU_JJGG			(unsigned short)0x0614		//查询基金公告信息
#define	XT_NEW_QU_JJINFO		(unsigned short)0x0615		//查询基金信息
#define	XT_NEW_QU_FH			(unsigned short)0x0616		//查询基金分红
#define	XT_NEW_QU_JJGS			(unsigned short)0x0617		//查询未开户的基金公司
#define XT_NEW_QU_JJDTXX		(unsigned short)0x0618		//查询基金定投信息
#define XT_NEW_QU_JJWDQHG		(unsigned short)0x0619

#define XT_NEW_QU_MUTI_ZIJIN	(unsigned short)0x0622		//查询多币种资金
#define XT_NEW_QU_MUTI_GP	    (unsigned short)0x0623		//查询多币种股票
#define XT_NEW_QU_DB			(unsigned short)0x0624		

#define XT_NEW_QU_GZBZQ			(unsigned short)0x0625		//查询国债标准券	
#define	XT_NEW_QU_ZJCJ			(unsigned short)0x0626		//查询最近成交记录
#define XT_NEW_QU_GDDL			(unsigned short)0x0627		//查询挂单队列
#define XT_NEW_QU_ZTMX			(unsigned short)0x0628		//查询在途明细
#define XT_NEW_QU_ZQZYZKYE		(unsigned short)0x0629		//查询债券质押在库余额


#define XT_NEW_QU_YYSG_DM		(unsigned short)0x063f      //查询要约收购要约代码
#define XT_NEW_QU_YYSG_SGDM		(unsigned short)0x0640      //查询要约收购收购人代码
#define XT_NEW_QU_ZQ			(unsigned short)0x0641      //查询中签		
#define XT_NEW_QU_DL			(unsigned short)0x0642      //查询代理业务开通关闭情况
#define XT_NEW_QU_HZ			(unsigned short)0x0643      //查询合作配售，申购，回购功能	

#define XT_RAW_DATA				(unsigned short)0x0700		//无格式数据

#define XT_STAT_DATA			(unsigned short)0x0710		//统计委托情况
#define XT_STAT_DETAIL			(unsigned short)0x0711		//统计明细委托情况
#define XT_REMOTE_SETUP			(unsigned short)0x0712		//远程配置
#define XT_STAT_CURRENCY		(unsigned short)0x0713		//按币种统计

#define XT_LONG_DATA			(unsigned short)0x0714		//发送带附加数据的请求包

#define XT_MM_DATA				(unsigned short)0x0717		//处理管理客户端过来的数据包

#define XT_JIJIN			(unsigned short)0x0800		//开放基金查询

//#define XT_JIJIN_INFO		(unsigned short)0x0801		//查询基金信息
#define XT_JIJIN_RENGOU		(unsigned short)0x0802		//基金认购
#define XT_JIJIN_SHENGOU	(unsigned short)0x0803		//基金申购
#define XT_JIJIN_SHUHUI		(unsigned short)0x0804		//基金赎回
#define XT_JIJIN_CHEXIAO	(unsigned short)0x0805		//撤销委托
#define XT_JIJIN_TRANS		(unsigned short)0x0806		//基金转换
#define XT_JIJIN_INVEST		(unsigned short)0x0807		//甚至再投资


//0x09--  主站不做处理，直接到接口的请求
#define XT_DATA_TRANS		(unsigned short)0x0900		//中转请求
#define XT_DT_QU_HKXX	    (unsigned short)0x0901      //查询客户信息
#define XT_DT_CHG_HKXX	    (unsigned short)0x0902      //修改客户信息
#define XT_DT_QU_JJ_KHXX	(unsigned short)0x0903		//查询基金客户信息
#define XT_DT_CHG_JJ_KHXX	(unsigned short)0x0904		//修改基金客户信息
#define XT_DT_QU_YW			(unsigned short)0x0905		//查询业务代码
#define XT_DT_CHG_YW		(unsigned short)0x0906		//修改业务代码的申请状态
#define XT_DT_QU_JJ_TZFS	(unsigned short)0x0907		//查询基金投资方式
#define XT_DT_KFJJ			(unsigned short)0x0908		//开放基金的请求 具体的请求由CMD字段区分
#define XT_DT_ETF			(unsigned short)0x0909		// ETF 交易类请求
#define XT_DT_RZRQ			(unsigned short)0x090A		// 融资融券类请求

////修改-冯 银河-营业部公告 #2934# 2012/4/27 公告请求类型
#define XT_DT_INFO			(unsigned short)0x090B		// 公告请求

#define XT_DT_LHJY			(unsigned short)0x090C		// 量化交易类请求

#define XT_DT_HK_REQ		(unsigned short)0x090D		// 港股交易请求

#define XT_DT_ZDJY_REQ		(unsigned short)0x090E		// 自运营-自动交易请求

#define XT_DT_LOG_REQ		(unsigned short)0x090F		// 自运营-下单上传日志

#define XT_DT_UNSAFE_REQ	(unsigned short)0x091C		// 受限扩展请求类型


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
//#define XT_HXDB_QU_KSQGD	(unsigned short)0x0A23		//查询可申请股东
#define XT_HXDB_QU_SQGD		(unsigned short)0x0A24		//查询申请股东历史
#define XT_HXDB_QU_SQZJ		(unsigned short)0x0A25		//查询申请资金
#define XT_HXDB_QU_DETAIL	(unsigned short)0x0A30		//查询明细，子类别在查询起始日期，查询参数serial_no放在查询结束日期

#define XT_HXDB_HOST_QU_DUORIWT	(unsigned short)0x0A80	//查询主站查询今日需要的多日委托
#define XT_HXDB_HOST_QU_ZSZYWT	(unsigned short)0x0A81	//查询主站查询止损止盈委托
#define XT_HXDB_HOST_QU_TRAN	(unsigned short)0x0A82	//查询需要发送的请求
#define XT_HXDB_HOST_UPDATE_TRAN	(unsigned short)0x0A83	//修改请求状态
#define XT_HXDB_HOST_SMART_TRAN	(unsigned short)0x0A84	//根据止损止盈和行情产生今日的委托请求

// sz/2003/08/11短信定制请求
#define XT_HXDB_MESSAGE          (unsigned short)0x0AA0		 //短信
#define XT_HXDB_MG_CON			 (unsigned short)0x0AA1		 //短信定制
#define XT_HXDB_MG_QUERRY        (unsigned short)0x0AA2      //短信定制内容查询
#define XT_HXDB_MG_CANCEL        (unsigned short)0x0AA3      //取消短信定制
#define XT_HXDB_MG_REGEDIT       (unsigned short)0x0AA4      //手机注册
#define XT_HDDB_MG_CHECK_REG     (unsigned short)0x0AA5      //查询手机注册
#define XT_HDDB_MG_CANCEL_REG     (unsigned short)0x0AA6     //注销手机注册
#define XT_HDDB_MG_MODIFY_REG     (unsigned short)0x0AA7     //修改注册信息
#define XT_HXDB_MG_HQ_QUERRY     (unsigned short)0x0AA8      //查询行情定制


#define XT_HDDB_MG_RETURN_REG     (unsigned short)0x0AB0      //手机发送注册码后的确认（中间件用）
#define XT_HDDB_MG_SCAN_CJHB	  (unsigned short)0x0AB1      //扫描数据库成交回报（中间件用）
#define XT_HDDB_MG_SCAN_PHSJCJ	  (unsigned short)0x0AB2      //盘后数据采集（中间件用）
#define XT_HDDB_MG_SCAN_QP		  (unsigned short)0x0AB3      //清盘（中间件用）
#define XT_HDDB_MG_SCAN_CJHBHZ    (unsigned short)0x0AB4      //盘后成交回报（中间件用）
#define XT_HDDB_MG_SCAN_HQDZ    (unsigned short)0x0AB5        //扫描行情定制（中间件用）

#define XT_HDDB_MG_SCAN_TASK	(unsigned short)0x0AC0		// 短信扫描任务
#define XT_HDDB_MG_LOG			(unsigned short)0x0AC1		// 记录短信日志
 
#define XT_HXDB_END			(unsigned short)0x0AFF

#define XT_SERVER_REQ		(unsigned short)0x0B00			//主站扩展请求

// 要约收购合作配售申购晖够
#define XT_YY				(unsigned short)0x0C00		//要约收购等
#define XT_YY_MAIRU			(unsigned short)0x0C01		//要约收购
#define XT_YY_MAICHU		(unsigned short)0x0C02		//解除要约

#define XT_KAIHU_REQ		(unsigned short)0x0D00		// 用户绑定相关请求
#define XT_VERIFY_REQ		(unsigned short)0x0E02		// （统一）认证类请求


//返回值
#define XD_SECCESS					0
#define XD_ERROR_INVALID			-1	//m_szReturnText中返回错误信息
#define XD_ERROR_RECONNECT			-2	//m_szReturnText中返回错误信息

#define XD_ERR_AUTO_REG_URL			0x7001	//m_szReturnText中返回自动注册的URL
#define XD_ERR_UPGRADE_INFO			0x7002	//m_szReturnText中返回自动升级的信息
#define XD_ERR_SELECT_DPT			0x7003	//需要选择营业部id
#define XD_ERR_HEXIN_AUTO_REG		0x7004	//需要使用hexin加密自动开户
#define XD_ERR_FORCE_UPGRADE		0x7005	//强制客户端升级
#define XD_ERR_NOBIND				0x7006  //指明用户不在绑定的电脑上使用而返回的错误

#define XD_SECCESS_ALL				3	//股东校验合法
                                        //m_szReturnText中返回合法的交易所

//扩展请求类型(m_cExtend)
#define XT_EX_MRJG			'1'		//修改成本价
#define XT_EX_PLCB			'2'		//批量撤买
#define XT_EX_PLCS			'3'		//批量撤卖
#define XT_EX_QUERY         '4'     //查询扩展请求类型
#define XT_EX_JJKH			'd'		//基金开户
#define XT_EX_QUSTOCKINFO   'Q'     //查询股票信息

#define XDCOMM_FLAG0 ((unsigned short)0xffff)
#define XDCOMM_FLAG1 ((unsigned short)0xfffe)
#define XDCOMM_FLAG2 ((unsigned short)0xfffd)
#define XDCOMM_FLAG3 ((unsigned short)0xfffc)
#define XDCOMM_FLAG5 ((unsigned short)0xfffb)
#define XDCOMM_FLAG4 ((unsigned short)0xfffa)


// 是否是主站发出交易数据包，不是从客户端发出的数据包
#define IsHostPacket(a)  (a == XDCOMM_FLAG4)

#define XDCOMM_FLAG ((unsigned short)0xfffe)

#define WM_CHECKACCOUNT	WM_USER	+ 221
#define WM_SHOWSTOCK	WM_USER	+ 222
#define WM_CHECKACCOUNT2 WM_USER	+ 223

//不加密的委托请求
struct COldXiaDanRequest
{
	unsigned short	m_nFlag;
	unsigned short	m_nType;
	long			m_nId;
	
	char			m_szAccount[16];		//登录帐户，不变
	char			m_szPwd[16];			//柜台密码或通讯密码
											//银行转帐：密码 + 银行帐户16位以后
	char			m_szNewPwd[16];			//撤单：股东帐户
											//查询：[起始日期(long)][终止日期(long)]
											//修改密码：新密码
											//请求ID，对多请求有效，如批量下单、撤单等。
											//银行转帐：银行帐户前16位
	char			m_szZJZH[16];
	char			m_szSHZH[16];
	char			m_szSZZH[16];
	char			m_szJJZH[16];
	char			m_szGDXM[11];

	char m_cSetCode;
	char m_szStockCode[7];
	float m_fWeiTuoPrice;
	long m_nWeiTuoAmount;				//查询：起始页码
	char m_szHeTongBianHao[16];			//买卖：股东帐户
 	
 	COldXiaDanRequest()
	{
		memset(this,'\0',sizeof(COldXiaDanRequest));
		m_nFlag = XDCOMM_FLAG0;
		m_nType = 0;
	}
};

//身份认证
//应答数据中的可选数据
#define XO_MASK				0x00FF
#define XO_MULITACCOUNT		0x0001			//此用户下有多个股东
#define XO_NEEDCHG_JYPWD	0x0002			//用户必须修改交易密码，才能做其他操作
#define XO_NEEDCHG_TXPWD	0x0004			//用户必须修改通讯密码，才能做其他操作
#define XO_NEED_UPGRADE     0x0008          //用户需要升级客户端程序
#define XO_SUPPORT_YZT      0x0010          //该帐号支持银证通方式
#define XO_PASSPORT         0x0020          //服务器支持passport
#define XO_SUPPORT_YZZH     0x0040          //该帐号支持银证转帐
#define XO_SUPPORT_KFJJ     0x0080          //该帐号支持开发基金
#define XO_SUPPORT_HZYW     0x0100          //该帐号支持合作业务
#define XO_SUPPORT_SHORT_MESSAGE     0x0200          //该帐号支持短消息

//__Add_by_lirenbo_SEC_VER_<[34535]>[广发证券-PC需求]委托主站增加URL升级方式且要区分合一版或独立委托版进行自动升级_BEGIN  [2016-3-10 10:20]
#define XO_SUPPORT_URL      0x0400          //升级方式采用URL升级
//__Add_by_lirenbo_SEC_VER_<[34535]>END

struct Passport
{
    short m_nSize;            //整个通行证的长度
    char  m_cType;             //认证分类
    short m_nSignLength;      //数字签名的长度
    char  m_cData[1];          //数据，前面是数字签名，后面是文本数据
};

struct MenuList
{
	char  m_szFlag[2];			//有菜单权限的标志
	unsigned long  m_list1;		//第一组菜单
	unsigned long  m_list2;		//第二组菜单
	unsigned long  m_list3;		//第三组菜单
	unsigned long  m_list4;		//第四组菜单
	unsigned long  m_list5;		//第五组菜单
	unsigned long  m_list6;		//第六组菜单
	unsigned long  m_list7;		//第七组菜单
	unsigned long  m_list8;		//第八组菜单
	unsigned long  m_list9;		//第九组菜单
};

struct CXiadanOtherData
{
	union
	{	
		char		m_szSetName[41];	//交易所信息
		MenuList	m_MenuList;			//菜单功能控制
	};
	char	m_szVerInfo[10];	//主站程序版本信息
	char	m_szYybName[17];	//营业部名称
	long	m_lOptions;			//某些选项
	double	m_fKYYE;			//可用资金余额
};

//查询股票
struct CXiadanStockData
{
	char	m_cSumFareRate;		//交易费用成交金额比例，单位：1/10000
	char	m_cAmountFareRate;	//交易费用成交数量比例，单位：1000 股
	char	m_cMinFare;			//交易费用最低费用，单位：元
	long	m_lCanbuy;			//可买量(单位:股)
	float	m_fLimit;			//涨跌停板限制
	char	m_szStockPYJC[5];	//拼音简称
	char	m_cCodeType;		//证券类型
	char	m_szStockCode[7];	//证券代码
	double	m_fPrevClose;		//前收盘
	double	m_fOpen;			//今开盘
	//20071114 wj 解决以前昨收被占用的问题
	union
	{
		struct
		{
			double	m_fMaxPrice;		//最高价
			double	m_fMinPrice;		//最低价
			long	m_lTotal;			//成交量(单位:股)
			double	m_fMoney;			//成交金额(单位:元)
		};
		struct 
		{
			char    m_cNewFlag;			//使用新结构的标志位‘N'，有此标志，下面的数据才有效
			char	m_szUnit[7];		//显示单位，空仍按原来的处理
			float   m_fOriPreClose;		//原始的昨收，m_fPrevClose可能由于计算权证涨跌停的时候做修改了
			double  m_fZtPrice;			//涨停价格，小于等于0时无效
			double  m_fDtPrice;			//跌停价格，小于等于0时无效
		};
	};
		
	long	m_lOptions;			//某些选项
	union
	{
		double	m_fKYYE;			//可用资金余额，没有使用的项目 
		struct 
		{
			long	m_lHQTime;		//当前行情时间
			long	m_lSvrTime;		//服务器当前时间
		};
	};
};

//应答数据中的可选数据
#define XS_MASK_SHOW		0x0F00		//表示买卖盘行情显示‘手’还是‘股’
										//数值代表10的(n-1)次幂
										//0：老版本 / 100，即显示‘手’
										//1：/ 1，即显示‘股’
										//2：/ 10，显示‘手’
										//3：/ 100，显示‘手’
#define XS_MASK_VALVOL		0xF000		//表示可买数量显示‘手’还是‘股’
										//表示方法同上，不同的是
										//0：老版本 / 10，即显示‘手’

#define XS_MASK_QU_BUYVOL	0x0001		// 是否查询可买数量
#define XS_MASK_QU_SELLVOL	0x0002		// 是否查询可卖数量
#define XS_MASK_QU_WTSL		0x0004		// 委托数量是后台查询的


//查询总资产，包括所有股票和资金
struct CXiadanMoneyData
{
	char	m_szReserved[19];		//保留		
	
	char	m_cExtend;			// 1
	char	m_cSetCode;			// 1 +  1 = 2
	char	m_szReserved2[7];	// 7 +  2 = 9   保留			
	double	m_fZZC;				// 8 +  9 = 17	总资产
	double	m_fZJYE;			// 8 + 17 = 25	资金余额
	double	m_fDJYE;			// 8 + 25 = 33	冻结金额		
	double	m_fCQYE;			// 8 + 33 = 41	可取金额
	double	m_fSJYE;			// 8 + 41 = 49	实际金额
//
	long	m_lOptions;			// 4 + 49 = 53  某些选项
	double	m_fKYYE;			// 8 + 53 = 61  可用资金余额
};

//应答数据中的可选数据
#define XM_MASK				0xFF0000		//

#define XM_RMB				0x000000		//人民币
#define XM_DOLLAR			0x010000		//美圆
#define XM_HONGKONG			0x020000		//港币


//其他请求
struct CXiadanUsefulData
{
	char	m_szReserved[19];		//保留		
//请求包中的部分重要数据
	char	m_cExtend;				//1
	char	m_cSetCode;				//1  +  1 = 2
	char	m_szStockCode[7];		// 7 +  2 = 9
	float	m_fWeiTuoPrice;			// 4 +  9 = 13
	long	m_nWeiTuoAmount;		// 4 + 13 = 17		
	char	m_szHeTongBianHao[16];	//16 + 17 = 33 	
	char	m_szNewPwd[16];			//16 + 33 = 49
//
	long	m_lOptions;				// 4 + 49 = 53  某些选项
	double	m_fKYYE;				// 8 + 53 = 61  可用资金余额
//	char    m_szReserved2[17];
};

//原始应答数据
struct CXiadanInfoData
{
	char	m_szZqdm[6];			//6
	char	m_szWtjg[14];			//6 + 14 = 20
	char	m_szWtsl[14];			//20 + 14 = 34
	char	m_szHtbh[14];			//34 + 14 = 48
	char	m_szPriExp[14];			//48 + 14 = 62
	char	m_szExtend[18];			//62 + 18 = 80
};
//应答数据头
struct COldXiaDanReply
{
	unsigned short	m_nFlag;
	unsigned short	m_nType;
	long			m_nId;

	short			m_nReturnCode;
	union
	{
		char		m_szReturnText[80]; //返回信息
		CXiadanOtherData	m_xoData;
	};

	char			m_szAccount[16];
	char			m_szZJZH[16];
	char			m_szSHZH[16];
	char			m_szSZZH[16];
	char			m_szJJZH[16];
	char			m_szGDXM[11];

	COldXiaDanReply()
	{
		memset(this,'\0',sizeof(COldXiaDanReply));
		m_nFlag = XDCOMM_FLAG0;
		m_nType = 0x8000;
	}
};

struct CXiaDanRequest
{
	unsigned short	m_nFlag;
	long			m_nId;
	unsigned short	m_nType;
	unsigned char 	m_szMac[8];
	long			m_lTime;
	long 			m_lSequence;
	
	char			m_szAccount[16];
	char			m_szPwd[16];
	char			m_szNewPwd[16];

	char			m_szZJZH[16];
	char			m_szSHZH[16];
	char			m_szSZZH[16];                          
	char			m_szJJZH[14];
	char			m_cAccountType;			//登录时，用户选择的帐户类型。
	char			m_nUserID;				//用户ID，柜台用于区分用户。
	char			m_szGDXM[11];

	char m_cSetCode;
	char m_szStockCode[7];
	float m_fWeiTuoPrice;
	long m_nWeiTuoAmount;
	char m_szHeTongBianHao[16];
 	
 	CXiaDanRequest()
	{
		memset(this,'\0',sizeof(CXiaDanRequest));
		m_nFlag = XDCOMM_FLAG1;
		m_nType = 0;
	}
};

struct CXiaDanRequest2
{
	unsigned short	m_nFlag;
	long			m_nId;
	unsigned short	m_nType;
	unsigned char 	m_szMac[128];
	long			m_lTime;
	long 			m_lSequence;
	
	char			m_szAccount[16];		//登录帐户，不变
	char			m_szPwd[16];			//柜台密码或通讯密码
	union
	{
		char			m_szNewPwd[16];			//撤单：股东帐户
												//查询：[起始日期(long)][终止日期(long)]
												//修改密码：新密码
												//请求ID，对多请求有效，如批量下单、撤单等。
												//银行转帐：银行帐户(BCD,每两个数字占一个字节)
												//银证通买卖：存折密码
												//自动交易查询：[起始日期(long)][终止日期(long)]
												//自动交易委托：0-3交易类型 4-7截止日期 8-11止损价格 12-15止赢价格 （多日委托和止损止赢委托）
		char			m_szUpgradeFile[16];	//升级：升级的文件名
	};
	char			m_szZJZH[16];
	char			m_szSHZH[16];           // 如果登录帐户长度超过14位，存放在m_szAccount[0..15]
	                                        // 和m_szSHZH[0..9],m_szSZZH[0..9]中。登录帐号的前两位存放标志YZ
                                            // 如果登录时需要传营业部编号，存放在m_szSHZH[11..15]+m_szSZZH[11..15]
	char			m_szSZZH[16];           // 其中m_szSHZH[11..12]存放标志DP.
	//char			m_szJJZH[14];
	_int64			m_nIDCard;				//用户的身份证号码
											//15位、18位、
											//19位，最后两位是00：身份证最后一位是X
	char			m_cExtend;				//扩展请求类型
	                                        //如果是买入，卖出，撤单请求，并且m_cEXtend='A'，表示需要请求包以后有补充包
	char			m_cDeliver;				//转发标志='Z': 此数据包经过转发，并且通过认证
	long			m_lLoginIP;				//用户登录的原始IP地址
	char			m_cAccountType;			//登录时，用户选择的帐户类型。
	char			m_nUserID;				//用户ID，柜台用于区分用户。
	union
	{
		char			m_szGDXM[11];			//银行转帐：转帐密码
		char			m_szVerInfo[11];		//登录：本程序的版本号
	};

	char m_cSetCode;
	union
	{
		char m_szStockCode[7];					//银行转帐：银行代码
		struct
		{
			long m_lClass;							//用户登录时的等级
			unsigned char m_nDynpwndType;			//动态口令类型，为了多种动态口令同时使用
		};
	};

	float m_fWeiTuoPrice;					//银行转帐：转帐金额(double)
	union
	{
		long	m_nWeiTuoAmount;			//查询：起始页码
											// 发第一个包时，这个字段有特殊意义
											// 最高位为1，表示使用新数据格式标志，即0x80000000
											// 低4位表示数据包格式，如 XT_ZIP
											// 第5位－第12位，表示语言版本

		long	m_lUpgradeFileOffset;		//升级：文件的偏移	
	};
	union
	{
		char m_szHeTongBianHao[16];			//买卖、查询：股东帐户
											//银行转帐：身份证号码 资金流水号(char[4] _int64 long)
											//char = "YYY:" _int64 = 身份证号码 long = 资金流水号
		char m_szUpgradeVer[16];			//升级：文件版本号
	};
	
 	CXiaDanRequest2()
	{
		Empty();
	}

	void Empty()
	{
		memset(this,'\0',sizeof(CXiaDanRequest2));
		m_nFlag = XDCOMM_FLAG2;
		m_nType = 0;
	}
};

struct CXiaDanRequest3		//新的通讯包，主要是给CXiaDanRequest2加壳
{
	unsigned short	m_nFlag;
	long			m_nId;
	unsigned short	m_nType;	//0xFFFF表示新的数据包
	
	unsigned short	m_nOption;	//
	unsigned short  m_nHeadLen;	//包头长度
	unsigned short  m_nZipedLen;//压缩之后的长度
	unsigned short	m_nAllLen;	//压缩数据部分的原始长度
	char			m_szData[1];
	CXiaDanRequest3()
	{
		memset(this,'\0',sizeof(CXiaDanRequest3));
		m_nFlag = XDCOMM_FLAG2;
		m_nType = 0xFFFF;

		m_nHeadLen = sizeof(CXiaDanRequest3) - 1;
	}
};


struct CMMRequest
{
	union
	{
		char m_szReserverd[8];	//保持和CXiaDanRequest2开始部分的兼容
		struct {
			unsigned short	m_nFlag;
			long			m_nId;
			unsigned short	m_nType;
		};
	};
	char   m_nDest[16];		//目的地址
	char   m_nPassed[16];		//经过的路径
	int    m_cbData;		//数据长度
	char   m_szData[1];		//CHexinPacket数据
	CMMRequest()
	{
		m_nFlag = XDCOMM_FLAG2;
		m_nId   = 0;
		m_nType = XT_MM_DATA;
		memset(m_nDest, 0, sizeof(m_nDest));
		memset(m_nPassed, 0, sizeof(m_nPassed));
	}
};

// 2002/4/18 wangchen 请求的补充结构，目前在买入卖出撤单时增加一个签名。
//                    如果买入卖出撤单请求中的m_cEXtend='A'，使用下面的请求包结构
struct CXiaDanRequestExtra
{
	struct CXiaDanRequest2  m_XiaDanRequest;
	int    m_nAppendixSize;
	char   m_szAppendix[1];
};

//用户端在委托主站的请求日志
struct RequestTrace
{
	char	m_szFlag[4];
	long	m_lSize;				//本结构的长度加 CXiaDanRequest2 的长度 或 WEB 委托的长度
	char	m_szType[4];			// WEB 或 EXE
	char	m_szAccount[16];
	char	m_szPasswordPrompt[16];	//密码提示
	char	m_szIP[16];
	char	m_szError[32];
	long	m_lCurtime;
	long	m_lStartTime;
	char	m_szDigest[16];			//未加密前，请求包的摘要，用于判断解密的正确与否。
	RequestTrace()
	{
		memset(this, 0, sizeof(RequestTrace));
		memset(m_szFlag, '@', sizeof(m_szFlag));
	}
};

typedef struct __RequestTraceList
{
	RequestTrace data;
	int         data2length;
	char*       data2;
	struct __RequestTraceList *Next;
}RequestTraceList;

//用户端返回产生的DES密钥
struct CXDDesKeyRequest
{
	CXiaDanRequest2	m_hd;
	unsigned short m_nKeySize;
	unsigned char m_szDesKey[128];
};

//应答数据头
struct CXiaDanReply
{
	unsigned short	m_nFlag;
	long			m_nId;
	unsigned short	m_nType;
	unsigned char 	m_szMac[8];
	long			m_lTime;
	long 			m_lSequence;

	short			m_nReturnCode;
	union
	{
		char				m_szReturnText[80]; //返回信息
		CXiadanOtherData	m_xoData;
		CXiadanStockData	m_xsData;
		CXiadanUsefulData	m_xuData;
		CXiadanMoneyData	m_xmData;
		CXiadanInfoData		m_xiData;			//InfoExch记录中的数据
	};

	char			m_szAccount[16];
	char			m_szZJZH[16];
	char			m_szSHZH[16];
	char			m_szSZZH[16];
	char			m_szJJZH[14];
	short			m_nUserID;				//用户ID，柜台用于区分用户。
	char			m_szGDXM[11];

	CXiaDanReply()
	{
		memset(this,'\0',sizeof(CXiaDanReply));
		m_nFlag = XDCOMM_FLAG;
		m_nType = 0x8000;
	}
};

struct CXiaDanReply2
{
	unsigned short	m_nFlag;
	long			m_nId;
	unsigned short	m_nType;
	unsigned char 	m_szMac[128];
	long			m_lTime;
	long 			m_lSequence;

	short			m_nReturnCode;
	union
	{
		char				m_szReturnText[80]; //返回信息
		CXiadanOtherData	m_xoData;
		CXiadanStockData	m_xsData;
		CXiadanUsefulData	m_xuData;
		CXiadanMoneyData	m_xmData;
		CXiadanInfoData		m_xiData;			//InfoExch记录中的数据
	};

	char			m_szAccount[16];
	char			m_szZJZH[16];
	char			m_szSHZH[16];
	char			m_szSZZH[16];
	char			m_szJJZH[14];
	short			m_nUserID;				//用户ID，柜台用于区分用户。
	union
	{
		char			m_szGDXM[11];
		char			m_szVerInfo[11];	//客户登录：主站程序版本信息
	};

	CXiaDanReply2()
	{
		memset(this,'\0',sizeof(CXiaDanReply2));
		m_nFlag = XDCOMM_FLAG2;
		m_nType = 0x8000;
	}
};

//m_nOption值选择
//#define XT_REPLY			(unsigned short)0x8000		//应答
//#define XT_PLAINTEXT		(unsigned short)0x4000		//明文
//#define XT_ZIP			(unsigned short)0x2000		//压缩数据包
struct CXiaDanReply3		//新的通讯包，主要是给CXiaDanReply2加壳
{
	unsigned short	m_nFlag;
	long			m_nId;
	unsigned short	m_nType;	//0xFFFF表示新的数据包
	
	unsigned short	m_nOption;	//XT_ZIP,XT_PLAINTEXT
	char			m_szData[1];
	CXiaDanReply3()
	{
		memset(this,'\0',sizeof(CXiaDanReply3));
		m_nFlag = XDCOMM_FLAG2;
		m_nType = 0xFFFF;
	}
};

struct CXDKeyInfo
{
	CXiaDanReply	m_hd;
	unsigned short m_nKeySize;
	unsigned char m_szPrivKey[1440];
	unsigned char m_szPubKey[514];
	unsigned char m_szDesKey[128];
};

struct CXDKeyInfo2
{
	CXiaDanReply2	m_hd;
	unsigned short m_nKeySize;
	unsigned char m_szPrivKey[1440];
	unsigned char m_szPubKey[514];
	unsigned char m_szDesKey[128];
};

struct CXDKeyInfo3
{
	CXiaDanReply2	m_hd;
	char            m_szDesKeyData[8];
};


//校验股东、更改密码、撤单直接返回数据头
//买卖委托返回数据
struct CXDWeiTuoInfo
{
	CXiaDanReply	m_hd;
	char			m_szHTBH[16];	//合同编号
	char            m_szMesg[40];
};

struct CXDWeiTuoInfo2
{
	CXiaDanReply2	m_hd;
	char			m_szHTBH[16];	//合同编号
	char            m_szMesg[40];
};

//资金余额查询返回数据
struct CXDZiJinYuEInfo
{
	CXiaDanReply m_hd;
	double m_fZJYE;		//资金余额
	double m_fDJYE;		//冻结余额
	double	m_fCQYE;	//可取金额
	double	m_fSJYE;	//实际金额
 	double m_fKYYE;		//可用余额
};

//资金余额查询返回数据
struct CXDZiJinYuEInfo2
{
	CXiaDanReply2 m_hd;
	double m_fZJYE;		//资金余额
	double m_fDJYE;		//冻结余额
	double	m_fCQYE;	//可取金额
	double	m_fSJYE;	//实际金额
	double m_fKYYE;		//可用余额
};

//上版本资金余额查询返回数据
struct CXDOldZiJinYuEInfo
{
	CXiaDanReply m_hd;
	float m_fZJYE;		//资金余额
	float m_fDJYE;		//冻结余额
	float m_fCXYE;		//撤消余额
	float m_fHZYE;		//回转余额
 	float m_fKYYE;		//可用余额
};

//股票查询返回数据
struct CXDOneStockYuE
{
    char	m_szZQDM[7];		//证券代码
    char	m_szZQMC[11];		//证券名称
 
    long	m_nGPYE;			//证券余额
    long	m_nDJSL;			//冻结数量
	long	m_nHZSL;			//回转数量
	long	m_nCXSL;			//撤消数量
	long	m_nKYYE;			//可用余额
	float	m_fPJJG;			//平均价格
	char	m_szNote[20];		//注释 
};

struct CXDStockYuEInfo
{
	CXiaDanReply m_hd;
	short m_nStocks;
	CXDOneStockYuE m_YuEInfo[1];	
};

//委托查询返回数据
struct CXDOneWeiTuo
{
	char	m_szZQDM[7];		//证券代码
	char	m_szZQMC[11];		//证券名称
	char	m_szMM[5];			//买 卖
	long	m_nWTSL;			//委托数量
	long	m_nHZSL;			//回转数量
	float	m_fWTJG;			//委托价格
	float	m_fPJCJJG;			//平均成交价格
	char	m_szHTBH[16];		//合同编号
	char	m_szWTSJ[9];		//委托时间
	char	m_szWTRQ[9];		//委托日期
	char	m_szNote[20];		//注释 
};

struct CXDQuWeiTuoInfo
{
	CXiaDanReply m_hd;
	short m_nWeiTuo;
	CXDOneWeiTuo m_WTInfo[1];
};

//成交查询返回数据
struct CXDOneChengJiao
{
	char	m_szZQDM[7];		//证券代码
	char	m_szZQMC[11];		//证券名称
	char	m_szMM[5];			//买 卖
	long	m_nCJSL;			//成交数量
	float	m_fCJJG;			//成交价格
	char	m_szHTBH[16];		//合同编号
	char	m_szCJSJ[9];		//成交时间
	char	m_szCJRQ[9];		//成交日期
	char	m_szNote[20];		//注释
};

struct CXDChengJiaoInfo
{
	CXiaDanReply m_hd;
	short m_nChengJiao;
	CXDOneChengJiao m_CJInfo[1];
};

//股票明细查询返回数据
struct CXDOneStockMXi
{
	char	m_szZQDM[7];		//证券代码
	char	m_szZQMC[11];		//证券名称
 	long	m_lGPYE;			//股票余额
	float	m_fFSE;				//发生额
	float	m_fPJJG;			//平均价格
	char	m_szFSRQ[9];		//发生日期
 	char	m_szNote[20];		//注释
};

struct CXDStockMXiInfo
{
	CXiaDanReply m_hd;
	short m_nStockMXi;
	CXDOneStockMXi m_SMXiInfo[1];
};

//资金明细查询返回数据
struct CXDOneZiJinMXi
{
 	double	m_fZJYE;			//资金余额
 	double	m_fFSE;				//发生额
 	char	m_szFSRQ[9];		//发生日期
	char	m_szNote[20];		//注释
};
struct CXDZiJinMXiInfo
{
	CXiaDanReply m_hd;
	short m_nZiJinMXi;
	CXDOneZiJinMXi m_ZMXiInfo[1];
};

//上版本资金明细查询返回数据
struct CXDOldOneZiJinMXi
{
 	float	m_fZJYE;			//资金余额
 	float	m_fFSE;				//发生额
 	char	m_szFSRQ[9];		//发生日期
	char	m_szNote[20];		//注释
};

struct CXDOldZiJinMXiInfo
{
	CXiaDanReply m_hd;
	short m_nZiJinMXi;
	CXDOldOneZiJinMXi m_ZMXiInfo[1];
};

//新股买卖返回数据
struct CXDOneNewStock
{
 	char	m_szGDZH[16];	//股东帐户
 	char	m_szGDXM[16];	//股东姓名
 	long	m_lGPYE;        //股票余额
 	long	m_lMDSL;		//每单数量
	char	m_szNote[20];	//注释
};

struct CXDNewStockInfo
{
	CXiaDanReply	m_hd;
 	double			m_fKYYE;			//可用资金余额
	short			m_nNewStock;
	CXDOneNewStock	m_NewStockInfo[1];
};

//银行转帐: 银行信息
struct CXDOneBank
{
 	char	m_szBankCode[7];	//银行代码
	char	m_szBankName[21];	//银行名称
};

struct CXDBankInfo
{
	CXiaDanReply	m_hd;
	short			m_nBank;
	CXDOneBank		m_BankInfo[1];
};

struct CXDSendStockInfoOld			//股票行情
{
	CXiaDanReply2	m_hd;
	char			m_szStockName[9];		//股票名称
	double			m_fNewPrice;			//最新价
	double			m_fSH_Index_Price;		//上证价格
	double			m_fSH_Index_Money;		//上证成交金额
	long			m_fSH_Index_Volume;		//上证成交量
	double			m_fSZ_Index_Price;		//深证价格
	double			m_fSZ_Index_Money;		//深证成交金额
	long			m_fSZ_Index_Volume;		//深证成交量
	double			m_fPrice[6];			//买1-3价,卖1-3
	long			m_lCount[6];			//买量1-3,卖量1-3
	char            m_cIsPeishou;           //是否是配售股票0不是，1是
};

struct CXDSendStockInfo : public CXDSendStockInfoOld		//扩充买卖盘 
{
	double			m_fAddPrice[4];			//买4-5价,卖4-5
	long			m_lAddCount[4];			//买量4-5,卖量4-5
};

struct CXDSendNewStockInfo : public CXDSendStockInfo		//扩充买卖盘 
{
	short			m_nLen;			//后续数据长度
	char			m_szData[1];	//数据
};


struct CXDStockInfoOld			//股票行情
{
	CXiaDanReply	m_hd;
	char			m_szStockName[9];		//股票名称
	double			m_fNewPrice;			//最新价
	double			m_fSH_Index_Price;		//上证价格
	double			m_fSH_Index_Money;		//上证成交金额
	long			m_fSH_Index_Volume;		//上证成交量
	double			m_fSZ_Index_Price;		//深证价格
	double			m_fSZ_Index_Money;		//深证成交金额
	long			m_fSZ_Index_Volume;		//深证成交量
	double			m_fPrice[6];			//买1-3价,卖1-3
	long			m_lCount[6];			//买量1-3,卖量1-3
	char            m_cIsPeishou;           //是否是配售股票0不是，1是
	
	int      GetOldStockSize()
	{
		return (sizeof(CXiaDanReply) + sizeof(double)*11 + sizeof(long)*8 + sizeof(char)*2);
	}
};

struct CXDStockInfo : public CXDStockInfoOld		//扩充买卖盘 
{
	double			m_fAddPrice[4];			//买4-5价,卖4-5
	long			m_lAddCount[4];			//买量4-5,卖量4-5
};
		
struct CXDStockInfoNew : public CXDStockInfo
{
	short			m_nLen;			//后续数据长度
	char			m_szData[1];	//数据
};

struct CXDQueryInfo			//新版查询
{
	CXiaDanReply	m_hd;
	long			m_lSize;			//数据长度
	char			m_szBuffer[1];		//数据
};


struct CXDQueryInfo2			//新版查询
{
	CXiaDanReply2	m_hd;
	long			m_lSize;			//数据长度
	char			m_szBuffer[1];		//数据
};


struct CXDStatInfo						//委托统计信息
{
	long	m_lDate;					//日期 YYYYMMDD
	char	m_szDeptID[16];				//营业部ID
	char	m_szDeptName[32];			//营业部名称
	long	m_lRequest;					//当日请求次数
	long	m_lReqSuccess;				//当日请求成功次数
	long	m_lLogin;					//当日登录次数
	long	m_lLoginSuccess;			//当日登录成功次数
	long	m_lTrade;					//当日委托次数
	long	m_lTraSuccess;				//当日委托成功次数
	double	m_fTraMoney;				//当日委托总金额
	double	m_fBusMoney;				//当日成交总金额
	short	m_nOnline;					//在线人数
	short	m_nMaxOnline;				//最大在线
	short	m_nThread;					//并发请求数
	short	m_nMaxThread;				//最大并发请求数

	double m_fSHAMoney;
	double m_fSHBMoney;
	double m_fSZAMoney;
	double m_fSZBMoney;	
	double m_fSHGMoney;
	double m_fSZGMoney;
	double m_fSHJMoney;
	double m_fSZJMoney;
	CXDStatInfo()
	{
		memset(this, 0, sizeof(CXDStatInfo));
	}
};

struct CXDSendStatInfo
{
	CXiaDanReply	m_hd;
	CXDStatInfo		m_xdStat;
};

struct CXDSendStatInfo2
{
	CXiaDanReply2	m_hd;
	CXDStatInfo		m_xdStat;
};

//分币种统计请求应答结构
struct CXDSendEveryStatInfo2
{
	CXiaDanReply2	m_hd;
	int				m_nCount;
	CXDStatInfo		m_pxdStat[3];
	CXDSendEveryStatInfo2()
	{
//		memset(this, 0, sizeof(CXDSendEveryStatInfo2));
		memset(m_pxdStat, 0, 3*sizeof(CXDStatInfo));
		m_nCount = 3;
	}
};

struct CXDSendEveryStatInfo
{
	CXiaDanReply	m_hd;
	int				m_nCount;
	CXDStatInfo		m_pxdStat[3];
	CXDSendEveryStatInfo()
	{
//		memset(this, 0, sizeof(CXDSendEveryStatInfo2));
		memset(m_pxdStat, 0, 3*sizeof(CXDStatInfo));
		m_nCount = 3;
	}
};

struct CXDDetailStatInfo				//明细委托统计信息
{
	long	m_lMaa;					//记录的唯一标志
	long	m_lTime;				//请求发生的时间
	char	m_szDeptID[16];			//营业部ID
	char	m_szDeptName[32];		//营业部名称
	char	m_reqType;				//请求标志	
	char	m_ansType;				//应答标志
	char	m_szDlzh[16];			//登录帐户
	char	m_szZjzh[16];			//资金帐户
	char	m_szShzh[16];			//上海帐户
	char	m_szSzzh[16];			//深圳帐户
	char	m_szGdxm[16];			//股东姓名
	char	m_szZqdm[8];			//证券代码
	char	m_cSetcode;				//交易所代码
	char	m_cMmlb;				//买卖类别
	double	m_fWtjg;				//委托价格
	long	m_lWtsl;				//委托数量
	char	m_szHtbh[16];			//合同编号
	long	m_lCjsl;				//成交数量
	double	m_fCjje;				//成交金额
	char	m_szGdzh[16];			//股东帐户
	char	m_szDlip[16];			//登录IP
	char	m_szYhid[16];			//用户ID
	char	m_szCwxx[40];			//错误信息
	
	CXDDetailStatInfo()
	{
		memset(this, 0, sizeof(CXDDetailStatInfo));
	}
};

struct CXDSendDetailStatInfo
{
	CXiaDanReply		m_hd;
	short				m_nRecordLen;	//结构 CXDDetailStatInfo 的长度
	long				m_lSize;		//记录数
	CXDDetailStatInfo	m_xdStat[1];
};

struct CXDSendDetailStatInfo2
{
	CXiaDanReply2		m_hd;
	short				m_nRecordLen;	//结构 CXDDetailStatInfo 的长度
	long				m_lSize;		//记录数
	CXDDetailStatInfo	m_xdStat[1];
};

struct CXDSendLongData2
{
	CXiaDanReply2		m_hd;
	long				m_lSize;		
	char				m_szData[1];
};

struct CXDSendLongData
{
	CXiaDanReply		m_hd;
	long				m_lSize;		
	char				m_szData[1];
};

struct CXDUpgradeInfo2			//升级信息
{
	CXiaDanReply2	m_hd;
	long			m_lFileSize;		//文件总长
	long			m_lOffset;			//偏移
	long			m_lSize;			//数据长度
	char			m_szBuffer[1];		//数据
};

CString FixAccount(CXiaDanRequest2 *pRequestPacket);
CString FixAccount(CXiaDanReply2 *pReply);

// 个人理财增加的查询股票每日收盘价格
struct CXDStockDay
{
	long m_lDate;        // 日期
	long m_lPrice;       // 收盘价
};
struct ReqTimeLog
{
    char m_UserID[10];       //用户唯一ID;
	char m_Day[10];          //日期;
	char m_LoginTime[10];    //用户登陆时间;
	char m_LogoutTime[10];   //用户退出时间;
	char m_OnlineTime[10];   //用户在线时间;
	char f_sep[2];		     //记录之间的分隔符
	ReqTimeLog()
	{
		memset(this, 0x0, sizeof(ReqTimeLog));
		f_sep[0] = '\r';
		f_sep[1] = '\n';
	}
};
/////时间统计
struct Tongji
{
	char m_flag;             //         '1'是实时的时间/人数分布统计 
	                         //请求类型 '2'是在线时间长短/人数分布统计
	                         //         'E'是错误标记,错误信息放在m_strNum中
	char m_day[10];          //查询日期
	char m_startTime[10];    //统计起始日期
	char m_endTime[10];      //统计结束日期
	int  m_ntime;            //统计时间间隔（以分钟计算）
	int  m_nNum;             //记录条数
	char m_strNum[100];        //统计完后的在线人数，以;间隔，#结束 例：20;30;40;50;#
	long m_nstart;           //查询开始时间
    long m_nend;             //查询结束时间

	Tongji()
	{
      memset(this,0x0,sizeof(Tongji));
	}
};

#pragma pack()
#endif
