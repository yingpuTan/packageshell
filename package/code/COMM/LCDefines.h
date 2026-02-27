//个人理财数据定义文件
//文件名：LCDfines.h
//生成日期：2002.1.16 王建

#if !defined _INC_LCDEFINES_H
#define _INC_LCDEFINES_H
#pragma pack(1)

#define		LC_HQ_MSG		_T("Hexin_Finance")	//与行情客户端的消息连接


//理财数据的定义ID是一个DWORD型数据，前16位是用来标记ID的属性的，后16位是其ID
//前16属性的定义如下：(从高到低)
//  位		说明					具体值
//----------------------------------------------------------------------------------
//  1		系统ID					1-是 0－否
//  2-3		操作的资金流向			00－不影响  10－流入(资金增加)  01-流出(资金减少)
//
//
//

//标志定义
#define		LC_SYS_FLAG			0x40000000		//系统ID定义
#define		LC_INCOME_FLAG		0x20000000		//资金流向标志
#define		LC_PAY_FLAG			0x10000000		//资金流出标志

#define		LC_DATA_IMPORT		0x80000000		//从外部引入的数据
#define		LC_NONEED_CALC		0x40000000		//不需要重新计算的数据
//系统ID定义
#define		LC_SYSID_BEGIN		0			//系统ID定义开始

#define		LC_ZJZH_ID			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 1))	//资金帐户ID
#define		LC_ZJZH_NAME		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 2))	//资金帐户名称
#define		LC_MONEY_TYPE		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 3))	//币种
#define		LC_MONEY_BEGIN		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 4))	//起始资金
#define		LC_ACCOUNT_OTHER	(LC_SYS_FLAG|(LC_SYSID_BEGIN + 5))	//相关帐号
#define		LC_ACCOUNT_TYPE		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 6))	//帐号类型
#define		LC_RECORD_NUM		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 7))	//记录号
#define		LC_MARKET_ID		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 8))	//市场ID
#define		LC_MARKET_NAME		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 9))	//市场名称
#define		LC_KEYCODE			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 10))	//特征代码
#define		LC_MONEY_NAME		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 11))	//币种名称
#define		LC_NOTE				(LC_SYS_FLAG|(LC_SYSID_BEGIN + 12))	//备注
#define		LC_MARKET_OPTION	(LC_SYS_FLAG|(LC_SYSID_BEGIN + 13))	//市场参数
#define		LC_INVEST_TYPE		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 14))	//理财种类（包括股票，期货，储蓄，外汇等)

#define		LC_GP_ZQDM			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 41))	//证券代码
#define		LC_GP_ZQMC			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 42))	//证券名称	
#define		LC_GP_CJJG			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 43))	//成交价格	
#define		LC_GP_CJSL			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 44))	//成交数量	
#define		LC_GP_FY			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 45))	//费用
#define		LC_GP_YJ			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 46))	//佣金	
#define		LC_GP_CJRQ			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 47))	//成交日期
#define		LC_GP_SIGN			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 48))	//数据标志
#define		LC_GP_CCSL			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 49))	//持仓数量
#define		LC_GP_CCCB			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 50))	//持仓成本
#define		LC_GP_SZ			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 51))	//市值
#define		LC_GP_FDYK			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 52))	//浮动盈亏
#define		LC_GP_HFFDYK		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 53))	//含费浮动盈亏
#define		LC_GP_JJ			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 54))	//均价
#define		LC_GP_SPJ			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 55))	//收盘价
#define		LC_GP_BBJ			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 56))	//保本价
#define		LC_GP_SYL			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 57))	//浮动收益率
#define		LC_GP_DATE			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 58))	//股价刷新日期
#define		LC_GP_ZQPY			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 59))	//证券拼音简称
#define		LC_GP_SJYK			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 60))	//实际盈亏
#define		LC_GP_PREJJ			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 61))	//上个交易日均价
#define		LC_GP_TRADETYPE		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 62))	//股票交易方式
#define		LC_GP_ZSSET			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 63))	//股票止损设置 有按百分比计算和按实际价格计算两种
#define		LC_GP_ZSLIMIT		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 64))	//股票止损限制
#define		LC_GP_ZYLIMIT		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 65))	//股票止赢限制
#define		LC_GP_ZSCONDITION	(LC_SYS_FLAG|(LC_SYSID_BEGIN + 66))	//股票止损条件

