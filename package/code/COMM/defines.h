#ifndef _INC_DEFINES_H
#define _INC_DEFINES_H

#pragma pack(1)
/////////////////////////////////////////////////////////////////////////////
//所有数据项的定义值用 short 表示，其中高四位代表数据类型
//最高位表示是否计算项目
//数据类型
#define	SF_ITME_MASK		0xFFF
#define	SF_TYPE_MASK		0x7000

#define	SF_CALC				0x8000		//计算项目

#define DTE_CHAR		0x1000			//字符串（长度小于等于 8）
#define DTE_STRING		0x2000			//字符串（长度大于 8）
#define DTE_LONG		0x3000			//整数
#define DTE_DATETIME	0x4000			//日期时间
#define DTE_DOUBLE		0x5000			//浮点数
#define DTE_MEMO		0x6000			//不定长的备注型数据

#define SF_DOUBLE		DTE_DOUBLE		//浮点数
#define SF_LONG  		DTE_LONG  		//整数
#define SF_STRING		DTE_STRING		//字符串（长度大于 8）
#define SF_CHAR  		DTE_CHAR  		//字符串（长度小于等于 8）
#define SF_DATETIME		DTE_DATETIME	//日期时间
#define SF_MEMO			DTE_MEMO		//不定长的备注型数据

#define SF_ITEM(x)		(x & SF_ITME_MASK)
#define SF_TYPE(x)		(x & SF_TYPE_MASK)
#define SF_ISCALC(x)	(x & SF_CALC) 

//空值
#ifndef SS_MINTIME
#define SS_MINTIME		100000000		//最小时间
#endif

#define DTE_CHAR_NULL		"NULL"			//字符串空值
#define DTE_LONG_NULL		LONG_MIN		//整数空值
#define DTE_DATETIME_NULL	SS_MINTIME		//日期时间空值
#define DTE_DOUBLE_NULL		LONG_MIN		//符点数空值
#define WT_SERIAL_NUMBER	999			// 序号

#define WT_KCBZ				1017			// 可撤标志
/************************************************************************/
/* 这个范围内的字段ID没用特殊意义，分配给接口返回自定义字段，仅显示用。*/
/* 请不要在客户端定义这个范围内有特殊意义的字段ID。2001~2045*/
/************************************************************************/
#define WT_RESERVE_BEGIN	2001
#define WT_RESERVE_END		2045
/*****************************END******************************************/
#define WT_WFSYJE			2048		//未付收益金额

//委托数据项
#define SM_WT_BEGIN			2102		//委托数据定义开始2102

#define WT_ZQDM				2102		//证券代码
#define WT_ZQMC				2103		//证券简称
#define WT_RIQI				2104		//日期
#define WT_NOTE				2105		//备注
#define WT_GDZH				2106		//股东帐户
#define WT_GDXM				2107		//股东姓名
#define WT_JYS				2108		//交易市场
#define WT_CZLB				2109		//操作（名称）
#define WT_FSJE				2110		//发生金额
#define WT_FSSL				2111		//发生数量


#define WT_ZJ_YE			2112		//资金余额
#define WT_ZJ_DJJE			2113		//冻结金额
#define WT_ZJ_CXJE			2114		//撤消金额/可取金额
#define WT_ZJ_HZJE			2115		//回转金额
#define WT_ZJ_KYYE			2116		//资金可用余额

#define WT_GP_YE			2117		//股票余额
#define WT_GP_DJSL			2118		//股票冻结数量
#define WT_GP_HZSL			2119		//股票回转数量
#define WT_GP_CXSL			2120		//股票撤消数量
#define WT_GP_KYYE			2121		//股票可用余额
#define WT_GP_MRJG			2122		//股票买入价格（平均，摊薄）
#define WT_GP_MRCB			2123		//股票买入成本
#define WT_GP_ZXJG			2124		//股票最新价格
#define WT_GP_SZ			2125		//股票市值

#define WT_GP_WTSL			2126		//股票委托数量
#define WT_GP_WTJG			2127		//股票委托价格
#define WT_GP_CJSL			2128		//股票成交数量
#define WT_GP_CJJG			2129		//股票成交价格
#define WT_GP_CJBH			2130		//股票成交编号
#define WT_GP_CJJE			2131		//股票成交金额

#define WT_FY_SXF			2132		//股票委托手续费
#define WT_FY_YHF			2133		//股票委托印花费
#define WT_FY_QTZF			2134		//股票委托其他杂费

#define WT_HTBH				2135		//合同编号
#define WT_MDSL				2136		//新股每单最大认购数量

#define WT_BK_CODE			2137		//银行代码
#define WT_BK_NAME			2138		//银行名称

#define WT_WT_RQ			2139		//委托日期
#define WT_WT_SJ			2140		//委托时间
#define WT_CJ_RQ			2141		//成交日期
#define WT_CJ_SJ			2142		//成交时间

#define WT_LS_RQ			2143		//流水帐－发生日期
#define WT_LS_ZY			2144		//流水帐－发生摘要
#define WT_LS_JF			2145		//流水帐－发生借方
#define WT_LS_DF			2146		//流水帐－发生贷方

#define WT_GP_PROFIT		2147		//股票浮动盈亏
#define WT_GPB_JYRI			2148		//Ｂ股结余日期
#define WT_GPB_SYJY			2149		//Ｂ股上月结余
#define WT_GPB_DRFSB		2150		//Ｂ股当日发生买
#define WT_GPB_DRFSS		2151		//Ｂ股当日发生卖

#define WT_WT_FANGSHI		2152		//委托方式
#define WT_ZHMC				2153		//帐户名称

#define WT_GP_QCSL			2154		//期初数量
#define WT_GP_QMSL			2155		//期末数量

#define WT_ZJ_QCZJ			2156		//期初资金余额
#define WT_CJ_CJBS			2157		//成交笔数

#define WT_XX_XXNR			2158		//详细内容
#define WT_XX_ZT			2159		//主题

#define WT_ZJ_BCJE			2160		//本次金额
#define WT_GP_BCYE			2161		//本次余额
#define WT_GP_BBJ			2162		//保本价

#define WT_CJ_PH			2163		//配号
#define WT_GP_SJSL			2164		//股票实际数量

#define WT_ZJ_LSH			2165		//资金流水号
#define WT_FY_GHF			2166		//股票委托过户费

#define WT_MK_CODE			2167		//市场代码
#define WT_MK_CODELEN		2168		//市场中股票代码的长度
#define WT_MK_DEFAULT		2169		//缺省选择的市场
#define WT_MK_KEYCODE		2170		//用于判断证券代码是否属于本市场的匹配字符串，字符串
													//例如：0*;4*   600*;500*  
													//可含有通配符'*'和'?'，多个匹配用'；'分开。
#define WT_SCMC				2171		//市场名称
#define WT_CURRENCY			2172		///币种代码

#define WT_PL_START         2173      //批量委托中的帐户起始号
#define WT_PL_AMOUNT        2174      //批量委托中的使用帐户数

#define	WT_OPTION			2175		//查询中的一些控制参数，客户端不显示的，用DD_HIDE属性，													
#define	WT_ISMAINACCOUNT	2176		//返回当前帐号是否是主帐号，1表示是，其他都不是


#define WT_JIESUANJIA       2177		//2002/3 交易所新增：结算价
#define WT_JINGJIA          2178		//2002/3 交易所新增：净价
#define WT_YJLIXI           2179		//2002/3 交易所新增：应记利息

#define WT_SHUIFEI          2180		//2002/3 税费

#define WT_FL_SXF			2181		//2002/5 手续费率，费率表
#define WT_FL_SXF_MIN		2182		//2002/5 最低手续费，费率表
#define WT_FL_GHF			2183		//2002/5 过户费率，费率表
#define WT_FL_GHF_MIN		2184		//2002/5 最低过户费，费率表

#define WT_BK_ACCOUNT		2185		//2002/7  银行帐号
#define WT_FL_DZQ			2186		//2002/10 打折前手续费
#define WT_FL_DZH			2187		//2002/10 打折后手续费
#define WT_FL_ZQL			2188		//2002/10 打折率”前两者的比例
#define WT_PAGE_ACTION		2189		// 合法翻页操作
#define WT_PAGE_LOCALIZER	2190		// 页面定位串
#define WT_ZJ_ZCC			2191		// 总资产
#define WT_YYDM				2192		// 要约代码  (华泰要约)
#define WT_SGRMC			2193		// 收购人名称(华泰要约)
#define WT_SGRDM			2194		// 收购人代码(华泰要约)
#define WT_KSRQ				2195		// 开始日期  (华泰要约)
#define WT_JSRQ				2196		// 截止日期  (华泰要约)
#define WT_SGJG				2197		// 收购价格  (华泰要约)
#define WT_ZQRQ				2198		// 中签日期
#define WT_ZQSL				2199		// 中签数量
#define WT_YWDM				2200		// 业务代码  (广发)
#define WT_YWMC				2201		// 业务名称  (广发)
#define WT_KTBZ				2202		// 开通标志  (广发)
#define WT_ZJSX				2203		// 资金上限  (广发)
#define WT_ZJXX				2204		// 资金下限  (广发)
#define WT_HGPZ				2205		// 回购品种  (广发)
#define WT_ZYZH				2206		// 专业帐户  (广发)

#define WT_GHF				2207		// 过户费  (丁志刚)////////sz/2003-07-23//
#define WT_YJ				2208		// 佣金    (丁志刚)
#define WT_ZGF				2209		// 证管费  (丁志刚)
#define WT_XDF				2210		// 下单费  (丁志刚)
#define WT_JSF				2211		// 经手费  (丁志刚)

#define WT_GNSM				2212		// 功能说明
#define WT_MK_SJWT			2213		// 市价委托类型
#define	WT_GP_TBFDYK		2214		// 股票摊薄浮动盈亏（该字段客户端只显示，目前不使用）
#define	WT_GP_WJSSL			2215		// 股票未交收数量

// 2009/06/23 zhuyanjun
#define WT_ZJ_GPSZ			2216		// 股票市值
#define WT_ZJ_JJSZ			2217		// 基金市值
#define WT_JJ_PROFIT		2218		// 基金盈亏
#define	WT_WTLX				2219		// 委托类型
#define WT_YXSBXLH			2220		// 意向申报序列号
#define	WT_HQSXSJ			2221		// 行情刷新时间
#define WT_JYDW				2222		// 交易单位
#define WT_MAX_JYSL			2223		// 最大交易数量
#define WT_MIN_JYSL			2224		// 最小交易数量
#define WT_KEY_NAME			2225		// 参数名
#define WT_KEY_VALUE		2226		// 参数值

#define WT_ZJ_KZJE			2227		// 可内转金额
#define WT_GP_CKSZ			2228		// 参考市值
#define WT_GP_CKSY			2229		// 参考损益
#define WT_ZJ_ZTZJ			2230		// 在途资金
#define WT_ZJ_ZQZRJZ		2231		// 证券转入净值
#define WT_ZJ_ZJCRJZ		2232		// 资金存入净值
#define WT_ZJ_TZSY			2233		// 投资损益
#define WT_ZJ_ZZC			2234		// 柜台返回的总资产，客户端不会修改
#define WT_NEXT_KKRQ		2235		// 下次扣款日期
#define WT_FAIL_LIMIT		2236		// 允许失败次数
#define WT_YCDJ				2237		// 异常冻结
#define WT_FLT_YE			2238		// 非流通余额
#define WT_CURRENCY_NAME	2239		// 币种名称
#define WT_YYSJ				2240		// 预约时间
#define	WT_DECIMAL			2241		// 小数位数
#define WT_SYSL				2242		// 剩余数量
#define WT_YADM				2243		// 议案代码
#define WT_YAMC				2244		// 议案名称
#define WT_YALX				2245		// 议案类型
#define WT_YALXMC			2246		// 议案类型（名称）
#define WT_GLZQDM			2247		// 关联证券代码
#define WT_GLZQMC			2248		// 关联证券名称
#define WT_VOTE				2249		// 投票意见
#define WT_VOTE_NAME		2250		// 投票意见（名称）
#define WT_RELATION			2251		// 存在关系
#define WT_RELATION_NAME	2252		// 存在关系（名称）
#define WT_VOTE_GYJRS		2253		// 持该意见客户数
#define WT_VOTE_CYRS		2254		// 参与投票客户数
#define WT_VOTE_GYJBL		2255		// 持该意见客户比率
#define WT_VOTE_CZGRS		2256		// 持有正股客户数
#define WT_VOTE_GYJCCS		2257		// 持该意见客户持仓数
#define WT_VOTE_GYJTPS		2258		// 持该意见客户票数
#define WT_VOTE_ZTPS		2259		// 总投票数量
#define WT_VOTE_CODE		2260		// 投票代码
#define WT_VOTE_YTPS		2261		// 已投票数量
#define WT_SBBH				2262		// 申报编号
#define WT_SBSX				2263		// 申报顺序
#define WT_SYBZ				2264		// 顺延标志
#define WT_SBSX_NAME		2265		// 申报顺序（名称）
#define WT_SYBZ_NAME		2266		// 顺延标志（名称）
#define	WT_ICON_ZIXUN		2267		// 持仓资讯（图标）
#define WT_PROMPT			2268		// 提示信息
#define WT_PROMPT2			2269		// 提示信息2
#define WT_PRICE_ENABLE		2270		// 价格可用标志
#define	WT_GLGDZH			2271		// 关联股东帐户
#define WT_GLZJZH			2272		// 关联资金账户
#define WT_GP_MRCBJ			2273		// 股票买入成本价
#define WT_GP_SZSL			2274		// 股票修正数量
#define	WT_ZJ_ZZJE			2275		// 转账金额

#define WT_DQ_NSYL			2276		// 到期年收益率
#define WT_TQZZ_NSYL		2277		// 提前终止年收益率
#define WT_DQ_RQ			2278		// 到期日期
#define WT_IS_ZDZQ			2279		// 是否自动展期
#define WT_CPQX				2280		// 产品期限
#define WT_RQLX				2281		// 日期类型
#define WT_RIQI_SH			2282		// 赎回日期
#define WT_GP_SXYK			2283		// 实现盈亏
#define WT_GP_ZYK			2284		// 总盈亏

#define WT_YY_DATE			2285		// 预约日期
#define WT_YY_FLAG			2286		// 预约标志

#define WT_ZH_ID			2287		// 组合ID
#define WT_ZH_CODE			2288		// 组合代码
#define WT_ZH_NAME			2289		// 组合名称
#define WT_IS_KRZMR			2290		// 是否可融资
#define WT_IS_KRQMC			2291		// 是否可融券
#define WT_IS_DBP			2292		// 是否担保品

#define WT_ALL_DATA			2293		// 表示提交请求时，需要打包所有字段（xd_%d=value\n格式, 再base64ex），通过扩展字段data传递给接口

#define WT_IS_ZDZQ_NAME		2294		// 是否自动展期（名称）
#define WT_YY_FLAG_NAME		2295		// 预约标志（名称）

#define	WT_RISE_RATE		2296		// 涨幅
#define WT_PROPERTY			2297		// 委托属性
#define WT_DIRECTION		2298		// 委托方向
#define WT_TYPE				2299		// 委托类别

#define WT_STATUS_NAME		2300		// 委托状态（名称）
#define WT_RIQI_FB			2301		// 发布日期
#define WT_KSSJ				2302		// 开始时间
#define WT_JSSJ				2303		// 结束时间
#define WT_KSRQ_YXZH		2304		// 允许转换开始日期
#define WT_JSRQ_YXZH		2305		// 允许转换结束日期
#define WT_SJWT_SH			2306		// 上海市价委托策略
#define WT_SJWT_SZ			2307		// 深圳市价委托策略
#define WT_YXYW_CFGTP		2308		// 成份股停牌允许业务
#define WT_CPBH				2309		// 产品编号
#define WT_DHBM				2310		//大会编码
//JT字段
#define	WT_ZHHM				2310		// 组合号码
#define WT_LJMRSL			2311		// 累计买入数量
#define WT_LJMCSL			2312		// 累计卖出数量
#define WT_HBMRSL			2313		// 回报买入数量
#define WT_MCJE_LJ			2314		// 累计卖出金额
#define WT_HBMRJE			2315		// 回报买入金额
#define WT_HBMCJE			2316		// 回报卖出金额
#define WT_MRJJ				2317		// 买入均价

#define WT_MBWT				2318		// 密保问题	
#define WT_MBWT_ID			2319		// 密保问题ID	
#define WT_HWINFO_ID		2320		// 特征码ID
#define WT_CPMC				2321		// 产品名称
#define WT_CODE_TYPE        2322        //市场代码类型

#define ZYSHG_BRZED			2573		// 本日总额度
#define ZYSHG_BRYSYED		2574		// 本日已使用额度
#define ZYSHG_FSRQ			2575		// 发生日期
#define ZYSHG_HTZT			2576		// 合同状态
#define ZYSHG_DQGHNSYL		2577		// 到期购回年收益率
#define ZYSHG_CSJYRQ 		2578		// 初始交易日期
#define ZYSHG_WTJE 			2579		// 委托金额
#define ZYSHG_GHJE 			2580		// 购回金额
#define ZYSHG_FY 			2581		// 费用
#define ZYSHG_ZGHJE 		2582		// 总购回金额
#define ZYSHG_GHRQ			2583		// 购回日期
#define ZYSHG_SJGHRQ 		2584		// 实际购回日期
#define ZYSHG_BDZQSZ		2585		// 标的证券市值
#define ZYSHG_LVBZB			2586		// 履约保障比
#define ZYSHG_LJBFJYSL 		2587		// 累计部分解押数量
#define ZYSHG_LJBFJYHL 		2588		// 累计部分解押红利
#define ZYSHG_XJCHJE 		2589		// 现金偿还金额
#define ZYSHG_YJLX 			2590		// 已结利息
#define ZYSHG_WJLX 			2591		// 未结利息
#define ZYSHG_XQYFLX 		2592		// 下期应付利息
#define ZYSHG_XQJXRQ 		2593		// 下期结息日期
#define ZYSHG_ZJYT 			2594		// 资金用途
#define ZYSHG_LVFS 			2595		// 利率方式
#define ZYSHG_GLHTBH 		2596		// 关联合同号
#define ZYSHG_FSSJ 			2597		// 发生时间
#define ZYSHG_SQLX 			2598		// 申请类型
#define ZYSHG_SQZT 			2599		// 申请状态
#define ZYSHG_YJLVBL        2600        //预警履约金比例
#define ZYSHG_JGLYBZB       2601        //警告履约保障比

//开放基金定义,其他未定义的，与股票含义相同的，用股票中的定义
#define JJ_CODE				2606		//基金代码
#define JJ_NAME				2607		//基金名称
#define JJ_BUY_PRICE		2608		//参考申购价格
#define JJ_SALE_PRICE		2609		//参考赎回价格
#define JJ_MIN_SGJE			2610		//最小申购金额
#define JJ_MIN_RGJE			2611		//最小认购金额
#define JJ_MIN_SHSL			2612		//最小赎回份数
#define JJ_JJZJE			2613		//基金总金额
#define JJ_STATE			2614		//基金状态标识
#define JJ_JJJZ				2615		//基金净值
#define JJ_DQFE				2616		//当前份额
#define JJ_JJZH				2617		//基金帐号
#define JJ_JJFE				2618		//基金份额
#define JJ_YWZL				2619		//业务种类
#define JJ_GGBT				2620		//公告标题
#define JJ_GGRQ				2621		//公告日期
#define JJ_GGNR				2622		//公告内容
#define	JJ_JJGS				2623		//基金公司名称
#define	JJ_WTJE				2624		//委托金额
#define	JJ_WTFE				2625		//委托份额
#define	JJ_KYFE				2626		//可用份额
#define	JJ_DJFE				2627		//冻结份额
#define	JJ_SGBC				2628		//申够步长
#define	JJ_RGBC				2629		//认购步长
#define	JJ_JJZT				2630		//基金状态
#define	JJ_JJGSDM			2631		//基金公司代码
#define	JJ_SFFS				2632		//基金公司收费方式
#define JJ_TZFS				2633		// 基金投资方式
#define JJ_FXJB_NAME		2634		// 基金风险级别（名称）
#define JJ_MIN_DTJE			2635		// 基金定投金额
#define JJ_FHFS				2636		// 基金分红方式
#define JJ_ZRDM				2637		// 转入基金代码
#define JJ_ZRMC				2638		// 转入基金名称
#define JJ_IS_DSDE			2639		// 能否定投
#define JJ_CHG_STAT			2640		// 基金转换状态
#define JJ_FHZJ_DZTS		2641		// 分红资金到帐天数
#define JJ_SGJE_ADDON		2642		// 追加申购金额
#define JJ_JJSY_10K			2643		// 万份基金单位收益
#define JJ_JJGS_QC			2644		// 基金公司全称
#define JJ_MIN_ZHFE			2645		// 基金最小转换份额
#define JJ_MIN_DTFE			2646		// 基金最小定投份额
#define JJ_SH_DZYQ			2647		// 基金赎回到帐延期
#define JJ_SGDW				2648		// 基金申购、认购单位
#define JJ_MIN_SCJE			2649		// 基金个人首次最低金额
#define JJ_MIN_SCJE_JG		2650		// 基金机构首次最低金额
#define JJ_MIN_SGJE_JG		2651		// 基金机构申购最低金额
#define JJ_MIN_RGJE_JG		2652		// 基金机构认购最低金额
#define JJ_SGBC_JG			2653		// 基金机构申购步长
#define JJ_RGBC_JG			2654		// 基金机构认购步长
#define JJ_DTZE				2655		// 基金定投总额
#define JJ_SG_DATA			2656		// 申购发生日期
#define	JJ_CLMC				2682		// 智能定投策略名称
#define	JJ_CLDM				2657		// 智能定投策略代码
#define	JJ_ZXCLZ			2658		// 智能定投最新策略值
#define	JJ_CLPDFX			2659		// 策略判断方向
#define	JJ_JJMAX			2660		// 激进型上限
#define	JJ_JJMIN			2661		// 激进型下限
#define	JJ_WJMAX			2662		// 稳健型上限
#define	JJ_WJMIN			2663		// 稳健型下限	
#define	JJ_BSMAX			2664		// 保守型上限
#define	JJ_BSMIN			2665		// 保守型下限
#define	JJ_JJNOTE			2666		// 激进备注
#define	JJ_WJNOTE			2667		// 稳健备注
#define	JJ_BSNOTE			2668		// 保守备注
#define	JJ_CLSM				2669		// 策略说明
#define	JJ_GFXTZED			2670		// 高风险投资额度
#define	JJ_ZFXTZED			2671		// 中风险投资额度
#define	JJ_DFXTZED			2672		// 低风险投资额度
#define	JJ_SQDTR			2673		// 上期定投日
#define	JJ_SQDTZT			2674		// 上期定投状态
#define	JJ_SQDTXX			2675		// 上期定投信息
#define	JJ_YJDTR			2676		// 预计定投日
#define	JJ_DTWTZT			2677		// 定投委托状态
#define	JJ_DTXX				2678		// 定投信息
#define	JJ_FXPC				2679		// 风险评测
#define	JJ_QYYG				2680		// 签约员工
#define	JJ_JYYG				2681		// 解约员工
#define JJ_NHSYL			2683		// 年化收益率
#define JJ_XYZT				2684		// 协议状态
#define JJ_BLED				2685		// 保留额度	
#define JJ_BLRQ				2686		// 保留日期
#define	JJ_SHBC				2687		// 赎回步长

//Add by ligaoliang; 金通#4098#
#define	WT_ICON_CANPIN		2689		// 产品介绍（图标
#define WT_CPJS_URL         2690
//Add end;

//___Begin_Modify_by_Tangjiahua_SEC_VER_#872#_[2013/7/12 11:10]
// 约定购回
#define	YDGH_CSJYJE			2700		// 初始交易金额
#define	YDGH_GHJYJE			2701		// 购回交易金额
#define	YDGH_GHQX			2702		// 购回期限
#define	YDGH_GHJYR			2703		// 购回交易日
#define	YDGH_GHLV			2704		// 购回利率
#define	YDGH_ZXGHLV			2705		// 最新购回利率
#define	YDGH_ZXGHR			2706		// 最新购回日
#define	YDGH_ZQSZ			2708		// 证券市值
#define	YDGH_GLCSCJBH		2709		// 关联初始成交编号
#define	YDGH_DBLYBZBL		2710		// 单笔履约保障比例
#define	YDGH_SYGHQX			2712		// 剩余购回期限
#define	YDGH_CPMC			2713		// 产品名称
#define	YDGH_CPQX			2714		// 产品期限
#define	YDGH_DQNLV			2715		// 到期年利率
#define	YDGH_CPZSL			2716		// 产品折算率
#define	YDGH_SXED			2717		// 授信额度
#define	YDGH_ZSL			2718		// 折算率
#define	YDGH_HYLX			2719		// 合约类型
#define	YDGH_SZJ			2720		// 市值价
#define	YDGH_SQGHR			2721		// 申请购回日
#define	YDGH_SQGHLV			2722		// 申请购回利率
#define	YDGH_SQGHJE			2723		// 申请购回金额
#define	YDGH_SJGHR			2724		// 实际购回日
#define	YDGH_SJGHLV			2725		// 实际购回利率
#define	YDGH_SJGHJE			2726		// 实际购回金额
#define	YDGH_CSCJBH			2730		// 初始成交编号
#define	YDGH_SYSXED			2731		// 剩余可用额度
#define	YDGH_GHJYFY			2732		// 购回交易费用
#define	YDGH_GHZJE			2733		// 购回总金额
#define	YDGH_XYJG			2735		// 协议价格
#define	YDGH_HGSL			2736		// 红股数量
#define	YDGH_HLJE			2737		// 红利金额
// 股票质押式回购
#define	ZYSHG_ZSL			2738		// 折算率
#define	ZYSHG_SET_PRICE		2739		// 是否启用公允价格
#define	ZYSHG_DBZSL			2740		// 担保折算率
#define	ZYSHG_TBX			2741		// 担保线
#define	ZYSHG_JJX			2742		// 警戒线
#define	ZYSHG_CZX			2743		// 处置线
#define	ZYSHG_CPTS			2744		// 产品天数
#define ZYSHG_LV			2745		// 产品利率
#define ZYSHG_RCFBH			2746		// 融出方编号
#define ZYSHG_RCFXM			2747		// 融出方姓名
#define ZYSHG_ZQRXM			2748		// 质权人姓名
#define ZYSHG_XYFXBL		2749		// 信用风险比率
#define ZYSHG_WYZCS			2750		// 违约总次数
#define ZYSHG_RCFLX			2751		// 融出方类型
#define ZYSHG_ZQRLX			2752		// 质权人类型
//___End_Modify_by_Tangjiahua_SEC_VER

//add by xuyapeng for #16391#历史成交
#define WT_ICON_LSCJ		2753
//add end

#define	WT_ZJZH				2908		//资金帐号
#define	WT_JYPWD			2909		//交易密码
#define	WT_TXPWD			2910		//通信密码
#define	WT_DEPTNAME			2911		//营业部名称
#define	WT_IP				2912		//营业部IP地址
#define	WT_COMMID			2913		//连接ID
#define	WT_PORT				2914		//营业部端口号
#define WT_CRYPT			2915		//加密方式
#define	WT_GDZHSIGN			2916		//股东帐号标志2916
#define	WT_NUMBER			2917		//请求序号
#define	WT_REQUESTSIGN		2918		//请求标志
#define	WT_RE_TIME			2919		//请求时间
#define	WT_AN_TIME			2920		//应答时间
#define	WT_REQUEST_ID		2921		//请求ID
#define	WT_DATE_BEGIN		2922		//查询起始日期
#define	WT_DATE_END			2923		//查询结束日期
#define	WT_PWDOLD			2924		//旧的密码
#define	WT_PWDNEW			2925		//新的密码
#define	WT_PWDTYPE			2926		//新的密码
#define WT_PAGE_NUM			2927		//查询页码(分页查询)
#define WT_BK_ZZJE			2928		//转帐金额
#define WT_BK_ZZMM			2929		//转帐密码
#define WT_YWBZ				2930		//业务标志，比如是否撤单查询，是否查询当日，是否银证通等
#define WT_FIELD_NAME		2931		//多行查询返回记录的字段名称
#define WT_OPER				2932		//操作员
#define WT_QX  				2933		//权限
#define WT_MAXBUY			2934		//最大买金额
#define WT_MAXSAIL			2935		//最大卖金额
#define WT_MAXTRADE			2936		//最大交易
#define WT_ZJZH_STATUS		2937		//资金帐户的状态 例如ZS_BUSY, ZS_IDLE
#define WT_GROUPNAME		2938		//用户组名称
#define WT_MAIDAN_CF		2939		//埋单满足触发条件，等待处理	0尚未触发 1已经满足触发条件
#define WT_MAIDAN_CFLX		2940		//触发条件类型'0'时间触发，'1'价格触发，'2'大盘成交量触发，'3'大盘指数触发
#define WT_MAIDAN_CFTJ		2941		//埋单触发条件描述，第一个字节描述"与或"逻辑关系，第二个字节大小关系，
										//第三段触发值 逗号隔开："&,>,093000", "&,<,5.45", "|,>,200000"

#define WT_SERIAL_NO		2942		//编号
#define WT_CZQ              2943        //操作员
#define WT_SQRQ             2944        //申请日期
#define WT_LSH              2945        //委托流水号
#define WT_ZT               2946        //状态
#define WT_END_DATE         2947        //截止日期
#define WT_SQJE             2948        //申请金额
#define WT_CSRQ             2949        //产生日期

#define	WT_ZCJK_ID			2950		//资产监控ID	
#define	WT_ZCJK_NAME		2951		//监控名称		
#define	WT_ZCJK_JKMM		2952		//监控密码	    
#define	WT_ZCJK_BEG_DATE	2953		//监控起始日期	
#define	WT_ZCJK_END_DATE	2954		//监控终止日期	
#define	WT_ZCJK_DYBL		2955		//抵押比例		
#define	WT_ZCJK_JKZC		2956		//监控资产		
#define WT_ZCJK_DYZC		2957		//抵押资产		
#define	WT_ZCJK_DKZC		2958		//贷方资产		
#define	WT_ZCJK_JJZC		2959		//警戒线		
#define	WT_ZCJK_PCZC		2960		//平仓线		
#define	WT_ZCJK_DKLL		2961		//贷款利率		
#define	WT_ZCJK_LLQX		2962		//利率期限		
#define	WT_ZCJK_LXZE		2963		//利息总额		
#define	WT_ZCJK_YFLX		2964		//已付利息		
#define	WT_ZCJK_QFLX		2965		//欠付利息		
#define	WT_ZCJK_DBF			2966		//担保费		
#define	WT_ZCJK_SXF			2967		//手续费		
#define	WT_ZCJK_STATUS		2968		//监控状态		
#define WT_ZCJK_ZCBL		2969		//占监控比例	
#define WT_ZCJK_NOTE		2970		//备注			
#define WT_ZJYE				2971		//资金余额		
#define WT_ZJZH_ZZC			2972		//总资产		
#define WT_ST_ZSZ			2973		//总市值		
#define WT_ZCJK_CURRENCY	2975		//监控币种

#define WT_DEPT_ID			2976		//营业部ID，送给委托主站做校验通信密码用
#define WT_ZCJK_INDEX		2977		//监控序号
#define WT_CERT_NAME		2978		//帐户证书绑定的证书名
#define WT_HYBH				2998		//合约编号 add by xuyapeng

