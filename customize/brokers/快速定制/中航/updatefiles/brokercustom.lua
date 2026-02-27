-- 中航定制
g_custom_cfg = {};

-- 系统设置
g_custom_cfg.system = {};
g_custom_cfg.system.appName = "中航证券极速交易";
g_custom_cfg.system.maintitle = "中航证券极速交易";		--主界面左上角文字
g_custom_cfg.system.companyName = "中航证券";	-- 主窗口属性和版本切换弹窗文字
g_custom_cfg.system.showServicePhone = false;	-- 是否显示客服电话
g_custom_cfg.system.ServicePhone = "客服电话: 95323"; -- 客服电话
g_custom_cfg.system.switchProduct = false;		-- 是否显示版本切换
g_custom_cfg.system.switchRole = false;			-- 是否显示角色切换
g_custom_cfg.system.setHotkey = true;			-- 是否显示快捷键设置
g_custom_cfg.system.modifyPassword = false;		-- 是否显示修改密码
g_custom_cfg.system.modifyUserInfo = false;		-- 是否显示修改用户信息
g_custom_cfg.system.showRiskPushMsg = true;		-- 是否显示风控提示信息
g_custom_cfg.system.showLeaveMsg = false;		-- 是否显示留言反馈菜单
g_custom_cfg.system.showYHWnd = false;			-- 是否显示远航小窗

-- 登陆框设置
g_custom_cfg.LoginDlg = {};
g_custom_cfg.LoginDlg.showRole = false;	-- 是否显示选择角色
g_custom_cfg.LoginDlg.showMsg = false;	-- 是否显示信息
g_custom_cfg.LoginDlg.Msg = "客服电话：95323 官网：http://www.cfsc.com.cn/"; -- 信息
g_custom_cfg.LoginDlg.OldDownload=true;	--按照旧版方式下载策略

-- 关于弹窗设置
g_custom_cfg.about = {};
g_custom_cfg.about.showCompany = false;		-- 是否显示公司名称
g_custom_cfg.about.showOfficalWeb = false;	-- 是否显示公司官网
g_custom_cfg.about.showCopyRight = false;	-- 是否显示版权信息
g_custom_cfg.about.CompanyName = "";		-- 设置公司名称 如 "浙江核新同花顺网络信息股份有限公司"
g_custom_cfg.about.OfficalWeb = "";			-- 设置公司官网 如 "www.10jqka.com"
g_custom_cfg.about.showVersion = true;		-- 是否显示版本号
g_custom_cfg.about.VersionTitle = "中航证券极速交易";		-- 版本号标题

-- 账户管理
g_custom_cfg.Account = {};
g_custom_cfg.Account.showAccountGroup = true;			-- 显示账户组
g_custom_cfg.Account.showSimulateAccount = false;		-- 显示模拟账户
g_custom_cfg.Account.defaultBroker = {};				-- 默认的券商站点列表
g_custom_cfg.Account.defaultSimulateBroker = {};		-- 默认的模拟券商站点列表
g_custom_cfg.Account.hiddenBroker = {}; -- 隐藏的券商站点列表
g_custom_cfg.Account.hiddenSimulateBroker = {}; 		-- 隐藏的模拟券商站点列表
g_custom_cfg.Account.limitBroker = {"中航证券"};				    -- 显示的券商站点列表 券商ID：181
g_custom_cfg.Account.limitSimulateBroker = {"中航证券"};			-- 显示的模拟券商站点列表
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
g_custom_cfg.znjy.CreditAccountCalcWtsl = false;			--信用账户通过接口计算委托数量     闪电下单需要在\\qsclient\\system\\systemset.cfg  设置CreditAccountCalcWtsl=true
g_custom_cfg.znjy.CreditAccountShow = false;				--信用账户是否显示 

--新股申购
g_custom_cfg.NewStock = {};
g_custom_cfg.NewStock.brokerModel = true;	-- 是否使用券商模式（券商模式从券商取新股）
g_custom_cfg.NewStock.addSimulateAccount = false;	-- 是否使用模拟账户（南京证券需支持模拟账户true）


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
g_custom_cfg.Algorithm.showAiAlgo = false;			-- 是否显示AI算法
g_custom_cfg.Algorithm.showCreditAccount = false;	-- 是否显示信用账户

--账户数据(信息查询)
g_custom_cfg.AccountData = {};
g_custom_cfg.AccountData.showQuestionPhone = false;		-- 是否显示 委托表>遇到问题>客服电话
g_custom_cfg.AccountData.showZJMX = false;				-- 是否显示资金明细
g_custom_cfg.AccountData.showJGD = false;		-- 是否显示交割单
g_custom_cfg.AccountData.showPH = false;		-- 是否显示配号

--风控管理
g_custom_cfg.RiskManager = {};
g_custom_cfg.RiskManager.showDayReverse = false;		-- 是否显示 风控日内反向(新建/查询/触警)（德邦true）

--银证转账
g_custom_cfg.BankToSecurity = {};
g_custom_cfg.BankToSecurity.showFundspassword = false;		-- 是否显示 银行转证券 资金密码（德邦true）
g_custom_cfg.BankToSecurity.showBankpassword = false;		-- 是否显示 证券转银行 银行密码（德邦true）
g_custom_cfg.BankToSecurity.addSimulateAccount = false;		-- 是否使用模拟账户（南京证券需支持模拟账户true）
g_custom_cfg.BankToSecurity.showBalanceValue = false;		-- 是否显示 银行资金余额（华鑫true）


-- 风险警示弹窗设置
g_custom_cfg.riskagreement = {};
g_custom_cfg.riskagreement.showRiskAgree = false;						--是否显示弹窗
g_custom_cfg.riskagreement.helpName = "《智能交易-使用说明》";			--设置使用说明名称
g_custom_cfg.riskagreement.riskName = "《智能交易-风险揭示书》";		--设置风险揭示书名称
g_custom_cfg.riskagreement.complianceName = "《智能交易-合规承诺函》";	--设置合规承诺函名称


-- 指令交易
g_custom_cfg.InstructionTrade = {};
g_custom_cfg.InstructionTrade.showActivateOrderBtn = false; -- 是否显示启动订单按钮
g_custom_cfg.InstructionTrade.showPauseOrderBtn = false;   -- 是否显示暂停订单按钮

--网格交易
g_custom_cfg.Grid = {};
g_custom_cfg.Grid.showAISection = false;


function GetCustomCfg()
	return g_custom_cfg;
end

return g_custom_cfg;