#define		LC_GP_SJSL			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 67))	//股票查询数量（实际数量）
#define		LC_GP_JSCE			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 68))	//股票查询数量与计算数量的差额

#define		LC_MKMX				(LC_SYS_FLAG|(LC_SYSID_BEGIN + 80))	//市场明细类别
#define		LC_DATE_BEGIN		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 81))	//有效起始日期
#define		LC_DATE_END			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 82))	//有效截止日期

#define		LC_SXF_RATE			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 101))	//手续费率
#define		LC_SXF_MIN			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 102))	//最低手续费
#define		LC_YHS				(LC_SYS_FLAG|(LC_SYSID_BEGIN + 103))	//印花税
#define		LC_GHF_RATE			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 104))	//过户费率
#define		LC_GHF_MIN			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 105))	//最低过户费
#define		LC_JYGF_RATE		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 106))	//交易规费
#define		LC_JSF_RATE			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 107))	//结算费
#define		LC_JSF_MAX			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 108))	//最高结算费
	
#define		LC_ZCJK_ID			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 120))	//资产监控ID
#define		LC_ZCJK_NAME		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 121))	//资产监控名称
#define		LC_ZCJK_BEG_DATE	(LC_SYS_FLAG|(LC_SYSID_BEGIN + 122))	//资产监控起始日期
#define		LC_ZCJK_END_DATE	(LC_SYS_FLAG|(LC_SYSID_BEGIN + 123))	//资产监控终止日期
#define		LC_ZCJK_DYBL		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 124))	//抵押比例 1:X (抵押方：贷方）
#define		LC_ZCJK_JKZC		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 125))	//监控资产
#define		LC_ZCJK_DYZC		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 126))	//抵押方资产
#define		LC_ZCJK_DKZC		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 127))	//贷方资产
#define		LC_ZCJK_JJZC		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 128))	//警戒线资产
#define		LC_ZCJK_PCZC		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 129))	//平仓线资产
#define		LC_ZCJK_DKLL		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 130))	//贷款利率
#define		LC_ZCJK_LLQX		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 131))	//利率期限 
#define		LC_ZCJK_LXZE		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 132))	//利息总额
#define		LC_ZCJK_YFLX		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 133))	//已付利息
#define		LC_ZCJK_QFLX		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 134))	//欠付利息
#define		LC_ZCJK_DBF			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 135))	//担保费
#define		LC_ZCJK_SXF			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 136))	//手续费
#define		LC_ZCJK_STATUS		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 137))	//监控状态
#define		LC_ZCJK_NOTE		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 138))	//备注
#define		LC_ZCJK_JKMM		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 139))	//监控密码
#define		LC_ZCJK_ZCBL		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 140))	//资产比例


#define		LC_OPERATE			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 141))	//操作
#define		LC_ZJYE				(LC_SYS_FLAG|(LC_SYSID_BEGIN + 142))	//资金余额
#define		LC_SYJE				(LC_SYS_FLAG|(LC_SYSID_BEGIN + 143))	//单笔成交金额
#define		LC_ZJZH_ZZC			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 144))	//单个资金帐户的总资产
#define		LC_ZJZH_ACTION		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 145))	//操作方式：模拟炒股 or 真实炒股

//统计数据
#define		LC_ST_ZSZ			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 200))	//总市值
#define		LC_ST_ZFDYK			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 201))	//总浮动盈亏
#define		LC_ST_ZHFFDYK		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 202))	//总含费浮动盈亏
#define		LC_ST_ZSJYK			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 203))	//总实际盈亏
#define		LC_ST_ZCB			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 204))	//总成本
#define		LC_ST_ZYJ			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 205))	//总佣金
#define		LC_ST_ZFY			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 206))	//总费用

