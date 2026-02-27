-- by zhangyanxiang 20191109 券商快速定制配置模板
-- 长江证券定制
g_custom_cfg = {};

-- 系统设置
g_custom_cfg.system = {};
g_custom_cfg.system.appName = "长江智能交易系统";
g_custom_cfg.system.maintitle = "长江智能交易系统";		--主界面左上角文字
g_custom_cfg.system.companyName = "长江证券";	-- 主窗口属性和版本切换弹窗文字
g_custom_cfg.system.showServicePhone = false;	-- 是否显示客服电话
g_custom_cfg.system.ServicePhone = "客服电话: 95105885, (0571)56768888"; -- 客服电话
g_custom_cfg.system.switchProduct = false;	-- 是否显示版本切换
g_custom_cfg.system.switchRole = false;		-- 是否显示角色切换
g_custom_cfg.system.setHotkey = true;			-- 是否显示快捷键设置
g_custom_cfg.system.modifyPassword = true;		-- 是否显示修改密码
g_custom_cfg.system.modifyUserInfo = false;		-- 是否显示修改用户信息
g_custom_cfg.system.showRiskPushMsg = true;		-- 是否显示风控提示信息
g_custom_cfg.system.showLeaveMsg = false;		-- 是否显示留言反馈菜单

-- 关于弹窗设置
g_custom_cfg.about = {};
g_custom_cfg.about.showCompany = false;		-- 是否显示公司名称
g_custom_cfg.about.showOfficalWeb = false;	-- 是否显示公司官网
g_custom_cfg.about.showCopyRight = false;	-- 是否显示版权信息
g_custom_cfg.about.CompanyName = "";		-- 设置公司名称 如 "浙江核新同花顺网络信息股份有限公司"
g_custom_cfg.about.OfficalWeb = "";			-- 设置公司官网 如 "www.10jqka.com"
g_custom_cfg.about.showVersion = true;		-- 是否显示版本号,如 "同花顺智能交易机构版(v7.2.5.286964)"
g_custom_cfg.about.VersionTitle = "长江智能交易系统";		-- 版本号标题, 如 "同花顺智能交易机构版"

-- 账户管理
g_custom_cfg.Account = {};
g_custom_cfg.Account.showAccountGroup = true;			-- 显示账户组
g_custom_cfg.Account.showSimulateAccount = false;		-- 显示模拟账户
g_custom_cfg.Account.limitBroker = {"长江证券"};		-- 显示的券商站点列表
g_custom_cfg.Account.limitSimulateBroker = {};			-- 显示的模拟券商站点列表
g_custom_cfg.Account.btnAddAccount = true;				-- 显示新增账户按钮
g_custom_cfg.Account.btnDelCheckedAccount = true;		-- 显示删除所选按钮
g_custom_cfg.Account.btnLoginCheckedAccount = true;		-- 显示登录所选按钮
g_custom_cfg.Account.btnLogoutCheckedAccount = true;	-- 显示登出所选按钮
g_custom_cfg.Account.btnExportAccount = true;			-- 显示导出账户按钮
g_custom_cfg.Account.btnInportAccount = true;			-- 显示导入账户按钮

g_custom_cfg.Account.addStockAccount = true;			-- 显示增加股票账户
g_custom_cfg.Account.addFuturesAccount = true;			-- 显示增加期货账户
g_custom_cfg.Account.addCreditAccount = true;			-- 显示增加信用账户
g_custom_cfg.Account.addOptionAccount = true;			-- 显示增加期权账户

g_custom_cfg.Account.operateEditAccount = true;			-- 列表内 编辑操作
g_custom_cfg.Account.operateLoginAccount = true;		-- 列表内 登录操作
g_custom_cfg.Account.operateBindAccount = true;			-- 列表内 绑定操作


--新股申购
g_custom_cfg.NewStock = {};
g_custom_cfg.NewStock.brokerModel = true;	-- 是否使用券商模式（券商模式从券商取新股）


--篮子管理
g_custom_cfg.Basket = {};
g_custom_cfg.Basket.brokerModel = true;		-- 是否使用券商模式（券商模式屏蔽问财选股功能）


--篮子算法
g_custom_cfg.Multialgo = {};
g_custom_cfg.Multialgo.showCreditAccount = false;	-- 是否显示信用账户
g_custom_cfg.Multialgo.showAdjustment = false;		-- 是否显示调仓功能

--条件算法
g_custom_cfg.Condalgo = {};
g_custom_cfg.Condalgo.showCreditAccount = false;		-- 是否显示信用账户

--算法功能
g_custom_cfg.Algorithm = {};
g_custom_cfg.Algorithm.showHCAlgo = false;			-- 是否显示华创算法
g_custom_cfg.Algorithm.showAiAlgo = false;			-- 是否显示AI算法

--账户数据(信息查询)
g_custom_cfg.AccountData = {};
g_custom_cfg.AccountData.showQuestionPhone = false;		-- 是否显示 委托表>遇到问题>客服电话

--风控管理(自营/德邦)
g_custom_cfg.RiskManager = {};
g_custom_cfg.RiskManager.showDayReverse = true;		-- 是否显示 风控日内反向(新建/查询/触警)

--银证转账(自营/德邦)
g_custom_cfg.BankToSecurity = {};
g_custom_cfg.BankToSecurity.showFundspassword = true;		-- 是否显示 银行转证券 资金密码
g_custom_cfg.BankToSecurity.showBankpassword = true;		-- 是否显示 证券转银行 银行密码

--网格交易
g_custom_cfg.Grid = {};
g_custom_cfg.Grid.showAISection = false;

function GetCustomCfg()
	return g_custom_cfg;
end

return g_custom_cfg;