#define WT_UID				3001		//唯一ID，  "UID"		//以下ID用于CHexinPacket和CTransMidData的转换，而CTransMidData又要和DBF_ASK挂钩
#define WT_LOGID			3002		//日志ID，  "LOGID"
#define WT_SHZH				3007		//上海帐号，"SHZH"
#define WT_SZZH				3008		//深圳帐号，"SZZH"
#define WT_EXTEND			3009		//扩展字段，"EXTEND"
#define WT_CWXX				3010		//错误信息，"CWXX"
#define WT_REQTYPE			3011		//请求类别，"REQTYPE"
#define WT_ANSTYPE			3012		//应答标志，"ANSTYPE"
#define WT_GDMM				3013		//股东密码，"GDMM"
#define WT_JJZH				3014		//基金帐户，"JJZH"
#define WT_WTJG				3015		//委托价格，"WTJG"
#define WT_WTSL				3016		//委托数量，"WTSL"
#define WT_PRI_EXP			3017		//未命名，  "PRI_EXP"
#define WT_SETCODE			3018		//市场代码，"SETCODE"
#define WT_MMLB				3019		//买卖类别，"MMLB"

#define WT_GDZH_LIST        3020        //短信股东帐号串
#define WT_MOBLIENO         3021        //手机号码
#define WT_SPCODE           3022        //各地联通或移动的接入代码
#define WT_MAIDAN_OPTION	3025		//埋单触发选项，第一个字节，是否立刻发送'0'否'1'是
#define	WT_WTJG_NAME		3026		//委托价格（名称）
#define	WT_AUTO_SEND		3027		//自动发送
#define WT_MRXX				3028		//默认选项
//**********有冲突*********
#define WT_THTS				3029		//推后天数
#define WT_ZQTS_MAX			3029		//最大展期天数
//*********end********
#define WT_SGGM				3030		//申购规模
#define WT_ZHXW				3031		//帐号席位
#define WT_RZRQ_MARK		3032		//保留，用于HQFusion功能中的特殊用途，在融资融券持仓中加入标记
#define WT_XYL_NSYL			3033		//下一轮年收益率
#define WT_NOTFRESH_ZXJG	3034		//不更新某些代码的市价

//表ID定义开始
#define  WT_LIST_BEGIN		3108

#define	 ZJZHB_ID			3109		//资金帐户表
#define	 GDZHB_ID			3110		//股东帐户表
#define	 REQUEST_ID			3111		//委托请求表
#define	 LISTVIEW_ID		3112		//视图格式表
#define  MAIDAN_ID			3113		//预埋单表
#define  KYGDZHB_ID			3114		//操作员可用帐号表
#define  YHQXB_ID			3115		//用户权限表
#define  ZJYEB_ID			3116		//资金余额表
#define  GDZHFZB_ID			3117		//股东帐户分组表
#define  ZHZXXB_ID			3118		//帐户组信息表
#define  YYBPZB_ID			3119		//营业部配置表
#define  ZCJKB_ID			3120		//资产监控表
#define  ZCJK_ZJZHB_ID		3121		//资产监控对应资金帐号表
#define  MAIDAN_CFTJB_ID	3122		//埋单触发条件表
#define	 BankB_ID			3123		//转帐银行表
#define  TEMPB_ID			3199		//临时表

#define  WT_LIST_END		(WT_LIST_BEGIN + 100)
#define  WT_DBMID_BEGIN		(WT_LIST_END + 1) //3209

//选择数据库的优先级是先DBMID_DBFLAG,然后在不能判断的情况下根据存储过程名来判断

#define	 DBMID_DBFLAG		 3210		//连接数据库类型
#define  DBMID_SQL			 3211		//需要执行的SQL语句或存储过程
#define  DBMID_RETTYPE		 3212		//请求返回类型 HXD  HD1
#define  DBMID_RETCODE		 3213		//请求返回码 0 成功 其他失败
#define  DBMID_RETMSG		 3214		//请求返回信息 DBMID_RETCODE不为0时有效
#define  DBMID_RETDATA		 3215		//请求返回数据
#define  DBMID_SPNAME		 3216		//存储过程名
#define  DBMID_BINARY		 3217		//二进制数据更新时用来存放数据
#define  DBMID_TABLE		 3218		//二进制数据更新时的数据表名
#define  DBMID_FIELD		 3219		//二进制数据更新时的数据字段名
#define  DBMID_FILTER		 3220		//二进制数据更新时定位数据表中的位置的过滤条件

//以下定义的数据项可以传到数据库处理中间件，但是数据库处理中间件不处理只是原样返回
//各个请求数据程序可以根据需要添加

#define  DBMID_REQUID		3240		//请求ID
#define  DBMID_PTRWND		3241		//请求窗口指针

#define  WT_DBMID_END		(WT_DBMID_BEGIN + 100)

////sz/2003/08/11短信的ID
#define  WT_MESSAGE_BEGIN    (WT_DBMID_END + 1) //3310

#define  WT_MESSAGE_CONTENT		(WT_MESSAGE_BEGIN + 1) //3311 短信定制内容
#define  WT_MESSAGE_MOBILE		(WT_MESSAGE_BEGIN + 2) //3312 注册手机号码
#define  WT_MESSAGE_CONID		(WT_MESSAGE_BEGIN + 3) //3313 短信注册验证ID
#define  WT_MESSAGE_INFO		(WT_MESSAGE_BEGIN + 4) //3314 短信内容
#define  WT_MESSAGE_LINKID		(WT_MESSAGE_BEGIN + 5) //3315 联通过来的验证ID，保留
#define  WT_MESSAGE_SERVICEID	(WT_MESSAGE_BEGIN + 6) //3316 短信业务ID
#define  WT_MESSAGE_SPCODE		(WT_MESSAGE_BEGIN + 7) //3317 手机SPCODE
#define  WT_MESSAGE_SPID		(WT_MESSAGE_BEGIN + 8) //3318 手机SPID（联通1、移动2）
#define  WT_MESSAGE_SP			(WT_MESSAGE_BEGIN + 9) //3319 手机SP接入号

#define  WT_MESSAGE_END      (WT_MESSAGE_BEGIN + 100) //3410
/////短信的定制内容
#define  MG_CJHB        (long)0x0001         //1  单次成交回报
#define  MG_CJHBC       (long)0x0002         //2  持续成交回报
#define  MG_CJHBR       (long)0x0004         //3  每日成交回报
#define  MG_ZCZKR       (long)0x0008         //5  每日资产状况
#define  MG_ZCZKZ       (long)0x0010         //4  每周资产状况
#define  MG_ZQTZ        (long)0x0020         //6  中签通知
#define  MG_ZHJK        (long)0x0040         //7  被盗通知(账户监控)
#define  MG_CCMX        (long)0x0080         //8  每日持仓明细
#define  MG_CCMXZ       (long)0x0100         //9  每周持仓明细
#define  MG_DZDZR       (long)0x0200         //10 每日电子对账单
#define  MG_DZDZZ       (long)0x0400         //11 每周电子对账单
#define  MG_YYBGG       (long)0x0800         //12 营业部公告

//////////////////////////////////////////////////////////////////////////
//委托网关程序数据定义
#define WT_GW_BEGIN			(WT_MESSAGE_END + 1)	//3411

#define	WT_GW_DEPT_NO		3411			//营业部编号、由我们自定义
#define	WT_GW_DEPT_ID		3412			//营业部ID，由营业部设置，和普通下单的ID意义相同
#define	WT_GW_DEPT_IP		3413			//营业部IP
#define	WT_GW_DEPT_PORT		3414			//营业部端口
#define	WT_GW_USER_ID		3415			//用户ID
#define	WT_GW_USER_ACCOUNT	3416			//用户登录帐号
#define	WT_GW_USER_TXMM		3417			//用户通讯密码
#define	WT_GW_USER_JYMM		3418			//用户交易密码
#define	WT_GW_REQUEST_DATA	3419			//用户请求数据包，现在为CXiaDanRequest2结构
#define	WT_GW_RET_CODE		3420			//请求返回码
#define	WT_GW_RET_MSG		3421			//请求返回信息
#define	WT_GW_RET_DATA		3422			//请求返回数据
#define WT_GW_PACKET_ID		3423			//数据包ID号
#define WT_GW_MOBILE_ID		3424			//Mobile用户ID号
#define	WT_GW_ACCOUNT_TYPE	3425			//用户登录帐号类型
#define WT_MOBILE_SIGN		3426			//手机用户的身份号(具有唯一性)
#define WT_GW_OPTION		3427			//附加信息  
	//OPTION 定义
	#define OP_NOBUFFER		0x0001			//不使用缓冲数据
	#define OP_KILLME		0x0002			//删除当前用户
	#define OP_VERCOMM		0x0004			//只校验通讯密码
	#define OP_USECERT		0x0008			//通讯密码使用证书指纹
	#define OP_VERUSER		0X0010			//只是校验用户
	#define OP_ADDMOBILE	0x0020			//给账号帮定手机号码
	#define OP_USEDEFTXMMM	0x0040			//强制主站使用默认通讯密码
	#define OP_USE_KSAPI	0x0080			//KSAPI
	//
#define WT_CONDUCT_THREAD   3428			//数据处理线程
#define WT_GW_DYNPWD		3429			//动态口令
#define WT_GW_BACK_SERVER	3430			//营业部备份地址 格式  地址1:端口1|地址2:端口2|...
#define WT_LANGUAGE			3431			//语言类别
#define	WT_GW_END			(WT_GW_BEGIN + 100)		//3511

//行情、下单、理财交互数据ID定义
#define WT_TD_BEGIN			(WT_GW_END + 1)			//3512

#define WT_TD_XD_REPLY		3512			//下单请求的返回数据，是CXiaDanReply的结构方式

#define WT_TD_END			(WT_TD_BEGIN + 100)		//3612
//

//委托扩展定义
#define		WT_NEW_ID_BEGIN		 (WT_TD_END + 1)		//3613

#define		WT_BK_OPTION			3614					// 查询银行选项
#define		WT_KEY_COL				3615					// 关键列
#define		WT_YKBL					3616					// 盈亏比例
#define		WT_GZBZQ_KYSL			3617					// 标准券可用数
#define		WT_GZBZQ_LBSM			3618					// 标准券类别
#define		WT_YX_QSRQ				3619					// 有效起始日期
#define		WT_YX_JZRQ				3620					// 有效截止日期
#define		WT_LICENCE				3621					// 用户协议

#define		WT_MRDJSL				3622					// 买入冻结数量
#define		WT_MCDJSL				3623					// 卖出冻结数量
#define		WT_ZRSPSZ				3624					// 昨日收盘市值

#define		WT_MRDJJE				3625					// 买入冻结金额
#define		WT_MCDJJE				3626					// 卖出冻结金额
#define		WT_BRCQJE				3627					// 本日存取金额
#define		WT_KRZJE				3628					// 可融资金额
#define		WT_WQSJE				3629					// 未清算金额

#define		WT_STATUS				3630					// 委托状态

#define		WT_LS_SJ				3631					// 发生时间
#define		WT_ZMYE					3632					// 帐面余额
#define		WT_WQSSL				3633					// 未清算数量
#define		WT_WDZJE				3634					// 未到帐金额
#define		WT_GMLL					3635					// 购买力量
#define		WT_KJYJE				3636					// 可交易金额
#define		WT_WTLY					3637					// 委托来源
#define		WT_JYPB					3638					// 交易盘别
#define		WT_ZRSP					3639					// 昨日收盘

#define		WT_RZRQ_RZFZ			3641					// 融资负债
#define		WT_RZRQ_LX				3642					// 负债利息
#define		WT_RZRQ_RQFZ			3643					// 融券负债
#define		WT_RZRQ_FY				3644					// 负债费用
#define		WT_RZRQ_HKFS			3645					// 还款方式（预留）
#define		WT_RZRQ_RZED			3646					// 融资额度（可融资额度）
#define		WT_RZRQ_RQED			3647					// 融券额度（可融券额度）
#define		WT_RZRQ_YYRZ			3648					// 预约融资
#define		WT_RZRQ_DBZC			3649					// 担保资产
#define		WT_RZRQ_FZZE			3650					// 负债总额
#define		WT_RZRQ_BRFH			3651					// 本日返还
#define		WT_RZRQ_BRRQ			3652					// 本日融券
#define		WT_RZRQ_RQXE			3653					// 融券限额（帐户最大融资额度）
#define		WT_RZRQ_RZXE			3654					// 融资限额（帐户最大融券额度）
#define		WT_RZRQ_ZKBL			3655					// 折扣比率
#define		WT_RZRQ_ZCGD			3656					// 转出股东
#define		WT_RZRQ_ZRGD			3657					// 转入股东
#define		WT_RZRQ_HZFX			3658					// 划转方向
#define		WT_RZRQ_HZSL			3659					// 划转数量
#define		WT_RZRQ_KYBZJ			3660					// 可用保证金
#define		WT_RZRQ_QSJE			3661					// 清算金额
#define		WT_RZRQ_FZJE			3662					// 负债金额
#define		WT_RZRQ_FZSL			3663					// 负债数量
#define		WT_RZRQ_FZLL			3664					// 负债利率
#define		WT_RZRQ_YHKBJ			3665					// 已还款本金
#define		WT_RZRQ_YHKLX			3666					// 已还款利息
#define		WT_RZRQ_YHKSL			3667					// 已还款数量
#define		WT_RZRQ_GHJZRQ			3668					// 归还截止日期
#define		WT_RZRQ_ZHGHRQ			3669					// 最后归还日期

#define		WT_ZRSP_SZ				3670					// 昨日收盘市值

#define		WT_RZRQ_RQQLSL			3671					// 融券权利数量
#define		WT_RZRQ_RQQLJ			3672					// 融券权利金
#define		WT_RZRQ_WCDBBL			3673					// 维持担保比例
#define		WT_RZRQ_RZLL			3674					// 融资利率
#define		WT_RZRQ_RQLL			3675					// 融券利率
#define		WT_RZRQ_KRED			3676					// 可融额度
#define		WT_RZRQ_YRED			3677					// 已融额度

// 20080509 zhuyanjun 
// 这两个字段定义重复了。新老两个版本增加字段的时候没注意，现在发现新的版本不能处理WT_INTEREST字段了。
// 股票市值修正不需要显示的，为了兼容新老版本，把3678默认名称设为：用户权益
#define		WT_INTEREST				3678					
#define		WT_GPSZ_FIX				3678					// 股票市值修正；主站计算市值与柜台返回市值的差

#define		WT_WT_DDLX				3680					// 订单类型：比如市价委托、普通委托等
#define		WT_INIT_DATE			3681					// 初始化日期
#define		WT_SQBH					3682					// 申请编号
#define		WT_JJ_SGJE				3683					// 基金申购金额
#define		WT_FUND_DATE			3684					// 扣款日期
#define		WT_DEAL_DATE			3685					// 处理日期
#define		WT_DEAL_FLAG			3686					// 处理标志
#define		WT_FAIL_TIME			3687					// 累计失败次数
#define		WT_FAIL_TIME_ZJ			3688					// 失败次数，用于自动补款

#define		WT_GZLX					3689					// 国债利息
#define		WT_USERID				3690					// 用户名
#define		WT_USERNAME				3691					// 用户昵称

#define		WT_LZDM					3692					// 篮子代码
#define		WT_LZMC					3693					// 篮子名称
#define		WT_CFGDM				3694					// 成份股代码
#define		WT_CFGMC				3695					// 成份股名称
#define		WT_CFGSL				3696					// 成份股数量
#define		WT_KSGSL				3697					// 可申购数量
#define		WT_MRSL					3698					// 买入数量
#define		WT_TDBZ					3699					// 替代标志(0禁止，1允许，2必须)
#define		WT_YJBL					3700					// 溢价比率
#define		WT_XJTDJE				3701					// 现金替代金额
#define		WT_KMCSL				3702					// 可卖数量
#define		WT_MCSL					3703					// 卖出数量

#define		WT_GPLB					3704					// 股票类别
#define		WT_DWSL					3705					// 单位数量
#define		WT_MRJE_LJ				3707					// 累计买入金额
#define		WT_FL_YHS				3708					// 印花税
#define		WT_GDFY					3709					// 固定费用
#define		WT_ZJ_SJJE				3710					// 实际金额

#define		JJ_PZDM					3711					// 基金品种代码
#define		JJ_FXJB					3712					// 基金风险级别
#define		JJ_JJSZ					3713					// 基金市值
#define		JJ_ZKL					3714					// 基金折扣率

#define		WT_SOLICITED			3715					// 投资建议

#define		JJ_SGYS					3716					// 申购月数
#define		JJ_PZMC					3717					// 品种名称

#define		WT_RZRQ_HQSL			3718					// 还券数量
#define		WT_RZRQ_HKJE			3719					// 还款金额
#define		WT_RZRQ_RZYL			3720					// 融资盈利(折)
#define		WT_RZRQ_RQYL			3721					// 融券盈利(折)
#define		WT_RZRQ_RQJE			3722					// 融券金额
#define		WT_RZRQ_RZJE			3723					// 融资金额
#define		WT_RZRQ_RQBZJ			3724					// 融券保证金
#define		WT_RZRQ_RZBZJ			3725					// 融资保证金
#define		WT_XJZC					3726					// 现金资产
#define		WT_RZRQ_RZSZ			3727					// 融资市值
#define		WT_RZRQ_ZYZQSZ			3728					// 自有证券市值
#define		WT_RZRQ_QCFZSL			3729					// 期初负债数量
#define		WT_RZRQ_DQFZSL			3730					// 当前负债数量
#define		WT_RZRQ_QCFZJE			3731					// 期初负债金额
#define		WT_RZRQ_DQFZJE			3732					// 当前负债金额
#define		WT_MRJE					3733					// 买入金额
#define		WT_MCJE					3734					// 卖出金额
#define		WT_RZRQ_YYED			3735					// 预约额度
#define		WT_RZRQ_WYED			3736					// 未用额度
#define		WT_RZRQ_EDLX			3737					// 额度类型
#define		WT_RZRQ_BDQED			3738					// 变动前额度
#define		WT_RZRQ_BDHED			3739					// 变动后额度
#define		WT_RZRQ_KCRQ			3740					// 开仓日期
#define		WT_RZRQ_PCRQ			3741					// 平仓日期
#define		WT_JYXW					3742					// 交易席位
#define		WT_CDSL					3743					// 撤单数量
#define		WT_RZRQ_FZLB			3744					// 负债类别
#define		WT_RZRQ_RZFY			3745					// 融资费用
#define		WT_RZRQ_RQFY			3746					// 融券费用
#define		WT_RZRQ_RZLX			3747					// 融资利息
#define		WT_RZRQ_RQLX			3748					// 融券利息
/****************************************************************************************/
#define		WT_RZRQ_FZBJ			3887					// 融资负债本金
#define		WT_RZRQ_YQLX			3888					//融资逾期利息
#define		WT_RZRQ_YQFY			3889					//融券逾期费用
#define		WT_RZRQ_LXFX			3891					//融资逾期利息罚息
#define		WT_RZRQ_FYFX			3892					//融券逾期费用罚息

#define		WT_WTPH					3749					// 委托批号
#define		WT_YJTJ					3750					// 预警条件
#define		WT_CFSJ					3751					// 触发时间
#define		WT_CFJG					3752					// 触发价格
#define		WT_SCSJ					3753					// 生成时间
#define		WT_INDEX				3754					// 编号

#define		WT_ZTSL					3755					// 在途数量
#define		WT_JYQX					3756					// 交易权限

#define		WT_ZCZH					3757					// 转出账户
#define		WT_ZRZH					3758					// 转入账户
#define		WT_ZZJE					3759					// 转账金额
#define		WT_ZZRQ					3760					// 转账日期
#define		WT_PERIOD_TYPE			3761					// 周期类型（代码）

#define		WT_HTLX					3762					// 合同类型
#define		WT_JYZH					3763					// 交易帐户
#define		WT_ZHLB					3764					// 帐户类别
#define		WT_ZJLB					3765					// 证件类别
#define		WT_ZJHM					3766					// 证件号码
#define		WT_HTSCBZ				3767					// 合同上传标志
#define		WT_HTHDZT				3768					// 合同核对状态
#define		WT_GLR_HTHDZT			3769					// 管理人合同核对状态
#define		WT_TGJG_HTHDZT			3770					// 托管机构合同核对状态
#define		WT_TGJG_JGDM			3771					// 托管机构代码

#define		WT_CZLB_CODE			3772					// 操作代码
#define		WT_PERIOD_NAME			3773					// 周期类型（名称）

#define		WT_QMLX					3774					// 期满类型
#define		WT_QMCS					3775					// 期满参数

#define		WT_SSCB					3776					// 实时成本
#define		WT_SSSY					3777					// 实时收益

#define		WT_TZYT					3778					// 投资用途
#define		WT_QMLX_NAME			3779					// 期满类型（名称）

#define		WT_SPJG					3780					// 上破价格
#define		WT_XPJG					3781					// 下破价格

#define		WT_CLRQ					3782					// 成立日期
#define		WT_FXRQ					3783					// 发行日期
#define		JJ_SHZJDZTS				3784					// 赎回资金到帐天数
#define		JJ_MZ					3785					// 基金面值
#define		JJ_MIN_CYFE				3786					// 基金最低持有份额
#define		JJ_MAX_SHSL				3787					// 赎回上限

#define		WT_MIN_GRMR				3788					// 个人买入上限
#define		WT_MAX_GRMR				3789					// 个人买入下限
#define		WT_MIN_FRMR				3790					// 法人买入上限
#define		WT_MAX_FRMR				3791					// 法人买入下限
#define		WT_MAX_FRCYBL			3792					// 法人最高持有比例
#define		WT_MIN_GRRGFS			3793					// 个人最低认购份数
#define		WT_MAX_GRCYBL			3794					// 个人最高持有比例
#define		JJ_JJLX					3795					// 基金类型

#define		WT_RZRQ_WCLPCCL			3796					// 融资融券维持率平仓策略
#define		WT_RZRQ_HYPCCL			3797					// 融资融券到期合约平仓策略
#define		WT_RZRQ_HTPCCL			3798					// 融资融券到期合同平仓策略
#define		WT_RZRQ_SFPCCL			3799					// 融资融券司法平仓策略
#define		WT_RZRQ_ZQTZPCCL		3800					// 融资融券证券调整平仓策略
#define		WT_RZRQ_PCTZTJ			3801					// 融资融券平仓停止条件

#define		WT_PKSL					3802					// 盘口数量
#define		WT_PKFE					3803					// 盘口份额
#define		WT_TDBZ_NAME			3804					// 替代标志（名称）
#define		WT_MRJG					3805					// 买入价格
#define		WT_MCJG					3806					// 卖出价格

#define		WT_MAC					3807					// MAC地址
#define		WT_HWINFO				3808					// 硬件信息

#define		WT_JJ_SHFE				3809					// 基金赎回份额
#define		WT_JJ_JEBZ				3810					// 基金巨额标志
#define		WT_JJ_JEBZ_NAME			3811					// 基金巨额标志（名称）

#define		WT_XWH					3812					// 席位号（三板委托）
#define		WT_YDH					3813					// 约定号（三板委托）
#define		WT_LXFS					3814					// 联系方式（三板委托）

#define		WT_YJTJ_NAME			3815					// 预警条件（名称）

#define		WT_SQYY					3816					// 申请原因
#define		WT_SHRQ					3817					// 审核日期
#define		WT_SHZT					3818					// 审核状态

#define		WT_RZRQ_RZSL			3819					// 融资数量
#define		WT_RZRQ_RQSL			3820					// 融券数量
#define		WT_XYDJ					3821					// 信用等级
#define		WT_DJRQ					3822					// 登记日期
#define		WT_XGRQ					3823					// 修改日期
#define		WT_RZRQ_RZSXED			3824					// 融资授信额度
#define		WT_RZRQ_RQSXED			3825					// 融券授信额度
#define		WT_DRFJYFY				3826					// 当日非交易费用
#define		WT_BGRQ					3827					// 变更日期
#define		WT_PCCL					3828					// 平仓策略
#define		WT_RZRQ_RZYJLX			3829					// 融资预计利息
#define		WT_RZRQ_RQYJLX			3830					// 融券预计利息
#define		WT_RZRQ_DBXS			3831					// 担保系数
#define		WT_YXRQ					3832					// 有效日期
#define		WT_ZBCS					3833					// 追保次数
#define		WT_PCCS					3834					// 平仓次数
#define		WT_ZBJE					3835					// 追保金额
#define		WT_SYQX					3836					// 剩余期限

#define		WT_ZJ_KYHKJE			3837					// 可用还款金额
#define		WT_ZJ_JZC				3838					// 净资产
#define		WT_RZRQ_QTFZ			3839					// 其他负债

#define		WT_XSLS					3840					// 显示列数，用于把资金列表的数据，显示成静态文本控件方式的列数
#define		WT_XSLK					3841					// 显示列宽

#define		WT_RZRQ_KQBZJ			3842					// 可取保证金
#define		WT_RZRQ_YJDBBL			3843					// 预计维持担保比例
#define		WT_RZRQ_DRMQHKJE		3844					// 当日卖券还款金额
#define		WT_RZRQ_RZFZ_YCJ		3845					// 融资负债(已成)
#define		WT_RZRQ_RZFZ_WCJ		3846					// 融资负债(未成)
#define		WT_RZRQ_RQFZ_YCJ		3847					// 融券负债(已成)
#define		WT_RZRQ_RQFZ_WCJ		3848					// 融券负债(未成)
#define		WT_RZRQ_RZYK			3849					// 融资盈亏
#define		WT_RZRQ_RQYK			3850					// 融券盈亏
#define		WT_RZRQ_MQHKJE			3851					// 卖券还款金额
#define		WT_RZRQ_RQFZGH			3852					// 融券负债归还
#define		WT_RZRQ_RZEDGLF			3853					// 融资额度管理费
#define		WT_RZRQ_HTSXED			3854					// 合同授信额度
#define		WT_RZRQ_RZKYSXED		3857					// 融资可用授信额度
#define		WT_RZRQ_RQKYSXED		3858					// 融券可用授信额度
#define		WT_RZRQ_SXXS			3859					// 授信系数
#define		WT_RZRQ_XYGLFL			3860					// 信用管理费率
#define		WT_RZRQ_SXSQLB			3861					// 授信申请类别
#define		WT_RZRQ_LXJSFS			3862					// 利息计算方式
#define		WT_RZRQ_SHJG			3863					// 审核结果
#define		WT_RZRQ_SHYJ			3864					// 审核意见
#define		WT_RZRQ_JGSM			3865					// 结果说明
#define		WT_RZRQ_PJRQ			3866					// 评级日期
#define		WT_RZRQ_PJFS			3867					// 评级分数
#define		WT_RZRQ_XYDJ			3868					// 信用等级
#define		WT_RZRQ_XYGLFY			3869					// 信用管理费用
#define		WT_RZRQ_ZSL				3870					// 折算率
#define		WT_RZRQ_KSFS			3871					// 开始分数
#define		WT_RZRQ_JSFS			3872					// 结束分数
#define		WT_RZRQ_LLLXFW			3873					// 利率类型范围
#define		WT_RZRQ_RZSYLLFD		3874					// 融资使用利率浮动
#define		WT_RZRQ_RQSYLLFD		3875					// 融券使用利率浮动
#define		WT_RZRQ_RZXYZYLL		3876					// 融资信用占用利率
#define		WT_RZRQ_RQXYZYLL		3877					// 融券信用占用利率
#define		WT_RZRQ_RZEDLLFD		3878					// 融资额度利率浮动
#define		WT_RZRQ_RQEDLLFD		3879					// 融券额度利率浮动
#define		WT_RZRQ_RZFZ_HIS		3880					// 历史融资负债
#define		WT_RZRQ_RQFZ_HIS		3881					// 历史融券负债
#define		WT_RZRQ_RZHTSXED		3882					// 融资合同授信额度
#define		WT_RZRQ_RQHTSXED		3883					// 融券合同授信额度
#define		WT_RZRQ_SQZJE			3884					// 尚欠总金额
#define		WT_RZRQ_SQJE			3885					// 尚欠金额
#define		WT_RZRQ_SXZED			3886					// 授信总额度
#define		WT_LC_CFZT				3887					// 触发状态
#define		WT_LC_CFJE				3888					// 触发金额
#define     WT_LICENCE_AGREE        3889                    // 是否接爱协议内容说明
#define		WT_IS_DQZH				3890					// 是否当期组合(JT)
#define		WT_TG_RQFZHZ			3891					// （中山直接还券）由于中山直接还券界面负债列表中的负债数量已经是汇总后的结果，特加此列WT_TG_RQFZHZ，如果有这一列，那么通过这一行判断应显示的负债数量
#define		WT_LJ_WHJE				3892					// 累计未还金额

//************************************以下ID存在冲突，使用时请注意，保证不要让他们同时出现**************************************************
#define		WT_RZRQ_KZCDBZC			3893					// 可转出担保资产
#define		WT_RZRQ_RQMCSDJE		3894					// 融券卖出所得金额
#define		WT_RZRQ_RQEDDJ          3895					// 融券额度冻结
#define		WT_RZRQ_RZBJ			3896					// 融资本金
#define		WT_RZRQ_YFRQSZ			3897					// 应付融券市值
#define		WT_ZRT_YYQ_ZL			3898					// 预约券总量
#define		WT_ZRT_YYQ_KYSL			3899					// 预约券可用数量

#define		WT_FYFZ					3893
#define		WT_FYFZ_LX				3894
#define		WT_QTFZ					3895
#define		WT_QTFZ_LX				3896
#define     WT_NEW_ZZC				3897					//新的总资产字段，供金通使用，对应需求#5582#
#define		WT_ZCSX					3898
#define		WT_DZHT_CZ				3899					// 电子合同操作
//******************************************end*******************************************************************************
#define		WT_DZHT_CPSM			3900					// 电子合同产品说明
#define		WT_DZHT_FXJS			3901					// 电子合同风险揭示
#define		WT_DZHT_CPHT			3902					// 电子合同产
#define		WT_DZHT_CPSMURL			3903					// 电子合同产品说明
#define		WT_DZHT_FXJSURL			3904					// 电子合同产品说明
#define		WT_DZHT_CPHTURL			3905					// 电子合同
#define     WT_CSJE					3906					// 委托初始金额
#define		WT_HBLYB				3907					// 合笔履约比
#define		WT_GHRQ					3908					// 购回日期
#define     WT_GHLL					3909					// 购回利率
#define		WT_GHJE					3910					// 购回金额
//****************************************以下ID存在冲突，请谨慎使用***************************************************
#define		WT_RZZFZ				3911					// 融资总负债 
#define		WT_CHECKBOX_MODE		3911					// 列表复选框状态
#define		WT_RGXE					3911					// 最小金额
#define		WT_RQXF					3912					// 融券息费
#define		WT_MRXE					3912
//****************************************end***************************************************
#define		WT_MCXE					3913
#define		WT_SSDM					3914					// 申赎代码
#define		WT_DZJE					3915					// 递增金额
#define		WT_XYBH					3916					// 协议编号
#define		WT_RZXF					3917					// 融资息费
//********重复定义****
#define		WT_YHRQSL				3918					// 应还融券数量

#define		RG_MIN					3918					// 认购最低限量
#define		RG_STEP					3919					// 认购数量变动单位
#define		RG_MAX					3920					// 认购最高限量
#define		RG_DR_MAX				3921					// 当日认购累计最高限量
#define		WT_ZYFY					3920					// 占用费用
#define		WT_SYFY					3921					// 使用费用
#define		PRICE_MIN				3918					// 价格下限
#define		PRICE_STEP				3919					// 价格上限
#define		PRICE_MAX				3920					// 价差
//*********end