#define		LC_ST_MRJG			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 207))	//买入价格(元)
#define		LC_ST_MRSL			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 208))	//买入数量(股)
#define		LC_ST_MRJE			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 209))	//买入金额(元)
#define		LC_ST_MRFY			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 210))	//买入费用(元)
#define		LC_ST_MCJG			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 211))	//卖出价格(元)
#define		LC_ST_MCSL			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 212))	//卖出数量(股)
#define		LC_ST_MCJE			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 213))	//卖出金额(元)
#define		LC_ST_MCFY			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 214))	//卖出费用(元)
#define		LC_ST_FHJE			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 215))	//分红金额(元)
#define		LC_ST_PGJG			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 216))	//配股价格(元)
#define		LC_ST_PGSL			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 217))	//配股数量(股)
#define		LC_ST_PGJE			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 218))	//配股金额(元)
#define		LC_ST_SGSL			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 219))	//送股数量(股)
#define		LC_ST_JYCS			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 220))	//交易次数
#define		LC_ST_YLCS			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 221))	//盈利次数
#define		LC_ST_KSCS			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 222))	//亏损次数
#define		LC_ST_CKJE			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 223))	//存款金额
#define		LC_ST_QKJE			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 224))	//取款金额
#define		LC_ST_ZJTR			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 225))	//资金投入,和时间有关

#define		LC_HQ_USER			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 250))	//行情用户，y为行情用户
#define		LC_SYS_VERSION		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 251))	//文件版本号
#define		LC_SYS_DATE			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 252))	//文件版本日期

//数据字典列
#define		LC_DIC_TYPE			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 300))	//数据类型
#define		LC_DIC_OPTION		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 301))	//数据参数
#define		LC_DIC_DATA			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 302))	//数据
#define		LC_DIC_DECL			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 303))	//数据说明

#define		LC_DIC_MONEY		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 310))	//货币类型
#define		LC_DIC_MARKET		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 311))	//市场类型
#define		LC_DIC_OPERATE		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 312))	//操作类型
#define		LC_DIC_ZHLB			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 313))	//帐号类型
#define		LC_DIC_LIST			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 314))	//表ID
#define		LC_DIC_COLSTYLE		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 315))	//列风格（仅对齐方式）
#define		LC_DIC_COLEXSTYLE	(LC_SYS_FLAG|(LC_SYSID_BEGIN + 316))	//扩展风格
#define		LC_DIC_SIMDATE		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 317))	//普通数据(只是为了得到标识)
#define		LC_DIC_DATATYPE		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 318))	//类型自解释
#define		LC_DIC_INVESTTYPE	(LC_SYS_FLAG|(LC_SYSID_BEGIN + 319))	//投资分类
#define		LC_DIC_SETTING		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 320))	//系统设置项
#define		LC_DIC_TRADETYPE	(LC_SYS_FLAG|(LC_SYSID_BEGIN + 321))	//交易方式
#define		LC_DIC_IDNAME		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 322))	//数据ID名称

//列表视图定义项
#define		LC_LIST_ID			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 401))	//视图ID
#define		LC_COL_DATA			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 402))	//列ID
#define		LC_COL_CAPT			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 403))	//列标题
#define		LC_COL_STYLE		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 404))	//列风格
#define		LC_COL_EXSTYLE		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 405))	//列扩展风格
#define		LC_COL_WIDTH		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 406))	//列宽度
#define		LC_COL_INDEX		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 407))	//列索引位置
#define		LC_COL_NAME			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 408))	//列名称
#define		LC_COL_SCALE		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 409))	//数字显示比例，可以根据需要放大和缩小

//系统配置项
#define		LC_SET_ID			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 420))	//配置项ID
#define		LC_SET_MASK			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 421))	//配置掩码（从低到高，1表示有效，0表示无效，字体、背景色、前景色、位置，大小）
#define		LC_SET_FONT			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 422))	//配置字体
#define		LC_SET_BGCOLOR		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 423))	//配置颜色
#define		LC_SET_FGCOLOR		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 424))	//配置颜色
#define		LC_SET_POS			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 425))	//配置位置（高16位是x， 低16位是y）
#define		LC_SET_SIZE			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 426))	//配置大小（高16位是width， 低16位是height）

//汇率表数据项
#define		LC_MONEY_SOURCE		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 450))	//当前币种
#define		LC_MONEY_DEST		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 451))	//目标币种
#define		LC_MONEY_RATE		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 452))	//当前币种
#define		LC_MONEY_JC			(LC_SYS_FLAG|(LC_SYSID_BEGIN + 453))	//币种简称

