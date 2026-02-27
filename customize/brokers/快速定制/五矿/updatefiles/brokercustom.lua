-- by zhangyanxiang 20191109 券商快速定制配置模板
local brokerinfo = require('qsclient.system.lua_config.brokerinfo');
-- 五矿证券定制
g_custom_cfg = {};

-- 系统设置
g_custom_cfg.system = {};
g_custom_cfg.system.appName = "五矿证券智能交易版";
g_custom_cfg.system.maintitle = "五矿证券智能交易版";		--主界面左上角文字
g_custom_cfg.system.companyName = "五矿证券";	-- 主窗口属性和版本切换弹窗文字
g_custom_cfg.system.showServicePhone = false;	-- 是否显示客服电话
g_custom_cfg.system.ServicePhone = "客服电话: 95105885, (0571)56768888"; -- 客服电话
g_custom_cfg.system.switchProduct = false;	-- 是否显示版本切换
g_custom_cfg.system.switchRole = false;		-- 是否显示角色切换
g_custom_cfg.system.setHotkey = true;		-- 是否显示快捷键设置
g_custom_cfg.system.setRemind = true;          -- 是否显示消息提醒设置
g_custom_cfg.system.setExport = true;           -- 是否显示文件导出
g_custom_cfg.system.BasketAlgrithm = true;      -- 是否显示篮子算法
g_custom_cfg.system.modifyPassword = true;		-- 是否显示修改密码
g_custom_cfg.system.modifyUserInfo = false;		-- 是否显示修改信息
g_custom_cfg.system.showRiskPushMsg = true;		-- 是否显示风控提示信息
g_custom_cfg.system.showLeaveMsg = false;		-- 是否显示留言反馈菜单
g_custom_cfg.system.showSelfDefineMenu = false;	-- 是否显示功能模块设置
g_custom_cfg.system.loginMode = "default"       -- 登录模式, default 表示默认的登录方式, account 表示使用资金账户作为用户名登录
g_custom_cfg.system.showQstudioChm = false;		-- 是否显示入门教程
g_custom_cfg.system.showYHWnd = false;		    -- 是否显示远航小窗
g_custom_cfg.system.hideExpireDate = true;		-- 是否隐藏账号权限到期时间
g_custom_cfg.system.showDelistingTip = false;	-- 下单前是否显示退市提醒   目前就华西支持   多账户/单账户/条件/篮子
g_custom_cfg.system.showNewStockDialog = true;	-- 是否在每日首次登陆客户端时提醒可申购新股新债
 
-- 登陆框设置
g_custom_cfg.LoginDlg = {};
g_custom_cfg.LoginDlg.showRole = false;	-- 是否显示选择角色
g_custom_cfg.LoginDlg.showMsg = false;	-- 是否显示登录框的信息
g_custom_cfg.LoginDlg.Msg = ""; 		-- 设置登录框的显示信息
g_custom_cfg.LoginDlg.OldDownload = false;	-- 是否按旧版策略下载方式，从后台下载

-- 关于弹窗设置
g_custom_cfg.about = {};
g_custom_cfg.about.showCompany = false;		-- 是否显示公司名称
g_custom_cfg.about.showOfficalWeb = false;	-- 是否显示公司官网
g_custom_cfg.about.showCopyRight = false;	-- 是否显示版权信息
g_custom_cfg.about.CompanyName = "";		-- 设置公司名称 如 "浙江核新同花顺网络信息股份有限公司"
g_custom_cfg.about.OfficalWeb = "";			-- 设置公司官网 如 "www.10jqka.com"
g_custom_cfg.about.showVersion = true;		-- 是否显示版本号,如 "同花顺智能交易机构版(v7.2.5.286964)"
g_custom_cfg.about.VersionTitle = "五矿证券智能交易版";		-- 版本号标题, 如 "同花顺智能交易机构版"

-- 账户管理
g_custom_cfg.Account = {};
g_custom_cfg.Account.showAccountGroup = true;			-- 显示账户组
g_custom_cfg.Account.showSimulateAccount = false;		-- 显示模拟账户
g_custom_cfg.Account.defaultBroker = {"五矿证券"};				-- 默认的券商站点列表
g_custom_cfg.Account.defaultSimulateBroker = {};		-- 默认的模拟券商站点列表
g_custom_cfg.Account.hiddenBroker = {}; -- 隐藏的券商站点列表
g_custom_cfg.Account.hiddenSimulateBroker = {}; 		-- 隐藏的模拟券商站点列表
g_custom_cfg.Account.limitBroker = brokerinfo.Account.limitBroker or {};	-- 显示的券商站点列表
g_custom_cfg.Account.limitSimulateBroker= brokerinfo.Account.limitSimulateBroker or {};	  -- 显示的模拟券商站点列表
g_custom_cfg.Account.authBroker = {}; -- 需要开通权限才能登录的券商，自营默认安信，券商部署根据情况去除
g_custom_cfg.Account.btnShowApplySimulateAccount = false;-- 显示申请模拟账户按钮
g_custom_cfg.Account.btnAddAccount = true;				-- 显示新增账户按钮
g_custom_cfg.Account.btnDelCheckedAccount = true;		-- 显示删除所选按钮
g_custom_cfg.Account.btnLoginCheckedAccount = true;		-- 显示登录所选按钮
g_custom_cfg.Account.btnLogoutCheckedAccount = true;	-- 显示登出所选按钮
g_custom_cfg.Account.btnExportAccount = true;			-- 显示导出账户按钮
g_custom_cfg.Account.btnInportAccount = true;			-- 显示导入账户按钮