#define		SG_MIN					3922					// 申购最低限量
#define		SG_STEP					3923					// 申购数量变动单位
#define		SG_MAX					3924					// 申购最高限量
#define		SG_DR_MAX				3925					// 当日申购累计最高限量
#define		SH_MIN					3926					// 赎回最低限量
#define		SH_STEP					3927					// 赎回数量变动单位
#define		SH_MAX					3928					// 赎回最高限量
#define		SH_DR_MAX				3929					// 当日赎回累计最高限量
#define		WT_SXBL					3930					// 上限比例
#define		WT_ZJBL					3931					// 资金比例
#define		WT_FPZJ					3932					// 分配资金
#define		WT_LL					3933					// 利率

//__Add_by_lirenbo_SEC_VER_<[10306]> [恒泰－委托需求]基金评测系统的个性需求_BEGIN  [2014-9-26 17:44]
#define		WT_DZHT_ZJLY			3934					// 电子合同资金来源
#define		WT_DZHT_TZZSM			3935					// 电子合同投资者申明
#define		WT_DZHT_ZJLYURL			3936					// 电子合同资金来源 URL
#define		WT_DZHT_TZZSMURL		3937					// 电子合同投资者申明 URL
//__Add_by_lirenbo_SEC_VER_<[10306]>END
//add_by_zhangqizeng_[55993]_东北增加电子协议展示_20170221
#define		WT_DZHT_DXXY			3938					// 代销协议
#define		WT_DZHT_DXXYURL			3939					// 代销协议URL
//end_by_zhangqizeng_[55993]_东北增加电子协议展示_20170221
//add_by_zhangqizeng_[58705]_万联证券_20170519
#define		WT_JJ_SDXQRS			3940					// 适当性确认书
#define		WT_JJ_SDXQRSURL			3941					// 代销协议URL
#define     CMD_JJ_CX_SDXQRS       _T("jj_cx_sdxqrs")       // 查询适当性确认书
#define		WT_JJ_FXJSCODE			3942					// 风险揭示代码

//end_by_zhangqizeng_[58705]_万联证券_20170519
#define		WT_GGQQ_HYBM			3950					// 8位合约编码、期权交易代码
#define		WT_GGQQ_HYMC			3951					// 合约名称、期权名称
#define		WT_GGQQ_HYLX			3952					// 合约类型、期权类别
#define		WT_GGQQ_XQRQ			3953					// 行权日期
#define		WT_GGQQ_XQJG			3954					// 行权价格
#define		WT_GGQQ_QQCCLB			3955					// 期权持仓类别(hs)
#define		WT_GGQQ_CCFX			3956					// 持仓方向
#define		WT_GGQQ_BDBZ			3957					// 备兑标志
#define		WT_GGQQ_HYDW			3958					// 合约单位
#define		WT_GGQQ_XWH				3959					// 席位号
#define		WT_GGQQ_XDXWH			3960					// 下单席位号
#define		WT_GGQQ_HYJYDM			3961					// 合约交易代码
#define		WT_GGQQ_DQRQ			3962					// 合约到期日
#define		WT_GGQQ_ZHJYR			3963					// 合约最后交易日
#define		WT_GGQQ_DWBZJ			3964					// 单位保证金
#define		WT_GGQQ_TPBZ			3965					// 停牌标志
#define		WT_GGQQ_HYZDZDY1		3966					// 合约字段自定义1
#define		WT_GGQQ_HYZDZDY2		3967					// 合约字段自定义2
#define		WT_GGQQ_HYZDZDY3		3968					// 合约字段自定义3
#define		WT_GGQQ_YWLB			3969					// 业务类别，隐藏列，值如mrkc mrpc mckc

#define		WT_RZRQ_CHYXJ			3961					//融资融券偿还优先级

#define		WT_CTP_ZRCC				3970					//昨日持仓数量
#define		WT_CTP_ZRCCDJ			3971					//昨日持仓冻结数量
#define		WT_CTP_JRSSCC			3972					//今日申赎持仓数量
#define		WT_CTP_JRSSCCDJ			3973					//今日申赎持仓冻结数量

#define     WT_RZRQ_GJFZZE			3160					//国金负债总额
#define     WT_RZRQ_GJFZZLX			3161					//国金负债总利息
#define		WT_NEW_ID_END			(4000)					//4000


/////////////////////////////////////////////////////////////////////////////
//自定义类数据库文件数据结构
//高两位代表对齐方式
#define	DD_MASK			0x3F
#define	DD_LEFT			0x00		//左对齐
#define	DD_RIGHT		0x80		//右对齐
#define	DD_CENTER		0x40		//对中

#define DD_KEY			0x20		//本列是关键列，可用于行检索
#define DD_HIDE			0x10		//本列不显示

#define DD_FIELD_NAME	0x01		//本列接口程序提供列标题
#define DD_ICON			0x02		//图标类型

struct DbFieldDescr
{
	unsigned short	m_nType;		//数据类型和数据项
	unsigned char	m_cFormat;		//对齐方式(高2位)
	unsigned char	m_cLength;		//CHAR - 数据长度
									//其他 - 整数部分长度(高4位)和小数部分长度(低4位)
									//对于整型，如果指定‘小数部分长度’，同时代表
									//显示比例，如指定‘小数部分长度’为 3，表示原数据
									//除以1000，并保留3位小数显示。
};

//如果DTE_MEMO字段，有每条记录的长度还是定长的，MEMO数据放在文件的尾部。
//对于DTE_MEMO字段类型，数据长度＝8。分为两个long型。
//long[0]：从文件正常结束的尾部开始记数的偏移量。
//long[1]：MEMO内容的长度
struct DbFileFlag
{
	TCHAR			m_szFlag[6];		//文件头标志 = hd1.0
	unsigned long	m_lRecordSum;		//记录总数
	unsigned short	m_nHeadSize;		//文件头长度
	unsigned short	m_nRecordLen;		//每个记录的长度
	unsigned short	m_nField;			//字段个数
	union
	{
		DbFieldDescr	m_dfDescr[1];		//字段描述
		DbFieldDescr*	m_pDescr;			//字段指针
	};
	DbFileFlag()
	{
		memset(this, 0, sizeof(DbFileFlag));
		strcpy(m_szFlag, _T("hd1.0"));
	}
};

#define DF_FIELD_NAME	16			//字段名称的最大长度

//字段名称作为文件头的一种扩展，紧跟在文件头后面。
struct DbFieldName						
{
	char	m_szFieldName[DF_FIELD_NAME];
};

/////////////////////////////////////////////////////////////////////////////

//扩展请求数据字段设置

#define		STR_SPC_FLAG	_T("spc_flag")	// 资金股票三种币种全部显示 东方#5560# Ebel 2012年12月10日
//华泰证券简单通讯密码处理控制  add by niebinbin 2011.8.31
#define     STR_YWJS        _T("ywjs")
#define		STR_JDMM		_T("jdmm")		//简单密码提示标志
#define		STR_CLFS_TX		_T("clfs_tx")	//简单密码处理方法	通讯密码
#define		STR_JDJYMM		_T("jdjymm")	//是否是简单的交易密码，柜台返回
#define		STR_CLFS_JY		_T("clfs_jy")	//简单密码处理方法	交易密码
#define		STR_DJSSJ		_T("djssj")		//倒计时时间
#define		STR_MSGTX		_T("msgtx")		//TX提示信息
#define		STR_MSGJY		_T("msgjy")		//JYMM提示信息


#define		STR_HQFS		_T("hqfs")
#define		STR_HKFS		_T("hkfs")
#define		STR_JSHQ        _T("jshq")
#define		STR_HKJE		_T("hkje")
////修改-冯 广发-转融通业务 #5742# 2012/08/16
#define		STR_YYMS		_T("yyms")		//预约模式
#define		STR_KYYSL		_T("kyysl")		//可预约数量	
#define		STR_YYQX		_T("yyqx")		//预约期限
#define		STR_HYLL		_T("hyll")		//合约利率
#define		STR_MODE		_T("mode")				


#define		LOF_FLAG		_T("lof_flag")		// LOF“交易类型”标志
#define		STR_LOFF		_T("lof_flag")		// LOF“交易类型”标志
#define		STR_PTWT		_T("ptwt")			// 普通委托标志

//__Modify_by_lirenbo_SEC_VER_<[1001][1574]>[华泰—担保品划转增加批量委托功能]_BEGIN [2013-8-8 17:14]
#define		STR_PLHZ		_T("plhz")			// 担保品批量划转标志
//__Modify_by_lirenbo_SEC_VER_<[1001][1574]>END

//账户清仓
#define		STR_ZHQC			_T("zhqc")				// 账户清仓标志
#define		STR_SXCC			_T("sxcc")				// 刷新持仓标志

// 电子理财//修改-冯 南京-申请开通电子理财 #4400# 2012/08/06
#define		STR_DZLC_YYQK_CXWT	_T("dzlc_yyqk_cxwt")	// 撤销预约取款委托

//#2740新增#
#define		STR_AUTHPROP		_T("authprop")			//认证用户属性串
//END

#define		STR_BZ2SC			_T("bz2sc")			//币种与市场代码对应表  [1/30/2013 niebinbin]

#define		STR_ZHWT			_T("zhwt")				// 组合委托标志
#define		STR_ZHWT_CD			_T("zhwt_cd")			// 组合委托撤单
#define		STR_ZHWT_BD_CD		_T("zhwt_bd_cd")		// 组合委托补单中的撤销
#define		STR_ZHWT_XY_CD		_T("zhwt_xy_cd")		// 组合信用委托撤单
#define		STR_ZHWT_XY_BDCD	_T("zhwt_xy_bdcd")		// 组合信用委托补单撤单
#define		STR_ZHWT_XY			_T("zhwt_xy")			// 组合信用委托标志
#define		STR_ZHWT_DGWT		_T("zhwt_dgwt")			// 组合单个委托标志
#define		STR_ZHWT_XY_CX		_T("zhwt_xycxzh")		// 组合信用委托查询账户
#define		STR_ZHWT_BE_CXGP	_T("zhwt_befor_cxgp")	// 买入操作前查询股票

#define		STR_ZRT_JR			_T("zrt_jr")			// 转融通借入（融资融券）

#define		STR_JK_OPT		_T("jk_opt")		//接口选项，第一个字节为STR_SJZJ_KMSL设置
#define		JK_OPT_SJZJ_KMSL 0					//接口选项，第一个字节宏定义,实际资金可买数量
#define     JK_OPT_MMLX      1                  //接口选项，第二个字节宏定义，接口是否支持返回密码类型
#define		JK_OPT_VIP_SERVER 2					//接口选项，第三个字节宏定义，接口股票交易连接vip站点
#define		JK_OPT_SINGLE_JJINFO 3				//接口选项，第四个字节宏定义，接口支持查询单行基金信息
#define		JK_OPT_SUPP_PLWT 4					//接口选项，第5个自己宏定义，接口支持后台组织批量委托

#define		STR_ZZWT        _T("zzwt")			// 自主委托标志

#define     STR_GZYFX_KCWT  _T("gzyfx_kcwt")   //国债预发行可撤委托标志
#define     STR_GZYFX       _T("gzyfx")         //国债预发行标志
#define		STR_JESH		_T("jesh")			///修改-冯 方正-开发基金转换增加巨额赎回标志 #5033# 2012/06/25
#define		STR_SBWT		_T("sbwt")			// 三板委托标志
#define		STR_SBWT_NEW	_T("sbwt_new")		// 新三板委托标志，金通#3993
#define		STR_GZ_GPGP	    _T("gz_gpgp")		// 挂牌股票标志，金通#3993
#define		STR_GZXT	    _T("gzxt")		   // 股转系统标识，金通#3993
#define     STR_SBNEW_YXD   _T("sbnew_yxd")    // 股转系统意向单，金通#3993
#define		STR_DZJY		_T("dzjy")			// 大宗交易标志
#define		STR_YMD			_T("ymd")			// 预埋单标志
#define		YMWT_FLAG		_T("ymwt")			// 预埋委托标志 1表示为预埋委托，其他为正常委托
#define		STR_YMWT		_T("ymwt")			// 预埋委托标志 1表示为预埋委托，其他为正常委托
#define		STR_SJWT		_T("sjwt")			// 市价委托标志、类型
#define		STR_BJFS		_T("bjfs")			// 报价方式
#define		STR_PLWT		_T("plwt")			// 批量委托标志
#define		STR_PLWTO		_T("plwto")			// 单笔批量委托标志
#define		STR_PLWTN		_T("plwtn")			// 多笔批量委托标志
#define		STR_PLWT_HT		_T("plwt_ht")		// 批量委托只发一笔，有后台组织发送到柜台
#define		STR_JJWT		_T("jjwt")			// 基金委托标志
#define		STR_XJCP_SGSHWT		_T("xjcp_sgshwt")		// 现金产品手工赎回委托
#define		STR_XJCP_SGSHWT_CD	_T("xjcp_sgshwt_cd")		// 现金产品手工赎回委托撤单
#define		STR_YYWT		_T("yywt")			// 预约委托标志
#define		STR_ZDSHWT		_T("zdshwt")		// 自动赎回委托标志
#define		STR_HBCPZJ		_T("hbcpzj")		// 货币产品资金
#define		STR_JJKH		_T("jjkh")			// 基金开户标志
#define		STR_LCWT		_T("lcwt")			// 理财委托标志
#define		STR_PHWT		_T("phwt")			// 盘后委托标志
#define		STR_GQJL		_T("gqjl")			// 股权激励标志
#define		STR_ETF_WX		_T("etf_wx")		// ETF网下委托标志
#define		STR_ETF_WS		_T("etf_ws")		// ETF网上委托标志
#define		STR_HZBZ		_T("hzbz")			// 查询汇总标志
#define		STR_RZRQ		_T("rzrq")			// 融资融券标志 1表示融资融券帐户
#define		MMCL_FLAG		_T("mmcl")			// 买卖策略
#define		STR_MMLB		_T("mmlb")			// 买卖类别
#define		STR_MMCL		_T("mmcl")			// 买卖策略
#define		REC_DATE		_T("date")			// 日期字段：需要回传日期的请求使用
#define		STR_DATE		_T("date")			// 日期字段：需要回传日期的请求使用
#define		STR_DATE_BEGIN		_T("date_begin")// 开始日期字段：需要回传日期的请求使用
#define		STR_DATE_END		_T("date_end")	// 结束日期字段：需要回传日期的请求使用
#define		STR_PAUSE_DATE  _T("pause_date")	// 暂停日期
#define		STR_YLED		_T("yled")			// 预留额度
#define		STR_TIME		_T("time")			// 时间字段
#define		NEW_PRICE		_T("zxjg")			// 最新价格
#define		STR_ZXJG		_T("zxjg")			// 最新价格
#define		STR_HTBH		_T("htbh")			// 合同编号
#define		STR_HTLX		_T("htlx")			// 合同类型
#define		STR_HYBH		_T("hybh")			
#define		STR_WTPH		_T("wtph")			// 委托批号
#define		STR_SCDM		_T("scdm")			// 市场代码
#define		STR_SCMC		_T("scmc")			// 市场名称
#define		STR_YHDM		_T("yhdm")			// 银行代码
#define		STR_YHZH		_T("yhzh")			// 银行帐户
#define		STR_YHMM		_T("yhmm")			// 银行密码
#define		STR_ZZFX		_T("zzfx")			// 转账方向
#define		STR_ZDZYH       _T("zdzyh")			// 自动转银行 ////修改-冯 华宝-内部调拨增加下一个工作日自动转银河扩展字段 #4124# 2012/06/20
#define		STR_MRJE		_T("mrje")			// 买入金额
#define		STR_MCSL		_T("mcsl")			// 卖出数量
#define		STR_ZHLX		_T("zhlx")			// 帐户类型
#define		STR_DLZH		_T("dlzh")			// 登录帐户
#define		STR_XYZT		_T("xyzt")			// 协议状态	
#define		STR_XYBH		_T("xybh")			// 协议编号
#define		STR_ZJZH		_T("zjzh")			// 资金帐户
#define		STR_GDZH		_T("gdzh")			// 股东帐户
#define		STR_GFLB		_T("gflb")			// 股份类别
#define		STR_GLZJZH		_T("glzjzh")		// 关联资金账户
#define		STR_GLSCDM		_T("glscdm")		// 关联市场代码
#define		STR_GLGDZH		_T("glgdzh")		// 关联股东帐户
#define		STR_GDMM		_T("gdmm")			// 股东密码
#define		STR_TXMM		_T("txmm")			// 通讯密码
#define		STR_ZJMM		_T("zjmm")			// 资金密码
#define		STR_MMLX		_T("mmlx")			// 密码类型
#define		STR_ZZMM1		_T("zzmm1")			// 银证转帐密码1
#define		STR_ZZMM2		_T("zzmm2")			// 银证转帐密码2
#define		STR_YMM			_T("ymm")			// 原密码
#define		STR_XMM			_T("xmm")			// 新密码
#define		STR_GDZHLB		_T("gdzhlb")		// 股东帐户列表
#define		STR_LZDM		_T("lzdm")			// 篮子代码
#define		STR_JGLX		_T("jglx")			// 价格类型, mrj1-mrj5, mcj1-mcj5, zxjg
#define		STR_HAZH		_T("hazh")			// 沪A帐户
#define		STR_SAZH		_T("sazh")			// 深A帐户
#define		STR_HBZH		_T("hbzh")			// 沪B帐户
#define     STR_SBZH		_T("sbzh")			// 深B帐户
#define		STR_YADM		_T("yadm")			// 议案代码
#define		STR_YALX		_T("yalx")			// 议案类型
#define		STR_VOTE		_T("vote")			// 投票意见
#define		STR_RELATION	_T("relation")		// 存在关系
#define		STR_KTPSL		_T("ktpsl")			// 可投票数量
#define		STR_YTPSL		_T("ytpsl")			// 已投票数量
#define		STR_GDXM		_T("gdxm")			// 股东姓名
#define		STR_YY_DATE		_T("yy_date")		// 预约日期
#define		STR_YY_DAYS		_T("yy_days")		// 预约天数
#define		STR_CRYPT_PROP	_T("crypt_prop")	// 登录方式
#define		STR_GDDHBM	    _T("meetingseq")	// 股东大会代码

#define		STR_CLIENT		_T("client")		// 委托来源：比如exe，cgiwt等
#define		STR_WTFS		_T("wtfs")			// 委托方式：用于区分是页面委托还是网站认证（华泰接口使用）
#define		STR_MENU_ID		_T("menuid")		// 菜单ID：用于区分是从哪个菜单发的请求
#define		STR_DATA_ID		_T("dataid")		// 数据ID，能返回的情况下，原样返回给客户端使用
#define		STR_CRYPT_ID	_T("crypt_id")		// 加密类型ID
#define		STR_CRYPT_NAME	_T("crypt_name")	// 加密类型名称
#define		STR_DXYZM		_T("dxyzm")			// 短信验证码
#define		STR_DEF_TXMM	_T("def_txmm")		// 强制使用默认通讯密码，如切换到短信验证时使用
#define     STR_MMLXLB      _T("mmlxlb")        // 密码类型列表
#define		STR_CJYXJ		_T("cjyxj")			// 成交优先级
#define		STR_KCWT		_T("kcwt")

#define		STR_ZQDM		_T("zqdm")			// 证券代码
#define		STR_ZQMC		_T("zqmc")			// 证券名称
#define		STR_KYSL		_T("kysl")			// 可用数量
#define		STR_WTJG		_T("wtjg")			// 委托价格
#define		STR_JGJD		_T("jgjd")			// 价格精度：小数位数
#define		STR_WTSL		_T("wtsl")			// 委托数量
#define		STR_SDHQ		_T("sdhq")			// 锁定还券
#define		STR_YHSL		_T("yhsl")			// 应还数量
#define		STR_CXSL		_T("cxsl")			// 撤消数量
#define		STR_FZSL		_T("fzsl")			// 负债数量
#define		STR_WTJE		_T("wtje")			// 委托金额
#define		STR_WTBS		_T("wtbs")			// 委托笔数
#define		STR_DBSL		_T("dbsl")			// 单笔数量
#define		STR_YYSJ		_T("yysj")			// 预约时间
#define		STR_DTZE		_T("dtze")			// 定投总额
#define		STR_SBSX		_T("sbsx")			// 申报顺序
#define		STR_SYBZ		_T("sybz")			// 顺延标志
#define		STR_YXSBCS		_T("yxsbcs")		// 允许失败次数
#define		STR_YYBID		_T("yybid")			// 接口返回的营业部id
#define		STR_YYBNAME		_T("yybname")		// 接口返回的营业部名称
#define		STR_DEPTID		_T("deptid")		// 登录时用的营业部id
#define		STR_DEPTNAME	_T("deptname")		// 登录时选择的营业部名称
#define		STR_UP_PASSPORT	_T("up_passport")	// 强制更新通行证标志
#define		STR_HQ_RESART	_T("hq_restart")	// 强制行情程序重启
#define		STR_EXPRESS		_T("express")		// 接口返回计算表达式
#define		STR_CPQX		_T("cpqx")
#define     STR_SENDPARAM	_T("sendparam")		// 发送请求标志配置文件

#define		STR_MAIRUINFO	_T("mairuinfo")
#define		STR_MAICHUINFO	_T("maichuinfo")

//修改-冯 广发-东兴需求#236# 2011/12/27
#define		STR_JYMMCW_COUNT	_T("jymmcw_count")		// 交易密码错误次数
#define		STR_ERRCODE			_T("errcode")		//错误类型
#define		STR_TDX_MODE		_T("tdx_mode")	//通达信模式

#define		STR_CLEAR_DATA		_T("clear_data")

#define     STR_KHBH        _T("khbh")          // 接口返回的客户号
#define		STR_KHCZH		_T("khczh")			// 接口返回客户端长账号
#define		STR_CHGTYPECFG		_T("chgtypecfg")	// 安全方式转换配置字符串


#define     STR_MAX_PASSWORDLEN  _T("max_pwd_len") //密码最大长度
#define     STR_MENU_CONTROL     _T("menu_ctl") //标签、菜单显示控制信息

#define		STR_QSRQ		_T("qsrq")			// 起始日期
#define		STR_JZRQ		_T("jzrq")			// 截止日期
#define		STR_YYLX		_T("yylx")			// 预约类型
#define		STR_YYRQ		_T("yyrq")			// 预约日期

#define		STR_ID			_T("id")			// ID编号
#define		STR_ZQTS_MAX	_T("zqts_max")		// 最大展期天数

#define		STR_HBDM		_T("hbdm")			// 货币代码
#define		STR_ZJYE		_T("zjye")			// 资金余额
#define		STR_KYYE		_T("kyye")			// 可用余额
#define		STR_DJJE		_T("djje")			// 冻结金额
#define     STR_MRDJ		_T("mrdj")			// 买入冻结金额
#define		STR_MCDJ		_T("mcdj")			// 卖出冻结金额
#define		STR_NEW_ZZC     _T("newzzc")		// 新的总资产字段，供金通使用，对应需求#5582#
#define		STR_SJJE		_T("sjje")			// 实际金额
#define		STR_KQJE		_T("kqje")			// 可取金额
#define		STR_WQSJE		_T("wqsje")			// 未清算金额
#define		STR_GPSZ		_T("gpsz")			// 股票市值
#define		STR_ZZC			_T("zzc")			// 总资产
#define		STR_ZTZJ		_T("ztzj")			// 在途资金
#define		STR_JJSZ		_T("jjsz")			// 基金市值
#define		STR_JJJZ		_T("jjjz")			// 基金净值
#define		STR_JJSZ_JS		_T("jjsz_js")		// 基金市值计算标志
#define		STR_JJZC		_T("jjzc")			// 基金资产
#define		STR_JJZC_JS		_T("jjzc_js")		// 基金资产计算标志
#define		STR_ADD_JJSZ	_T("add_jjsz")		// 计算总资产时是否加上基金市值的标志
#define		STR_ADD_GPSZ	_T("add_gpsz")		// 计算基金总资产的时候是否加上股票市值
#define		STR_SHARE_ZC	_T("share_zc")		// 保持基金资产与股票资产相同
#define		STR_ZTJG		_T("ztjg")
#define		STR_DTJG		_T("dtjg") 
#define		STR_INI_VER		_T("ini_ver")		// 配置文件版本
#define		STR_GTLX		_T("gtlx")			// 柜台类型
#define		STR_GT			_T("gt")			// 柜台脚本版本
#define		STR_ZZMC		_T("zzmc")			// 主站名称
#define		STR_ZJDYNTIP	_T("zj_dyntip")

#define		STR_WTRQ		_T("wtrq")			// 委托日期
#define		STR_CJRQ		_T("cjrq")			// 成交日期
#define		STR_CJBH		_T("cjbh")			// 成交编号
#define		STR_PCH			_T("pch")			// 批次号
#define		STR_ZDZQ		_T("zdzq")			// 自动展期
#define		STR_ZDXZ		_T("zdxz")			// 自动续做
#define		STR_XQDM		_T("xqdm")			// 行权代码
#define		STR_ZZXQ_YJS	_T("zzxq_yjs")		// 自主行权应缴税费
#define		STR_QZDM		_T("qzdm")			// 权证代码
#define		STR_BDZQDM		_T("bdzqdm")		// 标的证券代码

#define		STR_SHOW_MODE   _T("show_mode")		// 显示模式 //修改-冯-#4331#-规还融券费用接口返回模式-2012/06/30

#define		STR_YH_YLZJ		_T("yh_ylzj")		// 银行卡预留资金
#define		STR_YH_ZGDJ		_T("yh_zgdj")		// 银行最高冻结金额

#define		STR_CONFIRM		_T("confirm")		// 确认标志
#define		STR_KTBZ		_T("ktbz")			// 开通标志
#define		STR_CZLB		_T("czlb")			// 操作类别
#define		STR_NOTE		_T("note")			// 备注
#define		STR_TYPE		_T("type")			// 类型
#define     STR_QQMC        _T("qqmc")			// 请求名称
#define		STR_RZRQ_ZJZH	_T("rzrq_zjzh")		// 信用资金帐户
#define		STR_RZRQ_GDMM	_T("rzrq_gdmm")		// 信用股东密码
#define		STR_RZRQ_GDZH	_T("rzrq_gdzh")		// 信用股东帐户
#define		STR_RZRQ_SXED	_T("rzrq_sxed")		// 授信额度
#define     STR_RZRQ_YYSXED _T("rzrq_yysxed")	// 已用授信额度
#define		STR_RZRQ_RZED	_T("rzrq_rzed")		// 融资额度
#define		STR_RZRQ_RQED	_T("rzrq_rqed")		// 融券额度
#define		STR_RZRQ_RZFZ	_T("rzrq_rzfz")		// 融资负债
#define		STR_RZRQ_RQFZ	_T("rzrq_rqfz")		// 融券负债
#define		STR_RZRQ_RZLL	_T("rzrq_rzll")		// 融资利率
#define		STR_RZRQ_RQLL	_T("rzrq_rqll")		// 融券利率
#define		STR_RZRQ_XYGLFL	_T("rzrq_xyglfl")	// 信用管理费率
#define		STR_RZRQ_LXJSFS	_T("rzrq_lxjsfs")	// 利息计算方式
#define		STR_RZRQ_TOTAL	_T("rzrq_total")	// 融资融券总额度
//! Begin Added by chaiyonghong _14101_ [齐鲁证券]融资融券额度变更 Des:额度上限 2015/01/16
#define		STR_RZRQ_EDSX	_T("rzrq_edsx")		// 授信额度上限
//! End Added by chaiyonghong _14101_ 2015/01/16
#define		STR_HQMS		_T("hqms")			// 还券模式
#define		STR_RZRQ_RZEDSX _T("rzedsx")		// 融资额度上限
#define		STR_RZRQ_RZEDXX _T("rzedxx")		// 融资额度下限
#define		STR_RZRQ_RQEDSX _T("rqedsx")		// 融券额度上限
#define		STR_RZRQ_RQEDXX _T("rqedxx")		// 融券额度下限
#define		STR_RZRQ_JZCZE  _T("jzcze")			// 净资产总额
//Add by ligaoliang; 德邦#8252#
#define     STR_RZRQ_XYDJ   _T("dqxydj")        //当前信用等级
#define     STR_RZRQ_SXXS   _T("sxxs")          //授信系数
#define     STR_PTZH_ZZC    _T("ptzh_zzc")      //普通账户总资产
#define     STR_RZRQ_JZC    _T("xy_jzc")        //信用净资产
#define     STR_RZRQ_XYSX   _T("xy_sx")         //信用上限
//Add end

//Add by ligaoliang; 中信#16653#
#define     STR_DRSX        _T("drsx")         //单人上限
#define     STR_DRDBSX      _T("drdbsx")       //单人单笔上限
#define     STR_DRDRSX      _T("drdrsx")       //单人单日上限
//Add end
	

#define		STR_UPFLAG		_T("upflag")		// 增量更新标志
#define     STR_UPCX		_T("upcx")			// 增量查询
#define     STR_ISZL		_T("iszl")			// 刷新是否为增量
#define		STR_PAGE_ROLL	_T("page_roll")		// 支持翻页标志
#define		STR_PAGE_FLAG	_T("page_flag")		// 翻页标志，“U”或者“D”
#define		STR_PAGE_LOC	_T("page_loc")		// 翻页定位串
#define		STR_PAGE_PREV	_T("page_prev")		// 上翻定位串
#define		STR_PAGE_NEXT	_T("page_next")		// 下翻定位串
#define		STR_PAGE_REFRESH	_T("page_refresh")	// 刷新定位串
#define		STR_PAGE_FIRST	_T("page_first")	// 翻页第一条定位串
#define		STR_PAGE_LAST	_T("page_last")		// 翻页最后一条定位串
#define		STR_PAGE_CACHE	_T("page_cache")	// 是否缓存页面标志
#define		STR_DATA_CACHE	_T("data_cache")	// 是否缓存数据标志
#define		STR_PAGE_JK		_T("page_jk")		// 接口控制是否显示翻页控件，1显示，0隐藏
#define		STR_RULES		_T("rules")			// 后台返回的控制规则，xml格式数据，使用base64ex编码
#define		STR_DYNPWD_TYPE	_T("dynpwd_type")	// 动态口令类型
#define		STR_SIMPLE_CERT	_T("simple_cert")	// 简单证书协议：目前中投UKey使用
#define		STR_AUTH_DATA	_T("auth_data")		// 接口返回的认证串
#define		STR_AUTH_DATA2	_T("auth_data2")	// 使用客户签名过的认证串
#define		STR_USER_CERT	_T("user_cert")		// 用户证书信息
#define		STR_CERT_DN		_T("cert_dn")		// 用户证书dn信息
#define		STR_CERT_P10	_T("cert_p10")		// 用户证书p10信息
#define		STR_CERT_PWD	_T("cert_pwd")		// 用户证书密码
#define		STR_NEED_UP_CERT	_T("need_up_cert")		// 需要更新证书标志
#define		STR_UP_CERT_TIP		_T("up_cert_tip")		// 证书更新提示
#define		STR_CERT_VALIDAITY	_T("cert_validaity")	// 证书有效期
#define		STR_DYNPWD			_T("dynpwd")			// 动态口令
#define		STR_SESSION_ID		_T("session_id")		// 统一认证session_id
#define		STR_GET_AUTHDATA	_T("get_authdata")		// 校验用户时取原文
#define		STR_QUACC_LOGIN		_T("quacc_login")		// 表示查询账号是才做登录 [3/21/2013 niebinbin]