#define		LC_SYS_BEGIN        (LC_SYS_FLAG|(LC_SYSID_BEGIN + 950))	//系统自定义开始
#define		LC_USER_BEGIN		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 951))	//用户自定义开始值

#define		LC_RESERVE_DATA		(LC_SYS_FLAG|(LC_SYSID_BEGIN + 998))	//保留数据
#define		LC_SYSID_END		(LC_SYSID_BEGIN + 1000)


//////////////////////////////////////////////////////////////////////////
//资产监控状态	
//位置         说明
//  0		   0-终止监控 1－启动监控	
//  1		   0－未达到警戒线 1－到达警戒线
//  2		   0－未到达平仓线 1－到达平仓线
//
//
//

#define		ZCJK_START			0x0001		//监控启动
#define		ZCJK_ALERT			0x0002		//到达警戒线
#define		ZCJK_PICANG			0x0004		//到达平仓线

//数据字典数据定义
#define		LC_DIC_BEGIN		1000					//1000

//操作类型定义
#define		OP_MAIRU			((LC_DIC_BEGIN + 1) | LC_SYS_FLAG | LC_PAY_FLAG)	//买入股票
#define		OP_MAICHU			((LC_DIC_BEGIN + 2) | LC_SYS_FLAG | LC_INCOME_FLAG)	//卖出股票
#define		OP_FENHONG			((LC_DIC_BEGIN + 3) | LC_SYS_FLAG | LC_INCOME_FLAG)	//分红
#define		OP_PEIGU			((LC_DIC_BEGIN + 4) | LC_SYS_FLAG | LC_PAY_FLAG)	//配股
#define		OP_SONGGU			((LC_DIC_BEGIN + 5) | LC_SYS_FLAG)					//送股
#define		OP_CUNKUAN			((LC_DIC_BEGIN + 6) | LC_SYS_FLAG | LC_INCOME_FLAG)	//存款
#define		OP_QUKUAN			((LC_DIC_BEGIN + 7) | LC_SYS_FLAG | LC_PAY_FLAG)	//取款
#define		OP_ZHUANZHANG		((LC_DIC_BEGIN + 8) | LC_SYS_FLAG | LC_PAY_FLAG)	//转帐
#define		OP_NEWSTOCK			((LC_DIC_BEGIN + 9) | LC_SYS_FLAG | LC_PAY_FLAG)	//新股
#define		OP_GPHUARU			((LC_DIC_BEGIN + 10) | LC_SYS_FLAG | LC_PAY_FLAG)	//股票划入
#define		OP_GPHUACHU			((LC_DIC_BEGIN + 11) | LC_SYS_FLAG | LC_INCOME_FLAG)	//股票划出


//币种定义
#define		MO_RMB				((LC_DIC_BEGIN + 21) | LC_SYS_FLAG) 					//人民币
#define		MO_HONGKONG			((LC_DIC_BEGIN + 22) | LC_SYS_FLAG) 					//港币
#define		MO_DOLLAR			((LC_DIC_BEGIN + 23) | LC_SYS_FLAG) 					//美元

//帐号类别	
#define		AT_GDZH				((LC_DIC_BEGIN + 41) | LC_SYS_FLAG)						//股东帐号
#define		AT_QHZH				((LC_DIC_BEGIN + 42) | LC_SYS_FLAG) 					//期货帐号
#define		AT_JJZH				((LC_DIC_BEGIN + 43) | LC_SYS_FLAG) 					//基金帐号
#define		AT_CZZH				((LC_DIC_BEGIN + 44) | LC_SYS_FLAG) 					//存折帐号

//市场类别
#define		MK_SHA				((LC_DIC_BEGIN + 101) | LC_SYS_FLAG)					//上海A
#define		MK_SHB				((LC_DIC_BEGIN + 102) | LC_SYS_FLAG) 					//上海B
#define		MK_SZA				((LC_DIC_BEGIN + 103) | LC_SYS_FLAG) 					//深圳A
#define		MK_SZB				((LC_DIC_BEGIN + 104) | LC_SYS_FLAG) 					//深圳B
#define		MK_DLQH				((LC_DIC_BEGIN + 105) | LC_SYS_FLAG) 					//大连期货
#define		MK_SHQH				((LC_DIC_BEGIN + 106) | LC_SYS_FLAG) 					//上海期货
#define		MK_ZZQH				((LC_DIC_BEGIN + 107) | LC_SYS_FLAG) 					//郑州期货


