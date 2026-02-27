-- by zhangyanxiang 20191109 券商快速定制配置模板
-- 券商落地公版
g_custom_cfg = {};

-- 系统设置
g_custom_cfg.system = {};
g_custom_cfg.system.appName = "E万通PC版";
g_custom_cfg.system.maintitle = "E万通PC版";		-- 主界面左上角文字
g_custom_cfg.system.companyName = "E万通PC版";	-- 主窗口属性和版本切换弹窗文字
g_custom_cfg.system.isTotalUseCompanyName = true;	-- 登陆框任务显示时是否完全使用companyName显示，自营版会带上（智能交易）
g_custom_cfg.system.showServicePhone = false;	-- 是否显示客服电话
g_custom_cfg.system.ServicePhone = "客服电话: 95105885, (0571)56768888"; -- 客服电话
g_custom_cfg.system.switchProduct = false;	-- 是否显示版本切换
g_custom_cfg.system.switchRole = false;		-- 是否显示角色切换
g_custom_cfg.system.setHotkey = true;		-- 是否显示快捷键设置
g_custom_cfg.system.modifyPassword = true;		-- 是否显示修改密码
g_custom_cfg.system.modifyUserInfo = false;		-- 是否显示修改信息
g_custom_cfg.system.showRiskPushMsg = true;		-- 是否显示风控提示信息
g_custom_cfg.system.showLeaveMsg = false;		-- 是否显示留言反馈菜单
g_custom_cfg.system.showSelfDefineMenu = false;	-- 是否显示功能模块设置
g_custom_cfg.system.loginMode = "account"       -- 登录模式, default 表示默认的登录方式, account 表示使用资金账户作为用户名登录
g_custom_cfg.system.showQstudioChm = false;		-- 是否显示入门教程

-- 登陆框设置
g_custom_cfg.LoginDlg = {};
g_custom_cfg.LoginDlg.showRole = false;	-- 是否显示选择角色
g_custom_cfg.LoginDlg.showMsg = false;	-- 是否显示登录框的信息
g_custom_cfg.LoginDlg.Msg = ""; 		-- 设置登录框的显示信息

-- 关于弹窗设置
g_custom_cfg.about = {};
g_custom_cfg.about.showCompany = true;		-- 是否显示公司名称
g_custom_cfg.about.showOfficalWeb = true;	-- 是否显示公司官网
g_custom_cfg.about.showCopyRight = true;  	-- 是否显示版权信息,如 "CopyRight 2012-2020 All Rights Reserved"
g_custom_cfg.about.CompanyName = "万联证券股份有限公司";		-- 设置公司名称, 如 "浙江核新同花顺网络信息股份有限公司" 
g_custom_cfg.about.OfficalWeb = "";		-- 设置公司官网, 如 "www.10jqka.com"
g_custom_cfg.about.showVersion = true;		-- 是否显示版本号,如 "同花顺智能交易机构版(v7.2.5.286964)"
g_custom_cfg.about.VersionTitle = "E万通PC版";		-- 版本号标题, 如 "同花顺智能交易机构版"


-- 账户管理
g_custom_cfg.Account = {};
g_custom_cfg.Account.showAccountGroup = true;			-- 显示账户组
g_custom_cfg.Account.showSimulateAccount = false;		-- 显示模拟账户
g_custom_cfg.Account.defaultBroker = {};				-- 默认的券商站点列表
g_custom_cfg.Account.defaultSimulateBroker = {};		-- 默认的模拟券商站点列表
g_custom_cfg.Account.hiddenBroker = {"华泰证券","华泰证券vip","华泰证券vip2","南京证券"}; -- 隐藏的券商站点列表
g_custom_cfg.Account.hiddenSimulateBroker = {}; 		-- 隐藏的模拟券商站点列表
g_custom_cfg.Account.limitBroker = {};					-- 显示的券商站点列表
g_custom_cfg.Account.limitSimulateBroker = {};			-- 显示的模拟券商站点列表
g_custom_cfg.Account.btnAddAccount = true;				-- 显示新增账户按钮
g_custom_cfg.Account.btnDelCheckedAccount = true;		-- 显示删除所选按钮
g_custom_cfg.Account.btnLoginCheckedAccount = true;		-- 显示登录所选按钮
g_custom_cfg.Account.btnLogoutCheckedAccount = true;	-- 显示登出所选按钮
g_custom_cfg.Account.btnExportAccount = true;			-- 显示导出账户按钮
g_custom_cfg.Account.btnInportAccount = true;			-- 显示导入账户按钮

g_custom_cfg.Account.addStockAccount = true;			-- 显示增加股票账户
g_custom_cfg.Account.addFuturesAccount = false;			-- 显示增加期货账户
g_custom_cfg.Account.addCreditAccount = false;			-- 显示增加信用账户
g_custom_cfg.Account.addOptionAccount = false;			-- 显示增加期权账户

g_custom_cfg.Account.operateEditAccount = true;			-- 列表内 编辑操作
g_custom_cfg.Account.operateLoginAccount = true;		-- 列表内 登录操作
g_custom_cfg.Account.operateBindAccount = true;			-- 列表内 绑定操作

