#ifndef _ess_feature_hpp_
#define _ess_feature_hpp_


/*
@function:		初始化，初始化COM组件，内部调用CoInitializeEx函数，如果在前面已经调用功能相同或相似函数，
@               如AfxOleInit、CoInitializeEx、CoInitialize等，就不用再调用本函数
@				本函数在一个进程中调用一次就可以
@param:		    void
@return : 
		0 成功
		1 初始化失败
*/
extern "C" int initialize();

/*
@function:		卸载，内部调用 CoUninitialize 以关闭COM组件，要与initialize函数成对调用
@param:		    void
@return :		void
*/
extern "C" void uninitialize();

/*
@function:		将特征码做hash,hash后的值用于交易客户端显示
@param[in]:		hf,特征码
@param[out]:	buf,hash 值 
@param[out]:	buf_len,buf长度，不能小于25字节 
@return : 
0 成功
-1 hf为空或长度为0或非法字符串
> 0  字符串长度太短 
<0  错误,使用GetLastError取错误码(-1除外)
*/
extern "C" int hash_hf(char * hf, char * buf,int buf_len );


/*
@function:		获取本地特征码，用于特征码绑顶和校验
@param[out]:	ret,特征码
@param[in]:	    len,ret长度，不能小于65字节 
@return : 
0 成功
> 0  字符串长度太短 
<0  错误,使用GetLastError取错误码
*/
extern "C" int query_features_hash(char* ret,int len);



/*
@function:		使用windows wmi查询本地特征数据
@param[out]:	ret,特征数据
@param[in]:	    retlen,ret长度
@param[in]:     table 
@param[in]:     field
@param[in]:     where
@return : 
0 成功
> 0  字符串长度太短 
<0  错误,使用GetLastError取错误码
*/
extern "C" int query_features(char*ret,int retlen,const char*table,const char*field,const char*where);

#endif // _ess_feature_hpp_