//投资分类	Invest Type
#define		IT_STOCK			((LC_DIC_BEGIN + 200) | LC_SYS_FLAG) 					//证券理财
#define		IT_FUTURES			((LC_DIC_BEGIN + 201) | LC_SYS_FLAG) 					//期货理财
#define		IT_BANK				((LC_DIC_BEGIN + 202) | LC_SYS_FLAG) 					//储蓄理财
#define		IT_FUND				((LC_DIC_BEGIN + 203) | LC_SYS_FLAG) 					//投资基金理财

//设置项
#define		SET_CAPTION_DISP	((LC_DIC_BEGIN + 250) | LC_SYS_FLAG) 					//标题栏字符显示
#define		SET_CURZJZH_DISP	((LC_DIC_BEGIN + 251) | LC_SYS_FLAG) 					//当前帐号显示
#define		SET_CAPTION_BAR		((LC_DIC_BEGIN + 252) | LC_SYS_FLAG) 					//标题栏
#define		SET_STATUS_BAR		((LC_DIC_BEGIN + 253) | LC_SYS_FLAG) 					//状态栏
#define		SET_BASEDLG			((LC_DIC_BEGIN + 254) | LC_SYS_FLAG) 					//嵌入对话框
#define		SET_BASEPOPDLG		((LC_DIC_BEGIN + 255) | LC_SYS_FLAG) 					//抬出对话框

#define		LC_DIC_END			(LC_DIC_BEGIN + 999)
//

#define		LC_FUN_BEGIN		2000						//个人理财功能ID定义开始

//用户管理功能
#define		LC_FUN_CHGPWD		(LC_FUN_BEGIN + 1)			//修改密码
#define		LC_FUN_BACKDATA		(LC_FUN_BEGIN + 2)			//备份文件
#define		LC_FUN_RELOGIN		(LC_FUN_BEGIN + 3)			//退出当前用户，用新用户登录
#define		LC_FUN_MAIRU		(LC_FUN_BEGIN + 4)			//股票买入
#define		LC_FUN_MAICHU		(LC_FUN_BEGIN + 5)			//股票卖出
#define		LC_FUN_FENHONG		(LC_FUN_BEGIN + 6)			//股票分红
#define		LC_FUN_PEIGU		(LC_FUN_BEGIN + 7)			//股票配股
#define		LC_FUN_SONGGU		(LC_FUN_BEGIN + 8)			//股票送股
#define		LC_FUN_CUNKUAN		(LC_FUN_BEGIN + 9)			//存款
#define		LC_FUN_QUKUAN		(LC_FUN_BEGIN + 10)			//取款
#define		LC_FUN_NEWSTOCK		(LC_FUN_BEGIN + 11)			//新股
#define		LC_FUN_GPHUARU		(LC_FUN_BEGIN + 12)			//股票划入
#define		LC_FUN_GPHUACHU		(LC_FUN_BEGIN + 13)			//股票划出
#define		LC_FUN_ZHUANZHANG	(LC_FUN_BEGIN + 14)			//转帐
#define		LC_FUN_XZQTZH		(LC_FUN_BEGIN + 15)			//增加相关帐号(包括股东帐号，银行帐号等)
#define		LC_FUN_RCAL			(LC_FUN_BEGIN + 16)			//重新计算股票费用
#define		LC_FUN_DELETEME		(LC_FUN_BEGIN + 17)			//删除当前用户
#define		LC_FUN_BACKUP		(LC_FUN_BEGIN + 18)			//备份当前用户数据文件
#define		LC_FUN_USEBACK		(LC_FUN_BEGIN + 19)			//使用备份数据
#define		LC_FUN_USEFILE		(LC_FUN_BEGIN + 20)			//使用指定文件

