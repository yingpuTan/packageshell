-- by zhangyanxiang 20191109 券商快速定制配置模板
local brokerinfo = require('qsclient.system.lua_config.brokerinfo');
-- 南京证券定制
g_custom_cfg = {};

-- 系统设置
g_custom_cfg.system = {};
g_custom_cfg.system.switchProduct = false;		-- 是否显示版本切换
g_custom_cfg.system.switchRole = false;			-- 是否显示角色切换
g_custom_cfg.system.setHotkey = true;			-- 是否显示快捷键设置
g_custom_cfg.system.showRiskPushMsg = true;		-- 是否显示风控提示信息
g_custom_cfg.system.showLeaveMsg = false;		-- 是否显示留言反馈菜单
g_custom_cfg.system.showSelfDefineMenu = true;	-- 是否显示功能模块设置
g_custom_cfg.system.showQstudioChm = true;		-- 是否显示入门教程
g_custom_cfg.system.showLockScreen = false;		-- 是否显示锁屏界面
  

-- 账户管理
g_custom_cfg.Account = {};
g_custom_cfg.Account.showAccountGroup = true;			-- 显示账户组
g_custom_cfg.Account.showSimulateAccount = true;		-- 显示模拟账户
g_custom_cfg.Account.defaultBroker = {};				-- 默认的券商站点列表
g_custom_cfg.Account.defaultSimulateBroker = {};		-- 默认的模拟券商站点列表
g_custom_cfg.Account.hiddenBroker = {"安信证券"}; -- 隐藏的券商站点列表
g_custom_cfg.Account.hiddenSimulateBroker = {}; 		-- 隐藏的模拟券商站点列表
g_custom_cfg.Account.limitBroker = brokerinfo.Account.limitBroker or {};	-- 显示的券商站点列表
g_custom_cfg.Account.limitSimulateBroker= brokerinfo.Account.limitSimulateBroker or {};	  -- 显示的模拟券商站点列表
g_custom_cfg.Account.authBroker = {"安信证券","国泰君安","西藏东方财富证券","联讯证券","红塔证券"};         -- 需要开通权限才能登录的券商，自营默认安信，券商部署根据情况去除
g_custom_cfg.Account.btnShowApplySimulateAccount = false;-- 显示申请模拟账户按钮
g_custom_cfg.Account.btnAddAccount = true;				-- 显示新增账户按钮
g_custom_cfg.Account.btnDelCheckedAccount = true;		-- 显示删除所选按钮
g_custom_cfg.Account.btnLoginCheckedAccount = true;		-- 显示登录所选按钮
g_custom_cfg.Account.btnLogoutCheckedAccount = true;	-- 显示登出所选按钮
g_custom_cfg.Account.btnExportAccount = true;			-- 显示导出账户按钮
g_custom_cfg.Account.btnInportAccount = true;			-- 显示导入账户按钮
g_custom_cfg.Account.isFreeVersion = false;				-- 免费券商，添加后账户管理页面为免费版模式
g_custom_cfg.Account.btnAddCustomAccount = false;		-- 显示新增自定义账户按钮
g_custom_cfg.Account.addStockAccount = true;			-- 显示增加股票账户
g_custom_cfg.Account.addFuturesAccount = false;			-- 显示增加期货账户
g_custom_cfg.Account.addCreditAccount = true;			-- 显示增加信用账户
g_custom_cfg.Account.addOptionAccount = false;			-- 显示增加期权账户

g_custom_cfg.Account.operateEditAccount = true;			-- 列表内 编辑操作
g_custom_cfg.Account.operateLoginAccount = true;		-- 列表内 登录操作
g_custom_cfg.Account.operateBindAccount = true;			-- 列表内 绑定操作