--多账户
g_custom_cfg.znjy = {};
g_custom_cfg.znjy.QueryMaxAmount = false;                --是否向柜台查询账户可委托数量
g_custom_cfg.znjy.CreditAccountCalcWtsl = false;		--信用账户通过接口计算委托数量     闪电下单需要在\\qsclient\\system\\systemset.cfg  设置CreditAccountCalcWtsl=true
g_custom_cfg.znjy.CreditAccountShow = false;			--信用账户是否显示
g_custom_cfg.znjy.CreditAccountModelSingle = false;		--信用账户模式是否为单账户
g_custom_cfg.znjy.PtAccountShow = true;					--普通账户是否显示


--新股申购
g_custom_cfg.NewStock = {};
g_custom_cfg.NewStock.brokerModel = true;	-- 是否使用券商模式（券商模式从券商取新股）
g_custom_cfg.NewStock.addSimulateAccount = false;	-- 是否使用模拟账户（南京证券需支持模拟账户true）
g_custom_cfg.NewStock.addCreditAccount = false;	-- 是否使用信用账户（华西证券需支持信用账户true）
g_custom_cfg.NewStock.addTomorrowOrder = true;	-- 是否使用预约申购明日新股（支持预约true）


--篮子管理
g_custom_cfg.Basket = {};
g_custom_cfg.Basket.brokerModel = true;		-- 是否使用券商模式（券商模式屏蔽问财选股功能）

--篮子算法
g_custom_cfg.Multialgo = {};
g_custom_cfg.Multialgo.showCreditAccount = false;	-- 是否显示信用账户
g_custom_cfg.Multialgo.showAdjustment = true;		-- 是否显示调仓功能
g_custom_cfg.Multialgo.isshowalgo = true;			-- 是否显示篮子算法
g_custom_cfg.Multialgo.noshowalgodetail= "";
--不显示的算法  twap|TWAP,twapplus|TWAPPLUS,iceberg|ICEBERG,vwap|VWAP,rechase|定时撤追单,nanjing_custom|南京定制算法;


--条件算法
g_custom_cfg.Condalgo = {};
g_custom_cfg.Condalgo.showCreditAccount = false;		-- 是否显示信用账户
g_custom_cfg.Condalgo.showSettingMACD = false;		-- 是否显示设置弹窗macd
g_custom_cfg.Condalgo.showMultiOrder = false;		-- 是否显示交易区域的批量生成


--算法功能
g_custom_cfg.Algorithm = {};
g_custom_cfg.Algorithm.wideScreen = false;			-- 是否显示切换宽屏
g_custom_cfg.Algorithm.showHCAlgo = false;			-- 是否显示华创算法
g_custom_cfg.Algorithm.showAiAlgo = false;			-- 是否显示AI算法

--网格交易
g_custom_cfg.Grid = {};
g_custom_cfg.Grid.showAISection = false;		-- 是否显示智能区间

--账户数据(信息查询)
g_custom_cfg.AccountData = {};
g_custom_cfg.AccountData.showQuestionPhone = false;		-- 是否显示 委托表>遇到问题>客服电话

--风控管理(自营/德邦)
g_custom_cfg.RiskManager = {};
g_custom_cfg.RiskManager.showDayReverse = false;		-- 是否显示 风控日内反向(新建/查询/触警)（德邦true）

--银证转账
g_custom_cfg.BankToSecurity = {};
g_custom_cfg.BankToSecurity.showFundspassword = false;		-- 是否显示 银行转证券 资金密码（德邦true）
g_custom_cfg.BankToSecurity.showBankpassword = false;		-- 是否显示 证券转银行 银行密码（德邦true）
g_custom_cfg.BankToSecurity.addSimulateAccount = false;		-- 是否使用模拟账户（南京证券需支持模拟账户true）
g_custom_cfg.BankToSecurity.showBalanceValue = false;		-- 是否显示 银行资金余额 (华鑫证券需显示true)
g_custom_cfg.BankToSecurity.showPasswordBankMode = false;    -- 是否以银行返回字段模式显示密码 (华西显示true)
g_custom_cfg.BankToSecurity.addCreditAccount = false;		-- 是否使用信用账户（部分券商不显示信用账户false）

--用户管理
g_custom_cfg.institution = {};
g_custom_cfg.institution.showImportConfiguration = false;      -- 是否显示管理端角色配置编辑中导入模板功能
g_custom_cfg.institution.showInstitutionType = {3};

-- 风险警示弹窗设置
g_custom_cfg.riskagreement = {};
g_custom_cfg.riskagreement.showRiskAgree = true;						--是否显示弹窗
g_custom_cfg.riskagreement.helpName = "《智能交易-使用说明》";			--设置使用说明名称
g_custom_cfg.riskagreement.riskName = "《智能交易-风险揭示书》";		--设置风险揭示书名称
g_custom_cfg.riskagreement.complianceName = "《智能交易-合规承诺函》";	--设置合规承诺函名称


-- 指令交易
g_custom_cfg.InstructionTrade = {};
g_custom_cfg.InstructionTrade.showActivateOrderBtn = true; -- 是否显示启动订单按钮
g_custom_cfg.InstructionTrade.showPauseOrderBtn = true;   -- 是否显示暂停订单按钮

--网格交易
g_custom_cfg.Grid = {};
g_custom_cfg.Grid.showAISection = false;

function GetCustomCfg()
	return g_custom_cfg;
end

return g_custom_cfg;