#define		LC_FUN_DELITEM		(LC_FUN_BEGIN + 100)		//删除一行记录
#define		LC_FUN_EDITITEM		(LC_FUN_BEGIN + 101)		//编辑一行记录
#define		LC_FUN_ADDITEM		(LC_FUN_BEGIN + 102)		//新增一行记录
#define		LC_FUN_SORT_TIME	(LC_FUN_BEGIN + 103)		//按时间排序
#define		LC_FUN_SORT_STOCK	(LC_FUN_BEGIN + 104)		//按股票排序

//显示功能
//显示类别
#define		LC_FUN_TYPE_GP		(LC_FUN_BEGIN + 110)		//只显示资金活动
#define		LC_FUN_TYPE_ZJ		(LC_FUN_BEGIN + 111)		//只显示股票活动
#define		LC_FUN_ONEGP		(LC_FUN_BEGIN + 112)		//显示某一只股票
#define		LC_FUN_TYPE_ALL		(LC_FUN_BEGIN + 113)		//显示某一只股票

//显示时间
#define		LC_FUN_DISDAY		(LC_FUN_BEGIN + 120)		//显示当天活动
#define		LC_FUN_DISWEEK		(LC_FUN_BEGIN + 121)		//显示当周活动
#define		LC_FUN_DISMONTH		(LC_FUN_BEGIN + 122)		//显示当月活动
#define		LC_FUN_ALLTIME		(LC_FUN_BEGIN + 123)		//显示所有活动
#define		LC_FUN_SETTIME		(LC_FUN_BEGIN + 124)		//显示指定时间活动

#define		LC_FUN_ZOOMIN		(LC_FUN_BEGIN + 130)		//放大
#define		LC_FUN_ZOOMOUT		(LC_FUN_BEGIN + 131)		//缩小
//

//工具栏命令
#define		LC_FUN_MOVEPREV		(LC_FUN_BEGIN + 200)		//后退
#define		LC_FUN_MOVENEXT		(LC_FUN_BEGIN + 201)		//前进
#define		LC_FUN_CALCULATOR	(LC_FUN_BEGIN + 202)		//计算器
#define		LC_FUN_GETSTINFO	(LC_FUN_BEGIN + 203)		//取行情信息
#define		LC_FUN_GPCALC		(LC_FUN_BEGIN + 204)		//股票计算器
#define		LC_FUN_DKCALC		(LC_FUN_BEGIN + 205)		//贷款计算器
#define		LC_FUN_CKCALC		(LC_FUN_BEGIN + 206)		//定期存款计算器
#define		LC_FUN_SDSCALC		(LC_FUN_BEGIN + 207)		//所得税计算器

#define		LC_FUN_REFRESH		(LC_FUN_BEGIN + 250)		//刷新当前窗口
#define		LC_FUN_CLOSE		(LC_FUN_BEGIN + 251)		//关闭当前窗口
#define		LC_FUN_EXIT			(LC_FUN_BEGIN + 252)		//退出理财程序
#define		LC_FUN_ABOUT		(LC_FUN_BEGIN + 253)		//关于
#define		LC_FUN_HELP			(LC_FUN_BEGIN + 254)		//帮助
#define		LC_FUN_PRINT		(LC_FUN_BEGIN + 255)		//打印

//界面功能
#define		LC_FUN_FUNMAP		(LC_FUN_BEGIN + 300)		//功能地图
#define		LC_FUN_ZHB			(LC_FUN_BEGIN + 301)		//帐户表
#define		LC_FUN_XZH			(LC_FUN_BEGIN + 302)		//新帐户
#define		LC_FUN_GPMXB		(LC_FUN_BEGIN + 303)		//股票明细表
#define		LC_FUN_FLB			(LC_FUN_BEGIN + 304)		//费率表
#define		LC_FUN_ZQCC			(LC_FUN_BEGIN + 305)		//证券持仓
#define		LC_FUN_GPCHART		(LC_FUN_BEGIN + 306)		//股票成本分布图
#define		LC_FUN_STOCKINFO	(LC_FUN_BEGIN + 307)		//股票信息
#define		LC_FUN_GDZHB		(LC_FUN_BEGIN + 308)		//股东帐号表
#define		LC_FUN_MARKET		(LC_FUN_BEGIN + 309)		//市场表
#define		LC_FUN_STOCK		(LC_FUN_BEGIN + 310)		//证券投资主界面
#define		LC_FUN_SYS_SETTING	(LC_FUN_BEGIN + 311)		//系统设置
#define		LC_FUN_DATA_DIC		(LC_FUN_BEGIN + 312)		//数据字典设置
#define		LC_FUN_LISTVIEW		(LC_FUN_BEGIN + 313)		//列表视图设置
#define     LC_FUN_YKRECORD     (LC_FUN_BEGIN + 314)		//盈亏记录
#define		LC_FUN_ZSSET		(LC_FUN_BEGIN + 315)		//股票止损设置
#define		LC_FUN_ZCJK			(LC_FUN_BEGIN + 316)		//资产监控

