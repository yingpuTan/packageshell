-- by zhangyanxiang 20191109 券商快速定制配置模板
local brokerinfo = require('qsclient.system.lua_config.brokerinfo');
-- 联想证券定制
g_custom_cfg = {};

-- 系统设置
g_custom_cfg.system = {};
g_custom_cfg.system.appName = "二级市场投资合规信息管理系统";
g_custom_cfg.system.maintitle = "合规管理系统";		--主界面左上角文字
g_custom_cfg.system.companyName = "联想控股合规信息管理系统";	-- 主窗口属性和版本切换弹窗文字
g_custom_cfg.system.isTotalUseCompanyName = true;	-- 登录框标题是否全部使用公司名
g_custom_cfg.system.showServicePhone = false;	-- 是否显示客服电话
g_custom_cfg.system.ServicePhone = "客服电话: 95105885, (0571)56768888"; -- 客服电话
g_custom_cfg.system.switchProduct = false;	-- 是否显示版本切换
g_custom_cfg.system.switchRole = false;		-- 是否显示角色切换
g_custom_cfg.system.setHotkey = false;		-- 是否显示快捷键设置
g_custom_cfg.system.modifyPassword = false;		-- 是否显示修改密码
g_custom_cfg.system.modifyUserInfo = true;		-- 是否显示修改用户信息
g_custom_cfg.system.showRiskPushMsg = false;	-- 是否显示风控提示信息
g_custom_cfg.system.showLeaveMsg = false;		-- 是否显示留言反馈菜单
g_custom_cfg.system.showSelfDefineMenu = false;	-- 是否显示功能模块设置
g_custom_cfg.system.loginMode = "default"       -- 登录模式, default 表示默认的登录方式, account 表示使用资金账户作为用户名登录
g_custom_cfg.system.showHelpDoc = false;		-- 是否显示帮助文档
g_custom_cfg.system.showQstudioChm = false;		-- 是否显示入门教程
g_custom_cfg.system.showYHWnd = false;		    -- 是否显示远航小窗
g_custom_cfg.system.showMsgTip = false;		    -- 是否显示消息中心
  
-- 登陆框设置
g_custom_cfg.LoginDlg = {};
g_custom_cfg.LoginDlg.showRole = false;	-- 是否显示选择角色
g_custom_cfg.LoginDlg.showMsg = false;	-- 是否显示登录框的信息
g_custom_cfg.LoginDlg.Msg = ""; 		-- 设置登录框的显示信息
g_custom_cfg.LoginDlg.OldDownload = false;	-- 是否按旧版策略下载方式，从后台下载

-- 关于弹窗设置
g_custom_cfg.about = {};
g_custom_cfg.about.showCompany = true;		-- 是否显示公司名称
g_custom_cfg.about.showOfficalWeb = false;	-- 是否显示公司官网
g_custom_cfg.about.showCopyRight = true;	-- 是否显示版权信息
g_custom_cfg.about.CompanyName = "联想控股股份有限公司";		-- 设置公司名称 如 "浙江核新同花顺网络信息股份有限公司"
g_custom_cfg.about.OfficalWeb = "http://www.legendholdings.com.cn";		-- 设置公司官网 如 "www.10jqka.com"
g_custom_cfg.about.showVersion = true;		-- 是否显示版本号,如 "同花顺智能交易机构版(v7.2.5.286964)"
g_custom_cfg.about.VersionTitle = "二级市场投资合规信息管理系统";		-- 版本号标题, 如 "同花顺智能交易机构版"