--新股申购
g_custom_cfg.NewStock = {};
g_custom_cfg.NewStock.addSimulateAccount = true;	-- 是否使用模拟账户（南京证券需支持模拟账户true）
g_custom_cfg.NewStock.addCreditAccount = false;	-- 是否使用信用账户（华西证券需支持信用账户true）
g_custom_cfg.NewStock.addTomorrowOrder = true;	-- 是否使用预约申购明日新股（支持预约true）


--账户数据(信息查询)
g_custom_cfg.AccountData = {};
g_custom_cfg.AccountData.showQuestionPhone = true;		-- 是否显示 委托表>遇到问题>客服电话

--风控管理
g_custom_cfg.RiskManager = {};
g_custom_cfg.RiskManager.showDayReverse = true;		-- 是否显示 风控日内反向(新建/查询/触警)（德邦true）

--银证转账
g_custom_cfg.BankToSecurity = {};
g_custom_cfg.BankToSecurity.showFundspassword = true;		-- 是否显示 银行转证券 资金密码（德邦true）
g_custom_cfg.BankToSecurity.showBankpassword = true;		-- 是否显示 证券转银行 银行密码（德邦true）
g_custom_cfg.BankToSecurity.addSimulateAccount = true;		-- 是否使用模拟账户（南京证券需支持模拟账户true）
g_custom_cfg.BankToSecurity.showBalanceValue = false;		-- 是否显示 银行资金余额 (华鑫证券需显示true)
g_custom_cfg.BankToSecurity.showPasswordBankMode = false;    -- 是否以银行返回字段模式显示密码 (华西显示true)
g_custom_cfg.BankToSecurity.addCreditAccount = true;		-- 是否使用信用账户（部分券商不显示信用账户false）

--用户管理
g_custom_cfg.institution = {};
g_custom_cfg.institution.showImportConfiguration = true;      -- 是否显示管理端角色配置编辑中导入模板功能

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

--融资融券
g_custom_cfg.rzrq = {};
g_custom_cfg.rzrq.showPayBackByCashCheckBox = true;	-- 是否显示现金还款界面融资负债表勾选框（华西false 不显示 ，其他默认true显示）
g_custom_cfg.rzrq.showFinCompactalance = false;	-- 是否显示融资总负债（现金还款，华西true显示 ，其他默认false不显示）
g_custom_cfg.rzrq.creditNumberModel = false;	-- 是否使用查询可委托数量模式（华西true显示 ，部分券商不支持查询false）

--网格交易
g_custom_cfg.Grid = {};
g_custom_cfg.Grid.showAISection = false;


--处理免费版定制
local file = io.open("./qsclient/system/lua_config/FreeVersion.lua",'rb');
if file then
	file:close();
	local FreeVersion = require('qsclient.system.lua_config.FreeVersion');
	
	if FreeVersion.defaultBroker then
		g_custom_cfg.Account.defaultBroker = FreeVersion.defaultBroker;
	end
	
	if FreeVersion.defaultSimulateBroker then
		g_custom_cfg.Account.defaultSimulateBroker = FreeVersion.defaultSimulateBroker;
	end
	
	if FreeVersion.isTotalUseCompanyName ~= nil then
		g_custom_cfg.system.isTotalUseCompanyName = FreeVersion.isTotalUseCompanyName;
	end
	
	if FreeVersion.btnExportAccount ~= nil then
		g_custom_cfg.Account.btnExportAccount = FreeVersion.btnExportAccount;
	end
	
	if FreeVersion.btnInportAccount ~= nil then
		g_custom_cfg.Account.btnInportAccount = FreeVersion.btnInportAccount;
	end
	
	if FreeVersion.isFreeVersion ~= nil then
		g_custom_cfg.Account.isFreeVersion = FreeVersion.isFreeVersion;
	end
	if FreeVersion.btnAddCustomAccount ~= nil then
		g_custom_cfg.Account.btnAddCustomAccount = FreeVersion.btnAddCustomAccount;
	end
end

function GetCustomCfg()
	return g_custom_cfg;
end

return g_custom_cfg;