#define		LC_FUN_STOCKALL		(LC_FUN_BEGIN + 330)		//报表－证券投资一览表
#define		LC_FUN_ZIJINCHG		(LC_FUN_BEGIN + 331)		//报表－资金变化表
#define		LC_FUN_YKREPORT		(LC_FUN_BEGIN + 332)		//报表－证券持仓盈亏表
#define		LC_FUN_JYMXREPORT	(LC_FUN_BEGIN + 333)		//报表－交易明细表

#define		LC_FUN_WTDATAIMPORT (LC_FUN_BEGIN + 350)		//从委托主站导入委托数据

#define		LC_XD_MAIRU			(LC_FUN_BEGIN + 400)		//委托功能
#define		LC_XD_MAICHU		(LC_FUN_BEGIN + 401)		//委托功能
#define		LC_XD_CHEDAN		(LC_FUN_BEGIN + 402)		//委托功能
#define		LC_XD_YUMAI			(LC_FUN_BEGIN + 403)		//委托功能
#define		LC_XD_QU_ZIJIN		(LC_FUN_BEGIN + 404)		//委托功能
#define		LC_XD_QU_CHENGJIAO	(LC_FUN_BEGIN + 405)		//委托功能
#define		LC_XD_QU_WEITUO		(LC_FUN_BEGIN + 406)		//委托功能

#define		LC_FUN_DIFF			(LC_FUN_BEGIN + 450)		//资产曲线与大盘走势比较
#define		LC_FUN_ZCBB			(LC_FUN_BEGIN + 451)		//资产报表

#define		LC_FUN_TEST			(LC_FUN_BEGIN + 499)		//测试页面

#define		LC_FUN_END			2500						//个人理财功能ID定义结束

//数据表	
#define		LC_LIST_BEGIN		2500						//个人理财数据表定义开始

#define		LC_ZHB_ID			(LC_LIST_BEGIN + 1)				//资金帐户表ID
#define		LC_GDZHB_ID			(LC_LIST_BEGIN + 2)				//股东帐号表ID
#define		LC_GPMXB_ID			(LC_LIST_BEGIN + 3)				//股票明细表ID
#define		LC_FLB_ID			(LC_LIST_BEGIN + 4)				//费率表ID
#define		LC_SCB_ID			(LC_LIST_BEGIN + 5)				//市场表ID
#define		LC_DIC_ID			(LC_LIST_BEGIN + 6)				//数据字典ID
#define		LC_LISTVIEW_ID		(LC_LIST_BEGIN + 7)				//数据列表视图ID
#define		LC_GPXXB_ID			(LC_LIST_BEGIN + 8)				//股票信息表ID
#define		LC_ZQCCB_ID			(LC_LIST_BEGIN + 9)				//证券持仓表ID（只是临时用，程序退出时删除）
#define		LC_SETTING_ID		(LC_LIST_BEGIN + 10)			//系统设置
#define		LC_STAT_ID			(LC_LIST_BEGIN + 11)			//单个资金帐号统计信息表
#define		LC_HLB_ID			(LC_LIST_BEGIN + 12)			//汇率表
//#define		LC_ZQCCB2_ID		(LC_LIST_BEGIN + 13)			//证券每日持仓表ID（只是临时用，程序退出时删除）
#define		LC_YKRECB_ID		(LC_LIST_BEGIN + 13)			//显示股票的交易盈亏记录
#define		LC_GPZSB_ID			(LC_LIST_BEGIN + 14)				//股票止损表
#define		LC_ZCJKB_ID			(LC_LIST_BEGIN + 15)				//资产监控表
#define		LC_ZCJKZHB_ID		(LC_LIST_BEGIN + 16)				//资产监控帐户表
#define		LC_LASTZQCCB_ID		(LC_LIST_BEGIN + 17)			//最后持仓表
#define		LC_REALZQCCB_ID		(LC_LIST_BEGIN + 18)			//真实最后持仓表
#define		LC_ZQCOMPARECCB_ID	(LC_LIST_BEGIN + 19)			//持仓比较表
#define		LC_FILEVERSION_ID	(LC_LIST_BEGIN + 20)			//文件版本表
#define		LC_REALYK_ID		(LC_LIST_BEGIN + 21)			//理财实际盈亏表
#define		LC_TRADEDAYCC_ID	(LC_LIST_BEGIN + 22)			//交易日持仓表
#define		LC_SELBACK_ID		(LC_LIST_BEGIN + 23)			//备选股票表