#define		STR_PARAM		_T("param")			// 参数
#define		STR_DATA		_T("data")			// 数据，格式化或者特殊编码过的字符串
#define		STR_FWRITE		_T("fwrite")		// 是否写文件标志
#define		STR_FNAME		_T("fname")			// 文件名

#define		STR_FINANCE		_T("finance")		// 集合理财标志
#define		STR_OTC			_T("otc")
#define		STR_XYOTC		_T("xyotc")
#define		STR_XJCP		_T("xjcp")
#define		STR_ZQBJHG		_T("zqbjhg")		// 集合报价回购

#define		STR_SBBH		_T("sbbh")			// 申报编号
#define		STR_CJSL		_T("cjsl")			// 成交数量
#define		STR_CJHB_CX		_T("cjhb_cx")		// 成交回报查询标志
#define		STR_ZCSX		_T("zcsx")			// 客户端当前使用资产自动刷新标志

#define		STR_CODELIST	_T("codelist")		// 代码列表
#define		STR_DEBTTYPE	_T("debttype")		// 负债类型
#define		STR_C_SUPPORT	_T("c_support")		// 客户端支持功能标志位
#define		STR_CX_FLB		_T("cx_flb")		// 需要查询费率表的标志位
#define		STR_CX_ZJTZLB	_T("cx_zjtzlb")		// 查询资金台账列表的标志位
#define		STR_CX_ZHXX		_T("cx_zhxx")		// 查询帐户信息的标志位
#define		STR_USER_TYPE	_T("user_type")		// 用户类型
#define		STR_SOLICITED	_T("solicited")		// 高华投资建议选项
#define		STR_HASTIPPED	_T("hastipped")		// 通知接口 用户已经看到提示信息 并确认委托 Ebel 2012年12月15日
#define		STR_CX_USER_INFO	_T("cx_user_info")		// 查询用户信息
#define		STR_USER_INFO	_T("user_info")		// 用户信息
#define		STR_USER_INFO_BASE64 _T("user_info_base64") //经过base64ex_url加密的用户信息

#define		STR_VOLNAME		_T("volname")		//数量提示信息，如可用余额，可融(张)
#define     STR_PERNAME	    _T("prevolname")	//单笔可买上限名称

#define		STR_JGSL_TS		_T("jgsl_ts")		// 价格数量提示
#define		STR_TRADE_UNIT	_T("trade_unit")	// 交易单位
#define		STR_TDSX		_T("tdsx")			// 替代上限(ETF使用)
#define     STR_IOPV		_T("iopv")			// 基金IOPV
#define		STR_SLXX		_T("slxx")			// 数量下限
#define		STR_SLSX		_T("slsx")			// 数量上限
#define		STR_SLBC		_T("slbc")			// 数量步长
#define		STR_JGBC		_T("jgbc")			// 价格步长
#define		STR_INDEX		_T("index")			// 序号
#define		STR_COUNT		_T("count")			// 记录数，请求数等，表示计数	
#define		STR_INTERACT	_T("interact")		// 交互模式
#define		STR_INTERACT_JK	_T("interact_jk")	// 接口控制交互模式，1表示请求处理前交互，2表示请求处理后交互
#define		STR_FLAG		_T("flag")			// 标志串
#define		STR_TIP_URL		_T("tip_url")		// tip信息的url链接
#define		STR_NUM_CUR		_T("num_cur")		// 当前请求序号，多笔请求时使用
#define		STR_NUM_ALL		_T("num_all")		// 总共请求数量
#define		STR_SUCC_NUM	_T("succ_num")		// 成功笔数
#define		STR_SUCC_AMOUNT	_T("succ_amount")	// 成功数量

#define		STR_QMLX		_T("qmlx")			// 期满类型
#define		STR_QMCS		_T("qmcs")			// 期满参数
#define		STR_TZYT		_T("tzyt")			// 投资用途
#define		STR_ZJYT		_T("zjyt")			// 资金用途
#define		STR_SRC			_T("src")			// 上次登录客户端来源
#define		STR_LGTYPE		_T("lgtype")		// 认证类型
#define		STR_AUTHFLAG	_T("authflag")		// 用户绑定校验标志
#define		STR_AUTHCODE	_T("authcode")		// 验证码标志，表示验证码方式登录
#define		STR_PROMPT		_T("prompt")		// 预留验证信息
#define		STR_S_BIND		_T("s_bind")		// 支持绑定标志
#define		STR_U_BIND		_T("u_bind")		// 用户绑定标志
#define		STR_HXUI		_T("hxui")			// hxui
#define		STR_U_MIBAO		_T("u_mibao")		// 用户密保设置标志
#define		STR_YYB_URL		_T("yyb_url")		//
#define		STR_LOCALIP		_T("localip")		// 本机地址
#define		STR_PUBLICIP	_T("publicip")		// 本机公网地址
#define		STR_SERVERIP	_T("serverip")		// 服务器地址
#define		STR_DYNSID		_T("dynsid")		// 动态口令sessionID
#define		STR_VERINFO		_T("verinfo")		// 券商版本特殊标志，配置时修改版本号SpecialBuild字段
#define		STR_CLIENTVER	_T("clientver")		// 客户端版本
#define		STR_CLIENTNAME	_T("clientname")	// 客户端名称
#define		STR_CLIENTVER2	_T("clientver2")	// 客户端版本，用于区分相同exe不同安装包的版本
#define		STR_STIME		_T("stime")			// 服务器时间 time(null)返回值
#define		STR_STOFFSET	_T("stoffset")		// 服务器时间相对本地时间的偏移量
#define		STR_SGSX		_T("sgsx")			// 申购上限
#define		STR_SGJG		_T("sgjg")			// 申购价格
#define		STR_KMSL		_T("kmsl")			// 可买数量
#define		STR_OPTION		_T("option")		// 某些控制选项
#define		STR_XD_DJPP		_T("xd_djpp")		// 下单支持普通股票等级匹配标志

#define		STR_HXUI_SUPPORT	_T("hxui_support")	//后台支持返回HXUI框架
#define		STR_FOLDERS		_T("folders")		// 接口返回标签
#define		STR_FOLDERS_SETTING	_T("folders_setting") //接口标签对应设置

#define		STR_MENU_ALL    _T("menu_all")		// 全部菜单的crc32值
#define		STR_MENU_ADD    _T("menu_add")		// 增加菜单的crc32值

#define		STR_BIND_AUTH	_T("bind_auth")		// 绑定验证标志
#define		STR_BIND_MODE	_T("bind_mode")		// 绑定模式，0或1单服务器模式，2多服务器模式
#define		STR_BIND_STEP	_T("bind_step")		// 绑定步骤，bind_mode=2时使用
#define		STR_BIND_TYRZ	_T("bind_tyrz")		// 统一认证版本调用绑定
#define		STR_LAST_IP		_T("last_ip")		// 上次登录ip地址
#define		STR_LAST_TIME	_T("last_time")		// 上次登录时间
#define		STR_LAST_VER	_T("last_ver")		// 上次登录版本
#define		STR_LAST_MAC	_T("last_mac")		// 上次登录mac地址
#define		STR_LOGIN_COUNT	_T("login_count")	// 登录次数
#define		STR_USER_KHH	_T("user_khh")		// 用户客户号
#define     STR_SHOW_NEWTIPBTN  _T("new_tip_btn") //金通#1907#是否显示提示按钮信息
#define     STR_NEWTIP_BTN_NAME _T("new_tipbtn_name") //金通#1907#提示按钮名称
#define     STR_REQ_XYGG_INFO   _T("req_xy_gginfo") //Add by ligaoliang; 华福#5585#，华福判断是否请求融资融券公告栏信息

#define		STR_LOGIN_MODE	_T("login_mode")	// 登录方式 //修改-冯-#1732#-信达统一认证-2011/12/7
#define		STR_LAST_WT_MODE	_T("last_wt_mode")	// 上次委托方式 
#define		STR_LAST_HOST	_T("last_host")		// 上次登录机器呢称
#define		STR_LAST_SP		_T("last_sp")		// 上次登录运营商

#define		STR_DIRECT_LOGIN 	_T("dierect_login")	// ajax直接登录到客户端 //修改-冯-华泰紧急登录-2011/11/14
#define		STR_TYRZ_GETDATA 	_T("tyrz_getdata")		// 统一认证模式行情客户端调用下单来获取一些数据
#define		STR_ONLYCHKPWD		_T("onlychkpwd")		//只校验密码，不做登录
#define		STR_USER_STATUS		_T("user_status")	//用户状态，例如锁定，冻结，正常等
#define		STR_ST_BUSI_SET		_T("st_busi_set")		// 申万强身份认证业务集a,修改密码，b，券商转银行 [1/9/2013 niebinbin]
#define		STR_ST_AUTH_PER_FLAG _T("st_auth_per_flag")	// 申万强身份认证客户认证方式0令牌，1证书，2未开通 [1/9/2013 niebinbin]
#define		STR_USER_KHH		_T("user_khh")		// 用户客户号
#define		STR_UPDATE_MODE		_T("update_mode")	// 证书更新模式，2表示新模式，根据后台的指令来进行对应操作
#define		STR_DOWN_SVRCFG		_T("down_svrcfg")	// 表示需要发送请求到后台下载相关配置，配置文件做成xml格式，方便扩展
#define		STR_SVRCFG			_T("svrcfg")		// 后台配置
#define		STR_NO_CD_CODE		_T("no_cd_code")	//不需要拆单的代码
#define     STR_ZDCDBS          _T("zdcdbs")        //接口返回最大拆单笔数， add by ligaoliang; 东方1821
#define     STR_GZYFX_SYL_CODE  _T("gzyfx_syl_code") //国债预发行收益率申报类型代码；
#define     STR_GZYFX_JG_CODE   _T("gzyfx_jg_code")  //国债预发行价格申报类型代码

// 高华证券查资金增加返回字段
#define		STR_ZQZRJZ		_T("zqzrjz")		// 证券转入净值
#define		STR_ZJCRJZ		_T("zjcrjz")		// 资金存入净值
#define		STR_TZSY		_T("tzsy")			// 投资收益
#define		STR_SXYK		_T("sxyk")			// 实现盈亏
#define		STR_MRJG		_T("mrjg")			// 买入价格
#define		STR_ZYK			_T("zyk")			// 总盈亏
#define		STR_FDYK		_T("fdyk")			// 浮动盈亏
#define		STR_CBJG		_T("cbjg")			// 成本价格
#define		STR_DQNSYL		_T("nsyl")			// 到期年收益率
#define		STR_WDQNSYL		_T("wdqnsyl")		// 提前终止年收益率

#define		STR_JDMMQR		_T("jdmmqr")		// 简单密码确认
#define		STR_XTMMQR		_T("xtmmqr")		// 相同密码确认，交易密码和通讯密码相同的情况

#define		STR_HARDWARECODE		_T("hardwarecode")		// 本地硬件信息
#define		STR_HDDINFO				_T("hddinfo")			// 明文硬盘序号
#define		STR_MACINFO				_T("macinfo")			// 明文MAC地址列表（可能有多个，中间用:分割）
#define		STR_CPUID				_T("cpuid")				// CPU序列号
#define		STR_COMPUTERNAME		_T("computername")		// 计算机名
#define		STR_GUID				_T("guid")				// UUID
#define		STR_BIOS_DATE			_T("bios_date")			// BIOS生产日期
#define		STR_CPUINFO				_T("cpuinfo")			// CPU信息，如厂家、型号、核心数量等
#define		STR_SIGNATURE_S			_T("signature_s")		// 海通证券的特征码传递给后台的
#define		STR_SIGNATURE_C			_T("signature_c")		// 海通证券的特征码客户端显示用的
#define		STR_LAST_LOGIN_MSG		_T("last_login_msg")	// 上次登录信息
#define		STR_LOGIN_VERIFY_MSG	_T("login_verify_msg")	// 登录验证信息
#define		STR_RISK_LEVEL			_T("risk_level")		// 用户风险等级
#define		STR_JJ_RISK_LEVEL		_T("jj_risk_level")		// 基金风险等级信息
#define		STR_JJ_URL				_T("jj_url")			// 基金评价网站链接
#define		STR_JJ_URL_TEXT			_T("jj_url_text")		// 基金评价链接文本

#define		STR_TQZZLL				_T("tqzzll")			// 提前终止利率

#define		STR_OCT_RISK_LEVEL		_T("oct_risk_level")

#define		STR_LINK_FASTEST		_T("link_fastest")		// 连接最快主站方式
#define		STR_DYNTOKEN			_T("dyntoken")			// 动态矩阵卡token
#define		STR_MD5DYNPWD			_T("md5dynpwd")			// md5编码后的动态口令字段
#define		STR_TOKEN				_T("token")				// token或UUID
#define		STR_URL					_T("url")				// #6528# 2012-10-25 lizhangqing 宏源：获取URL
#define		STR_CERT_IDENT_CODE		_T("cert_ident_code")	// 硬件序列号
#define		STR_CERT_SERIAL_NUMBER	_T("cert_serial_number")// 证书序列号
#define		STR_RZTOKEN				_T("rztoken")			// 从集中认证返回的token

// zhuyanjun 20080409 基金定投修改
#define		STR_FUND_DATE	_T("fund_date")		// 扣款日期
#define		STR_JJ_DTJE		_T("jj_dtje")		// 基金定投金额
#define		STR_JJ_DSFE		_T("jj_dsfe")		// 基金定赎份额
#define		STR_SQBH		_T("sqbh")			// 申请编号
#define		STR_JJ_SGYS		_T("jj_sgys")		// 申购月数
#define		STR_JJ_MIN_SGJE	_T("jj_min_sgje")	// 最小申购金额
#define		STR_JJ_JEBZ		_T("jj_jebz")		// 巨额标志
#define		STR_JJ_KAIHU	_T("jj_kaihu")		// 基金开户标志
#define		STR_KRQSL		_T("krqsl")			// 可融券数量
#define		STR_YRQSL		_T("yrqsl")			// 已融券数量
#define		STR_KRZJE		_T("krzje")			// 可融资金额
#define		STR_YRZJE		_T("yrzje")			// 已融资金额
#define		STR_DBPYE		_T("dbpye")			// 担保品余额，国都#3323



#define     STR_ZXGLIST			_T("zxglist")		// 自选股列表
#define		STR_VERSION			_T("version")		// 自选股版本
#define		STR_MD5				_T("md5")			// MD5值
#define		CMD_UPLOAD_ZXG		_T("upload_zxg")	// 自选股上传
#define		CMD_DOWNLOAD_ZXG	_T("download_zxg")	// 自选股下载
#define		CMD_UPLOAD_ZXG_TIP	_T("upload_zxg_tip")	// 自选股上传提示信息命令
#define		STR_SW_UPLOAD_TIP	_T("sw_upload_tip") //自选股上传提示内容

#define		STR_PERIOD_TYPE	_T("period_type")	// 周期类型

#define		STR_ZJTZ_LIST	_T("zjtz_list")		// 资金台账列表，格式如：101|101*(工行)|102|102(工行)|103|103(建行)|104|104(农行)|
#define		STR_ZC_ZJTZ		_T("zc_zjtz")		// 转出资金台账
#define		STR_ZR_ZJTZ		_T("zr_zjtz")		// 转入资金台账
#define		STR_ZR_ZJZH		_T("zr_zjzh")		// 转入资金账户
#define		STR_ZC_ZJZH		_T("zc_zjzh")		// 转出资金账户
#define		STR_TBZR_ZZH	_T("tbzr_zzh")		// 同步转入主帐户标志
#define		STR_NOTIFY_WTZZ	_T("notify_wtzz")	// 通知委托主站
#define		STR_SBLX		_T("sblx")			// 申报类型（三板委托/大宗交易）
#define		STR_XWH			_T("xwh")			// 席位号（三板委托/大宗交易)
#define		STR_XYXW		_T("xyxw")			// 信用席位
#define		STR_PTXW		_T("ptxw")			// 普通席位
#define		STR_DFXW		_T("dfxw")			// 对方席位
#define		STR_DFZH		_T("dfzh")			// 对方帐户
#define		STR_YDH			_T("ydh")			// 约定号（三板委托）
#define		STR_TITLE		_T("title")			// 窗口标题
#define		STR_USER_MENU	_T("user_menu")		// 用户功能菜单级别，客户端使用对应级别的功能菜单
#define		STR_MENU_VER	_T("menu_ver")		// 功能菜单版本
#define		STR_MENU_ALL	_T("menu_all")		// 所有菜单，返回后保存到menu.xml文件中
#define		STR_SHOW_LICENCE	_T("show_licence")	// 显示用户协议
#define		STR_ZRDM_LIST	_T("zrdm_list")		// 基金转入代码列表

//__Modify_by_lirenbo_SEC_VER_<[1021][1205]>[广发证券—担保品划转传递持仓成本价]_BEGIN [2013-6-9 11:05]
#define		STR_GP_MRJG	_T("gp_mrjg")		//股票买入价格，成本价
//__Modify_by_lirenbo_SEC_VER_<[1021][1205]>END

#define		STR_FIN_REQ			_T("fin_req")
#define		STR_FIN_DOWN		_T("fin_down")
#define		STR_FIN_SILENT		_T("fin_silent")
#define		STR_FIN_OWNER		_T("fin_owner")
#define		STR_FIN_BEGIN		_T("fin_begin")
#define		STR_FIN_END			_T("fin_end")
#define		STR_FIN_PERIOD		_T("fin_period")
#define		STR_FIN_REVERSE		_T("fin_reverse")
#define		STR_FIN_CAPTION		_T("fin_caption")
#define		STR_FIN_WTID		_T("fin_wtid")
#define		STR_FIN_PARENT		_T("fin_parent")
#define		STR_LXFS			_T("lxfs")
#define     STR_HWND            _T("hwnd")
#define     STR_SFM             _T("sfm_name")
#define     STR_CLOSE           _T("app_close")

// 基金部分
#define		STR_RGDW			_T("rgdw")			// 认购单位
#define		STR_JJZJZH			_T("jjzjzh")		// 基金资金帐户
#define     STR_JJGSDM			_T("jjgsdm")		// 基金公司代码
#define		STR_JJGS			_T("jjgs")			// 基金公司名称
#define		STR_CFZT			_T("cfzt")			// 触发状态
#define		STR_JJZH			_T("jjzh")			// 基金帐户
#define		STR_JJDM			_T("jjdm")			// 基金代码
#define     STR_JJRGDM			_T("rgdm")          // 认购代码
#define		STR_JJMC			_T("jjmc")			// 基金名称
#define		STR_RGJG			_T("rgjg")			// 基金认购价格
#define		STR_RGXX			_T("rgxx")			// 基金认购下限
#define		STR_MFJZ			_T("mfjz")			// 基金每份净值
#define		STR_SGDW			_T("sgdw")			// 基金申购单位
#define		STR_RGSX			_T("rgsx")			// 基金认购上限
#define		STR_KSGSL			_T("ksgsl")			// 基金可申购数量
#define		STR_KSHSL			_T("kshsl")			// 基金可赎回数量
#define		STR_ETF_MIN_SSFE	_T("etf_min_ssfe")	// ETF基金最小申赎份额
#define		STR_ETF_DRYGXJYE	_T("etf_drygxjye")	// ETF基金当日预估现金余额
#define		STR_ETF_XJTDBLSX	_T("etf_xjtdblsx")	// ETF基金现金替代比例上限
#define		STR_ETF_SRYGXJCE	_T("etf_srygxjce")	// ETF基金上日现金预估差额
#define		STR_JJ_RGJE			_T("jj_rgje")		// 基金认购金额
#define		STR_JJ_SGJE			_T("jj_sgje")		// 基金申购金额
#define		STR_JJ_SHFE			_T("jj_shfe")		// 基金赎回份额
#define		STR_JJ_ZCDM			_T("jj_zcdm")		// 基金转出代码
#define		STR_JJ_ZRDM			_T("jj_zrdm")		// 基金转入代码
#define		STR_JJ_ZHFE			_T("jj_zhfe")		// 基金转换份额
#define		STR_JJ_PZDM			_T("jj_pzdm")		// 基金品种代码
#define		STR_JJ_SFFS			_T("jj_sffs")		// 基金收费方式
#define		STR_JJ_SFFSLB		_T("jj_sffslb")		// 基金收费方式列表
#define		STR_JJ_FXJB			_T("jj_fxjb")		// 基金风险级别
#define		STR_JJ_FXJB_CUR		_T("jj_fxjb_cur")	// 基金当前风险级别
#define		STR_JJ_FXJB_ALL		_T("jj_fxjb_all")	// 基金所有风险级别列表
#define     STR_SGSH			_T("sgsh")			// 输入ETF申购赎回代码标志（针对跨境ETF）
#define		STR_SGSH_CODE		_T("sgshcode")		
#define		STR_LISTHEAD		_T("listhead")		// 列表列标题信息
#define		STR_QYHLS			_T("qyhls")			// 取银行流口标志
#define     STR_CONTENT			_T("content")
#define		STR_ISZQBJHG		_T("zqbjhg")		// 债券报价回购标志
#define		STR_KSGGM			_T("ksggm")			// 可申购规模
#define		STR_SYED			_T("syed")			// 剩余额度
#define		STR_EXTRAMSG        _T("extramsg")
#define		STR_BASE64			_T("base64")		// base64标志
#define		STR_DZJE			_T("dzje")			// 递增金额
#define     STR_HTBH_LIST       _T("htbh_list")     //广发融资融券明细列表勾选的所有合同编号列表，Add by ligaoliang 广发#1511#
#define     STR_DEBIT_LIST      _T("debitstr_list")    //中原融券明细列表勾选的所有debit列表 add by ligaoliang中原1515;
#define     STR_ECTITLE			_T("ectitle")
#define     STR_EXCEEDFLAG		_T("exceedflag")	//银行理财巨额赎回
#define		STR_JJ_FHFS			_T("jj_fhfs")		// 基金收费方式
#define		STR_JZJY_KYYE		_T("jzjy_kyye")		// 集中交易可用余额
#define		STR_YHLC_YHDM		_T("yhdm")			// 银行理财-银行代码
#define		STR_YHLC_DEFAULT	_T("default")		// 银行理财-银行代码-默认银行

//Add by zhangqizeng; 中泰#42599#
#define     STR_BLEDYXQX            _T("bledyxqx") //保留额度有效期限
//Add end;

//JT字段部分
#define		STR_JYLB			_T("jylb")	//交易类别
#define		STR_ZHDM			_T("zhdm")	//组合代码 
#define		STR_ZHHM			_T("zhhm")	//组合号码
#define		STR_ZHDM2			_T("zhdm2")	//转换后代码
#define		STR_ZHHM2			_T("zhhm2")	//转换后号码
#define		STR_DJGS			_T("djgs")	//登记公司	//! modify by wenxingsen[38607][中信证券]Des:新增中信证券信金宝业务 2016/06/27
#define		STR_CPDM			_T("cpdm")	//产品代码
#define		STR_CPMC			_T("cpmc")	//产品名称		
#define		STR_CPLX			_T("cplx")	//产品类型

#define		STR_HGDM		    _T("hgdm")	//回购代码

//Add by ligaoliang; 金通#2226#
#define     STR_GXJE            _T("gxje") //更新金额
//Add end;

//智能定投部分
#define		STR_CLDM			_T("cldm")		//策略代码
#define		STR_TZFXLX			_T("tzfxlx")	//投资风险类型
#define		STR_FXED_H			_T("fxed_h")	//高风险投资额度
#define		STR_FXED_M			_T("fxed_m")	//中风险投资额度
#define		STR_FXED_L			_T("fxed_l")	//低风险投资额度
//end

#define		STR_FXDJ			_T("fxdj")	//风险等级
#define     STR_TQGHSQ          _T("tqghsq") //Add by ligaoliang;中原#1360#;
#define     STR_GDFL            _T("gdfl")              //固定费率
#define     STR_YGYYBZB         _T("ygyybzb")           //预警预约保障比
#define     STR_ZDYYBZB         _T("zdyybzb")           //最低预约保障比

#define     STR_YDGHJYR         _T("ydghjyr")

#define		STR_BANKPWDFLAG		_T("bankpwdflag")//华龙证券银行密码选项
//__Modify_by_dingjun_SEC_VER_<[17613]>[方正—交割单佣金模式]_BEGIN
#define		STR_JYJ_MODE		_T("jyj_mode")		//交割单查询-佣金模式（全佣和净佣）
//__Modify_by_dingjun_SEC_VER_<[17613]>END

//港股通类型用来区分沪港通和深港通 [#30807# dingjun 2016/09/26]
#define		STR_GGT_TYPE		_T("ggt_type")
//end [#30807# dingjun 2016/09/26]


// DT请求Extend部分
#define		DT_CMD				_T("cmd")			// DataTrans请求的子请求类型
#define     DT_RETCODE			_T("retcode")		// 子请求类型的返回代码
#define		DT_RETMSG			_T("retmsg")		// 子请求类型的返回提示
#define		DT_SHOW_RETMSG		_T("show_retmsg")	// 客户端是否强制显示retmsg信息
#define		DT_SUCCESS			_T("1")				// 子请求类型的成功标志
#define		DT_TRUE				_T("1")				// 请求数据项逻辑真值
#define		STR_EXTRAMSG		_T("extramsg")		// 子请求类型的返回提示 lizhangqing #6522#

#define		STR_DISPART_COUNT	_T("dispart_count")

//跑马灯信息
#define		STR_MARQUEE			_T("marquee")

#define     STR_SHOW_CPJS       _T("show_cpjs_icon") //Add by ligaoliang; 金通#4098#， 查询模板中判断是否需要显示产品介绍图标

//川财验证码扩展字段
#define		STR_CK_POP			_T("ck_pop")		//弹框标志
#define		STR_CK_LEN			_T("ck_len")		//验证码长度
#define		STR_CK_MSG			_T("ck_msg")		//弹框提示信息
#define		STR_CK_X			_T("ck_x")			//对话框宽
#define		STR_CK_Y			_T("ck_y")			//对话框高

//银河启用绿盟控件，告诉后台，需要调用绿盟控件解密
#define		STR_PWD_ENC		_T("pwd_enc")		//为LM时表示需要用绿盟控件解密

//华泰#2585#动态口令到期提示
#define		STR_IS_EXPIRED		_T("is_expired")	//动态口令是否到快期标志
#define		STR_EXPIRED_MSG		_T("expired_msg")	//动态口令将要到期提示
#define		STR_DYNOFFSET		_T("dynoffset")		//动态口令偏移自动弹出同步标志
#define		STR_BKPWD_FLAG		_T("bkpwd_flag")		//华龙证券银证转账功能 银行转券商时是否显示银行密码标志位
#define		STR_TOKENTYPE		_T("tokentype")		//UKEY的类型，如文鼎创 飞天诚信等
#define		STR_UKEY_VER		_T("ukey_ver")		//UKEY的版本，一代还是二代
#define		STR_UKEY_UNSAFE_LOGIN	_T("ukey_unsafe_login")	//key非交易登录用于向后台请求签名原文
#define		STR_BROKER			_T("broker")		//券商选项，资源中的IDS_BROKER如果配置了，校验用户的时候传后台
#define		STR_RCQX			_T("rcqx")			//融出期限
#define		STR_YXRCQX			_T("yxrcqx")		//允许融出期限
#define		STR_NHLV			_T("nhlv")			//年化利率
#define		STR_ACTION			_T("action")		//操作，例如后台返回的需要再次发送请求包"try_again"
#define		STR_UKEY_URGENT		_T("ukey_urgent")	//ukey紧急口令登录
#define		STR_UNSAFE_LOGIN	_T("unsafe_login")	//非安全方式登录
#define		STR_QX			_T("qx")			//期限
#define		STR_KCWT		_T("kcwt")			//可撤单委托标志	1表示可
#define		STR_CJWDH		_T("cjwdh")			//成交约定号
#define		STR_GLBKTQSY	_T("glbktqsy")		//是否过滤不可提前索还的 1表示过滤
#define		STR_SHYY		_T("shyy")			//索还原因
#define		STR_WTXH		_T("wtxh")			//委托序号
#define		STR_TQRQ		_T("tqrq")			//提前索还日期
#define		STR_HYBH		_T("hybh")			//合约编号
#define		STR_DFHYBH		_T("dfhybh")		//对方合约编号
#define		STR_ZQQX		_T("zqqx")			//展期期限

//以下字段定义按照海通转融通董陈刚写的文档中的字段来定义的			
#define		STR_QX			_T("qx")			//期限
#define		STR_KCWT		_T("kcwt")			//可撤单委托标志	1表示可
#define		STR_CJWDH		_T("cjwdh")			//成交约定号
#define		STR_GLBKTQSY	_T("glbktqsy")		//是否过滤不可提前索还的 1表示过滤
#define		STR_SHYY		_T("shyy")			//索还原因
#define		STR_WTXH		_T("wtxh")			//委托序号
#define		STR_TQRQ		_T("tqrq")			//提前索还日期
#define		STR_HYBH		_T("hybh")			//合约编号
#define		STR_HYSL		_T("hysl")			//合约数量
#define		STR_DFHYBH		_T("dfhybh")		//对方合约编号
#define		STR_ZQQX		_T("zqqx")			//展期期限
//////////////////////
#define     STR_CX_GPXX     _T("cx_gpxx")       // #6923# [11/29/2012 lizhangqing]金元提示创业板或退市信息查询   
#define     STR_TIPCOUNT     _T("tipcount")      // #6923# [11/29/2012 lizhangqing]
#define		STR_CTP_EXTEND	_T("ctp_extend")	// Task[956]：ctp扩展数据__Modify_by_NieBinBin_Begin_[6/20/2013]

//Add by ligaoliang; 金通#2210# ；
#define     STR_QSZT        _T("qs_zt") // 签署状态
#define     STR_QS_MENUID   _T("qs_menu_id") //协议签署 menu ID
//Add end; 

#define     STR_DATA_TYPE  _T("data_type") //Add by ligaoliang;金通#4103# 保存列表的datatype；

#define		STR_PL_CDCL		_T("pl_cdcl")			// 批量拆单策略
#define		STR_GDSLCX		_T("gdslcx")			// 固定数量策略
#define		STR_SJSLCX		_T("sjslcx")			// 随机数量策略
#define		STR_DJSLCX		_T("djslcx")			// 递减数量策略

//Add by ligaoliang; 金通#5215#
#define     STR_RZJE        _T("rzje")  //融资金额
#define     STR_RZLX        _T("rzlx")  //融资利息
#define     STR_RZFY        _T("rzfy")  //融资费用
#define     STR_CX_GT_GPXX  _T("cx_gt_gpxx") //主站没有股票信息，从柜台查
//Add end

#define		STR_YJSG_SUPPORT		_T("yjsg_support")	//后台是否支持一键新股申购
#define     STR_YJSG_INIT_FINISHED	_T("yjsg_init_finished")	//新股一键申购页面读取完毕

//__Add_by_lirenbo_SEC_VER_<[60702][61202]>[委托需求]适当性管理_BEGIN  [2017-6-6 13:40]
#define		STR_SUPPORT_JJ_RISK		   _T("support_jj_risk")	//后台是否支持基金适当性管理
#define		STR_SUPPORT_JJ_DSDE_RISK   _T("support_jj_dsde_risk")	//后台是否支持基金定投适当性管理
#define		STR_USER_LEVEL  		   _T("user_level")	        //用户类别  个人 0   机构 1
//__Add_by_lirenbo_SEC_VER_<[60702][61202]>END

