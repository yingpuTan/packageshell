#ifndef dbf_h
#define dbf_h

#pragma	pack(1)
struct FileFlag
{
  unsigned char  flag;           //0x03
  unsigned char  date[3];        //Record date
  unsigned long  RecordSum;     //Total record sum
  unsigned short dbfHeadSize;   //The size of *.dbf file's head
  unsigned short RecordLen;     //A single record's size
  unsigned char  Reserve[20];   //Reserved
};

struct FieldDescr
{
     char          FieName[11]; // field  name
     unsigned char FieType;     // field type  example:N;C;D etc
     unsigned long BegPos;       // The first field is 1 ,the others is BegPos + Seglen
     unsigned char FieLen;      // field length
     unsigned char DotLen;      //float dot length
     unsigned char reserve[14];
};

//数据库结构
//请求库
struct DBF_ASKOld
{
	char	f_delete;		//删除标志; 正常(0X20) 删除(0X2A)
	char	f_anstype;		//应答标志		
	char	f_reqtype;		//请求标志
   
	char	f_gdzh[11];		//股东帐户 ; C ; 11
	char	f_gdmm[6];		//股东密码 ; C ; 6
	char	f_zjzh[10];		//资金帐户 ; C ; 10
	char	f_shzh[10];		//上海帐户 ; C ; 10
	char	f_szzh[10];		//深圳帐户 ; C ; 10
	char	f_jjzh[10];		//基金帐户 ; C ; 10
	char	f_gdxm[10];		//股东姓名 ; C ; 10

	char	f_zqdm[6];		//证券代码 ; C ; 6	
	char	f_wtjg[14];		//委托价格 ; C ; 14
	char	f_wtsl[14];		//委托数量 ; C ; 14
	char	f_htbh[14];		//合同编号 ; C ; 14
	char	f_pri_exp[14];	//指数价格 ; C ; 14

	char	f_setcode;		//交易所代码 ; C ; 1
	                      // '1' 深圳   '2' 上海
	char	f_mmlb;			//买卖标志 ; C ; 1
	                        //'B' 买     'S' 卖
	char	f_cwxx[30];		//错误信息
};

struct DBF_ASKOld2
{
	char	f_delete;		//删除标志; 正常(0X20) 删除(0X2A)
	char	f_anstype;		//应答标志		
	char	f_reqtype;		//请求标志
   
	char	f_gdzh[11];		//股东帐户 ; C ; 11
	//char	f_gdmm[6];		//股东密码 ; C ; 6
	char	f_gdmm[16];		//股东密码 ; C ; 16
	char	f_zjzh[10];		//资金帐户 ; C ; 10
	char	f_shzh[10];		//上海帐户 ; C ; 10
	char	f_szzh[10];		//深圳帐户 ; C ; 10
	char	f_jjzh[10];		//基金帐户 ; C ; 10
	char	f_gdxm[10];		//股东姓名 ; C ; 10

	char	f_zqdm[6];		//证券代码 ; C ; 6	
	char	f_wtjg[14];		//委托价格 ; C ; 14
	char	f_wtsl[14];		//委托数量 ; C ; 14
	char	f_htbh[14];		//合同编号 ; C ; 14
	char	f_pri_exp[14];	//指数价格 ; C ; 14

	char	f_setcode;		//交易所代码 ; C ; 1
	                      // '1' 深圳   '2' 上海
	char	f_mmlb;			//买卖标志 ; C ; 1
	                        //'B' 买     'S' 卖
	//char	f_cwxx[30];		//错误信息
	char	f_cwxx[40];		//错误信息
};

struct DBF_ASK
{
	char	f_delete;		//删除标志; 正常(0X20) 删除(0X2A)
	char	f_anstype;		//应答标志		
	char	f_reqtype;		//请求标志
   
	//char	f_gdzh[11];		//股东帐户 ; C ; 11
	char	f_gdzh[16];		//股东帐户 ; C ; 16
	char	f_gdmm[16];		//股东密码 ; C ; 16
	//char	f_zjzh[10];		//资金帐户 ; C ; 10
	char	f_zjzh[16];		//资金帐户 ; C ; 16
	char	f_shzh[10];		//上海帐户 ; C ; 10
	char	f_szzh[10];		//深圳帐户 ; C ; 10
	char	f_jjzh[10];		//基金帐户 ; C ; 10
	char	f_gdxm[10];		//股东姓名 ; C ; 10

	char	f_zqdm[6];		//证券代码 ; C ; 6	
	char	f_wtjg[14];		//委托价格 ; C ; 14
	char	f_wtsl[14];		//委托数量 ; C ; 14
	char	f_htbh[14];		//合同编号 ; C ; 14
	char	f_pri_exp[14];	//指数价格 ; C ; 14

	char	f_setcode;		//交易所代码 ; C ; 1
	                      // '1' 深圳   '2' 上海
	char	f_mmlb;			//买卖标志 ; C ; 1
	                        //'B' 买     'S' 卖
	char	f_cwxx[40];		//错误信息 ; C ; 40
	char	f_extend[20];	//扩展数据 ; C ; 20
};

//记录请求、应答数据结构
struct DBF_ASK_TRACE : public DBF_ASK
{
	char f_sep[2];		//记录之间的分隔符
	DBF_ASK_TRACE()
	{
		memset(this, 0x20, sizeof(DBF_ASK_TRACE));
		f_sep[0] = '\r';
		f_sep[1] = '\n';
	}
};

//委托、成交、股票查询结果库
struct DBF_BACK
{
  char f_delete;    //删除标志; 正常(0X20) 删除(0X2A)
  char f_zqdm[6];    //证券代码 ; C ; 6
  char f_zqmc[8];      //证券名称 ; C ; 8
  char f_mmlb[4];     //买卖类别 ; C ; 2   买、卖
  
  char f_wtsl[14];   //委托数量 ; C ; 14 : 0     成交数量            股票余额
  char f_hzsl[14];   //回转数量 ; C ; 14 : 0                         回转数量 
  char f_wtjg[14];   //委托价格     ; C ; 14 : 0   成交价格          冻结数量
  char f_pjcjjg[14];  //平均成交价格   ; C ; 14 : 0                   平均价格
  
  char f_htbh[14];   //合同编号  ; C ; 14                           撤消数量
  char f_wttim[14];  //委托时间  ; C ; 14         成交时间
  char f_date[8];  //日期  ; C ; 8 
  char f_note[20];   //注释  ; C ; 20
                  //  委托、成交、 撤消 或 其它信息
};

//Read DBF
unsigned char LockRecord(int nHandle,long lOffset,int nLen);
unsigned char UnLockRecord(int nHandle,long lOffset);
int AppendRecord(const char* fName,char* pData);
int UpdateRecord(const char* fName, int nRecord,char* pData);
int ReadRecord(const char* fName,char** pData,char* strKey=NULL,char* strValue=NULL);
int ReadRecord(const char* fName,char* pData, int nRecord);

#pragma pack()
#endif