-- 账户管理
g_custom_cfg.Account = {};
g_custom_cfg.Account.showAccountGroup = true;			-- 显示账户组
g_custom_cfg.Account.showSimulateAccount = true;		-- 显示模拟账户
g_custom_cfg.Account.defaultBroker = {};				-- 默认的券商站点列表
g_custom_cfg.Account.defaultSimulateBroker = {};		-- 默认的模拟券商站点列表
g_custom_cfg.Account.hiddenBroker = {"安信证券","信达证券","华泰证券","华泰证券vip","华泰证券vip2","南京证券","申万宏源（原宏源）","申万宏源（原申万）","申万宏源-上海"}; -- 隐藏的券商站点列表
g_custom_cfg.Account.hiddenSimulateBroker = {}; 		-- 隐藏的模拟券商站点列表
g_custom_cfg.Account.limitBroker = brokerinfo.Account.limitBroker or {};				-- 显示的券商站点列表
g_custom_cfg.Account.limitSimulateBroker= brokerinfo.Account.limitSimulateBroker or {};	  -- 显示的模拟券商站点列表
g_custom_cfg.Account.authBroker = {"安信证券","国泰君安"};         -- 需要开通权限才能登录的券商，自营默认安信，券商部署根据情况去除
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


--新股申购
g_custom_cfg.NewStock = {};
g_custom_cfg.NewStock.brokerModel = false;	-- 是否使用券商模式（券商模式从券商取新股）
g_custom_cfg.NewStock.addSimulateAccount = false;	-- 是否使用模拟账户（南京证券需支持模拟账户true）


--篮子管理
g_custom_cfg.Basket = {};
g_custom_cfg.Basket.brokerModel = false;		-- 是否使用券商模式（券商模式屏蔽问财选股功能）


--篮子算法
g_custom_cfg.Multialgo = {};
g_custom_cfg.Multialgo.showCreditAccount = false;	-- 是否显示信用账户
g_custom_cfg.Multialgo.showAdjustment = true;		-- 是否显示调仓功能

--条件算法
g_custom_cfg.Condalgo = {};
g_custom_cfg.Condalgo.showCreditAccount = false;		-- 是否显示信用账户


--算法功能
g_custom_cfg.Algorithm = {};
g_custom_cfg.Algorithm.wideScreen = true;			-- 是否显示切换宽屏
g_custom_cfg.Algorithm.showHCAlgo = true;			-- 是否显示华创算法
g_custom_cfg.Algorithm.showAiAlgo = true;			-- 是否显示AI算法

--账户数据(信息查询)
g_custom_cfg.AccountData = {};
g_custom_cfg.AccountData.showQuestionPhone = true;		-- 是否显示 委托表>遇到问题>客服电话

--风控管理
g_custom_cfg.RiskManager = {};
g_custom_cfg.RiskManager.showDayReverse = true;		-- 是否显示 风控日内反向(新建/查询/触警)

--银证转账
g_custom_cfg.BankToSecurity = {};
g_custom_cfg.BankToSecurity.showFundspassword = true;		-- 是否显示 银行转证券 资金密码
g_custom_cfg.BankToSecurity.showBankpassword = true;		-- 是否显示 证券转银行 银行密码
g_custom_cfg.BankToSecurity.addSimulateAccount = false;		-- 是否使用模拟账户（南京证券需支持模拟账户true）
g_custom_cfg.BankToSecurity.showBalanceValue = false;		-- 是否显示 银行资金余额 (华鑫证券需显示true)

-- 风险警示弹窗设置
g_custom_cfg.riskagreement = {};
g_custom_cfg.riskagreement.showRiskAgree = false;						--是否显示弹窗
g_custom_cfg.riskagreement.helpName = "《智能交易-使用说明》";			--设置使用说明名称
g_custom_cfg.riskagreement.riskName = "《智能交易-风险揭示书》";		--设置风险揭示书名称
g_custom_cfg.riskagreement.complianceName = "《智能交易-合规承诺函》";	--设置合规承诺函名称


-- 指令交易
g_custom_cfg.InstructionTrade = {};
g_custom_cfg.InstructionTrade.showActivateOrderBtn = true; -- 是否显示启动订单按钮
g_custom_cfg.InstructionTrade.showPauseOrderBtn = true;   -- 是否显示暂停订单按钮


function GetCustomCfg()
	return g_custom_cfg;
end

return g_custom_cfg;