//__Add_by_lirenbo_SEC_VER_<[65137]>OTC要同步开放式基金下推荐品匹配_BEGIN  [2017-7-4 10:37]
#define		STR_SUPPORT_OTC_RISK		   _T("support_otc_risk")	//后台是否支持OTC适当性管理
//__Add_by_lirenbo_SEC_VER_<[65137]>END

#define		STR_TOOL_NOTICE	_T("tool_notice") //工具栏的提示文本
#define		STR_ROW_WIDTH	_T("row_width")  //工具栏的提示文本控件宽度，从右边到左边

#define		STR_DQRQ		_T("dqrq")		//到期日期 add by xuyapeng
#define		STR_KZHSL		_T("kzhsl")		//可转换数量 add by xuyapeng

#define		STR_INTERACT_SH		_T("interact_separate_handle")		//交互模式单独处理标识 add by dingjun

#define     STR_GPHZ_PTMM   _T("gphz_ptmm")  //Add by ligaoliang; 股票划转普通密码
#define     STR_GPHZ_PTZH   _T("gphz_ptzh")  //Add by ligaoliang; 股票划转普通账号
#define     STR_GPHZ_CHECKDLG _T("gphz_checkdlg") //Add by ligaoliang; 股票划转是否弹出密码输入框。

#define     STR_DWBZ          _T("dwbz")  //Add by ligaoliang;中金#29903#
#define     STR_ADDQUERY      _T("addquery") //Add by ligaoliang;中金#29903#

#define		STR_MINI_WEITUO	  _T("mini_weituo")			//中信证券-闪电下单过滤撤单 闪电下单标识 [#37976# dingjun 2016/05/17]
//日信证券-指定三方存管增加撤销功能 [#32122# dingjun 2016/05/04]
#define		STR_BANK_NAME	  _T("bank_name")		//银行名称
#define		STR_NEED_PASSWORD _T("need_password")	//三方存管撤销是否需要密码
#define		STR_BZ			  _T("bz")				//币种
#define		STR_ORIGIN_YHDM	  _T("origin_yhdm")		//原始银行代码
#define		STR_ORIGIN_YHMM	  _T("origin_yhmm")		//原始银行密码
#define		STR_ORIGIN_YHKH	  _T("origin_yhkh")		//原始银行卡号
#define		STR_ORIGIN_BZ	  _T("origin_bz")		//原始币种
//end [#32122# dingjun 2016/05/04]

//东莞证券-手机密保绑定解绑	[#55485# dingjun 2017/03/09]
#define		STR_SERIAL_NUMBER			_T("serial_number")	//密保序列号
#define		STR_CELLPHONE_NUMBER		_T("cp_number")		//手机号码
#define		STR_NO_INTERACT				_T("no_interact")	//接口不要返回交互模式
#define		STR_CP_DYNPWD				_T("cp_dynpwd")		//手机密令
//end [#55485# dingjun 2017/03/09]

#define		STR_FXJB				_T("fxjb")		       //风险级别

#define		STR_TIP					_T("tip")				//提示信息
//CMD 的具体请求
#define    CMD_GPHZ_CHECKPTZH  _T("gphz_checkptzh")  //Add by ligaoliang; 股票划转中对普通账户的校验。

//基金智能定投CMD
#define		CMD_ZN_CXWT   		_T("zn_cxwt")					// 查询智能委托
#define		CMD_ZN_CXCLZB		_T("zn_cxclzb")					// 查询策略指标
#define		CMD_ZN_DTQY			_T("zn_dtqy")					// 智能定投签约
#define		CMD_ZN_DTJY			_T("zn_dtjy")					// 智能定投解约
//end
#define		CMD_XD_GET_PASSPORT _T("xd_get_passport")			//通过下单取通行证
#define		CMD_CX_XGXX			_T("cx_xgxx")	//修改-冯 银河-新股申购 #3804# 2012/5/10 查询新股信息

///修改-冯 华宝-增加待购回菜单 #4125# 2012/06/20 
#define		CMD_CX_DGH			_T("cx_dgh")					//待购回查询

#define		CMD_QL_ZJTZ				_T("ql_zjtz")			// 查询资金台帐列表
#define		CMD_QL_ZJTZ_LIST		_T("ql_zjtz_list")		// 查询资金台帐列表（多行）
#define		CMD_QL_ZJTZ_YE			_T("ql_zjtz_ye")		// 查询资金台帐资金余额
#define		CMD_QL_ZJTZZZ			_T("ql_zjtzzz")			// 资金台帐内部转账
#define		CMD_QL_MRZJGJ			_T("ql_mrzjgj")			// 买入资金归集
#define		CMD_QL_ZJTZ_ZZLS		_T("ql_zjtz_zzls")		// 查询资金台帐转账流水
#define		CMD_QL_ZJTZ_BANK		_T("ql_zjtz_bank")		// 查询资金台帐银行列表
#define		CMD_QL_ZJTZ_YHZZ		_T("ql_zjtz_yhzz")		// 资金台帐银行转帐
#define		CMD_QL_ZJTZ_YHLS		_T("ql_zjtz_yhls")		// 查询资金台帐银行流水
#define		CMD_QL_ZJTZ_JHZZ		_T("ql_zjtz_jhzz")		// 资金台帐计划转账
#define		CMD_QL_ZJTZ_JHZZXG		_T("ql_zjtz_jhzzxg")	// 资金台帐计划转账修改
#define		CMD_QL_ZJTZ_JHZZCX		_T("ql_zjtz_jhzzcx")	// 资金台帐计划转账撤消
#define		CMD_QL_ZJTZ_JHZZLS		_T("ql_zjtz_jhzzls")	// 查询资金台帐计划转账流水
#define		CMD_QL_ZJTZ_ZJMX		_T("ql_zjtz_zjmx")		// 查询资金台帐资金明细
#define		CMD_QL_ZJTZ_ZJMX_HIS	_T("ql_zjtz_zjmx_his")	// 查询资金台帐历史资金明细

#define		CMD_ZDSHWT_CX_HBCPZJ	_T("zdshwt_cx_hbcpzj")	// 查询货币产品资金
#define		CMD_ZDSHWT_CX_ZDSHBZ	_T("zdshwt_cx_zdshbz")	// 查询自动赎回标志
////修改-冯 银河-营业部公告 #2934# 2012/5/2
#define		CMD_GET_INFO_INDEX		_T("get_info_index")	// 获取公告索引
#define		CMD_GET_INFO_DATA		_T("get_info_data")	// 获取公告索引

#define		CMD_ZQBJHG_MAIRU		_T("zqbjhg_mairu")		// 债券报价回购买入
#define		CMD_ZQBJHG_CHEDAN		_T("zqbjhg_chedan")		// 债券报价回购撤单
#define		CMD_ZQBJHG_TQZZ			_T("zqbjhg_tqzz")		// 债券报价回购提前终止
#define		CMD_ZQBJHG_YYTQZZ		_T("zqbjhg_yytqzz")		// 债券报价回购预约提前终止
#define		CMD_ZQBJHG_YYCX			_T("zqbjhg_yycx")		// 债券标价回购预约撤消
#define		CMD_ZQBJHG_TZXZ			_T("zqbjhg_tzxz")		// 债券报价回购停止续作
#define		CMD_ZQBJHG_CX_WT		_T("zqbjhg_cx_wt")		// 债券报价回购查询委托
#define		CMD_ZQBJHG_CX_KCWT		_T("zqbjhg_cx_kcwt")	// 债券报价回购查询可撤委托
#define		CMD_ZQBJHG_CX_CJ		_T("zqbjhg_cx_cj")		// 债券报价回购查询成交
#define		CMD_ZQBJHG_CX_LSWT		_T("zqbjhg_cx_lswt")	// 债券报价回购查询历史委托
#define		CMD_ZQBJHG_CX_LSCJ		_T("zqbjhg_cx_lscj")	// 债券报价回购查询历史成交
#define		CMD_ZQBJHG_CX_WDQ		_T("zqbjhg_cx_wdq")		// 债券报价回购查询未到期
#define		CMD_ZQBJHG_CX_CPXX		_T("zqbjhg_cx_cpxx")	// 债券报价回购查询产品信息
#define		CMD_ZQBJHG_CX_SQLS		_T("zqbjhg_cx_sqls")	// 债券报价回购查询申请流水
#define		CMD_ZQBJHG_CX_ZYWMX		_T("zqbjhg_cx_zywmx")	// 债券报价回购查询质押物明细
#define     CMD_ZQBJHG_ZDXZ	        _T("zqbjhg_zdxz")       // 债券报价回购自动续作
#define		CMD_ZQBJHG_XGXZ			_T("zqbjhg_xgxz")		// 债券报价回购修秘诀续作
#define     CMD_ZQBJHG_YWJS         _T("zqbjhg_ywjs")       // 债券报价回购业务介绍
#define		CMD_ZQBJHG_CX_YYWT		_T("zqbjhg_cx_yywt")	// 债券报价回购查询预约委托
#define		CMD_ZQBJHG_CX_SYED		_T("zqbjhg_cx_syed")	// 债券报价回购查询剩余额度
#define		CMD_ZQBJHG_CX_CC		_T("zqbjhg_cx_cc")		// 债券报价回购查询持仓
#define		CMD_ZQBJHG_CX_KYYE		_T("zqbjhg_cx_kyye")	// 债券报价回购查询可用余额

//___Begin_Modify_by_Tangjiahua_SEC_VER_方正泉购通泉银通_[2013/5/31 11:01]
#define		CMD_ZQBJHG_FZQYLAUTH	_T("zqbjhg_fzqyl_auth")		// 泉友利认证
#define		CMD_ZQBJHG_FZQGTAUTH	_T("zqbjhg_fzqgt_auth")		// 泉购通认证
#define		CMD_ZQBJHG_FZQYTAUTH	_T("zqbjhg_fzqyt_auth")		// 泉银通认证
#define		CMD_ZQBJHG_FZQGTOPEN	_T("zqbjhg_fzqgt_open")		// 泉购通签署协议
#define		CMD_ZQBJHG_FZQYTOPEN	_T("zqbjhg_fzqyt_open")		// 泉银通签署协议
#define		CMD_ZQBJHG_FZQGTCPCX	_T("zqbjhg_fzqgt_cpcx")		// 泉购通产品查询
#define		CMD_ZQBJHG_FZQGTSQCX	_T("zqbjhg_fzqgt_sqcx")		// 泉购通申请查询
#define		CMD_ZQBJHG_FZQGTDJ		_T("zqbjhg_fzqgt_dj")		// 泉购通登记
#define		CMD_ZQBJHG_FZQGTXG		_T("zqbjhg_fzqgt_xg")		// 泉购通修改
#define		CMD_ZQBJHG_FZQGTQX		_T("zqbjhg_fzqgt_qx")		// 泉购通取消
#define		CMD_ZQBJHG_FZQYTCXZZ	_T("zqbjhg_fzqyt_cxzz")		// 泉银通查询转账
#define		CMD_ZQBJHG_FZQYTDJ		_T("zqbjhg_fzqyt_dj")		// 泉银通登记
#define		CMD_ZQBJHG_FZQYTXG		_T("zqbjhg_fzqyt_xg")		// 泉银通修改
#define		CMD_ZQBJHG_FZQYTQX		_T("zqbjhg_fzqyt_qx")		// 泉银通取消
//___End_Modify_by_Tangjiahua_SEC_VER

#define     CMD_SHOW_NEWTIPINFO       _T("show_new_tip_info")    //Add by ligaoliang;中信金通#1907#显示新业务提示说明

//Task[935]：__Modify_by_yinkanjie_Begin_[7/17/2013]
#define		CMD_ZJDB_CX_DBLS		_T("zjdb_cx_dbls")			// 宏源资金调拨流水
#define		CMD_ZJDB_CX_KSJY		_T("zjdb_cx_ksjy")			// 宏源资金调拨快速交易
#define		CMD_ZJDB_CX_JZJY		_T("zjdb_cx_jzjy")			// 宏源资金调拨集中交易
#define		CMD_ZJDB_CX_KYJE		_T("zjdb_cx_kyje")			// 宏源资金调拨查询可用金额
#define		CMD_ZJDB_CX_KQJE		_T("zjdb_cx_kqje")			// 兴业资金调拨查询可取余额

#define		CMD_GFDB_CX_DBLS		_T("gfdb_cx_dbls")			// 股份调拨查询流水
#define		CMD_GFDB_WT				_T("gfdb_wt")				// 股份调拨提交委托
#define		CMD_XYCTPJZJY_CHECK		_T("xyctpjzjy_check")		// 兴业CTP集中交易登陆校验

#define		CMD_SZ_BJHG_CX_CPXX		_T("sz_bjhg_cx_cpxx")	// 查询深证证券报价回购产品信息
#define		CMD_SZ_BJHG_MAIRU		_T("sz_bjhg_mairu")		// 深证报价回购买入
#define		CMD_SZ_BJHG_CX_KGHSL	_T("sz_bjhg_cx_kghsl")	// 深证报价回购查询可购回数量
#define		CMD_SZ_BJHG_CHEDAN		_T("sz_bjhg_chedan")	// 深证债券报价回购撤单
#define		CMD_SZ_BJHG_CX_KCWT		_T("sz_bjhg_cx_kcwt")	// 深证报价回购查询可撤委托
#define		CMD_SZ_BJHG_YYMR		_T("sz_bjhg_yymr")		// 深圳报价回购预约买入
#define		CMD_SZ_BJHG_CX_WDQHG	_T("sz_bjgh_cx_wdqhg")	// 深圳报价回购查询未到期购回
#define		CMD_SZ_BJHG_YYTQGH		_T("sz_bjhg_yytqgh")	// 深圳报价回购预约提前购回
#define		CMD_SZ_BJHG_YYQX		_T("sz_bjhg_yyqx")		// 深圳报价回购预约取消
#define		CMD_SZ_BJHG_CX_YYWT		_T("sz_bjhg_cx_wt")		// 深证报价回购查询委托
#define		CMD_SZ_BJHG_CX_YYQKSQLS _T("sz_bjhg_cx_yyqksqls") //深圳报价回购查询预约取款申请流水
#define		CMD_SZ_BJHG_YYQK_SQ		_T("sz_bjhg_yyqk_sq")   // 深圳报价回购预约取款申请
#define		CMD_SZ_BJHG_YYQK_CX		_T("sz_bjhg_yyqk_cx")   // 深圳报价回购预约取款撤销
#define     CMD_SZ_BJHG_ZDXZ        _T("sz_bjhg_zdxz")     //深圳报价回购自动续作
#define     CMD_SZ_BJHG_TZXZ        _T("sz_bjhg_tzxz")     //深圳报价回购停止续作
#define     CMD_SZ_BJHG_XGXZ        _T("sz_bjhg_xgxz")     //深证报价回购修改续作
#define		CMD_SZ_BJHG_CX_FDLL		_T("sz_bjhg_cx_fdll")	// 查询深证证券报价回购产品分段利率
#define		STR_XYJG				_T("xyjg")					// 协议价格
#define		STR_ZSL					_T("zsl")					// 折算率

//债券回购
#define		CMD_ZQHG_CX_BZQMX		_T("zqhg_cx_bzqmx")		// 债券回购查询标准券明细
#define		CMD_ZQHG_CX_BZQ			_T("zqhg_cx_bzq")		// 债券回购查询标准券
#define		CMD_ZQHG_CX_RZHGHZ		_T("zqhg_cx_rzhghz")	// 债券回购查询融资回购汇总
#define		CMD_ZQHG_CX_GHQ			_T("zqhg_cx_ghq")		// 债券回购查询购回券

#define		CMD_ZQNHG_CX_KYSL		_T("zqnhg_cx_kysl")		// 债券逆回购查询可用数量  
#define		CMD_ZQNHG_GH			_T("zqnhg_gh")

//__Add_by_lirenbo_SEC_VER_<[58677]>[中信证券-交易需求]质押回购客户端同步调整_BEGIN  [2017-4-17 10:02]
#define		CMD_ZQHG_CX_ZKTS_GHJ	_T("zqhg_cx_zktx_ghj")	// 债券回购查询占款天数和购回价  
//__Add_by_lirenbo_SEC_VER_<[58677]>END

#define		STR_CSJE				_T("csje")					// 初始金额
#define		STR_GHJE				_T("ghje")					// 购回金额
#define		STR_GHLL				_T("ghll")					// 购回利率
#define		STR_LYBZB				_T("lybzb")					// 履约保障比
#define		CMD_YDGH_CSJE			_T("ydgh_cx_csje")			// 约定购回初始金额
#define		CMD_YDGH_GHXX			_T("ydgh_cx_ghxx")			// 约定购回相关（利率和金额）
#define		CMD_YDGH_CX_BDQ			_T("ydgh_cx_bdq")			// 约定购回查询标的券
#define		CMD_YDGH_CX_CPLL		_T("ydgh_cx_cpll")			// 约定购回查询产品利率
#define		CMD_YDGH_CX_SXED		_T("ydgh_cx_sxed")			// 约定购回查询授信额度
#define		CMD_YDGH_CX_WGHHY		_T("ydgh_cx_wghhy")			// 约定购回未购回合约
#define		CMD_YDGH_CX_BDQXX		_T("ydgh_cx_bdqxx")			// 约定购回标的券信息查询

#define		CMD_YDGH_CX_DQHY		_T("ydgh_cx_dqhy")			// 约定购回查询当前合约
#define		CMD_YDGH_CX_ZZHY		_T("ydgh_cx_zzhy")			// 约定购回查询终止合约
#define		CMD_YDGH_CX_LSHY		_T("ydgh_cx_lshy")			// 约定购回查询历史合约


#define		CMD_YDGH_CSJYSQ			_T("ydgh_csjysq")			// 约定购回初始交易申请
#define		CMD_YDGH_LYBZJYSQ		_T("ydgh_lybzjysq")			// 约定购回履约保证交易申请
#define		CMD_YDGH_TQGHSQ			_T("ydgh_tqghsq")			// 约定购回提前购回申请
#define		CMD_YDGH_YQGHSQ			_T("ydgh_yqghsq")			// 约定购回延期购回申请
#define		CMD_YDGH_CX_KCWT		_T("ydgh_cx_kcwt")			// 约定购回可撤委托
#define		CMD_YDGH_CD				_T("ydgh_cd")				// 约定购回撤单
#define     CMD_YDGH_EXTRABLXX      _T("ydgh_extra_blxx")       //约定购回初始交易申请额外比例信息，中原1360

//___Begin_Modify_by_Tangjiahua_SEC_VER_#872#_[2013/6/26 14:58]
#define		CMD_GPZYHG_BDQ				_T("gpzyhg_bdq")			// 股票质押回购标的券
#define		CMD_GPZYHG_CPLL				_T("gpzyhg_cpll")			// 股票质押回购产品利率
#define		CMD_GPZYHG_SXED				_T("gpzyhg_sxed")			// 股票质押回购授信额度
#define		CMD_GPZYHG_RCF				_T("gpzyhg_rcf")			// 股票质押回购融出方
#define		CMD_GPZYHG_P1_ZDCSJE		_T("gpzyhg_p1_zdcsje")		// 股票质押回购最大初始金额
#define		CMD_GPZYHG_P1_GLGJLBFYYL	_T("gpzyhg_p1_glgjlbfyyl")	// 股票质押回购购回利率、购回金额、履约保障比、费用、预计利息
#define		CMD_GPZYHG_CSJYSQ			_T("gpzyhg_csjysq")			// 股票质押回购初始交易申请
#define		CMD_GPZYHG_JYHT_BCZY		_T("gpzyhg_jyht_bczy")		// 股票质押回购交易合同-补充质押
#define		CMD_GPZYHG_JYHT_BFJCZY		_T("gpzyhg_jyht_bfjczy")	// 股票质押回购交易合同-部分解除质押
#define		CMD_GPZYHG_JYHT_TQYQGH		_T("gpzyhg_jyht_tqyqgh")	// 股票质押回购交易合同-提前延期购回
#define		CMD_GPZYHG_P2_FYZXLYBZB		_T("gpzyhg_p2_fyzxlybzb")	// 股票质押回购费用、最新履约保障比
#define		CMD_GPZYHG_BCZYSQ			_T("gpzyhg_bczysq")			// 股票质押回购补充质押申请
#define		CMD_GPZYHG_BFJYSRQR			_T("gpzyhg_bfjysrqr")		// 股票质押回购部分解押输入确认
#define		CMD_GPZYHG_BFJCZYSQ			_T("gpzyhg_bfjczysq")		// 股票质押回购部分解除质押申请
#define		CMD_GPZYHG_P45_GLGJLBB		_T("gpzyhg_p45_glgjlbb")	// 股票质押回购申请购回利率、申请购回应付金额、最新履约保障比
#define		CMD_GPZYHG_TQYQGHSQ			_T("gpzyhg_tqyqghsq")		// 股票质押回购提前延期购回申请
#define		CMD_GPZYHG_SQCX				_T("gpzyhg_sqcx")			// 股票质押回购申请查询
#define		CMD_GPZYHG_SQCD				_T("gpzyhg_sqcd")			// 股票质押回购申请撤单
//___End_Modify_by_Tangjiahua_SEC_VER

//___Begin_Modify_by_Tangjiahua_SEC_VER_#12346#_[2014/11/18 10:17]
#define		CMD_WLTP_CX_GDDHXX			_T("wltp_cx_gddhxx")		// 网络投票查询股东大会信息
#define		CMD_WLTP_CX_TPYAXX			_T("wltp_cx_tpyaxx")		// 网络投票查询投票议案信息
#define		CMD_WLTP_WT					_T("wltp_wt")				// 网络投票委托确认
#define		CMD_WLTP_CX_WT				_T("wltp_cx_wt")			// 网络投票查询委托
//___End_Modify_by_Tangjiahua_SEC_VER

#define		CMD_ZQT_CY				_T("zqt_cy")				// 资券通参与
#define		CMD_ZQT_TC				_T("zqt_tc")				// 资券通退出
#define		CMD_ZQT_CX_KCYBDQ		_T("zqt_cx_kcybdq")			// 资券通查询可参与标的券
#define		CMD_ZQT_CX_ZQT			_T("zqt_cx_zqt")			// 资券通查询资券通
#define		CMD_ZQT_CX_GUPIAO		_T("zqt_cx_gupiao")			// 资券通查询持仓
#define		CMD_ZQT_CX_WEITUO		_T("zqt_cx_weituo")			// 资券通查询委托
#define		CMD_ZQT_CX_CHENGJIAO	_T("zqt_cx_chengjiao")		// 资券通查询成交

#define		CMD_CX_KHXX			_T("cx_khxx")			// 客户信息
#define		CMD_JJZJKH			_T("jjzjkh")			// 基金资金开户
#define		CMD_JJGSKH			_T("jjgskh")			// 基金公司开户
#define		CMD_JJGSKH_YY		_T("jjgskh_yy")			// 基金公司预约开户
#define		CMD_CXJJZJZH		_T("cxjjzjzh")			// 查询基金资金帐户
#define		CMD_JJ_CXKHXX		_T("jj_cxkhxx")			// 查询基金开户信息，如：是否已开户等
#define		CMD_JJ_DSDE_DJ		_T("jj_dsde_dj")		// 基金定时定额登记
#define		CMD_JJ_DSDE_BY		_T("jj_dsde_by")		// 基金定时定额变约
#define		CMD_JJ_DSDE_QX		_T("jj_dsde_qx")		// 基金定时定额取消
#define		CMD_JJ_CX_PZDMXX	_T("jj_cx_pzdmxx")		// 基金品种代码信息查询
#define		CMD_JJ_CX_JJXQ		_T("jj_cx_jjxq")		// 基金详细信息查询
#define		CMD_JJ_CX_JJZKL		_T("jj_cx_jjzkl")		// 基金折扣率查询
#define		CMD_JJ_QU_FXJB		_T("jj_qu_fxjb")		// 基金查询风险级别
#define		CMD_JJ_SET_FXJB		_T("jj_set_fxjb")		// 基金设置风险级别
#define		CMD_JJ_DSSH_DJ		_T("jj_dssh_dj")		// 基金定时定额赎回登记
#define		CMD_JJ_DSSH_BY		_T("jj_dssh_by")		// 基金定时定额赎回变约
#define		CMD_JJ_DSSH_QX		_T("jj_dssh_qx")		// 基金定时定额赎回取消
#define		CMD_JJ_DSSH_CXWT	_T("jj_dssh_cxwt")		// 基金定时定额赎回查询委托
#define		CMD_JJ_CX_ZRDM		_T("jj_cx_zrdm")		// 基金查询转入代码
#define		CMD_JJ_XG_CBJ		_T("jj_xg_cbj")			// 基金修改成本价
#define		CMD_JJ_CX_KCHSL		_T("jj_cx_kchsl")		// 基金查询可拆分合并数量
#define		CMD_JJ_CX_CFHBXX	_T("jj_cx_cfhbxx")		// 基金查询拆分合并公开信息
#define		CMD_JJ_CFHB			_T("jj_cfhb")			// 基金拆分合并委托
#define		CMD_JJ_CHANGE		_T("jj_change")			// 基金盘后业务转换
#define		CMD_JJ_CX_WTJH		_T("jj_cx_wtjh")		// 基金查询委托计划
#define		CMD_JJ_CX_CZLB		_T("jj_cx_czlb")		// 基金盘后业务查询交易类别
#define		CMD_JJ_QTJY			_T("jj_qtjy")			// 基金盘后业务其他交易委托
#define		CMD_JJ_CX_WTSL		_T("jj_cx_wtsl")		// 基金盘后业务其他交易查询委托数量
#define		CMD_JJ_CX_ZJYE		_T("jj_cx_zjye")		// 基金可用资金余额 宏源#2149

#define		CMD_JJ_CX_ZXJE		_T("jj_cx_zxje")		// 华融证券查询最小定投金额，基金信息中不返回

//__Add_by_lirenbo_SEC_VER_<[65501]>[东海证券-委托需求]基金转托管_BEGIN  [2017-7-31 17:34]
#define		CMD_JJ_CX_INFO		_T("jj_cx_info")	// 短期理财基金信息查询
#define		CMD_JJ_KXTZTG_ZC    _T("jj_kxtztg_zc")  //跨系统转托管转出
//__Add_by_lirenbo_SEC_VER_<[65501]>END

//___Begin_Modify_by_Tangjiahua_SEC_VER_#7568#_[2013/5/9 19:26]
#define		CMD_JJ_CX_DQLCJJXX		_T("jj_cx_dqlcjjxx")	// 短期理财基金信息查询
#define		CMD_JJ_CX_DQLCKSHMX		_T("jj_cx_dqlckshmx")	// 基金短期理财可赎回明细
#define		CMD_JJ_CX_DQLCDQKSHHZ	_T("jj_cx_dqlcdqkshhz")	// 基金短期理财到期可赎回汇总
//___End_Modify_by_Tangjiahua_SEC_VER
#define		CMD_JJ_CX_CPSY		_T("jj_cx_cpsy")		// 基金查询产品收益
#define		CMD_JJ_CX_CPSYXQ	_T("jj_cx_cpsyxq")		// 基金查询产品收益详情
#define		CMD_XJB_CX_CPSY_LIST _T("xjb_cx_cpsy_list")		// 信金宝查询产品收益
#define		CMD_XJB_CX_CPSYXQ	 _T("xjb_cx_cpsyxq")		// 信金宝查询产品收益详情

#define		CMD_DZHT_DZQMYD		_T("dzht_dzqmyd")		// 查询是否签署了电子签名约定
#define		CMD_DZHT_KQS_CX		_T("cx_kqsdzht")		// 查询电子合同（可签署的）
#define		CMD_DZHT_YQS_CX		_T("cx_yqsdzht")		// 查询电子合同（已签署的）
#define		CMD_DZHT_XGNR		_T("dzht_xgnr")			// 电子合同关内容
#define		CMD_DZHT_QS			_T("dzht_qs")			// 电子合同签署
#define		CMD_DZHT_JC			_T("dzht_jc")			// 电子合同解除
#define		CMD_DZHT_LS_CX      _T("dzht_cx_ls")		// 电子合同流水


#define		CMD_ETF_CASH		_T("etf_xjrg")			// ETF 现金认购
#define		CMD_ETF_STOCK		_T("etf_gprg")			// ETF 股票认购
#define		CMD_ETF_SHENGOU		_T("etf_shengou")		// ETF 申购
#define		CMD_ETF_SHUHUI		_T("etf_shuhui")		// ETF 赎回
#define		CMD_ETF_CXJJ		_T("etf_cxjj")			// ETF 查询基金信息
#define		CMD_ETF_CXRGCFG		_T("etf_cxrgcfg")		// ETF 查询认购成份股
#define		CMD_ETF_QU_LZDM		_T("etf_qu_lzdm")		// ETF 查询篮子代码
#define		CMD_ETF_QU_CFGXX	_T("etf_qu_cfgxx")		// ETF 查询成份股信息
#define		CMD_ETF_QU_LZWT_HB	_T("etf_qu_lzwt_hb")	// ETF 查询篮子委托合并
#define		CMD_ETF_QU_LZWT_MX	_T("etf_qu_lzwt_mx")	// ETF 查询篮子委托明细
#define		CMD_ETF_QU_CFG_WTSL _T("etf_qu_cfg_wtsl")	// 点击篮子补足时发请求到后台查询成分股委托数量

//__Add_by_lirenbo_SEC_VER_<[18076]>[中信证券_委托需求]深圳跨市ETF现金申购业务开发_BEGIN  [2015-6-4 14:36]
#define		CMD_CX_ETF_QXJTD_STATUS _T("etf_cx_qxjtd_status")		// 查询 ETF 是否支持全现金替代
//__Add_by_lirenbo_SEC_VER_<[18076]>END

#define		CMD_CNJJ_RG			_T("cnjj_rg")			// 场内基金认购
#define		CMD_CNJJ_SG			_T("cnjj_sg")			// 场内基金申购
#define		CMD_CNJJ_SH			_T("cnjj_sh")			// 场内基金赎回
#define		CMD_CNJJ_ZH			_T("cnjj_zh")			// 场内基金转换
#define		CMD_CNJJ_CXJJ		_T("cnjj_cxjj")			// 场内基金查询基金信息
#define		CMD_CNJJ_CXJJINFO	_T("cnjj_cxjjinfo")			//场内基金查询单只基金信息

#define		CMD_XQ_CX			_T("xq_cx")				// 行权查询：查询行权信息，如行权价格、可用数量等
#define		CMD_XQ_WT			_T("xq_wt")				// 行权委托

#define		CMD_YY_MAIRU		_T("yy_mairu")			// 要约买入
#define		CMD_YY_MAICHU		_T("yy_maichu")			// 要约卖出

#define		CMD_YYSG_WT			_T("yysg_wt")			// 预约申购：委托
#define		CMD_YYSG_CXWT		_T("yysg_cxwt")			// 预约申购：查询委托
#define		CMD_YYSG_CXCD		_T("yysg_cxcd")			// 预约申购：查询撤单
#define		CMD_YYSG_CD			_T("yysg_cd")			// 预约申购：撤单

#define		CMD_ZQ_FQ			_T("zq_fq")				// 中签放弃
#define		CMD_ZQ_CXFQ			_T("zq_cxfq")			// 中签撤销放弃

#define		CMD_QU_STK_PRICE	_T("cmd_qu_stk_price")	// 从委托主站取股票最新价
#define		CMD_REG_PUSH_CODE	_T("cmd_reg_push_code")	// 从委托主站注册股票推送
#define		CMD_CX_GDDL			_T("cx_gddl")			// 查询挂单队列
#define		CMD_CX_FUND			_T("cx_fund")			// 查询资金
#define		CMD_CX_GPXX			_T("cx_gpxx")			// 查询股票信息
#define		CMD_CX_WTSL			_T("cx_wtsl")			// 查询最大委托数量
#define		CMD_CX_GPXX_FROM_GT	_T("cx_gpxx_from_gt")	// 查询股票信息from柜台
	