g_custom_cfg.Account.addStockAccount = true;			-- 显示增加股票账户
g_custom_cfg.Account.addFuturesAccount = false;			-- 显示增加期货账户
g_custom_cfg.Account.addCreditAccount = true;			-- 显示增加信用账户
g_custom_cfg.Account.addOptionAccount = false;			-- 显示增加期权账户

g_custom_cfg.Account.operateEditAccount = true;			-- 列表内 编辑操作
g_custom_cfg.Account.operateLoginAccount = true;		-- 列表内 登录操作
g_custom_cfg.Account.operateBindAccount = true;			-- 列表内 绑定操作

--多账户
g_custom_cfg.znjy = {};
g_custom_cfg.znjy.QueryMaxAmount = false;                --是否向柜台查询账户可委托数量
g_custom_cfg.znjy.CreditAccountCalcWtsl = false;			--信用账户通过接口计算委托数量     闪电下单需要在\\qsclient\\system\\systemset.cfg  设置CreditAccountCalcWtsl=true
g_custom_cfg.znjy.CreditAccountShow = true;				--信用账户是否显示
g_custom_cfg.znjy.CreditAccountModelSingle = false;		--信用账户模式是否为单账户
g_custom_cfg.znjy.PtAccountShow = true;					--普通账户是否显示
 
--新股申购
g_custom_cfg.NewStock = {};
g_custom_cfg.NewStock.brokerModel = true;			-- 是否使用券商模式（券商模式从券商取新股）
g_custom_cfg.NewStock.addSimulateAccount = true;	-- 是否使用模拟账户（五矿证券需支持模拟账户true）
g_custom_cfg.NewStock.addCreditAccount = false;	-- 是否使用信用账户（华西证券需支持信用账户true）
g_custom_cfg.NewStock.addTomorrowOrder = false;	-- 是否使用预约申购明日新股（支持预约true）


--篮子管理
g_custom_cfg.Basket = {};
g_custom_cfg.Basket.brokerModel = true;		-- 是否使用券商模式（券商模式屏蔽问财选股功能）


--篮子算法
g_custom_cfg.Multialgo = {};
g_custom_cfg.Multialgo.showCreditAccount = true;	-- 是否显示信用账户
g_custom_cfg.Multialgo.showAdjustment = true;		-- 是否显示调仓功能
g_custom_cfg.Multialgo.isshowalgo = true;			-- 是否显示篮子算法
g_custom_cfg.Multialgo.noshowalgodetail= "rechase|定时撤追单,nanjing_custom|南京定制算法";
--不显示的算法  twap|TWAP,twapplus|TWAPPLUS,iceberg|ICEBERG,vwap|VWAP,rechase|定时撤追单,nanjing_custom|南京定制算法;

--组合条件
g_custom_cfg.CombiCond = {};
g_custom_cfg.CombiCond.isshowalgo = true;	-- 是否显示算法
g_custom_cfg.CombiCond.noshowalgodetail = "rechase|定时撤追单,nanjing_custom|南京定制算法";	-- 是否显示算法

--条件算法
g_custom_cfg.Condalgo = {};
g_custom_cfg.Condalgo.showCreditAccount = true;		-- 是否显示信用账户
g_custom_cfg.Condalgo.showSettingMACD = true;		-- 是否显示设置弹窗macd
g_custom_cfg.Condalgo.showMultiOrder = true;		-- 是否显示交易区域的批量生成


--算法功能
g_custom_cfg.Algorithm = {};
g_custom_cfg.Algorithm.wideScreen = false;			-- 是否显示切换宽屏
g_custom_cfg.Algorithm.showHCAlgo = false;			-- 是否显示华创算法
g_custom_cfg.Algorithm.showAiAlgo = false;			-- 是否显示AI算法

--分级买卖功能
g_custom_cfg.MultiGrade = {};
g_custom_cfg.MultiGrade.gradeSell = true;				-- 分级卖出 华西的要买卖(华西和自营保持一致)
g_custom_cfg.MultiGrade.condPosition = true;			-- 条件持仓功能（五矿需要这个功能）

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
g_custom_cfg.BankToSecurity.addSimulateAccount = true;		-- 是否使用模拟账户（五矿证券需支持模拟账户true）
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

--投后分析
g_custom_cfg.PostMoneyAnalysis = {};
g_custom_cfg.PostMoneyAnalysis.matchUrl = 'http://backtest.10jqka.com.cn/forfunds/activity/portfolio_match/';
g_custom_cfg.PostMoneyAnalysis.showAgreement = false;

function GetCustomCfg()
	return g_custom_cfg;
end

return g_custom_cfg;