#define		LC_GPMC_ID			(LC_LIST_BEGIN + 200)				//股票名称显示
#define		LC_GPHQ_ID			(LC_LIST_BEGIN + 201)				//股票行情显示
#define		LC_DATETIME_ID		(LC_LIST_BEGIN + 202)				//日期类型，用于数据转换

#define		LC_HQUSER_ID		(LC_LIST_BEGIN + 300)			//理财行情用户表，用于确定用户是否为行情用户

#define		LC_LIST_END		3000								//个人理财数据表定义结束
//


//止损设置类型
#define		LC_ZS_PRICE			0x0001						//按价格设置止损
#define		LC_ZS_LIMIT			0x0002						//按比例设置止损


//////////////////////////////////////////////////////////////////////////
//与行情交互相关的数据定义
#define	CPYDATA_HQ_DATA			0x00000000		// 外部程序向天网请求行情数据以及天网向外部程序返回数据
#define	CPYDATA_PASSPORT		0x00000001		// 外部程序传递PassPort给hexin.exe
#define	CPYDATA_WND_HANDLE		0x00000002		// 程序将自己的窗口句柄传递给其他程序
#define	CPYDATA_RUN_EXECUTE		0x00000003		// 发送消息者向消息接收者请求运行某个程序或者模块
#define	CPYDATA_EXTERN_DATA		0x00000004		// 天网向外部程序请求数据以及外部程序向天网返回数据
#define	CPYDATA_CALL_KEYSPRITE	0x00000005		// 天网向外部程序返回代码
												//以及外部程序向天网请求调用键盘精灵
#define	CPYDATA_NOTIFY_MSG		0x00000006		// 更新数据的通知 
//lxm,2003.10.6
#define	CPYDATA_LOGIN_PASS		0x00000007		//需要登陆的程序通过登陆
#define	CPYDATA_TRANSFER_DATA	0x00000008		// 转发数据的
#define CPYDATA_CHANGE_PASSWORD	0x00000009		//行情修改密码
#define CPYDATA_LC_CHANGEACCOUNT	0x0000000A	//理财改变帐号时发的消息
#define CPYDATA_HQ_DATA_XML		0x0000000C		//外部程序向行情请求XML格式的数据
#define CPYDATA_EXTERN_DATA_XML 0x0000000D // 行情向外请求XML格式的数据

#define DATA_TYPE_MASK		0x0000000F		// 类型的掩码
#define DATA_TYPE_NORMAL	0x00000000		// 表示后面跟的数据为明文XML数据
#define DATA_TYPE_ENCRYPT	0x00000001  	// 表示后面跟的数据经过加密
#define HXML_FLAG			_T("hxml1.0")	//数据标识

typedef struct _ipc_xml_head
{
	TCHAR			m_szFlag[8];		// 数据头标志
	ULONG			m_ulHeadSize;		// 本结构的长度
	ULONG			m_ulPacketLen;		// 数据包的总长度(包括头长度) 
	DWORD			m_dwStyle;			// 类型 DATA_TYPE_XXX

	_ipc_xml_head ()
	{
		memset(this, 0, sizeof(_ipc_xml_head));
		m_ulHeadSize = sizeof(_ipc_xml_head);
		_tcscpy(m_szFlag, _T("hxml1.0"));
	}
}ipc_xml_head;

//////////////////////////////////////////////////////////////////////////

#pragma pack()
#endif





