#define		CMD_CX_USER_INFO    _T("cx_user_info")		// 查询用户信息		

#define		CMD_CX_KYSL			_T("cx_kysl")			// 查询可用数量 //修改-冯 申万-要约收购需求#3341# 2012/5/9
//#define		CMD_CX_JKXX			_T("cx_jkxx")			// 查询接口信息
#define		CMD_CX_FLB			_T("cx_flb")			// 查询费率表
#define		CMD_XD_PLWT			_T("xd_plwt")			// 批量下单
#define		CMD_CX_FUND_ALL		_T("cx_fund_all")		// 查询所有币种信息
#define		CMD_CX_GPXX_ALL		_T("cx_gpxx_all")		// 查询所有股票信息
#define		CMD_CX_TOKEN		_T("cx_token")			// 从接口查询一个token（uuid）

//__Modify_by_lirenbo_SEC_VER_<[1003][3798]>[金通-委托需求]新三板报价转让委托确认增加资源_BEGIN  [2014-2-14 10:38]
#define		CMD_SBWT_CX_TRANSFER_TYPE		_T("sbwt_cx_transfer_type")		// 三板委托查询转让类型
#define		STR_SBWT_TRANSFER_TYPE	     	_T("sbwtzrlx")		            // 三板委托转让类型
#define     STR_SBWT_CJHB_TYPE              _T("sbwt_cjhb")			        // 三板委托成交互报类型
//__Modify_by_lirenbo_SEC_VER_<[1003][3798]>END

//__Add_by_lirenbo_SEC_VER_<[39757]>[中信证券-交易需求]全国股转交易界面优化_BEGIN  [2016-6-12 13:35]
#define		CMD_SBWT_CX_YXGSB		_T("sbwt_cx_yxgsb")		// 三板委托查询优先股申报行情
#define		CMD_DZJY_CX_YXGSB		_T("dzjy_cx_yxgsb")		// 大宗交易查询优先股申报行情
//__Add_by_lirenbo_SEC_VER_<[39757]>END

#define		CMD_SBWT_CX_YXD		_T("sbwt_cx_yxd")		// 三板委托查询意向单行情
#define		CMD_DZJY_CX_YXD		_T("dzjy_cx_yxd")		// 大宗交易查询意向单行情
#define		CMD_CX_XGSG			_T("cx_xgsg")			// 查询新股申购信息
#define		CMD_CX_XGINFO		_T("cx_xginfo")			// 查询全部新股列表
#define		CMD_XGSG_FQRG		_T("xgsg_fqrg")			// 新股申购放弃认购
#define		CMD_XGSG_BJJE		_T("xgsg_bjje")			// 新股申购补缴金额
#define		CMD_XGSG_JSSZ		_T("xgsg_jssz")			// 新股申购交收顺序设置

#define		CMD_CX_FQXGINFO		_T("cx_fqxginfo")		//查询可放弃新股列表
#define		CMD_CX_JSSZINFO		_T("cx_jsszinfo")		//查询交收设置新股列表

#define		CMD_CX_YH_ZJGL		_T("cx_yh_zjgl")		// 查询银行资金管理信息
#define		CMD_SZ_YH_ZJGL		_T("sz_yh_zjgl")		// 设置银行资金管理信息

#define		CMD_QT_ZDJY			_T("qt_zdjy")			// 其他交易：指定交易

#define		CMD_BKM_CX_BANK		_T("bkm_cx_bank")		// 查询第三方存管银行
#define		CMD_BKM_CX_INFO		_T("bkm_cx_info")		// 查询客户第三方存管信息
#define		CMD_BKM_SET			_T("bkm_set")			// 设置第三方存管银行
#define     CMD_CX_SFCG_ZJZH    _T("cx_sfcg_zjzh")      // 查询三方存管资金账户

#define		CMD_ZJGP_CX_KJFS	_T("zjgp_cx_kjfs")		// 查询资金股票界面快捷按钮配置（银河证券）
#define		CMD_CX_ZHXX			_T("cx_zhxx")			// 查询帐户信息

#define     CMD_CX_MMLXLB       _T("cx_mmlxlb")         //查询密码类型列表

#define     CMD_CX_LIUHENG      _T("cx_liuheng")        //基金查询留痕
#define     CMD_CX_YDGHJYR      _T("cx_ydghjyr")        //查询约定购回交易日
//__Modify_by_lirenbo_SEC_VER_<[1001][3349]>[华泰-委托需求]华泰大宗交易增加盘后定价委托_BEGIN  [2014-1-3 16:47]
#define		CMD_CX_DZJY_PHDJWT_PRICE			_T("cx_phdjwt_price")		//查询盘后定价委托价格
#define		CMD_CX_DZJY_PHDJWT_ZIJIN	    	_T("dzjy_phdjwt_cxzj")	    //查询盘后定价委托价格
#define		CMD_CX_DZJY_PHDJWT_WTSL         	_T("cx_phdjwt_wtsl")	    //查询盘后定价委托价格
#define		STR_PTICE_TYPE		                _T("price_type")		    //价格类型
#define		STR_PHDJWT_MMFX		                _T("phdjwt_mmfx")		    //价格类型
#define		STR_DZJY_PHDJWT             		_T("dzjy_phdjwt")			// 大宗交易盘后定价委托标志
//__Modify_by_lirenbo_SEC_VER_<[1001][3349]>END
#define		CMD_DZJY_CX_DRCJ					_T("dzjy_cx_drcj")			//大宗交易查询当日成交
#define		CMD_DZJY_CXCD						_T("dzjy_cxcd")				//大宗交易查询撤单

#define     CMD_GZYFX_SBLX      _T("gzyfx_sblx")       //国债预发行申报类型

//修改-冯 广发-东兴需求#236# 2011/12/27 
#define		CMD_BIND_MOBILE_QUERY	_T("bind_mobile_query") //安全手机号查询请求
#define		CMD_BIND_AUTH_QUERY		_T("bind_auth_query")	//查询短信验证码
#define		CMD_SET_MOBILE_PHONE	_T("set_mobile_phone")	//设置安全手机号
#define		CMD_CX_LSDL_INFO		_T("cx_lsdl_info")	//c查询历史登录信息
#define		CMD_LIMIT_QU_HARDINFO  _T("limit_qu_hardinfo") //取硬件信息
#define		CMD_REQUEST_XY_DEPTINFO	_T("request_xy_deptinfo")	// 查询融资融券公告栏信息

//__Add_by_lirenbo_SEC_VER_<[60702][61202]>[委托需求]适当性管理_BEGIN  [2017-6-7 15:40]
#define		STR_RISK_CHECK				_T("risk_check")				//适当性管理检查
#define		STR_RISK_MATCH				_T("risk_match")				//适当性匹配
#define		STR_RISK_SERIAL				_T("risk_serial")				//适当性留痕编号
#define		CMD_RISK_AUTH_QUERY		    _T("risk_auth_query")	        //适当性查询短信验证码
#define		CMD_RISK_AUTH_CHECK		   _T("risk_auth_check")	        //适当性校验短信验证码
#define		CMD_RISK_CHECK_JYMM		   _T("risk_check_jymm")	        //适当性校验交易密码
//__Add_by_lirenbo_SEC_VER_<[60702][61202]>END

//__Add_by_lirenbo_SEC_VER_<[67326]>[中银国际-委托需求]双向委托客户端修改_BEGIN  [2017-8-1 14:33]
#define		STR_RISK_RQMC_SERIAL				_T("risk_rqmc_serial")				//适当性融券卖出留痕编号
//__Add_by_lirenbo_SEC_VER_<[67326]>END


#define     CMD_RZRQ_GHRQFY     _T("rzrq_ghrqfy")       // 归还融券费用
#define		CMD_RZRQ_KHJY		_T("rzrq_khjy")			// 融资融券认证
#define		CMD_RZRQ_MAIRU		_T("rzrq_mairu")		// 融资融券普通买入
#define		CMD_RZRQ_RZMQ		_T("rzrq_rzmq")			// 融资融券融资买券
#define		CMD_RZRQ_MAICHU		_T("rzrq_maichu")		// 融资融券普通卖出
#define		CMD_RZRQ_RQMC		_T("rzrq_rqmc")			// 融资融券融券卖出
#define		CMD_RZRQ_XGSG		_T("rzrq_xgsg")			// 融资融券新股申购
#define		CMD_RZRQ_CD			_T("rzrq_cd")			// 融资融券撤单
#define		CMD_RZRQ_CXBANK		_T("rzrq_cxbank")		// 融资融券查询银行
#define		CMD_RZRQ_CXSXED		_T("rzrq_cxsxed")		// 融资融券查询授信额度
#define		CMD_RZRQ_CXZJ		_T("rzrq_cxzj")			// 融资融券查询资金
#define		CMD_RZRQ_CXGP		_T("rzrq_cxgp")			// 融资融券查询股票
#define		CMD_RZRQ_CXRZED		_T("rzrq_cxrzed")		// 融资融券查询融资额度
#define		CMD_RZRQ_CXRQED		_T("rzrq_cxrqed")		// 融资融券查询融券额度
#define		CMD_RZRQ_CXRZFZ		_T("rzrq_cxrzfz")		// 融资融券查询融资负债
#define		CMD_RZRQ_CXRQFZ		_T("rzrq_cxrqfz")		// 融资融券查询融券负债
#define		CMD_RZRQ_CXWT		_T("rzrq_cxwt")			// 融资融券查询委托
#define		CMD_RZRQ_CXCJ		_T("rzrq_cxcj")			// 融资融券查询成交
#define		CMD_RZRQ_RZFZ_CXZDYHK	_T("rzrq_rzfz_cxzdyhk")		// 融资融券查询自定义还款
#define		CMD_RZRQ_RQFZ_CXZDYHK	_T("rzrq_rqfz_cxzdyhk")		// 融资融券查询自定义还款
#define		CMD_RZRQ_CXZJLS		_T("rzrq_cxzjls")		// 融资融券查询资金流水
#define		CMD_RZRQ_CXJGD		_T("rzrq_cxjgd")		// 融资融券查询交割单
#define		CMD_RZRQ_CXHZLS		_T("rzrq_cxhzls")		// 融资融券查询划转流水
#define		CMD_RZRQ_CXDBP		_T("rzrq_cxdbp")		// 融资融券查询担保品
#define		CMD_RZRQ_CXMRBDQ	_T("rzrq_cxmrbdq")		// 融资融券查询可融资买入标的券
#define		CMD_RZRQ_CXMCBDQ	_T("rzrq_cxmcbdq")		// 融资融券查询可融券卖出标的券
#define		CMD_RZRQ_CXSXEDBG	_T("rzrq_cxsxedbg")		// 融资融券查询授信额度变更
#define		CMD_RZRQ_MQHK		_T("rzrq_mqhk")			// 融资融券卖券还款
#define		CMD_RZRQ_MQHQ		_T("rzrq_mqhq")			// 融资融券买券还券
#define		CMD_RZRQ_ZJHK		_T("rzrq_zjhk")			// 融资融券直接还款
#define		CMD_RZRQ_ZJHQ		_T("rzrq_zjhq")			// 融资融券直接还券
#define		CMD_RZRQ_DBPHZ		_T("rzrq_dbphz")		// 融资融券担保品划转
#define		CMD_RZRQ_CXDBPHZ	_T("rzrq_cxdbphz")		// 融资融券查询担保品划转
#define		CMD_RZRQ_DBPHZCD	_T("rzrq_dbphzcd")		// 融资融券担保品划转撤单
#define		CMD_RZRQ_XGMM		_T("rzrq_xgmm")			// 融资融券修改密码
#define		CMD_RZRQ_XGCBJ		_T("rzrq_xgcbj")		// 融资融券修改成本价
#define		CMD_RZRQ_SQBGSXED	_T("rzrq_sqbgsxed")		// 融资融券申请变更授信额度
#define		CMD_RZRQ_SQZZSXED	_T("rzrq_sqzzsxed")		// 融资融券申请终止授信额度
#define		CMD_RZRQ_CX_BZJ			_T("rzrq_cx_bzj")			// 融资融券查询保证金
#define		CMD_RZRQ_CX_PTGP		_T("rzrq_cx_ptgp")			// 融资融券查询普通股票
#define		CMD_RZRQ_CX_FZHZXX		_T("rzrq_cx_fzhzxx")		// 融资融券查询负债汇总信息
#define		CMD_RZRQ_CX_RZFZHZ		_T("rzrq_cx_rzfzhz")		// 融资融券查询融资汇总信息
#define		CMD_RZRQ_CX_RZFZDDMX	_T("rzrq_cx_rzfzddmx")		// 融资融券查询融资负债订单明细
#define		CMD_RZRQ_CX_RQFZDDMX	_T("rzrq_cx_rqfzddmx")		// 融资融券查询融券负债订单明细
#define		CMD_RZRQ_CX_QTFZDD		_T("rzrq_cx_qtfzdd")		// 融资融券查询其他负债订单
#define		CMD_RZRQ_CX_DHFZDD		_T("rzrq_cx_dhfzdd")		// 融资融券查询多还负债订单
#define		CMD_RZRQ_CX_FZBDLS		_T("rzrq_cx_fzdbls")		// 融资融券查询负债变动流水
#define		CMD_RZRQ_CX_NJYGHWT		_T("rzrq_cx_njyghwt")		// 融资融券查询非交易过户委托
#define		CMD_RZRQ_CX_YCHRZFZMX	_T("rzrq_cx_ychrzfzmx")		// 融资融券查询已偿还融资负债明细
#define		CMD_RZRQ_CX_YCHRQFZMX	_T("rzrq_cx_ychrqfzmx")		// 融资融券查询已偿还融券负债明细
#define     CMD_RZRQ_CX_RZFZMX		_T("rzrq_cx_rzfzmx")		// 查询融资负债明细
#define		CMD_RZRQ_CX_RQFZMX		_T("rzrq_cx_rqfzmx")		// 查询融券负债明细
#define		CMD_RZRQ_CX_FZBDLSLS	_T("rzrq_cx_fzbdlsls")		// 融资融券负债变动历史流水
#define		CMD_RZRQ_CX_NJYGHLSWT	_T("rzrq_cx_njyghlswt")		// 融资融券非交易过户历史委托
#define		CMD_RZRQ_CX_RQJYYK		_T("rzrq_cx_rqjyyk")		// 查询融券交易盈亏
#define		CMD_RZRQ_CX_CCZQYK		_T("rzrq_cx_cczqyk")		// 查询持仓证券盈亏
#define		CMD_RZRQ_CX_HTXX		_T("rzrq_cx_htxx")			// 融资融券合同查询
#define		CMD_RZRQ_CX_GPHZ_OP		_T("rzrq_cx_gphz_op")		// 融资融券查询股票划转选项，控制密码显示隐藏的功能
#define		CMD_RZRQ_CX_PJLS		_T("rzrq_cx_pjls")			// 融资融券查询评级流水
#define		CMD_RZRQ_CX_PJXX		_T("rzrq_cx_pjxx")			// 融资融券查询评级信息
#define		CMD_RZRQ_CX_XYDJ		_T("rzrq_cx_xydj")			// 融资融券查询信用等级
#define		CMD_RZRQ_CHYXJ			_T("rzrq_chyxj")			// 融资融券保存融资负债优先级
#define		CMD_RZRQ_PJSQ			_T("rzrq_pjsq")				// 融资融券客户评级申请
#define		CMD_VOTE_WT				_T("vote_wt")				// 融资融券 投票
#define		CMD_VOTE_CXYA			_T("vote_cxya")				// 融资融券 查询议案
#define		CMD_VOTE_CXJG			_T("vote_cxjg")				// 融资融券 投票结果查询
#define		CMD_VOTE_TJ				_T("vote_tj")				// 融资融券 条件查询
#define		CMD_VOTE_CXXX			_T("vote_cxxx")				// 融资融券 投票信息查询
#define		CMD_RZRQ_CX_OPPXX		_T("rzrq_cx_oppxx")			// 融资融券 担保品划转 查询 对方席位号和对方账号信息
#define		CMD_RZRQ_CX_ZHYE		_T("rzrq_cx_zhye")			// 融资融券卖出查询专户余额
#define     CMD_RZRQ_CX_HQMS		_T("rzrq_cx_hqms")			// 请求融资融券直接还券可用的还券模式
#define		CMD_RZRQ_CX_LLXX		_T("rzrq_cx_llxx")			// 融资融券查询利率信息
#define		CMD_RZRQ_CX_XYGD		_T("rzrq_cx_xygd")			// 查询信用股东
#define		CMD_RZRQ_CX_FZSL		_T("rzrq_cx_fzsl")			// 融资融券查询负债数量
#define		CMD_RZRQ_MX_MQHK	    _T("rzrq_mx_mqhk")          //融资融券明细卖券还款
#define		CMD_RZRQ_MX_MQHQ		_T("rzrq_mx_mqhq")			// 融资融券明细买券还券
#define		CMD_ZRT_ZX_MX_MQHK	    _T("rzrq_zx_mx_mqhk")          //融资融券专项明细卖券还款
#define		CMD_ZRT_ZX_MX_MQHQ		_T("rzrq_zx_mx_mqhq")			// 融资融券专项明细买券还券
#define		CMD_RZRQ_CX_DBPYE		_T("rzrq_cx_dbpye")			// 融资融券查询担保品余额
//__Modify_by_WanXiaoWei_SEC_VER_ID6686&6748_ [2012-12-4 10:02]
#define		CMD_RZRQ_CX_QYXS_JYLB	_T("rzrq_cx_qyxs_jylb")		// 融资融券权益行使查询交易类别
#define		CMD_RZRQ_QYXS_CX_WTSL	_T("rzrq_qyxs_cx_wtsl")	// 融资融券权益形式查询委托数量
#define		CMD_RZRQ_QYXS			_T	("rzrq_qyxs")		
//__Modify_by_WanXiaoWei_SEC_VER__
#define		CMD_RZRQ_SZ_ZDYCHSX	_T("rzrq_sz_zdychsx")		// 融资融券自定义偿还顺序设置
#define		CMD_RZRQ_CX_ZDYCHSX	_T("rzrq_cx_zdychsx")		// 融资融券自定义偿还顺序查询
//! Add by wenxingsen[45410][万联证券] 担保品划转-信用转普通 通过发请求来查询可用余额   2016/08/31
#define     CMD_RZRQ_KYYE_EX        _T("rzrq_kyye_ex")          //信用可用余额
#define		CMD_RZRQ_CX_RQMCSD		_T("rzrq_cx_rqmcsd")		// 查询融券卖出所得资金
//Add by ligaoliang; 金通#2110#
#define    CMD_CX_ZZYD_XX           _T("cx_zzyd_xx") //转账引导信息查询
//Add end

#define    CMD_SXED_JYTS            _T("sxed_jyts") //授信额度校验推送请求

//__Add_by_lirenbo_SEC_VER_<[72048]>[中原证券-委托需求]信用大宗交易_BEGIN  [2017-10-13 10:38]
#define		STR_RZRQ_DZJY		    _T("rzrq_dzjy")			     // 融资融券大宗交易标志
#define		CMD_RZRQ_DZJY_YXMR		_T("rzrq_dzjy_yxmr")		// 融资融券大宗交易意向买入
#define		CMD_RZRQ_DZJY_DJMR		_T("rzrq_dzjy_djmr")		// 融资融券大宗交易定价买入
#define		CMD_RZRQ_DZJY_ZCJMR		_T("rzrq_dzjy_zcjmr")		// 融资融券大宗交易成交确认买入

#define		CMD_RZRQ_DZJY_YXMC		_T("rzrq_dzjy_yxmc")		// 融资融券大宗交易意向卖出
#define		CMD_RZRQ_DZJY_DJMC		_T("rzrq_dzjy_djmc")		// 融资融券大宗交易定价卖出
#define		CMD_RZRQ_DZJY_ZCJMC		_T("rzrq_dzjy_zcjmc")		// 融资融券大宗交易成交确认卖出
//__Add_by_lirenbo_SEC_VER_<[72048]>END

////修改-冯 银河-营业部公告 #2934# 2012/4/20
#define		CMD_INFO_GET_CONTENT	_T("get_content")			//获取公告内容	
#define		CMD_INFO_BJHGJSQ_URL	_T("bjhgjsq_url")			//银河获取报价回购计算器地址	

#define		CMD_AJAX_HTML			_T("ajax_html")				// 请求Ajax的html页面
#define		CMD_AJAX_PKG			_T("ajax_pkg")				// 请求Ajax的pkg资源包
#define		CMD_CHG_PEIZHI_NOTIFY	_T("chg_peizhi_notify")		// 修改配置通知委托主战
#define		CMD_RESET_FWMM			_T("reset_fwmm")			// 重置服务密码
#define		CMD_UPDATE_CERT			_T("update_cert")			// 更新证书
#define		CMD_GP_XGCCJ			_T("gp_xgccj")				// 股票修改持仓价
#define		CMD_GP_XGCCJ_TEST		_T("gp_xgccj_test")			// 股票修改持仓价-试算

#define		CMD_LC_CX_XJCPDJXX		_T("lc_cx_xjcpdjxx")		// 理财：查询现金产品登记信息
#define		CMD_LC_XG_XJCPDJXX      _T("lc_xg_xjcpdjxx")		// 理财：修改现金产品登记信息
#define		CMD_LC_ZX_XJCPDJXX      _T("lc_zx_xjcpdjxx")		// 理财：注销现金产品登记信息
#define		CMD_LC_CX_XJCPKSFE		_T("lc_cx_xjcpksfe")		// 理财：查询先进产品可赎份额

//! Begin Added by wenxingsen [38607][中信证券] Des:新增中信证券信金宝业务 2016/06/27
#define		CMD_LC_CX_XJB_WQYCPXX	_T("lc_cx_xjb_wqycpxx")		//理财：查列表 信金宝 未签约产品信息查询
#define		CMD_LC_CX_XJB_DJCPXX	_T("lc_cx_xjb_djcpxx")		//理财：查列表 信金宝 登记产品信息查询
#define		CMD_LC_CX_XJB_ALLCPXX	_T("lc_cx_xjb_allcpxx")		//理财：查列表 信金宝 全部产品信息查询
#define		CMD_LC_CX_XJB_QUXIAO_CPXX	_T("lc_cx_xjb_ygq_cpxx")		//理财：查列表 信金宝 取消改签产品信息
#define		CMD_LC_CX_XJB_KCWT  	_T("lc_cx_xjb_kcwt")		//理财：查列表 信金宝 可撤委托信息查询

#define		CMD_LC_XJB_QIANYUE	    _T("lc_xjb_qianyue")		//理财：提交请求 信金宝 签约
#define		CMD_LC_XJB_JIEYUE		_T("lc_xjb_jieyue")			//理财：提交请求 信金宝 解约
#define		CMD_LC_XJB_SGSQ		    _T("lc_xjb_sgsg")			//理财：提交请求 信金宝 手工申购
#define		CMD_LC_XJB_CXSZ			_T("lc_xjb_cxsz")			//理财：提交请求 信金宝 重新设置
#define		CMD_LC_XJB_SHUHUI		_T("lc_xjb_shuhui")			//理财：提交请求 信金宝 赎回
#define		CMD_LC_XJB_GAIQIAN		_T("lc_xjb_gaiqian")			//理财：提交请求 信金宝 改签
#define		CMD_LC_XJB_QUXIAOGAIQIAN _T("lc_xjb_qxgq")			//理财：提交请求 信金宝 取消改签

#define		CMD_LC_XJB_CPINFO		_T("lc_cx_xjb_cpinfo")		//信金宝 查询产品信息
#define		CMD_LC_XJB_SGSX			_T("lc_cx_xjb_sgsx")		//信金宝 申购上限信息
#define     CMD_LC_XJB_KSHFE		_T("lc_cx_xjb_kshfe")		//信金宝 可赎份额擦洗
//! End Added by wenxingsen 2016/06/27
//////////////////////////////////////////////////////////////////////////
//银行理财
#define		CMD_YHLC_CX_LCCP		_T("yhlc_cx_lccp")			// 银行理财查询理财产品列表
#define		CMD_YHLC_LCCP			_T("yhlc_lccp")				// 银行理财查询理财产品列表
#define		CMD_YHLC_LCXX			_T("yhlc_lcxx")				// 银行理财查询理财信息
#define		CMD_YHLC_RG				_T("yhlc_rg")				// 银行理财认购
#define		CMD_YHLC_SG				_T("yhlc_sg")				// 银行理财申购
#define		CMD_YHLC_CX_LC_KCWT		_T("yhlc_cx_lc_kcwt")		// 银行理财查询委托
#define		CMD_YHLC_CX_WT_KCWT		_T("yhlc_cx_wt_kcwt")		// 银行理财查询当可撤委托
#define		CMD_YHLC_LCCD			_T("yhlc_lccd")				// 银行理财理财撤单
#define		CMD_YHLC_WTCD			_T("yhlc_wtcd")				// 银行理财委托撤单
#define		CMD_YHLC_CX_DRWT		_T("yhlc_cx_drwt")			// 银行理财查询当日委托
#define		CMD_YHLC_CX_DRCJ		_T("yhlc_cx_drcj")			// 银行理财查询当日成交
#define		CMD_YHLC_CX_LSWT		_T("yhlc_cx_lswt")			// 银行理财查询历史委托
#define		CMD_YHLC_CX_LSCJ		_T("yhlc_cx_lscj")			// 银行理财查询历史成交
#define		CMD_YHLC_CX_JGD			_T("yhlc_cx_jgd")			// 银行理财查询交割单
#define		CMD_YHLC_CX_KSHCP		_T("yhlc_cx_kshcp")			// 银行理财查询可赎回产品列表
#define		CMD_YHLC_SH				_T("yhlc_sh")				// 银行理财赎回
#define		CMD_YHLC_CX_ZJMX		_T("yhlc_cx_zjmx")			// 银行理财查询资金明细
#define		CMD_YHLC_CX_ZJSY		_T("yhlc_cx_zjsy")			// 银行理财查询资金收益
#define		CMD_YHLC_CX_JRZC		_T("yhlc_cx_jrzc")			// 银行理财查询金融资产
#define		CMD_YHLC_CX_WKHGS		_T("yhlc_cx_wkhgs")			// 银行理财查询未开户公司
#define		CMD_YHLC_CX_YKHGS		_T("yhlc_cx_ykhgs")			// 银行理财查询已开户公司
#define		CMD_YHLC_KH				_T("yhlc_kh")				// 银行理财开户
#define		CMD_YHLC_CHKFXPC		_T("yhlc_chkfxpc")			// 银行理财检查是否做过风险评测
#define		CMD_YHLC_CHKFXPP		_T("yhlc_chkfxpp")			// 银行理财检查风险等级是否匹配
#define		CMD_YHLC_XYURL			_T("yhlc_xyurl")			// 银行理财查询协议URL
#define		CMD_YHLC_CODELIST		_T("yhlc_codelist")			// 银行理财银行代码列表
#define		CMD_CX_DQLCXX			_T("cx_dqlcxx")
//__Add_by_lirenbo_SEC_VER_<[56834]>[首创证券-交易需求]现金宝快速取现_BEGIN  [2017-3-13 17:18]
#define		CMD_CX_YQS_XJLCCP _T("cx_yqs_xjlccp")  //查询已签署现金理财产品 
#define		CMD_DZLC_CX_FYFE  _T("dzlc_cx_kyfe")   // 查询可用份额
#define     CMD_DZLC_KSQK     _T("dzlc_ksqk")      //快速取款
//__Add_by_lirenbo_SEC_VER_<[56834]>END

//兴业OTC
//银行理财
#define		CMD_XYOTC_CX_OTCCP		_T("xyotc_cx_otccp")		// 兴业OTC查询OTC产品列表
#define		CMD_XYOTC_CX_OTCCP_HIDE	_T("xyotc_cx_otccp_hide")	// 兴业OTC查询OTC产品列表 该列表隐藏
#define		CMD_XYOTC_OTCXX			_T("xyotc_otcxx")			// 兴业OTC查询OTC信息
#define		CMD_XYOTC_RG			_T("xyotc_rg")				// 兴业OTC认购
#define		CMD_XYOTC_SG			_T("xyotc_sg")				// 兴业OTC申购
#define		CMD_XYOTC_SH			_T("xyotc_sh")				// 兴业OTC赎回
#define		CMD_XYOTC_KH			_T("xyotc_kh")				// 兴业OTC开户
#define		CMD_XYOTC_CX_OTC_KCWT	_T("xyotc_cx_otc_kcwt")		// 兴业OTC查询OTC可撤委托
#define		CMD_XYOTC_OTCCD			_T("xyotc_otccd")			// 兴业OTC撤单
#define		CMD_XYOTC_CX_DRWT		_T("xyotc_cx_drwt")			// 兴业OTC查询当日委托
#define		CMD_XYOTC_CX_DRWT_MX	_T("xyotc_cx_drwt_mx")		// 兴业OTC查询当日委托明细
#define		CMD_XYOTC_CX_DRCJ		_T("xyotc_cx_drcj")			// 兴业OTC查询当日成交
#define		CMD_XYOTC_CX_LSWT		_T("xyotc_cx_lswt")			// 兴业OTC查询历史委托
#define		CMD_XYOTC_CX_LSCJ		_T("xyotc_cx_lscj")			// 兴业OTC查询历史成交
#define		CMD_XYOTC_CX_JGD		_T("xyotc_cx_jgd")			// 兴业OTC查询交割单
#define		CMD_XYOTC_CX_KSHCP		_T("xyotc_cx_kshcp")		// 兴业OTC查询可赎回产品列表
#define		CMD_XYOTC_CX_WKHGS		_T("xyotc_cx_wkhgs")		// 兴业OTC查询未开户公司
#define		CMD_XYOTC_CX_YXZCJ		_T("xyotc_cx_yxzcj")		// 兴业OTC查询意向转成交委托列表
#define		CMD_XYOTC_YXZCJ			_T("xyotc_yxzcj")			// 兴业OTC意向转成交委托请求
#define		CMD_CX_YXZCJ_KMSL		_T("cx_yxzcj_kmsl")			// 兴业OTC意向转成交查询可委托数量

//__Add_by_lirenbo_SEC_VER_<[19541]>[方正证券_委托需求]多金融OTC from 金融终端_BEGIN  [2016-1-11 15:16]
#define		CMD_OTC_CX_CHICANG	   _T("xyotc_cx_chicang")			// OTC查询持仓
#define		CMD_OTC_CX_OTCCP	   _T("xyotc_cx_otccp")		    // OTC查询OTC
#define		CMD_OTC_CHANGE	 	   _T("xyotc_change")			    // OTC转换
#define		CMD_OTC_YYZH		   _T("xyotc_yyzh")				// otc预约转换
#define		CMD_OTC_CX_OTCXX	   _T("xyotc_cx_otcxx")		   // OTC查询OTC信息
#define		CMD_OTC_CX_ZRDM		   _T("xyotc_cx_zrdm")		        // OTC查询转入代码
//__Add_by_lirenbo_SEC_VER_<[19541]>END

#define		CMD_ZSOTC_CX_JCXX		_T("zsotc_cx_jcxx")			// 中山OTC查询基础信息
#define		CMD_ZSOTC_CX_WKHJG		_T("zsotc_cx_wkhjg")		// 中山OTC查询未开户机构
#define		CMD_ZSOTC_CX_YKHJG		_T("zsotc_cx_ykhjg")		// 中山OTC查询已开户机构
#define		CMD_ZSOTC_KH			_T("zsotc_kh")				// 中山OTC开户
#define		CMD_ZSOTC_DUMMY			_T("zsotc_dummy")			// 中山OTC无实际意义请求，方便接口路由
#define		CMD_ZSOTC_GTFXPC		_T("zsotc_gtfxpc")			// 中山OTC柜台风险评测，接口路由用	

