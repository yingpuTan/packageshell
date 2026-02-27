//证券之星用户注册请求说明
#ifndef _STOCKSTAR_H
#define _STOCKSTAR_H

#define HEAD_TAG		"register"			//注册字符串标志
#define TOKEN			'\n'				//分割符
#define STOKEN			"\n"				//分割符

//请求
#define REG_CHECKALIAS					'C'			//验证用户别名
#define REG_REGISTER					'R'			//注册用户
//应答	
#define REG_NOUSER						'U'			//用户不存在
#define REG_CHECKSUCCESS				'S'			//验证用户别名成功
#define REG_REPEATALIAS					'A'			//别名重复，返回推荐别名
#define REG_REPEATALIAS_NO				'N'			//别名重复，无推荐别名			

/*
请求时 ClxConnectParam.m_pszID 有效
应答时 所有返回信息在 CEV_CONNECT_FAIL 事件的错误信息 CNI_ConnectFail.m_pszErrorText 中返回。
注册成功时，返回 CEV_CONNECT_SUCC 事件，无任何信息

以下为 m_pszID 中的格式：

1、验证用户别名
	"register\nC\n用户别名"
2、注册用户
	"register\nR\n用户别名\n密码\n邮政编码\nE-mail\n密码提示\n身份证\n"

以下为 m_pszErrorText 中的格式：
1、用户不存在
	"register\nU\n"
2、验证用户别名成功
	"register\nS\n"
3、别名重复，返回推荐别名
	"register\nA\n推荐别名1\n推荐别名2\n推荐别名3\n"
4、别名重复，无推荐别名
	"register\nN\n"
*/
#endif