//jt
#define		CMD_JT_CXZH				_T("jt_cxzh")				// JT查询组合
#define		CMD_JT_CXZHCF			_T("jt_cxzhcf")				// jt查询组合成分
#define		CMD_JT_ZHMR				_T("jt_zhmr")				// jt组合买入
#define		CMD_JT_ZHMC				_T("jt_zhmc")				// jt组合卖出
#define		CMD_JT_ZHBC				_T("jt_zhbc")				// jt组合补充
#define		CMD_JT_ZHHB				_T("jt_zhhb")				// jt组合合并
#define		CMD_JT_CHMR				_T("jt_chmr")				// jt组合转换买入
#define		CMD_JT_CHMC				_T("jt_chmc")				// jt组合转换卖出
#define		CMD_JT_ZHQX				_T("jt_zhqx")				// jt组合取消（撤销）
#define		CMD_JT_CXWT				_T("jt_cxwt")				// jt组合查询委托
#define		CMD_JT_CXLSWT			_T("jt_cxlswt")				// jt组合查询历史委托
#define		CMD_JT_CXCC				_T("jt_cxcc")				// jt查询持仓
#define		CMD_JT_CXLSCC			_T("jt_cxlscc")				// jt查询历史持仓
#define		CMD_JT_CXCFCC			_T("jt_cxcfcc")				// jt查询组合成分持仓
#define		CMD_JT_CXCFLSCC			_T("jt_cxcflscc")			// jt查询成分股历史持仓	
//jt
//海通转融通
#define		CMD_ZRT_CX_WLJCJHY		_T("zrt_cx_wljcjhy")		// 查询未了结出借合约
#define		CMD_ZRT_CX_YLJCJHY		_T("zrt_cx_yljcjhy")		// 查询已了结出借合约
#define		CMD_ZRT_CX_DRCJSQ		_T("zrt_cx_drcjsq")			// 查询当日出借申请
#define		CMD_ZRT_CX_DRCJCJ		_T("zrt_cx_drcjcj")			// 查询当日出借成交
#define		CMD_ZRT_CX_LSCJSQ		_T("zrt_cx_lscjsq")			// 查询历史出借申请
#define		CMD_ZRT_CX_LSCJCJ		_T("zrt_cx_lscjcj")			// 查询历史出借成交
#define		CMD_ZRT_CX_CJBDQ		_T("zrt_cx_cjbdq")			// 查询出借证券信息费率
#define		CMD_ZRT_CX_CJLL			_T("zrt_cx_cjll")			// 查询出借利率
#define		CMD_ZRT_CX_DRWT			_T("zrt_cx_drwt")			// 查询当日委托
#define		CMD_ZRT_CJWTCD			_T("zrt_cjwtcd")			// 出借委托撤单
#define		CMD_ZRT_CX_GPCC			_T("zrt_cx_gpcc")			// 查询股票持仓
#define		CMD_ZRT_CX_KYSL			_T("zrt_cx_kysl")			// 查询可用数量
#define		CMD_ZRT_CJYXWT			_T("zrt_cjyxwt")			// 出借意向委托
#define		CMD_ZRT_CJCJWT			_T("zrt_cjcjwt")			// 出借成交委托
#define		CMD_ZRT_TYZQSB			_T("zrt_tyzqsb")			// 同意展期申报
#define		CMD_ZRT_CJTQSH			_T("zrt_cjtqsh")			// 出借提前索还
#define		CMD_ZRT_CX_QX			_T("zrt_cx_qx")				// 查询期限

////修改-冯 广发-转融通业务 #5742# 2012/08/16
#define		CMD_ZRT_QUERY_KYYBD_T0 _T("zrt_query_kyybd_t0")		//查询T+0可预约标的信息
#define		CMD_ZRT_QUERY_KYYSL	   _T("zrt_query_kyysl")		//查询可预约数量
#define		CMD_ZRT_QUERY_KYYBD_T1 _T("zrt_query_kyybd_t1")		//查询T+1可预约标的信息
#define		CMD_ZRT_QUERY_YYQXX	   _T("zrt_query_yyqxx")		//查询预约券信息
#define		CMD_ZRT_QUERY_HYLL	   _T("zrt_query_hyll")			//查询合约利率
#define		CMD_ZRT_QUERY_YYQMX	   _T("zrt_query_yyqmx")		//查询预约券明细
#define		CMD_ZRT_QUERY_YYBDQWT  _T("zrt_query_yybdqwt")		//查询预约标的券委托
#define		CMD_ZRT_QUERY_ALLWT	   _T("zrt_query_allwt")		//查询转融通全部委托，包含专项融资融券委托
#define		CMD_ZRT_QUERY_HDYY	   _T("zrt_query_hdyy")			//查询合单预约	
#define		CMD_ZRT_QUERY_YYQHY	   _T("zrt_query_yyqhy")		//查询预约券合约
#define		CMD_ZRT_QUERY_KMSL	   _T("zrt_query_kmsl")			//查询预约券最大可买
#define		CMD_ZRT_QUERY_YYQFZ	   _T("zrt_query_yyqfz")		//查询预约券负债
#define		CMD_ZRT_QUERY_RQFZ	   _T("zrt_query_rqfz")			//查询融券负债	
#define		CMD_ZRT_QUERY_LSWT	   _T("zrt_query_lswt")			//查询转融通历史委托
#define		CMD_ZRT_QUERY_LSYYHY   _T("zrt_query_lsyyhy")		//查询历史预约合约	
#define		CMD_ZRT_QUERY_QXFL	   _T("zrt_query_qxfl")			//查询期限费率
#define		CMD_ZRT_QUERY_WTSL	   _T("zrt_query_wtsl")			//查询委托数量	
#define		CMD_ZRT_QUERY_KHSL	   _T("zrt_query_khsl")			//查询可还数量	
#define		CMD_ZRT_QUERY_WLJHY	   _T("zrt_query_wljhy")		//查询未了结合约
#define		CMD_ZRT_QUERY_YLJHY	   _T("zrt_query_yljhy")		//查询已了结合约
#define		CMD_ZRT_QUERY_KCHY	   _T("zrt_query_kchy")			//查询开仓合约	
#define		CMD_ZRT_YYGH		   _T("zrt_yygh")				//预约归还
#define		CMD_ZRT_QUERY_RZMMWT   _T("zrt_query_rzmmwt")		//查询专项融资买卖委托	
#define		CMD_ZRT_QUERY_ZXZJTC   _T("zrt_query_zxzjtc")		//查询专项资金头寸	
#define		CMD_ZRT_QUERY_ZXGPTC   _T("zrt_query_zxgptc")		//查询专项股票头寸
#define		CMD_ZRT_QUERY_DQHY	   _T("zrt_query_dqhy")			//查询当前合约		
#define		CMD_ZRT_QUERY_DQHY_NEW _T("zrt_query_dqhy_new")

#define		CMD_ZRT_QUERY_RZMR_WTSL	_T("zrt_query_rzmr_wtsl")	//查询专项融资买入委托数量
#define		CMD_ZRT_YY_BDQ		   _T("zrt_yy_bdq")				//预约标的券委托
#define		CMD_ZRT_YYQ_ZQSQ	   _T("zrt_yyq_zqsq")			//预约券展期申请	
#define		CMD_ZRT_MAIRU_YYQ      _T("zrt_mairu_yyq")			//预约券买入	
#define		CMD_ZRT_MAIRU_ZXRZ      _T("zrt_mairu_zxrq")		//专项融资买入
#define		CMD_ZRT_MAICHU_YYQ	   _T("zrt_maichu_yyq")			//预约券卖出
#define		CMD_ZRT_MAICHU_ZXRZ    _T("zrt_maichu_zxrq")		//专项融资买出
#define		CMD_ZRT_TRANS_YYQFZ	   _T("zrt_trans_yyqfz")		//预约券负债转换
#define		CMD_ZRT_ZX_MQHQ		   _T("zrt_zx_mqhq")			//转融通专项买券还券
#define		CMD_ZRT_ZX_ZJHQ		   _T("zrt_zx_zjhq")			//转融通专项直接还券					

#define		CMD_ZRT_YYQK_CXWT	   _T("zrt_yyqk_cxwt")			// 预约取款，撤销委托	
#define		CMD_ZRT_YYQ_CXWT	   _T("zrt_yyq_cxwt")			// 预约券撤销委托	 	
		
#define		CMD_ZRT_ZXRQ_CXWT	   _T("zrt_zxrz_cxwt")			// 专项融资撤销委托	
#define		CMD_ZRT_CX_RQCTYY	   _T("zrt_cx_rqctyy")		    // 查询融券寸头预约

#define		CMD_ZRT_YY_BDQ_BG	   _T("zrt_yy_bdq_bg")		//预约标的券变更委托
#define		CMD_ZRT_CXYDQX	       _T("zrt_cxydqx")		    //查询约定期限 add by liuelei 中信[76318]

// 货币基金#6921# [12/25/2012 niebinbin]
#define		CMD_HBJJ_CXJJXX			_T("hbjj_cxjjxx")			// 查询货币基金信息
#define		CMD_HBJJ_CXJJ			_T("hbjj_cxjj")				// 查询货币基金单个基金信息
#define		CMD_HBJJ_JJSG			_T("hbjj_jjsg")				// 货币基金申购
#define		CMD_HBJJ_JJSH			_T("hbjj_jjsh")				// 货币基金赎回
#define		CMD_HBJJ_JJRG			_T("hbjj_jjrg")				// 货币基金基金认购
#define		CMD_HBJJ_JJCD			_T("hbjj_jjcd")				// 货币基金撤单
#define		CMD_HBJJ_CXWT			_T("hbjj_cxwt")				// 货币基金查询委托
#define		CMD_HBJJ_CXCD			_T("hbjj_cxcd")				// 货币基金查询撤单
#define		CMD_HBJJ_CXCC			_T("hbjj_cxcc")				// 货币基金查询持仓
#define		CMD_HBJJ_CXCJ			_T("hbjj_cxcj")				// 货币基金查询成交

// end [12/25/2012 niebinbin]

#define		CMD_ZZXQ_CXCC			_T("zzxq_cxcc")				// 自主行权-查询持仓
#define		CMD_ZZXQ_CXWT			_T("zzxq_cxwt")				// 自主行权-查询委托
#define		CMD_ZZXQ_CXYJS			_T("zzxq_cxyjs")			// 自主行权-查询应缴税
#define		CMD_ZZXQ_CXXQDMXX		_T("zzxq_cxxqdmxx")			// 自主行权-查询行权代码信息
#define		CMD_ZZXQ_XQWT			_T("zzxq_xqwt")				// 自主行权-行权委托
#define		CMD_ZZXQ_XQCD			_T("zzxq_xqcd")				// 自主行权-行权撤单

#define		CMD_SZHG_CXCPXX			_T("szhg_cxcpxx")			// 深证回购查询产品信息
#define		CMD_SZHG_CXWDQBJHG		_T("szhg_cxwdqbjhg")		// 深证回购查询未到期报价回购
#define		CMD_SZHG_MAIRU			_T("szhg_mairu")			// 深证回购买入
#define		CMD_SZHG_TQGH			_T("szhg_tqgh")				// 深证回购提前购回
#define		CMD_SZHG_DETQGHYY		_T("szhg_detqghyy")			// 深证回购大额提前购回预约
#define		CMD_SZHG_ZZXZ			_T("szhg_zzxz")				// 深证回购终止续做
#define		CMD_SZHG_YYMR			_T("szhg_yymr")				// 深证回购预约买入
#define		CMD_SZHG_CXSL			_T("szhg_cxsl")				// 深证回购查询可买、可用数量
#define		CMD_SZHG_TQZZ			_T("szhg_tqzz")				// 深证回购提前终止

#define     CMD_RZRQ_TCXX           _T("rzrq_tcxx")             // 融资融券头寸信息

#define     CMD_RZRQ_SZKCTC         _T("rzrq_szkctc")			// 融资融券设置开仓头寸

#define		CMD_LC_XG_XJCPDJXX _T("lc_xg_xjcpdjxx") //修改现金产品登记信息 ///修改-冯 广发-现金理财 #1849# 2011/11/30
#define		CMD_LC_SH_XJCP	_T("lc_sh_xjcp")	//赎回现金产品 ///修改-冯 广发-现金理财 #1849# 2011/12/2
#define		CMD_LC_KSQX_XJCP _T("lc_ksqx_xjcp")  //现金产品快速取现  ////add by xuyapeng  2014/11/27
#define		CMD_LC_DJ_XJCP	_T("lc_dj_xjcp") //登记现金产品
#define		CMD_LC_DJ_XJCP_CFJE	_T("lc_dj_xjcp_cfje") //登记现金产品触发金额
#define		CMD_LC_CX_XYQS	_T("lc_cx_yxqs") //查询协议是否签署

#define		CMD_CX_ORISIGN		_T("cx_orisign")			//二代UKEY从后台查询签名原文请求定义
#define		CMD_QUERY_ORIGIN		_T("query_origin")			//向后台取签名原文


//跨境ETF相关请求
#define		CMD_KJ_ETF_CC		_T("kjetf_cc")				// 跨境ETF持仓
#define		CMD_KJ_ETF_KSFE		_T("kjetf_ksfe_cx")			// 跨境ETF可赎份额查询
#define		CMD_ETF_CX_ETFXX	_T("etf_cx_etfxx")			// 查询ETF信息列表

#define		CMD_WS_ETF_CC		_T("wsetf_cc")				//网上ETF持仓
//Add by ligaoliang; 中信金通#2115#
#define    CMD_ETF_CX_ETFCODE   _T("cx_etf_code")          //查询ETF代码
#define    CMD_ETF_CX_CFGCODE   _T("cx_etf_cfg_code")      //查询ETF成分股代码
//Add end

//跨境ETF
//海通转融通
#define		CMD_ZRT_CX_WLJCJHY		_T("zrt_cx_wljcjhy")		// 查询未了结出借合约
#define		CMD_ZRT_CX_YLJCJHY		_T("zrt_cx_yljcjhy")		// 查询已了结出借合约
#define		CMD_ZRT_CX_DRCJSQ		_T("zrt_cx_drcjsq")			// 查询当日出借申请
#define		CMD_ZRT_CX_DRCJCJ		_T("zrt_cx_drcjcj")			// 查询当日出借成交
#define		CMD_ZRT_CX_LSCJSQ		_T("zrt_cx_lscjsq")			// 查询历史出借申请
#define		CMD_ZRT_CX_LSCJCJ		_T("zrt_cx_lscjcj")			// 查询历史出借成交
#define		CMD_ZRT_CX_CJBDQ		_T("zrt_cx_cjbdq")			// 查询出借证券信息费率
#define		CMD_ZRT_CX_CJLL			_T("zrt_cx_cjll")			// 查询出借利率
#define		CMD_ZRT_CX_DRWT			_T("zrt_cx_drwt")			// 查询当日委托
#define		CMD_ZRT_CJWTCD			_T("zrt_cjwtcd")			// 出借委托撤单
#define		CMD_ZRT_CX_GPCC			_T("zrt_cx_gpcc")			// 查询股票持仓
#define		CMD_ZRT_CX_KYSL			_T("zrt_cx_kysl")			// 查询可用数量
#define		CMD_ZRT_CJYXWT			_T("zrt_cjyxwt")			// 出借意向委托
#define		CMD_ZRT_CJCJWT			_T("zrt_cjcjwt")			// 出借成交委托
#define		CMD_ZRT_TYZQSB			_T("zrt_tyzqsb")			// 同意展期申报
#define		CMD_ZRT_CJTQSH			_T("zrt_cjtqsh")			// 出借提前索还


#define     CMD_LC_KSQK             _T("lc_ksqk")               //快速取款
#define		CMD_LC_KT_DZLC			_T("lc_kt_dzlc")			// 开通电子理财
#define		CMD_LC_SET_BLED         _T("lc_set_bled")			// 理财设置保留额度
#define		CMD_LC_SET_YLED			_T("lc_set_yled")			// 理财预留额度设置
#define		CMD_LC_BLEDLS			_T("lc_bledls")				// 保留额度流水
#define		CMD_LC_YYQK				_T("lc_yyqk")				// 预约取款
#define		CMD_LC_YYQK_CXWT        _T("lc_yyqk_cxwt")			// 查询预约取款委托
#define		CMD_LC_DZLC_CXKT		_T("lc_dzlc_cxkt")			// 查询已开通理财协议
#define		CMD_LC_CX_DZCP			_T("lc_cx_dzcp")			// 查询电子产品
#define		CMD_LC_CX_DZCP_INFO		_T("lc_cx_dzcp_info")		// 查询电子产品信息	
#define		CMD_LC_XG_DZLCXY		_T("lc_xg_dzlcxy")			// 修改电子理财协议
#define		CMD_LC_CX_YYQK_XYJYR	_T("lc_cx_yyqk_xyjyr")		// 查询预约取款下一交易日
#define		CMD_LC_CX_YCY_DZCP		_T("lc_cx_ycy_dzcp")		// 查询已参与电子理财产品信息	
#define		CMD_LC_CX_WTSL			_T("lc_cx_wtsl")			// 查询当前份额请求
#define		CMD_LC_DZLC_CXWT		_T("lc_dzlc_cxwt")			// 查询预约取款有效记录
#define		CMD_LC_YYQKWT_CD		_T("lc_yyqkwt_cd")			// 预约取款委托撤单
#define		CMD_LC_CX_YGSY			_T("lc_cx_ygjy")			// 查询预估收益
#define		STR_BLED				_T("bled")					// 保留额度

//add by xuyapeng for 南京证券otc权限请求
#define		CMD_OTC_CXQX			_T("otc_cxqx")				//查询otc权限
#define		DT_OTC_QX				_T("otc_qx")				//otc权限返回
#define		DT_OTC_SHOW				_T("otc_show")				//otc权限返回弹窗
#define		DT_OTC_MSG				_T("otc_msg")				//otc权限返回弹窗内容 
//add end
#define		CMD_OTC_CX_MJQCP		_T("otc_cx_mjqcp")			// 查询otc募集期产品
#define		CMD_OTC_CX_CXQCP		_T("otc_cx_cxqcp")			// 查询存续期产品
#define		CMD_OTC_CX_MRQCP		_T("otc_cx_mrqcp")			// 查询可买入产品
#define		CMD_OTC_CX_TGQURL		_T("otc_cx_tgqurl")			// 查询推广期url
#define		CMD_OTC_CX_FXDJ			_T("otc_cx_fxdj")			// 查询用户奉献等级
#define		CMD_OTC_CX_KMSL			_T("otc_cx_kmsl")			// 查询可买数量
#define		CMD_OTC_CX_WTJG			_T("otc_cx_wtjg")			// 查询委托价格
#define		CMD_OTC_MAIRU			_T("otc_mairu")				// OTC买入
#define		CMD_OTC_MAICHU			_T("otc_maichu")			// OTC卖出
#define		CMD_OTC_RG				_T("otc_rg")				// OTC认购
#define		CMD_OTC_CX_CC			_T("otc_cx_cc")				// OTC查询持仓	
#define		CMD_OTC_CX_OTC5_CPXX	_T("otc_cx_otc5_cpxx")		// 查询OTC5产品信息
#define		CMD_OTC_SG				_T("otc_sg")				// otc申购
#define		CMD_OTC_YYSG			_T("otc_yysg")				// otc预约申购
#define		CMD_OTC_YYRG			_T("otc_yyrg")				// otc预约认购	
#define		CMD_OTC_CX_OTC5_CPCC	_T("otc_cx_otc5_cpcc")		// OTC5查询产品持仓	
#define		CMD_OTC_SH				_T("otc_sh")				// otc赎回
#define		CMD_OTC_YYSH			_T("otc_yysh")				// otc预约赎回
#define		CMD_OTC_CX_YYWT			_T("otc_cx_yywt")			// otc查询预约委托
#define		CMD_OTC_CD_YYWT				_T("otc_cd_yywt")			// otc预约委托撤单
#define		CMD_OTC_CX_CPXX			_T("otc_cx_cpxx")			// 查询OTC产品信息
#define		CMD_OTC_CX_YXMRCPXX		_T("otc_cx_yxmrcpxx")		// 查询OTC意向买入产品信息
#define		CMD_OTC_CX_DJMRCPXX		_T("otc_cx_djmrcpxx")		// 查询OTC定价买入产品信息
#define		CMD_OTC_DJMC			_T("otc_djmc")				// OTC定价卖出
#define		CMD_OTC_CJQRMR			_T("otc_cjqrmr")			// OTC成交确认买入
#define		CMD_OTC_CJQRMC			_T("otc_cjqrmc")			// otc成交确认卖出
#define		CMD_OTC_CX_CJQRMRCPXX	_T("otc_cx_cjqrmrcpxx")		// 查询OTC成交确认买入产品信息
#define		CMD_OTC_CX_CJQRMCCPXX	_T("otc_cx_cjqrmccpxx")		// 查询OTC成交确认卖出产品信息
#define		CMD_OTC_CX_ZHHQ			_T("otc_cx_zhhq")			// 查询otc综合行情
#define		CMD_OTC_CX_OTCHQ		_T("otc_cx_otchq")			// 查询otc行情
#define		CMD_OTC_SG				_T("otc_sg")				// otc申购
#define		CMD_OTC_YYSG			_T("otc_yysg")				// otc预约申购
#define		CMD_OTC_YXMR			_T("otc_yxmr")				// otc意向买入
#define		CMD_OTC_DJMR			_T("otc_djmr")				// OTC定价买入
#define		CMD_OTC_YXMC			_T("otc_yxmc")				// otc意向卖出
#define		CMD_OTC_YYRG			_T("otc_yyrg")				// otc预约认购	
#define		CMD_OTC_CX_OTC5_CPCC	_T("otc_cx_otc5_cpcc")		// OTC5查询产品持仓	
#define		CMD_OTC_SH				_T("otc_sh")				// otc赎回
#define		CMD_OTC_YYSH			_T("otc_yysh")				// otc预约赎回
#define		CMD_OTC_CX_YYWT			_T("otc_cx_yywt")			// otc查询预约委托
#define		CMD_OTC_CX_WT			_T("otc_cx_wt")				// otc查询委托
#define		CMD_OTC_CX_CJ			_T("otc_cx_cj")				// otc查询成交
#define		CMD_OTC_CD_YYWT			_T("otc_cd_yywt")			// otc预约委托撤单
#define		CMD_OTC_CD_WT			_T("otc_cd_wt")				// otc委托撤单
#define		CMD_OTC_CX_KHXX			_T("otc_cx_khxx")			// otc查询客户信息
#define		CMD_OTC_CX_CPDM_INFO	_T("otc_cx_cpdm_info")		// otc查询产品信息

//__Add_by_lirenbo_SEC_VER_<[18040]>[国都证券_委托需求]国都证券增加OTC功能需求_BEGIN  [2015-7-15 16:28]
#define		CMD_OTC_CX_TZFS			_T("otc_cx_tzfs")				// otc查询委托
#define		CMD_OTC_INVEST			_T("otc_invest")				// otc分红方式设置
//__Add_by_lirenbo_SEC_VER_<[18040]>END

//海通转融通end
#define		CMD_QU_URL_TOKEN		_T("qu_url_token")			//取URL和TOKEN #6528#[10/25/2012 lizhangqing]

////修改-冯 广发-转融通业务 #5742# 2012/08/16
#define		CMD_ZRT_QUERY_KYYBD_T0 _T("zrt_query_kyybd_t0")		//查询T+0可预约标的信息
#define		CMD_ZRT_QUERY_KYYSL	   _T("zrt_query_kyysl")		//查询可预约数量
#define		CMD_ZRT_QUERY_KYYBD_T1 _T("zrt_query_kyybd_t1")		//查询T+1可预约标的信息
#define		CMD_ZRT_QUERY_YYQXX	   _T("zrt_query_yyqxx")		//查询预约券信息
#define		CMD_ZRT_QUERY_HYLL	   _T("zrt_query_hyll")			//查询合约利率
#define		CMD_ZRT_QUERY_YYQMX	   _T("zrt_query_yyqmx")		//查询预约券明细
#define		CMD_ZRT_QUERY_YYBDQWT  _T("zrt_query_yybdqwt")		//查询预约标的券委托
#define		CMD_ZRT_QUERY_ALLWT	   _T("zrt_query_allwt")		//查询转融通全部委托，包含专项融资融券委托
#define		CMD_ZRT_QUERY_HDYY	   _T("zrt_query_hdyy")			//查询合单预约	
#define		CMD_ZRT_QUERY_YYQHY	   _T("zrt_query_yyqhy")		//查询预约融券合约
#define		CMD_ZRT_QUERY_YYRZHY	_T("zrt_query_yyrzhy")		//查询预约融券合约
#define		CMD_ZRT_QUERY_KMSL	   _T("zrt_query_kmsl")			//查询预约券最大可买
#define		CMD_ZRT_QUERY_YYQFZ	   _T("zrt_query_yyqfz")		//查询预约券负债
#define		CMD_ZRT_QUERY_RQFZ	   _T("zrt_query_rqfz")			//查询融券负债	
#define		CMD_ZRT_QUERY_LSWT	   _T("zrt_query_lswt")			//查询转融通历史委托
#define		CMD_ZRT_QUERY_LSYYHY   _T("zrt_query_lsyyhy")		//查询历史预约合约	
#define		CMD_ZRT_QUERY_QXFL	   _T("zrt_query_qxfl")			//查询期限费率
#define		CMD_ZRT_QUERY_WTSL	   _T("zrt_query_wtsl")			//查询委托数量	
#define		CMD_ZRT_QUERY_ZXMQHQ_WTSL _T("zrt_query_zxmqhq_wtsl")	//查询专项卖券还券委托数量	
#define		CMD_ZRT_QUERY_ZXZJHQ_WTSL _T("zrt_query_zxzjhq_wtsl")	//查询专项直接还券委托数量	
#define		CMD_ZRT_QUERY_KHSL	   _T("zrt_query_khsl")			//查询可还数量	
#define		CMD_ZRT_QUERY_WLJHY	   _T("zrt_query_wljhy")		//查询未了结合约
#define		CMD_ZRT_QUERY_YLJHY	   _T("zrt_query_yljhy")		//查询已了结合约
#define		CMD_ZRT_QUERY_KCHY	   _T("zrt_query_kchy")			//查询开仓合约	
#define		CMD_ZRT_YYGH		   _T("zrt_yygh")				//预约归还
#define		CMD_ZRT_QUERY_RZMMWT   _T("zrt_query_rzmmwt")		//查询专项融资买卖委托	
#define		CMD_ZRT_QUERY_ZXZJTC   _T("zrt_query_zxzjtc")		//查询专项资金头寸	
#define		CMD_ZRT_QUERY_ZXCC		_T("zrt_query_zxcc")		//查询专项持仓 		//__add_by_xiejunyong_SEC_VER_<2636>[民族证券银行理财] <2013-11-20>
#define		CMD_ZRT_QUERY_ZXTCMX   _T("zrt_query_zxtcmx")		//查询专项头寸明细		
#define		CMD_ZRT_QUERY_ZXGPTC   _T("zrt_query_zxgptc")		//查询专项股票头寸
#define		CMD_ZRT_QUERY_DQHY	   _T("zrt_query_dqhy")			//查询当前合约	
#define		CMD_ZRT_QUERY_HYXX	   _T("zrt_query_hyxx")			//转融通出借查询合约信息		
#define		CMD_ZRT_QUERY_YYRZSQ	_T("zrt_query_yyrzsq")		//查询预约融资申请
#define		CMD_ZRT_YYRZSQ			_T("zrt_yyrzsq")		//查询预约融资申请
#define		CMD_ZRT_QUERY_YDZGKT	_T("zrt_query_ydzgkt")		//查询约定资格开通 //__add_by_xiejunyong_SEC_VER_<2636>[民族证券银行理财] <2013-11-25>
#define		CMD_ZRT_YDZGKT			_T("zrt_ydzgkt")			//客户约定资格开通 //__add_by_xiejunyong_SEC_VER_<2636>[民族证券银行理财] <2013-11-25>
#define		CMD_ZRT_QUERY_ZHSLDQRI_YYRQ	_T("zrt_query_zhsldqri_yyrq") //查询转换数量和到期日期，在预约券转融券
#define		CMD_ZRT_QUERY_ZHSLDQRI_RQYY	_T("zrt_query_zhsldqri_rqyy") //查询转换数量和到期日期，在预约券转融券

#define		CMD_ZRT_QUERY_RZMR_WTSL	_T("zrt_query_rzmr_wtsl")	//查询专项融资买入委托数量
#define		CMD_ZRT_YY_BDQ		   _T("zrt_yy_bdq")				//预约标的券委托
#define		CMD_ZRT_YYQ_ZQSQ	   _T("zrt_yyq_zqsq")			//预约券展期申请	
#define		CMD_ZRT_MAIRU_YYQ      _T("zrt_mairu_yyq")			//预约券买入	
#define		CMD_ZRT_MAIRU_ZXRZ      _T("zrt_mairu_zxrq")		//专项融资买入
#define		CMD_ZRT_MAICHU_YYQ	   _T("zrt_maichu_yyq")			//预约券卖出
#define		CMD_ZRT_MAICHU_ZXRZ    _T("zrt_maichu_zxrq")		//专项融资买出
#define		CMD_ZRT_TRANS_YYQFZ	   _T("zrt_trans_yyqfz")		//预约券负债转换
#define		CMD_ZRT_ZX_MQHQ		   _T("zrt_zx_mqhq")			//转融通专项买券还券
#define		CMD_ZRT_ZX_ZJHQ		   _T("zrt_zx_zjhq")			//转融通专项直接还券					

#define		CMD_ZRT_YYQK_CXWT	   _T("zrt_yyqk_cxwt")			// 预约取款，撤销委托	
#define		CMD_ZRT_YYQ_CXWT	   _T("zrt_yyq_cxwt")			// 预约券撤销委托	 	
//////////////////////////////////////////////////////////////////////////
#define		CMD_ZIJIN_DIAOBO	   _T("zijin_diaobo")			//资金调拨
#define		CMD_ZIJIN_HUABO		   _T("zijin_huabo")			// VIP跟普通账户资金互转
#define		CMD_ZJDB_CX_ZHLB	   _T("zjdb_cx_zhlb")			//资金调拨查询资金帐号列表
#define		CMD_DOWN_SVRCFG		   _T("down_svrcfg")			//下载后台配置请求，后续有从后台返回配置的需求都可以通过此请求来下载，配置文件格式采用xml，可以通过增加节点扩展
		
#define		CMD_ZRT_ZXRQ_CXWT	   _T("zrt_zxrz_cxwt")			// 专项融资撤销委托
#define		CMD_ZRT_ZX_MQHK			_T("zrt_zx_mqhk")			// 转融通专项卖券还款
#define		CMD_ZRT_ZX_MQHQ			_T("zrt_zx_mqhq")			// 转融通专项买券还券
#define		CMD_ZRT_ZX_ZJHK			_T("zrt_zx_zjhk")			// 转融通专项直接还券
#define		CMD_ZRT_ZX_ZJHQ			_T("zrt_zx_zjhq")			// 转融通专项直接还款	
//海通转融通end
#define		CMD_LC_KT_DZLC			_T("lc_kt_dzlc")			// 开通电子理财
#define		CMD_LC_SET_BLED         _T("lc_set_bled")			// 理财设置保留额度
#define		CMD_LC_SET_YLED			_T("lc_set_yled")			// 理财预留额度设置
#define		CMD_LC_BLEDLS			_T("lc_bledls")				// 保留额度流水
#define		CMD_LC_YYQK				_T("lc_yyqk")				// 预约取款
#define		CMD_LC_YYQK_CXWT        _T("lc_yyqk_cxwt")			// 查询预约取款委托
#define		CMD_LC_DZLC_CXKT		_T("lc_dzlc_cxkt")			// 查询已开通理财协议
#define		CMD_LC_CX_DZCP			_T("lc_cx_dzcp")			// 查询电子产品
#define		CMD_LC_XG_DZLCXY		_T("lc_xg_dzlcxy")			// 修改电子理财协议
#define		CMD_LC_CX_YYQK_XYJYR	_T("lc_cx_yyqk_xyjyr")		// 查询预约取款下一交易日


//华泰多空如意
#define		CMD_DKRY_CX_CP			_T("dkry_cx_cp")			// 多空如弈查询产品列表
#define		CMD_DKRY_CX_CC			_T("dkry_cx_cc")			// 多空如弈查询持仓
#define		CMD_DKRY_SG				_T("dkry_sg")				// 多空如弈申购
#define		CMD_DKRY_SH				_T("dkry_sh")				// 多空如弈赎回
#define		CMD_DKRY_CD				_T("dkry_cd")				// 多空如弈撤单
#define		CMD_DKRY_M2KZ			_T("dkry_m2kz")				// 多空如弈母份额转换为看涨份额
#define		CMD_DKRY_M2KD			_T("dkry_m2kd")				// 多空如弈母份额转换为看跌份额
#define		CMD_DKRY_KZ2M			_T("dkry_kz2m")				// 多空如弈看涨份额转换为母份额	
#define		CMD_DKRY_KD2M			_T("dkry_kd2m")				// 多空如弈看跌份额转换为母份额	
#define		CMD_DKRY_CX_DRWT		_T("dkry_cx_drwt")			// 多空如弈查询当日委托
#define		CMD_DKRY_CX_KCWT		_T("dkry_cx_kcwt")			// 多空如弈查询可撤委托
#define		CMD_DKRY_CX_LSWT		_T("dkry_cx_lswt")			// 多空如弈查询历史委托
#define		CMD_DKRY_CX_WTQR		_T("dkry_cx_wtqr")			// 多空如弈查询委托确认
#define		CMD_DKRY_CX_ZCJB		_T("dkry_cx_zcjb")			// 多空如弈查询资产净比

#define		CMD_GGQQ_CX_BDQ			_T("ggqq_cx_bdq")			// 个股期权标的券
#define		CMD_GGQQ_CX_KYBDCC		_T("ggqq_cx_kybdcc")		// 个股期权可用备兑持仓
#define		CMD_GGQQ_CX_GGQQHY		_T("ggqq_cx_ggqqhy")		// 个股期权个股期权合约
#define		CMD_GGQQ_CX_GGQQCC		_T("ggqq_cx_ggqqcc")		// 个股期权个股期权持仓

#define		CMD_GGQQ_KSDJSL			_T("ggqq_ksdjsl")			// 个股期权可锁定、可解锁量
#define		CMD_GGQQ_SDJS			_T("ggqq_sdjs")				// 个股期权锁定、解锁
#define		CMD_GGQQ_ZDKJYSL		_T("ggqq_zdkjysl")			// 个股期权最大可交易数量
#define		CMD_GGQQ_WTSB			_T("ggqq_wtsb")				// 个股期权委托申报
#define		CMD_GGQQ_CX_KCWT		_T("ggqq_cx_kcwt")			// 个股期权查询可撤委托
#define		CMD_GGQQ_CX_WEITUO		_T("ggqq_cx_drwt")			// 个股期权查询委托
#define		CMD_GGQQ_CX_LSWT		_T("ggqq_cx_lswt")			// 个股期权查询历史委托
#define		CMD_GGQQ_WTCD			_T("ggqq_wtcd")				// 个股期权委托撤单
#define		CMD_GGQQ_KYZJCX			_T("ggqq_kyzjcx")			// 个股期权可用资金查询
#define		CMD_GGQQ_CX_KYHYZC		_T("ggqq_cx_kyhyzc")		// 个股期权可用合约资产查询

#define		CMD_GGQQ_CX_ZDYCC		_T("ggqq_cx_zdycc")			// 华泰自定义持仓

#define		CMD_GGQQ_DLRZ			_T("ggqq_dlrz")				// 个股期权登陆认证
#define		CMD_GGQQ_CX_DRCJ		_T("ggqq_cx_drcj")			// 个股期权查询当日成交
#define		CMD_GGQQ_CX_LSCJ		_T("ggqq_cx_lscj")			// 个股期权查询历史成交
#define		CMD_GGQQ_CX_KCWT_FJY	_T("ggqq_cx_kcwt_fjy")		// 个股期权查非交易申请可撤委托
#define		CMD_GGQQ_WTCD_FJY		_T("ggqq_wtcd_fjy")			// 个股期权非交易申请委托撤单

#define		CMD_GGQQ_XGMM			_T("ggqq_xgmm")				// 个股期权修改密码
#define		CMD_GGQQ_KYZJCX_EX		_T("ggqq_kyzjcx_ex")		// 以列表方式返回
#define		CMD_GGQQ_CX_CHANGEHY	_T("ggqq_cx_changehy")		// 查询改变了的合约
#define		CMD_GGQQ_BZPXQMSG		_T("ggqq_bzpxqmsg")			// 个股期权被指派行权信息
#define		CMD_GGQQ_CX_XQZP		_T("ggqq_cx_xqzp")			// 行权指派查询
#define		CMD_GGQQ_WTFK			_T("ggqq_wtfk")				// 查询委托风控信息

// 中原自动行权
#define		CMD_GGQQZDXQ_XYQS			_T("ggqqzdxq_xyqs")			// 自动行权协议签署
#define		CMD_GGQQZDXQ_XYXG			_T("ggqqzdxq_xyxg")			// 自动行权协议修改
#define		CMD_GGQQZDXQ_XYSC			_T("ggqqzdxq_xysc")			// 自动行权协议删除
#define		CMD_GGQQZDXQ_XYCX			_T("ggqqzdxq_xycx")			// 自动行权协议查询

//个股期权 行权垫资
#define		CMD_GGQQXQDZ_QQHY			_T("ggqqxqdz_cx_qqhy")		//个股期权行权垫资,持仓
#define		CMD_GGQQXQDZ_DZSQ			_T("ggqqxqdz_dzsq")			//个股期权行权垫资,申请
#define		CMD_GGQQXQDZ_CX_CHEXIAO		_T("ggqqxqdz_cx_kcwt")		//个股期权行权查询垫资撤销
#define		CMD_GGQQXQDZ_CHEXIAO		_T("ggqqxqdz_wtcd")			//个股期权行权垫资撤销

#define		CMD_GGQQ_ZYZZ				_T("ggqq_zyzz")				// 证衍转账
#define		CMD_GGQQ_ZYZZ_LS			_T("ggqq_zyzz_ls")			// 证衍转账流水

#define		CMD_BANK_KTYYZZ				_T("bank_ktyyzz")				// 预约转账

#define		CMD_GGT_QUERY_JIACHA	_T("ggt_query_jiacha")		// 港股通查询价差
#define		CMD_GGT_QUERY_BDINFO	_T("query_ggt_bd_info")		// 港股通查询相关信息
#define		CMD_GGT_QUERY_KMSL		_T("query_ggt_kmsl")		// 港股通查询可委托数量

//Add by ligaoliang; 金通#2226#
#define     CMD_QU_ZDWTSZ_LIST      _T("zdwtsz_list")          //自动委托设置列表查询
#define     CMD_BJHG_GNKT           _T("bjhg_ktgn")            //深圳报价回购自动委托设置开通功能
#define     CMD_BJHG_GNQX           _T("bjhg_qxgn")            //深圳报价回购自动委托设置取消功能
#define     CMD_BJHG_GXJE           _T("bjhg_gxje")            //深圳报价回购自动委托设置更新金额
//Add end;
//Add by zhangqizeng; 东北证券#39188#
#define		CMD_ZRT_QUERY_CXMRBDQ   _T("rzrq_cxmrbdq")			//查询专项买入头寸明细
#define		CMD_ZRT_QUERY_CXMCBDQ   _T("rzrq_cxmcbdq")			//查询专项卖出头寸明细	__add_by_zhangqizeng_SEC_VER_<39188>[东北证券] <2016-6-2>
//Add end;
//Add by zhangqizeng;中信#45937#
#define     CMD_QU_LSMX_LIST		_T("ttlc_kqlsmx_list")          //现金快取-快取流水明细
#define     CMD_QU_LSHZ_LIST        _T("ttlc_kqlshz_list")          //现金快取-快取流水汇总
#define     CMD_WT_XJKQ				_T("ttlc_wt_xjkq")			   //现金快取-委托
#define     CMD_WT_XJKQ_ZSXY		_T("ttlc_wt_xjkq_zsxy")			//现金快取-展示协议
#define     CMD_WT_XJKQ_INFO		_T("ttlc_wt_xjkq_info")			//现金快取-取现页面展示信息
#define     CMD_WT_XJKQ_QXXY		_T("ttlc_wt_xjkq_qxxy")			//现金快取-取现页面取现服务协议
//Add end;
#define     CMD_QUERY_RZXX          _T("query_rzxx")          //按顺序还款时查询融资信息

#define		STR_HBLB			   _T("hblb")					//货币列表

//___Begin_Modify_by_Tangjiahua_SEC_VER_万联投顾产品保证金扣款_[2013/5/16 10:39]
#define		CMD_CHUNNEL_HQXDJK	   _T("chunnel_hqxdjk")
//___End_Modify_by_Tangjiahua_SEC_VER

#define		CMD_XD_TRANS_REQ	   _T("xd_trans_req")			// 下单中转请求
#define		CMD_ZRT_ZXRQ_CXWT	   _T("zrt_zxrz_cxwt")			// 专项融资撤销委托	

//__Add_by_lirenbo_SEC_VER_<[9410]> [浙商－委托需求]浙商小额贷需求_BEGIN  [2014-9-12 15:00]
#define		STR_TYPE_ERB	 	        _T("zszq_erb")			        //初始金额
#define		STR_CZFBH	 	            _T("czfbh")			            //出资方编号
//__Add_by_lirenbo_SEC_VER_<[9410]>END

//__Add_by_lirenbo_SEC_VER_<[1021][3713]>[广发-委托需求]网上交易增加打新宝功能_BEGIN  [2014-2-22 15:06]
#define		STR_INIT_JE	 	        _T("init_je")			        //初始金额
#define		STR_PL_INIT_JY	 	    _T("pljy")			            //批量初始金额
#define		STR_QXLX	 	        _T("qxlx")			            //期限类型
#define		STR_GLHT	 	        _T("glht")			            //关联合同
#define		STR_GHLL	 	        _T("ghll")			            //购回利率

//打新宝功能相关请求
#define		CMD_DXB_CX_CHICANG		_T("dxb_cx_cc")		          	//打新宝持仓查询
#define		CMD_DXB_CX_HT   		_T("dxb_cx_ht")		          	//打新宝合同查询
#define		CMD_DXB_CX_INFO	        _T("dxb_cx_info")         	    //打新宝查询折算率等信息
#define		CMD_DXB_CX_ZDCSJE  		_T("dxb_cx_zdcsje")		        //打新宝获取最大初始金额
#define		CMD_DXB_CX_INIT_INFO	_T("dxb_cx_init_info")         	//打新宝查询费用等信息
#define		CMD_DXB_CX_INIT_AMOUNT	_T("dxb_cx_init_amount")        //德邦初始金额信息
#define		CMD_DXB_INIT_TRADE		_T("dxb_init_trade")			//打新宝初始化交易
#define		CMD_DXB_CX_GHRQ	        _T("dxb_cx_ghrq")         	    //打新宝查询购回日期信息

//__Add_by_lirenbo_SEC_VER_<[19641]>[中信证券_委托需求]中信快e融需求客户端修改_BEGIN  [2015-5-21 13:20]
#define		CMD_DXB_CX_FYSM_URL  	_T("dxb_cx_yjfysm_url")		    //打新宝查询预计费用说明url地址
//__Add_by_lirenbo_SEC_VER_<[19641]>END

//批量

//新股申购
#define		CMD_DXB_CX_XGSG_INFO  _T("dxb_cx_xgsg_info")          	//打新宝查询新股申购相关信息
#define		CMD_DXB_XGSG    	  _T("dxb_xgsg")		          	//打新宝新股申购

//补充质押
#define		CMD_DXB_CX_GLHT       _T("dxb_cx_glht")	               //打新宝查询关联合同
#define		CMD_DXB_CX_BCZY_RQYBZB  _T("dxb_cx_bczy_rqybzb")       //打新宝查询购回交易日原履约保障比
#define		CMD_DXB_CX_BCZY_INFO  _T("dxb_cx_bczy_info")           //打新宝查询补充质押信息
#define		CMD_DXB_BCZY          _T("dxb_bczy")	               //打新宝补充质押
#define		CMD_DXB_SPJ          _T("dxb_spj")					   //查询股票收盘价

//部分解除质押
#define     CMD_DXB_BFJCZY        _T("dxb_bfjczy")                 //打新宝部分解除质押

//提前赎回
#define		CMD_DXB_CX_KTQSH	  _T("dxb_cx_ktqsh")	        	//打新宝查询可提前赎回列表
#define		CMD_DXB_TQSH    	  _T("dxb_tqsh")		          	//打新宝提前赎回

//Add by ligaoliang;德邦7379
//到期赎回
#define		CMD_DXB_CX_KDQSH	  _T("dxb_cx_kdqsh")	        	//打新宝查询可到期赎回列表
#define		CMD_DXB_DQSH    	  _T("dxb_dqsh")		          	//打新宝到期赎回

//延期赎回
#define		CMD_DXB_CX_KYQSH	  _T("dxb_cx_kyqsh")	        	//打新宝查询可延期赎回列表
#define		CMD_DXB_YQSH    	  _T("dxb_yqsh")		          	//打新宝延期赎回

//资金用途
#define     CMD_DXB_CX_ZJYT       _T("dxb_cx_zjyt")                 //打新宝查询资金用途
#define     CMD_DXB_CX_YQQX       _T("dxb_cx_yqqx")                 //打新宝查询延期期限
//Add end;

//__Add_by_lirenbo_SEC_VER_<[58677]>[中信证券-交易需求]质押回购客户端同步调整_BEGIN  [2017-4-17 14:51]
#define     CMD_ZYHG_CX_ZJYT       _T("zyhg_cx_zjyt")                 //打新宝查询资金用途
//__Add_by_lirenbo_SEC_VER_<[58677]>END

//撤单
#define		CMD_DXB_CX_KCWT	      _T("dxb_cx_kcwt")	        	   //打新宝查询可撤委托合同列表
#define		CMD_DXB_CD	          _T("dxb_cd")	        	       //打新宝撤单

//查询
#define		CMD_DXB_CX_DQHT       _T("dxb_cx_dqht")	               //打新宝查询当前合同
#define		CMD_DXB_CX_LSHT	      _T("dxb_cx_lsht")	        	   //打新宝查询历史合同
#define		CMD_DXB_CX_BDZQ		  _T("dxb_cx_bdzq")	               //打新宝持仓标的证券
#define		CMD_DXB_CX_BDCC		  _T("dxb_cx_bdcc")	               //打新宝持仓标的持仓
#define		CMD_DXB_CX_QXLL	      _T("dxb_cx_qxll")			       //打新宝期限利率查询
#define		CMD_DXB_CX_QXLX	      _T("dxb_cx_qxlx")			       //打新宝期限类型查询
#define		CMD_DXB_CX_DRWT	      _T("dxb_cx_drwt")	        	   //打新宝查询当日委托
#define		CMD_DXB_CX_LSWT	      _T("dxb_cx_lswt")	        	   //打新宝查询历史委托
#define		CMD_DXB_CX_ZHXX	      _T("dxb_cx_zhxx")	        	   //打新宝查询综合信息
//__Add_by_lirenbo_SEC_VER_<[1021][3713]>END

//__Add_by_lirenbo_SEC_VER_<[66460]>[九州证券-委托需求]九州极融e权限开通_BEGIN  [2017-7-24 11:42]
#define		CMD_JRE_CX_INFO       _T("jre_cx_info")       //极融E查询信息
#define		CMD_JRE_KT_SHGPZY     _T("jre_kt_shgpzy")     //极融开通上海股票质押权限
#define		CMD_JRE_KT_SZGPZY     _T("jre_kt_szgpzy")     //极融开通深圳股票质押权限
//__Add_by_lirenbo_SEC_VER_<[66460]>END

#define     CMD_CX_YMD_GPXX     _T("cmd_cx_ymd_gpxx")       // 预埋单查询股票信息（是否退市等）   
#define		CMD_CX_YYWT_NEXT_TRADE_DATE _T("cx_yywt_next_trade_date") //预约委托查询下一交易日

#define     CMD_GGT_ZIJING	_T("ggt_query_zijin") //港股通资金查询

#define		CMD_GGQQ_QQEDGL		_T("ggqq_edgl")					//个股期权额度管理
#define		CMD_GGQQ_CX_KSQED	_T("ggqq_cx_ksqed")				//个股期权查询可申请额度
#define		CMD_GGQQ_CX_EDINFO	_T("ggqq_cx_edinfo")				//个股期权查询可申请额度

//联讯证券-快速取款增加查询委托流水 
#define		CMD_LC_CX_KSQK_WTLS	_T("lc_cx_ksqk_wtls")				//理财查询快速取款委托流水
#define		CMD_HQ_CBLX         _T("cmd_hq_cblx")				//获取成本类型
#define		CMD_XG_CBLX         _T("cmd_xg_cblx")				//修改成本类型


//财富证券-现金宝
#define		CMD_CX_KHXY			_T("cmd_cx_khxy")				//查询开户协议
#define		CMD_CX_CPXY         _T("cmd_cx_cpxy")				//查询产品协议
#define		CMD_CX_FXJSSXY      _T("cmd_cx_fxjssxy")			//查询风险揭示书协议
//东莞证券-手机密保绑定解绑	[#55485# dingjun 2017/03/09]
#define		CMD_CP_SECURITY_QUERY_TIP 				_T("cp_security_query_tip")			//查询提示须知文字
#define		CMD_CP_SECURITY_BINDING					_T("cp_security_binding")			//手机密保绑定
#define		CMD_CP_SECURITY_UNBUNDING				_T("cp_security_unbunding")			//手机密保解绑
#define		CMD_CP_SECURITY_SEND_CP_NUMBER			_T("cp_security_send_cp_number")	//手机密保发送手机号码
#define		CMD_CP_SECURITY_VERIFY_CP_NUMBER		_T("cp_security_verify_cp_number")	//验证手机号是否与柜台保持一致
#define		CMD_CP_SECURITY_GET_VERIFY_CODE			_T("cp_security_get_verify_code")	//获取短信验证码
//end [#55485# dingjun 2017/03/09]

#define		CMD_VOTE_SERVICE_OPERATE			_T("vote_service_operate")				// 投票服务操作
#define		CMD_VOTE_SERVICE_QUERY_CODE_INFO	_T("vote_service_query_code_info")		// 投票服务查询代码信息

//_begin_add_by_zhangqizeng_[73572]_中信债券质押回购_20180202
#define		CMD_ZQZY_CSJY_CODEINFO				_T("zqzy_csjy_codeinfo")				// 债券质押，初始交易获取初始数据
#define		CMD_ZQZY_CSJY_TRADE					_T("zqzy_csjy_trade")						// 债券质押，初始交易，发起交易
#define		CMD_ZQZY_GHJY_GETLIST				_T("zqzy_ghjy_get_listinfo")					// 债券质押，购汇交易，获取列表数据
#define		CMD_ZQZY_GHJY_TRADE					_T("zqzy_ghjy_trade")						// 债券质押，购回发起交易
#define		CMD_ZQZY_CD_GETLIST					_T("zqzy_cd_list")						// 债券质押，撤单列表
#define		CMD_ZQZY_CD_TRADE					_T("zqzy_cd_trade")						// 债券质押,发起撤单
//_end_add_by_zhangqizeng_[73572]_中信债券质押回购_20180202
//__Add_by_lirenbo_SEC_VER_<[72550]>[申港证券-委托需求]大宗交易增加一个本方席位_BEGIN  [2017-11-6 10:24]
#define    CMD_DZJY_CX_BFXW         _T("dzjy_cx_bfxw")	       //大宗交易查询本方席位
//__Add_by_lirenbo_SEC_VER_<[72550]>END

//add by liulei 中信[78797]地方债
#define    CMD_DFZ_CXINFO         _T("dfz_cxinfo")   //查询债券信息
#define    CMD_DFZ_CXKGZ          _T("dfz_cxkgz")	 //查询可购债列表
#define    CMD_DFZ_CXGRGL         _T("dfz_cxgrgl")   //查询各利率下可购量
//end

// 用户信息查询、修改
#define		UI_NAME			_T("name")			// 用户信息－用户姓名
#define		UI_XMQC			_T("xmqc")			// 用户信息－姓名全称
#define		UI_SEX			_T("sex")			// 用户信息－性别
#define		UI_BIRTH		_T("birth")			// 用户信息－出生日期
#define		UI_ZJLB			_T("zjlb")			// 用户信息－证件类别
#define		UI_ZJHM			_T("zjhm")			// 用户信息－证件号码
#define		UI_JYCD			_T("jycd")			// 用户信息－教育程度
#define		UI_NATIVE		_T("native")		// 用户信息－籍贯
#define		UI_COUNTRY		_T("country")		// 用户信息－国家
#define		UI_JYXX			_T("jyxx")			// 用户信息－外围校验信息
#define		UI_BPHM			_T("bphm")			// 用户信息－Bp机号

//__Add_by_lirenbo_SEC_VER_<[60702][61202]>[委托需求]适当性管理_BEGIN  [2017-5-19 15:05]
//个人信息
#define		UI_BGDZ			_T("workaddress")   // 用户信息－办公地址
#define		UI_GZNX			_T("workyears")		// 用户信息－工作年限

#define		UI_SJSYR		_T("sjsyr")         // 用户信息－实际受益人
#define		UI_SJKZR		_T("sjkzr")         // 用户信息－实际控制人

#define		UI_SJSYR_DHHM	_T("sjsyrdh")       // 用户信息－实际受益人电话
#define		UI_SJKZR_DHHM	_T("sjkzrdh")       // 用户信息－实际控制人电话

#define		UI_GZDW			_T("workunit")      // 用户信息－工作单位
//#define		UI_GUOJI		_T("guoji")         // 用户信息－国际
#define		UI_ZJYXQ		_T("zjyxq")         // 用户信息－证件有效期
#define		UI_CXJL		    _T("cxjl")          // 诚信记录
#define		UI_NSR		    _T("nsy")           // 年收入
#define		UI_XXJSQD       _T("xxjsqd")        // 信息接收渠道

//add by liulei [73646]
#define		UI_MINZU_O       _T("minzu")          // 民族
#define		UI_GSJMSF_NO		_T("gsjmsf")      //个税居民身份
//end


//机构信息
#define		UI_JJMC       _T("jjmc")            // 机构名称
#define		UI_JYFW       _T("jyfw")            // 经营范围
#define		UI_JGZZDM     _T("jgzzdm")          // 机构组织代码
#define		UI_SYDJHM     _T("swdjhm")          // 税务登记号码
#define		UI_YYZZYXQ    _T("yyzzyxq")         // 营业执照有效期
#define		UI_FRXM1      _T("frxm")            // 法人姓名
#define		UI_FRZJLX     _T("frzjlx")          // 法人证件类型
#define		UI_FRZJHM     _T("frzjhm")          // 法人证件号码
#define		UI_FRZJYXQ    _T("frzjyxq")         // 法人证件有效期
#define		UI_BLRXM      _T("blrxm")           // 办理人姓名
#define		UI_BLRZHLX    _T("blrzhlx")         // 办理人账户类型
#define		UI_BLRZJHM    _T("blrzjhm")         // 办理人证件号码
#define		UI_BLRZJYXQ   _T("blrzjyxq")        // 办理人证件有效期
#define		UI_BLRDH      _T("blrzjdh")         // 办理人电话
#define		UI_BLRSJHM    _T("blrsjhm")         // 办理人手机号码
#define		UI_ZCDZ		  _T("zcdz")			// 注册地址
//__Add_by_lirenbo_SEC_VER_<[60702][61202]>END

//add by xuyapeng
#define		UI_JSLX			_T("jslx")			//结算类型 otc开户添加
#define		UI_ZHZDSX		_T("zhzdsx")		//账户指定属性 otc开户添加
#define		UI_ZZJGDMZ		_T("zzjgdmz")		//组织机构代码证 otc开户添加
#define		UI_FRDB			_T("frdb")			//法人代表 otc开户添加
#define		UI_JSZHLB		_T("jszhlb")		//结算账户类别 otc开户添加
//add end


#define		UI_DHHM			_T("dhhm")			// 用户信息－电话号码
#define		UI_YDDH			_T("yddh")			// 用户信息－移动电话
#define		UI_CZHM			_T("czhm")			// 用户信息－传真号码
#define		UI_DZYJ			_T("dzyj")			// 用户信息－电子邮件
#define		UI_LXFS			_T("lxfs")			// 用户信息－联系方式
#define		UI_LXDZ			_T("lxdz")			// 用户信息－联系地址
#define		UI_LXPD			_T("lxpd")			// 用户信息－联系频度
#define		UI_YZBM			_T("yzbm")			// 用户信息－邮政编码
#define		UI_SFZDZ		_T("sfzdz")			// 用户信息－身份证地址

#define		UI_ZJKH			_T("zjkh")			// 用户信息－资金卡号
#define		UI_ZJMM			_T("zjmm")			// 用户信息－资金密码
#define		UI_MMQR			_T("mmqr")			// 用户信息－密码确认

#define		UI_ZHLB			_T("ui_zhlb")		// 用户信息－帐户类别，比如：个人、机构等
#define		UI_FHFS			_T("ui_fhfs")		// 用户信息－基金分红方式
#define		UI_YJFS			_T("ui_yjfs")		// 用户信息－邮寄方式
#define		UI_KHRQ			_T("ui_khrq")		// 用户信息－开户日期

#define		UI_QYLX			_T("ui_qylx")		// 用户信息－企业类型
#define		UI_FRXM			_T("ui_frxm")		// 用户信息－法人姓名
#define		UI_JBR_NAME		_T("ui_jbr_name")	// 用户信息－经办人姓名
#define		UI_JBR_ZJLX		_T("ui_jbr_zjlx")	// 用户信息－经办人证件类型
#define		UI_JBR_ZJHM		_T("ui_jbr_zjhm")	// 用户信息－经办人证件号码
#define		UI_JBR_YDDH		_T("ui_jbr_yddh")	// 用户信息－经办人手机
#define		UI_KHYYB		_T("khyyb")			// 用户信息－开户营业部
//__Modify_by_lirenbo_SEC_VER_<[1018][4094]>[华融-委托需求]修改用户信息和密码功能_BEGIN  [2014-2-27 12:52]
#define		UI_XUELI		_T("xueli")			// 用户信息－学历
#define		UI_ZHIYE		_T("zhiye")			// 用户信息－职业
#define		UI_ZHIWU		_T("zhiwu")			// 用户信息－职务
//__Modify_by_lirenbo_SEC_VER_<[1018][4094]>END
//__Add_by_lirenbo_SEC_VER_<[60702][61202]>[委托需求]适当性管理_BEGIN  [2017-5-22 13:40]
#define		UI_KEXI		_T("ui_kexi")			// 用户信息－科系
#define		UI_CYZG		_T("ui_cyzg")			// 用户信息－联系方式
#define		UI_LXPL		_T("ui_lxpl")			// 用户信息－联系频率
#define		UI_LEADER	_T("ui_leader")			// 用户信息－是否公司高管
//__Add_by_lirenbo_SEC_VER_<[60702][61202]>END


// 新业务申请、撤销
#define		MANAGER_NAME	_T("khjlmc")		// 客户经理名称
#define		MANAGER_CODE	_T("khjlbh")		// 客户经理编号
#define		OTHER_PWD		_T("qtmm")			// 其他密码


// 查询投资方式
#define		TZFS_CUR		_T("dqtzfs")		// 当前投资方式
#define		TZFS_ALL		_T("sytzfs")		// 所有投资方式

// 批量卖出
#define		PL_QSZH			_T("pl_qszh")			// 起始帐户
#define		PL_DBZDS		_T("pl_dbzds")			// 单笔最大数
#define		PL_ZHSL			_T("pl_zhsl")			// 帐户数量


//批量还款发一个请求
#define    STR_HTLIST       _T("htlist")			// 合同列表

#define    STR_CXGP_XGSGED  _T("cxgp_xgsged")			//在查询股票时,是否显示新股额度

//上海固收请求  -begin
#define    STR_GUSHOU_HQ         _T("gs_hq")	       //查询固收行情  -请求号

//查询固收证券信息
#define    STR_GUSHOU_STOCKINFO  _T("gs_stockinfo")    //查询固收证券信息 -请求号
#define    STR_GUSHOU_ZRSPJ  _T("zrspj")	          //固收证券信息 -昨日收盘价
#define    STR_GUSHOU_ZRJJ  _T("zrpjj")	              //固收证券信息 -昨日平均价
#define    STR_GUSHOU_LXLX  _T("lxlx")	              //固收证券信息 -利息类型
#define    STR_GUSHOU_PMLL  _T("pmll")				  //固收证券信息 -票面利率

#define    STR_GUSHOU_JBLL  _T("jbll")	              //固收证券信息 -基本利率
#define    STR_GUSHOU_JBLC  _T("jblc")	              //固收证券信息 -基本利差
#define    STR_GUSHOU_QXN  _T("qxn")	              //固收证券信息 -期限(年)
#define    STR_GUSHOU_FXPL  _T("fxpl")				  //固收证券信息 -付息频率
#define    STR_GUSHOU_FXKSR  _T("fxksr")	              //固收证券信息 -发行开始日
#define    STR_GUSHOU_FXJSR  _T("fxjsr")				  //固收证券信息 -发行结束日




//固收请求
#define    STR_DDBH _T("ddbh")             				//固收请求-订单编号
#define    STR_GSWT _T("gswt")                          //固收请求标志


//固收委托类型
#define    GS_QDBJ      '1'  //确定报价
#define    GS_DJCJBJ    '2'  //点击成交报价
#define    GS_ZDDSBJ    '3'  //指定对手报价

//上海固收请求  -end


#define    STR_MUL_INTERACT      _T("mul_interact")      //单次请求多个交互
#define    STR_CALLBACKDATA      _T("callbackdata")      //接口需要的回送数据

//
#define		CT_STATIC		0					// 静态文本
#define		CT_EDIT			1					// 文本框
#define		CT_CHECK		2					// 复选框
#define		CT_COMBOX		3					// 下拉框

//深港通和沪港通交易市场代码
#define		GGT_HGT_MARKET_JY_TYPE			_T("8")		//沪港通
#define		GGT_SGT_MARKET_JY_TYPE			_T("9")		//深港通
//自主委托按钮ID
#define		ZZWT_START		120

#define		ZZWT_END		200

#pragma pack()
/////////////////////////////////////////////////////////////////////////////
#endif
