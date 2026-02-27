/**
 * @file    hcrypt.h
 * @author  chenjw@myhexin.com
 * @date    2010-03-13
 * @brief   密码操作接口
 * @note    原代码由郭昕编写, 陈建伟修改注释格式
 *          - 1.62.2010.0313
 *                  - 加入对证书UTF8解码支持
 *          - 1.63.2010.1119
 *                  - 加入AES算法ECB模式
 *			- 2.63.2011.1122
 *					- 加入SHA256散列算法
 *					- 加入ECC椭圆曲线算法签名/验证/密钥交换支持
 *					- 加入SM3散列算法
 *					- 加入SM2椭圆曲线算法加密/解密/签名/验证/密钥交换支持
 *					- 加入操作htoken库SM1算法支持
 *			- 2.64.2012.0516
 *					- 更新相关的OID(SHA256/国密SM2相关OID)
 */


#ifndef _HCRYPT_H
#define _HCRYPT_H

#define HE_INVALG				-1201		///< 不支持的算法
#define HE_NOMEM				-1202		///< 无法分配内存
#define HE_INVTYPE				-1203		///< 不支持的ctrl操作类型
#define HE_INVBLKSIZE			-1204		///< 块加密算法块数据长度错误
#define HE_BADDECRYPT			-1205		///< 解密数据错误
#define HE_BADHASHOP			-1206		///< HASH操作错误
#define HE_INVBUFSIZ			-1207		///< 结果数据缓冲区长度太小
#define HE_BADGENRSAKEYPAIR		-1208		///< 产生RSA密钥对错误
#define HE_INVRSAKEY			-1209		///< RSA密钥对错误
#define HE_BADRSAKEYOP			-1210		///< RSA密钥操作错误
#define HE_INVRSASIG			-1211		///< RSA签名错误
#define HE_BADRSACRYPT			-1212		///< RSA加密操作错误
#define HE_BADRANDOP			-1213		///< 随机数操作错误
#define HE_BADDHOP				-1214		///< DH操作错误
#define HE_BADGENDHPARAMS		-1215		///< 产生DH参数错误
#define HE_BADGENDHKEYPAIR		-1216		///< 产生DH密钥对错误
#define HE_BADGENDHKEY			-1217		///< 产生DH共享密钥错误
#define HE_INVDHPARAMS			-1218		///< DH参数错误
#define HE_BADLOADLIB			-1220       ///< 载入动态库失败
#define HE_BADLOADFUNC			-1221       ///< 载入函数失败
#define HE_BADECCKEYOP			-1230		///< ECC密钥操作错误
#define HE_BADGENECCKEYPAIR		-1231		///< 产生ECC密钥对错误
#define HE_INVECCKEY			-1232		///< ECC密钥对错误
#define HE_INVECCSIG			-1233		///< ECC签名错误
#define HE_BADECCCRYPT			-1234		///< ECC加密操作错误
#define HE_NOSUPPORTCURVE		-1235		///< 不支持的椭圆曲线图
#define HE_ERROR				-1299       ///< 加密库错误码最小值

#define HALG_NULL 				0
#define HALG_MD2 				0x1001
#define HALG_MD4 				0x1002
#define HALG_MD5 				0x1003
#define HALG_SHA0 				0x1004
#define HALG_SHA1 				0x1005
#define HALG_RIPEMD160			0x1006
#define HALG_MDC2				0x1007
#define HALG_SM3				0x1008		///< sm3杂湊算法
#define HALG_SHA256				0x1009
//#define HALG_SM4_ECB            0x100a//目前仅支持ECB CBC两种模式 add by liguojie 2014.7
//#define HALG_SM4_CBC            0x100b
#define HALG_SM4_ECB            0x2101//目前仅支持ECB CBC两种模式 add by liguojie 2014.7
#define HALG_SM4_CBC            0x2102

#define HALG_BLOWFISH_CBC		0x2000
#define HALG_BLOWFISH_ECB		0x2001  // ADD by zhangzhijia 2012-10-08，
#define HALG_AES_128_CBC		0x2010
#define HALG_AES_192_CBC		0x2011
#define HALG_AES_256_CBC		0x2012
#define HALG_AES_128_ECB		0x2013
#define HALG_AES_192_ECB		0x2014
#define HALG_AES_256_ECB		0x2015

#define HALG_AES_128_CFB		0x2016  // ADD by zhangzhijia 2014-02-19, CFB分组长度为128位，此系列中的128 192 256指对应的密钥长度为16 24 32字节
#define HALG_AES_192_CFB		0x2017  
#define HALG_AES_256_CFB		0x2018  

#define HALG_CAST_CBC			0x2020
#define HALG_DES_CBC			0x2030
#define HALG_DES_ECB			0x2031
#define HALG_DES_EDE_CBC		0x2040
#define HALG_DES_EDE_ECB		0x2041
#define HALG_DES_EDE3_CBC		0x2050
#define HALG_DES_EDE3_ECB		0x2051
#define HALG_IDEA_CBC			0x2060
#define HALG_RC2_128_CBC		0x2070
#define HALG_RC2_64_CBC			0x2071
#define HALG_RC2_40_CBC			0x2072
#define HALG_RC4_128			0x2080
#define HALG_RC4_40				0x2081
#define HALG_RC5_CBC			0x2090
#define HALG_SM1_CBC		    0x2100

#define HALG_RSA				0x3000
#define HALG_DH					0x3010
#define HALG_ECC				0x3020		///< 椭圆曲线加密算法
#define HALG_SM2				0x3030		///< 椭圆曲线加密算法[sm2]



#define HASH_MAX_MD_SIZE		32			///< 最大HASH值长度

#define HASH_GET_ALG			0           ///< 获取HASH值算法
#define HASH_GET_MD_SIZE		1           ///< 获取HASH值长度
#define HASH_GET_BLOCK_SIZE		2

#define CONV_MAX_IV_SIZE		16			///< 最大初始化向量长度
#define CONV_MAX_BLOCK_SIZE		32			///< 最大块长度

#define CONV_RC2_KEY_BITS_40	40
#define CONV_RC2_KEY_BITS_64	64
#define CONV_RC2_KEY_BITS_128	128

#define CONV_RC5_8_ROUNDS		8
#define CONV_RC5_12_ROUNDS		12
#define CONV_RC5_16_ROUNDS		16

#define CONV_GET_ALG			0
#define CONV_GET_BLOCK_SIZE		1
#define CONV_GET_IV_SIZE		2
#define CONV_GET_KEY_LEN		3
#define CONV_SET_KEY_LEN		4
#define CONV_SET_PADDING		5
#define CONV_GET_RC2_KEY_BITS	6
#define CONV_SET_RC2_KEY_BITS	7
#define CONV_GET_RC5_ROUNDS		6
#define CONV_SET_RC5_ROUNDS		7

#define PKC_GET_ALG				0		///< 获取算法 
#define PKC_GET_PUBLICKEY		1		///< 获取公钥(PKCS#1编码格式)
#define PKC_GET_PRIVATEKEY		2		///< 获取私钥(PKCS#1编码格式)
#define PKC_GET_PRIVATEKEYINFO	3		///< 获取私钥(PKCS#8编码格式)
#define PKC_GET_EPRIVATEKEYINFO	4		///< 获取加密私钥信息(PKCS#8编码格式)
#define PKC_SET_PUBLICKEY		5		///< 设置公钥(PKCS#1编码格式)
#define PKC_SET_PRIVATEKEY		6		///< 设置私钥(PKCS#1编码格式)
#define PKC_SET_PRIVATEKEYINFO	7		///< 设置私钥(PKCS#8编码格式)
#define PKC_SET_EPRIVATEKEYINFO	8		///< 设置加密私钥信息(PKCS#8编码格式)
#define PKC_GET_KEYSIZE			9		///< 获取密钥对大小
#define PKC_GEN_KEYPAIR			10		///< 生成密钥对
#define PKC_GET_PUBLICKEY_DATA	11		///< 获取公钥(自定义格式)
#define PKC_SET_PUBLICKEY_DATA	12		///< 设置公钥(自定义格式)
#define PKC_SET_DHPARAMS		13		///< 设置DH算法参数(PKCS#1编码格式)
#define PKC_GET_DHPARAMS		14		///< 获取DH算法参数(PKCS#1编码格式)
#define PKC_GEN_DHPARAMS		15		///< 生成DH算法参数
#define PKC_GEN_DHKEY			16		///< 生成DH算法密钥
#define PKC_SET_DHPARAMS_DATA	17		///< 设置DH算法参数(自定义格式)
#define PKC_GET_DHPARAMS_DATA	18		///< 获取DH算法参数(自定义格式)
#define PKC_SET_PUBLICKEYINFO	19		///< 设置DH算法参数(PKCS#8编码格式)
#define PKC_SET_PRIVATEKEY_DATA	20		///< 设置私钥(自定义格式)
#define PKC_GET_PRIVATEKEY_DATA 21		///< 获取私钥(自定义格式)
#define PKC_SET_ECC_GROUP		22		///< 通过椭圆曲线名称创建椭圆曲线并设置ECC
#define PKC_GET_ECC_GROUP		23		///< 获取椭圆曲线名称
#define PKC_SET_ECC_GROUP_DATA_PF	24	///< 生成素域椭圆(自定义格式)
#define PKC_SET_ECC_GROUP_DATA_P2M  25	///< 生成二元扩展域椭圆(自定义格式)
#define PKC_GET_ECCPARAMS		26      ///< 获取椭圆的参数p, a, b
#define PKC_GET_PUBLICKEYINFO	27	    ///< 获取公钥(PKCS#8编码格式)
#define PKC_ECC_ECDHKEY			28	    ///< ECC进行密钥交换
#define PKC_GEN_SM2_ZA			29	    ///< 生成SM2签名验证时用户标识
#define PKC_SM2_EXCHANGEKEY		30	    ///< SM2进行密钥交换
#define PKC_GET_PRIVATEKEYINFO_HT	31	///< 获取海泰格式私钥
#define PKC_GEN_DHPARAMS_RFC5114	32	///< 生成openssl自带的DH RFC5114算法参数
#define PKC_SET_DHPARAMS_RFC5114_DATA	33 ///< 设置DH RFC5114算法参数(自定义格式)
#define PKC_GET_DHPARAMS_RFC5114_DATA	34 ///< 获取DH RFC5114算法参数(自定义格式)

#define PKC_RSA_PKCS1_PADDING	0
#define PKC_RSA_NO_PADDING		1

#define PKC_RSA_PUBLICKEY_CRYPT		16	///< RSA公钥加密

///常见椭圆曲线名称, 值与obj_mac.h对应。
#define NID_X9_62_prime256_nist	415		///< 美国标准Pf256
//#define NID_X9_62_c2pnb257  	901		///< SM2测试P2m257
//#define NID_X9_62_prime256  	902		///< SM2测试Pf256
#define NID_X9_62_prime256_gb	903		///< 国家推荐椭圆曲线

typedef struct HASHContext		HASHContext;		///< HASH算法结构体
typedef struct HMACContext		HMACContext;
typedef struct CONVContext		CONVContext;		///< 对称加密结构体
typedef struct PKCContext		PKCContext;			///< 非对称加密结构体


#ifdef __cplusplus
extern "C" {
#endif

#ifdef BUILDHAPIDLL
#define HAPI __declspec(dllexport)
#elif defined(USEHAPIDLL)
#define HAPI __declspec(dllimport)
#else
#define HAPI
#endif


/** 创建HASH上下文
 * @param [in] hashalg HASH算法
 * @param [out] ctx HASH上下文
 * @return 成功返回0
 */
HAPI int hashCreate(int hashalg, HASHContext **ctx);

/** 释放HASH上下文
 * @param [in] ctx HASH上下文
 */
HAPI void hashDestroy(HASHContext *ctx);

/** 复制HASH上下文状态
 * @param [in] dst 目的HASH上下文
 * @param [in] src 源HASH上下文
 * @return 成功返回0
 */
HAPI int hashCopy(HASHContext *dst, HASHContext *src);

/** 初始化HASH上下文
 * @param [in] ctx HASH上下文
 * @return 成功返回0
 */
HAPI int hashInit(HASHContext *ctx);

/** HASH数据
 * @param [in] ctx HASH上下文
 * @param [in] data 输入数据
 * @param [in] datal 数据长度
 * @return 成功返回0
 */
HAPI int hashUpdate(HASHContext *ctx, const void *data, int datal);

/** 取得HASH结果
 * @param [in] ctx HASH上下文
 * @param [out] md 存放结果数据缓冲区,长度应为HASH_MAX_MD_SIZE
 * @param [out] mdl 如果非空存放结果长度
 * @return 成功返回0
 */
HAPI int hashFinal(HASHContext *ctx, unsigned char *md, int *mdl);

/** 计算数据的HASH值,是hashInit、hashUpdate、hashFinal函数的组合
 * @param [in] ctx HASH上下文
 * @param [in] data 输入数据
 * @param [in] datal 数据长度
 * @param [out] md 存放结果数据缓冲区,长度应为HASH_MAX_MD_SIZE
 * @param [out] mdl 如果非空存放结果长度
 * @return 成功返回0
 */
HAPI int hashData(HASHContext *ctx, const void *data, int datal, unsigned char *md, int *mdl);

/** 计算数据的HASH值,是hashCreate、hashInit、hashUpdate、hashFinal、hashDestroy函数的组合
 * @param [in] hashalg HASH算法
 * @param [in] data 输入数据
 * @param [in] datal 数据长度
 * @param [out] md 存放结果数据缓冲区,长度应为HASH_MAX_MD_SIZE
 * @param [out] mdl 如果非空存放结果长度
 * @return 成功返回0
 */
HAPI int hashAlgData(int hashalg, const void *data, int datal, unsigned char *md, int *mdl);

/** 
 * @param [in] ctx HASH上下文
 * @param [in] type 操作类型
 * @return 成功返回0
 * @note
 *      - HASH_GET_ALG
 *          - arg=0,ptr为int指针存放上下文算法,ptr1=NULL,ptr2=NULL
 *      - HASH_GET_MD_SIZE
 *          - arg=0,ptr为int指针存放hash结果长度,ptr1=NULL,ptr2=NULL
 *      - HASH_GET_BLOCK_SIZE
 *          - arg=0,ptr为int指针存放数据块长度,ptr1=NULL,ptr2=NULL
 */
HAPI int hashCtrl(HASHContext *ctx, int type, int arg, void *ptr, void *ptr1, void *ptr2);

/** HASH算法控制
 * @param [in] hashalg HASH算法
 * @param [in] type 操作类型
 * @return 成功返回0
 * @note    (其他参数与hashCtrl相同)
 *      - HASH_GET_ALG
 *          - arg=0,ptr为int指针存放上下文算法,ptr1=NULL,ptr2=NULL
 *      - HASH_GET_MD_SIZE
 *          - arg=0,ptr为int指针存放hash结果长度,ptr1=NULL,ptr2=NULL
 *      - HASH_GET_BLOCK_SIZE
 *          - arg=0,ptr为int指针存放数据块长度,ptr1=NULL,ptr2=NULL
 */
HAPI int hashAlgCtrl(int hashalg, int type, int arg, void *ptr, void *ptr1, void *ptr2);



/** 创建HMAC上下文
 * @param [in] hashalg HASH算法
 * @param [out] ctx HMAC上下文
 * @return 成功返回0
 */
HAPI int hmacCreate(int hashalg, HMACContext **ctx);

/** 释放HMAC上下文
 * @param [in] ctx HMAC上下文
 */
HAPI void hmacDestroy(HMACContext *ctx);

/** 初始化HMAC上下文
 * @param [in] ctx HMAC上下文
 * @param [in] key key为空表示使用上次设置的key
 * @param [in] keyl key长度
 * @return 成功返回0
 */
HAPI int hmacInit(HMACContext *ctx, const void *key, int keyl);

/** HMAC数据
 * @param [in] ctx HMAC上下文
 * @param [in] data 输入数据
 * @param [in] datal 数据长度
 * @return 成功返回0
 */
HAPI int hmacUpdate(HMACContext *ctx, const void *data, int datal);

/** 取得HMAC结果
 * @param [in] ctx HMAC上下文
 * @param [out] md 存放结果数据缓冲区,长度应为HASH_MAX_MD_SIZE
 * @param [out] mdl 如果非空存放结果长度
 * @return 成功返回0
 */
HAPI int hmacFinal(HMACContext *ctx, unsigned char *md, int *mdl);

/** 计算数据的HMAC值,是hmacInit、hmacUpdate、hmacFinal函数的组合
 * @param [in] ctx HMAC上下文
 * @param [in] key key为空表示使用上次设置的key
 * @param [in] keyl key长度
 * @param [in] data 输入数据
 * @param [in] datal 数据长度
 * @param [out] md 存放结果数据缓冲区,长度应为HASH_MAX_MD_SIZE
 * @param [out] mdl 如果非空存放结果长度
 * @return 成功返回0
 */
HAPI int hmacData(HMACContext *ctx, const void *key, int keyl, const void *data, int datal, unsigned char *md, int *mdl);

/** 计算数据的HMAC值,是hmacCreate、hmacInit、hmacUpdate、hmacFinal、hmacDestroy函数的组合
 * @param [in] hashalg HASH算法
 * @param [in] key key为空表示使用上次设置的key
 * @param [in] keyl key长度
 * @param [in] data 输入数据
 * @param [in] datal 数据长度
 * @param [out] md 存放结果数据缓冲区,长度应为HASH_MAX_MD_SIZE
 * @param [out] mdl 如果非空存放结果长度
 * @return 成功返回0
 */
HAPI int hmacAlgData(int hashalg, const void *key, int keyl, const void *data, int datal, unsigned char *md, int *mdl);



/** 创建加密上下文
 * @param [in] convalg 加密算法
 * @param [out] ctx 加密上下文
 * @return 成功返回0
 */
HAPI int convCreate(int convalg, CONVContext **ctx);

/** 释放加密上下文
 * @param [in] ctx 加密上下文
 */
HAPI void convDestroy(CONVContext *ctx);

/** 初始化加密上下文
 * @param [in] ctx 加密上下文
 * @param [in] key key为空表示使用上次设置的key
 * @param [in] iv iv为空表示使用上次设置的key,如果算法非CBC模式,可以传入空
 * @param [in] enc 非0表示加密,否则为解密
 * @return 成功返回0
 */
HAPI int convInit(CONVContext *ctx, const unsigned char *key, const unsigned char *iv, int enc);

/** 加解密数据
 * @param [in] ctx 加密上下文
 * @param [in] in 输入数据
 * @param [in] inl 数据长度
 * @param [out] out 空间应大于输入数据长度+初始化向量长度
 * @param [out] outl 结果数据长度
 * @return 成功返回0
 */
HAPI int convUpdate(CONVContext *ctx, const unsigned char *in, int inl, unsigned char *out, int *outl);

/** 加解密数据结束
 * @param [in] ctx 加密上下文
 * @param [out] out 结果数据,空间应大于初始化向量长度
 * @param [out] outl 结果数据长度
 * @return 成功返回0
 */
HAPI int convFinal(CONVContext *ctx, unsigned char *out, int *outl);

/** 加解密数据,是convInit、convUpdate、convFinal函数的组合
 * @param [in] ctx 加密上下文
 * @param [in] key key为空表示使用上次设置的key
 * @param [in] iv iv为空表示使用上次设置的key,如果算法非CBC模式,可以传入空
 * @param [in] enc 非0表示加密,否则为解密
 * @param [in] in 输入数据
 * @param [in] inl 数据长度
 * @param [out] out 结果数据,空间应大于输入数据长度+初始化向量长度
 * @param [out] outl 结果数据长度
 * @return 成功返回0
 */
HAPI int convData(CONVContext *ctx, const unsigned char *key, const unsigned char *iv, int enc, const unsigned char *in, int inl, unsigned char *out, int *outl);

/** 加密上下文控制
 * @param [in] ctx 加密上下文
 * @param [in] type 操作类型
 * @return 成功返回0
 * @note
 *      - CONV_GET_ALG
 *          - arg=0,ptr为int指针存放上下文算法,ptr1=NULL,ptr2=NULL
 *      - CONV_GET_BLOCK_SIZE
 *          - arg=0,ptr为int指针存放数据块长度,ptr1=NULL,ptr2=NULL
 *      - CONV_GET_IV_SIZE
 *          - arg=0,ptr为int指针存放初始化向量长度,ptr1=NULL,ptr2=NULL
 *      - CONV_GET_KEY_LEN
 *          - arg=0,ptr为int指针存放密钥长度,ptr1=NULL,ptr2=NULL
 *      - CONV_SET_KEY_LEN
 *          - arg设为密钥长度,ptr=NULL,ptr1=NULL,ptr2=NULL
 *      - CONV_SET_PADDING
 *          - arg非0表示使用PKCS5 PAD,否则表示不使用,ptr=NULL,ptr1=NULL,ptr2=NULL
 *      - CONV_GET_RC2_KEY_BITS
 *          - arg=0,ptr为int指针存放RC2 KEY BITS,ptr1=NULL,ptr2=NULL
 *      - CONV_SET_RC2_KEY_BITS
 *          - arg设为RC2 KEY BITS(CONV_RC2_KEY_BITS_40、CONV_RC2_KEY_BITS_64、CONV_RC2_KEY_BITS_128),ptr=NULL,ptr1=NULL,ptr2=NULL
 *      - CONV_GET_RC5_ROUNDS
 *          - arg=0,ptr为int指针存放RC5 ROUNDS,ptr1=NULL,ptr2=NULL
 *      - CONV_SET_RC5_ROUNDS
 *          - arg设为RC5 ROUNDS(CONV_RC5_8_ROUNDS、CONV_RC5_12_ROUNDS、CONV_RC5_16_ROUNDS),ptr=NULL,ptr1=NULL,ptr2=NULL
 */
HAPI int convCtrl(CONVContext *ctx, int type, int arg, void *ptr, void *ptr1, void *ptr2);

/** 算法控制
 * @param [in] convalg 加密算法
 * @return 成功返回0
 * @note (其他参数与convCtrl相同)
 *      - CONV_GET_ALG
 *          - arg=0,ptr为int指针存放上下文算法,ptr1=NULL,ptr2=NULL
 *      - CONV_GET_BLOCK_SIZE
 *          - arg=0,ptr为int指针存放数据块长度,ptr1=NULL,ptr2=NULL
 *      - CONV_GET_IV_SIZE
 *          - arg=0,ptr为int指针存放初始化向量长度,ptr1=NULL,ptr2=NULL
 *      - CONV_GET_KEY_LEN
 *          - arg=0,ptr为int指针存放密钥长度,ptr1=NULL,ptr2=NULL
 *      - CONV_SET_KEY_LEN
 *          - arg设为密钥长度,ptr=NULL,ptr1=NULL,ptr2=NULL
 *      - CONV_SET_PADDING
 *          - arg非0表示使用PKCS5 PAD,否则表示不使用,ptr=NULL,ptr1=NULL,ptr2=NULL
 *      - CONV_GET_RC2_KEY_BITS
 *          - arg=0,ptr为int指针存放RC2 KEY BITS,ptr1=NULL,ptr2=NULL
 *      - CONV_SET_RC2_KEY_BITS
 *          - arg设为RC2 KEY BITS(CONV_RC2_KEY_BITS_40、CONV_RC2_KEY_BITS_64、CONV_RC2_KEY_BITS_128),ptr=NULL,ptr1=NULL,ptr2=NULL
 *      - CONV_GET_RC5_ROUNDS
 *          - arg=0,ptr为int指针存放RC5 ROUNDS,ptr1=NULL,ptr2=NULL
 *      - CONV_SET_RC5_ROUNDS
 *          - arg设为RC5 ROUNDS(CONV_RC5_8_ROUNDS、CONV_RC5_12_ROUNDS、CONV_RC5_16_ROUNDS),ptr=NULL,ptr1=NULL,ptr2=NULL
 */
HAPI int convAlgCtrl(int convalg, int type, int arg, void *ptr, void *ptr1, void *ptr2);

/** 计算密钥
 * @param [in] hashalg HASH算法
 * @param [in] data 输入数据
 * @param [in] datal 数据长度
 * @param [in] salt SALT数据
 * @param [in] saltl SALT数据长度
 * @param [in] count 循环次数
 * @param [out] key 结果密钥
 * @param [in] keyl 密钥长度
 * @return 成功返回0
 */
HAPI int convBytesToKey(int hashalg, const unsigned char *data, int datal, const unsigned char *salt, int saltl, int count, unsigned char *key, int keyl);

/** 创建PKC上下文
 * @param [in] pkcalg 公钥算法
 * @param [out] ctx PKC上下文
 * @return 成功返回0
 */
HAPI int pkcCreate(int pkcalg, PKCContext **ctx);

/** 释放PKC上下文
 * @param [in] ctx PKC上下文
 * @return 成功返回0
 */
HAPI void pkcDestroy(PKCContext *ctx);

/** 加密数据
 * @param [in] ctx PKC上下文
 * @param [in] in 输入数据
 * @param [in] inl 数据长度
 * @param [out] out 结果数据,空间应为模长度
 * @param [out] outl 结果数据长度
 * @param [in] mode RSA PAD模式(PKC_RSA_PKCS1_PADDING、PKC_RSA_NO_PADDING)
 *					ECC SM2 hash算法模式(如HALG_SHA1, HALG_SM3)	
 * @return 成功返回0
 */
HAPI int pkcEncrypt(PKCContext *ctx, const unsigned char *in, int inl, unsigned char *out, int *outl, int mode);

/** 解密数据
 * @param [in] ctx PKC上下文
 * @param [in] in 输入数据
 * @param [in] inl 数据长度
 * @param [out] out 结果数据,空间应为模长度
 * @param [out] outl 结果数据长度
 * @param [in] mode RSA PAD模式(PKC_RSA_PKCS1_PADDING、PKC_RSA_NO_PADDING)
 *					ECC SM2 hash算法模式(如HALG_SHA1, HALG_SM3)	
 * @return 成功返回0
 */
HAPI int pkcDecrypt(PKCContext *ctx, const unsigned char *in, int inl, unsigned char *out, int *outl, int mode);

/** 签名数据
 * @param [in] ctx PKC上下文
 * @param [in] hashalg HASH算法
 * @param [in] md HASH数据
 * @param [in] mdl HASH数据长度
 * @param [out] sig 签名数据,空间应为模长度
 * @param [out] sigl 签名数据长度
 * @return 成功返回0
 */
HAPI int pkcSign(PKCContext *ctx, int hashalg, const unsigned char *md, int mdl, unsigned char *sig, int *sigl);

/** 签名数据
 * @param [in] ctx PKC上下文
 * @param [in] hashalg HASH算法
 * @param [in] pszData 签名数据
 * @param [in] nDatal 签名数据长度
 * @param [out] sig 签名数据,空间应为模长度
 * @param [out] sigl 签名数据长度
 * @return 成功返回0
 */
HAPI int pkcSignEx(PKCContext *ctx, int hashalg, const unsigned char *pszData, int nDatal, unsigned char *sig, int *sigl);

/** 验证数据
 * @param [in] ctx PKC上下文
 * @param [in] hashalg HASH算法
 * @param [in] md HASH数据
 * @param [in] mdl HASH数据长度
 * @param [out] sig 签名数据,空间应为模长度
 * @param [in] sigl 签名数据长度
 * @return 成功返回0
 */
HAPI int pkcVerify(PKCContext *ctx, int hashalg, const unsigned char *md, int mdl, unsigned char *sig, int sigl);

/** 验证数据
 * @param [in] ctx PKC上下文
 * @param [in] hashalg HASH算法
 * @param [in] pszData 签名数据
 * @param [in] nDatal 签名数据长度
 * @param [out] sig 签名数据,空间应为模长度
 * @param [in] sigl 签名数据长度
 * @return 成功返回0
 */
HAPI int pkcVerifyEx(PKCContext *ctx, int hashalg, const unsigned char *pszData, int nDatal, unsigned char *sig, int sigl);

/** PKC上下文控制
 * @param [in] ctx PKC上下文
 * @param [in] type 操作类型
 * @return 成功返回0
 * @note
 *      - 通用操作
 *          - PKC_GET_ALG               取得上下文算法(ECC, RSA 或 DH)
 *              - arg=0,ptr为int指针存放上下文算法,ptr1=NULL,ptr2=NULL
 *      - RSA算法
 *          - PKC_GET_PUBLICKEY         取得公钥数据(PKCS#1编码格式)
 *              - arg=0,ptr为char指针存放数据,ptr1为int指针存放数据长度,ptr2=NULL
 *          - PKC_GET_PUBLICKEYINFO     取得公钥数据(PKCS#8编码格式)
 *              - arg=0,ptr为char指针存放数据,ptr1为int指针存放数据长度,ptr2=NULL
 *          - PKC_GET_PUBLICKEY_DATA    取得公钥数据(自定义格式)
 *              - arg=0,ptr为char指针存放数据,ptr1为int指针存放数据长度,ptr2=NULL
 *          - PKC_GET_PRIVATEKEY        取得私钥数据(PKCS#1编码格式)
 *              - arg=0,ptr为char指针存放数据,ptr1为int指针存放数据长度,ptr2=NULL
 *          - PKC_GET_PRIVATEKEYINFO	取得私钥信息(PKCS#8编码格式)
 *              - arg=0,ptr为char指针存放数据,ptr1为int指针存放数据长度,ptr2=NULL
 *          - PKC_GET_EPRIVATEKEYINFO	取得加密私钥信息(PKCS#8编码格式)
 *              - arg=0,ptr为char指针存放数据,ptr1为int指针存放数据长度,ptr2存放加密密钥
 *          - PKC_GET_PRIVATEKEY_DATA	取得私钥数据(自定义格式)
 *              - arg=0,ptr为char指针存放数据,ptr1为int指针存放数据长度,ptr2=NULL
 *          - PKC_GET_KEYSIZE			取得密钥模长度
 *              - arg=0,ptr为int指针存放密钥模长度,ptr1=NULL,ptr2=NULL
 *          - PKC_GEN_KEYPAIR			产生密钥对
 *              - arg设为密钥位数,ptr=NULL,ptr1=NULL,ptr2=NULL
 *          - PKC_SET_PUBLICKEY		    设置公钥数据(PKCS#1编码格式)
 *              - arg为数据长度,ptr为char指针指向数据,ptr1=NULL,ptr2=NULL
 *          - PKC_SET_PUBLICKEYINFO	    设置公钥信息(RFC2049编码格式)
 *              - arg为数据长度,ptr为char指针指向数据,ptr1=NULL,ptr2=NULL
 *          - PKC_SET_PUBLICKEY_DATA	设置公钥数据(自定义格式)
 *              - arg为数据长度,ptr为char指针指向数据,ptr1=NULL,ptr2=NULL
 *          - PKC_SET_PRIVATEKEY		设置私钥数据(PKCS#1编码格式)
 *              - arg为数据长度,ptr为char指针指向数据,ptr1=NULL,ptr2=NULL
 *          - PKC_SET_PRIVATEKEYINFO	设置私钥信息(PKCS#8编码格式)
 *              - arg为数据长度,ptr为char指针指向数据,ptr1=NULL,ptr2=NULL
 *          - PKC_SET_EPRIVATEKEYINFO	设置加密私钥信息(PKCS#8编码格式)
 *              - arg为数据长度,ptr为char指针指向数据,ptr1=NULL,ptr2存放加密密钥
 *          - PKC_SET_PRIVATEKEY_DATA	设置私钥数据(自定义格式)
 *              - arg为数据长度,ptr为char指针指向数据,ptr1=NULL,ptr2=NULL
 *          - 在取得公钥和私钥时,如果ptr==NULL,*ptr1中存放需要的缓冲区大小
 *          - 自定义的公钥格式为
 *              - 2字节表示modulus长,
 *              - 2字节表示publicExponent长,
 *              - 其后为modulus数据和publicExponent数据,
 *              - 2字节表示长度格式,ab=(a << 8) | b
 *          - 自定义的私钥格式为
 *              - 2字节表示modulus长,
 *              - 2字节表示publicExponent长,
 *              - 2字节表示privateExponent长,
 *              - 2字节表示prime1长,
 *              - 2字节表示prime2长,
 *              - 2字节表示exponent1长,
 *              - 2字节表示exponent2长,
 *              - 2字节表示coefficient长,
 *              - 其后为modulus、publicExponent、privateExponent、prime1、prime2、exponent1、exponent2、coefficient数据
 *              - 2字节表示长度格式,ab=(a << 8) | b
 *          - 在取得和设置加密私钥时,ptr2存放加密密钥的格式是4个字节整数表示密钥长度,其后为密钥
 *      - DH算法
 *          - PKC_GEN_DHPARAMS		    产生DH参数
 *              - arg设为prime位数,ptr=NULL,ptr1=NULL,ptr2=NULL
 *			- PKC_GEN_DHPARAMS_RFC5114	产生openssl自带的DH RFC5114参数
 *				- arg设为prime位数,ptr=NULL,ptr1=NULL,ptr2=NULL
 *				- arg=160时,DH_get_1024_160();
 *				- arg=224时,DH_get_1024_224();
 *				- arg=224时,DH_get_1024_256();
 *			- PKC_SET_DHPARAMS_RFC5114_DATA	设置DH RFC5114算法参数(自定义格式)
 *			- PKC_GET_DHPARAMS_RFC5114_DATA	获取DH RFC5114算法参数(自定义格式)
 *				- 自定义的DH RFC5114参数格式为2字节表示p长,2字节表示g长,2字节表示q长,其后为p g和q数据,2字节表示长度格式,ab=(a << 8) | b
 *          - PKC_GET_DHPARAMS		    取得DH参数(DER编码格式)
 *              - arg=0,ptr为char指针存放数据,ptr1为int指针存放数据长度,ptr2=NULL
 *          - PKC_SET_DHPARAMS		    设置DH参数(DER编码格式)
 *              - arg为数据长度,ptr为char指针指向数据,ptr1=NULL,ptr2=NULL
 *          - PKC_GET_DHPARAMS_DATA	    取得DH参数(自定义格式)
 *              - arg=0,ptr为char指针存放数据,ptr1为int指针存放数据长度,ptr2=NULL
 *          - PKC_SET_DHPARAMS_DATA	    设置DH参数(自定义格式)
 *              - arg为数据长度,ptr为char指针指向数据,ptr1=NULL,ptr2=NULL
 *          - PKC_GET_KEYSIZE			取得prime长度
 *              - arg=0,ptr为int指针存放prime长度,ptr1=NULL,ptr2=NULL
 *          - PKC_GEN_KEYPAIR			产生密钥对
 *              - arg=0,ptr=NULL,ptr1=NULL,ptr2=NULL
 *          - PKC_GET_PUBLICKEY		    取得公钥数据
 *              - arg=0,ptr为char指针存放数据,ptr1为int指针存放数据长度,ptr2=NULL
 *          - PKC_SET_PUBLICKEY		    设置公钥数据
 *              - arg为数据长度,ptr为char指针指向数据,ptr1=NULL,ptr2=NULL
 *          - PKC_GET_PRIVATEKEY		取得私钥数据
 *              - arg=0,ptr为char指针存放数据,ptr1为int指针存放数据长度,ptr2=NULL
 *          - PKC_SET_PRIVATEKEY		设置私钥数据
 *              - arg为数据长度,ptr为char指针指向数据,ptr1=NULL,ptr2=NULL
 *          - PKC_GEN_DHKEY			    产生共享密钥
 *              - arg为对方公钥长度,ptr为char指针存放对方公钥,ptr1存放共享密钥(长度为prime长度),ptr2为int指针存放共享密钥长度
 *			- 在取得参数、公钥和私钥时,如果ptr==NULL,*ptr1中存放需要的缓冲区大小
 *          - 自定义的DH参数格式为2字节表示prime长,2字节表示base长,其后为prime数据和base数据,2字节表示长度格式,ab=(a << 8) | b
 *      - ECC和SM2算法通用操作
 *			- PKC_GET_PUBLICKEY         取得公钥数据(z||x||y, z = '压缩类型如\x04')
 *              - arg=0,ptr为char指针存放数据,ptr1为int指针存放数据长度,ptr2=NULL
 *          - PKC_GET_PUBLICKEYINFO     取得公钥数据(PKCS#8编码格式)
 *              - arg=0,ptr为char指针存放数据,ptr1为int指针存放数据长度,ptr2=NULL
 *          - PKC_GET_PRIVATEKEYINFO	取得私钥信息(PKCS#8编码格式)
 *              - arg=0,ptr为char指针存放数据,ptr1为int指针存放数据长度,ptr2=NULL
 *          - PKC_GET_EPRIVATEKEYINFO	取得加密私钥信息(PKCS#8编码格式)
 *              - arg=0,ptr为char指针存放数据,ptr1为int指针存放数据长度,ptr2存放加密密钥
 *          - PKC_GEN_KEYPAIR			产生密钥对(生成密钥前需要设置相关的椭圆曲线参数)
 *              - arg=0,ptr=NULL,ptr1=NULL,ptr2=NULL
 *          - PKC_SET_PUBLICKEY		    设置公钥数据(z||x||y, z = '压缩类型如\x04')
 *              - arg为数据长度,ptr为char指针指向数据,ptr1=NULL,ptr2=NULL
 *          - PKC_SET_PUBLICKEYINFO	    设置公钥信息(RFC2049编码格式)(同时设置椭圆曲线)
 *              - arg为数据长度,ptr为char指针指向数据,ptr1=NULL,ptr2=NULL
 *          - PKC_SET_PRIVATEKEYINFO	设置私钥信息(PKCS#8编码格式)(同时设置椭圆曲线)
 *              - arg为数据长度,ptr为char指针指向数据,ptr1=NULL,ptr2=NULL
 *          - PKC_SET_EPRIVATEKEYINFO	设置加密私钥信息(PKCS#8编码格式)(同时设置椭圆曲线)
 *              - arg为数据长度,ptr为char指针指向数据,ptr1=NULL,ptr2存放加密密钥
 *          - PKC_GET_PUBLICKEY_DATA    取得公钥数据(自定义格式)
 *              - arg=0,ptr为char指针存放数据,ptr1为int指针存放数据长度,ptr2=NULL
 *          - PKC_GET_PRIVATEKEY_DATA	取得私钥数据(自定义格式)
 *              - arg=0,ptr为char指针存放数据,ptr1为int指针存放数据长度,ptr2=NULL
 *          - PKC_SET_PUBLICKEY_DATA	设置公钥数据(自定义格式)
 *              - arg为数据长度,ptr为char指针指向数据,ptr1=NULL,ptr2=NULL
 *          - PKC_SET_PRIVATEKEY_DATA	设置私钥数据(自定义格式)
 *              - arg为数据长度,ptr为char指针指向数据,ptr1=NULL,ptr2=NULL
 *          - 设置或生成密钥时, 自定义的公钥和私钥格式:
 *				- 公钥:
 *				- 2字节表示公钥X点长度
 *				- 2字节表示公钥Y点长度
 *				- 其后为X, Y.
 *				- 私钥:
 *				- 2字节表示公钥X点长度
 *				- 2字节表示公钥Y点长度
 *				- 2字节表示私钥d长度
 *				- 其后为X, Y, d
 *          - PKC_GET_KEYSIZE			取得prime长度
 *              - arg=0,ptr为int指针存放prime长度,ptr1=NULL,ptr2=NULL
 *          - PKC_SET_ECC_GROUP			根据椭圆曲线名称生成椭圆曲线并设置ECC
 *				- arg为椭圆曲线名称,ptr=NULL,ptr1=NULL,ptr2=NULL
 *          - PKC_GET_ECC_GROUP			获取椭圆曲线名称
 *				- arg=0,ptr为椭圆曲线名称值,ptr1=NULL,ptr2=NULL
 *          - PKC_SET_ECC_GROUP_DATA_PF	生成素域椭圆
 *				- arg为数据长度,ptr为char指针指向数据, ptr1=NULL,ptr2=NULL
 *          - PKC_SET_ECC_GROUP_DATA_P2M  生成二元扩展域椭圆
 *				- arg为数据长度,ptr为char指针指向数据, ptr1=NULL,ptr2=NULL
 *          - 生成国密局素域椭圆和二元扩展域椭圆时, 
 *				- ptr数据格式为:
 *				- 2字节表示p长,
 *				- 2字节表示a长,
 *				- 2字节表示b长,
 *				- 2字节表示xg长,(xg 为基点x坐标)
 *				- 2字节表示yg长,(yg 为基点y坐标)
 *				- 2字节表示order长,(order 为椭圆曲线的阶)
 *				- 2字节表示cofactor长,(cofator为椭圆曲线的余因子)
 *				- 其后为p, a, b, xg, yg, order, cofator数据
 *				- 2字节表示长度格式,ab=(a << 8) | b
 *          - PKC_GET_ECCPARAMS			获取椭圆参数p, a, b
 *				- 此时生成得到的结果ptr:
 *				- 2字节表示p长,
 *				- 2字节表示a长,
 *				- 2字节表示b长,
 *				- 其后为p, a, b数据
 *				- ptr1为ptr长度. arg = 0, ptr2 = NULL.
 *          - PKC_GET_PRIVATEKEYINFO_HT			获取海泰格式私钥
 *				- ptr输出私钥缓冲区. ptr1 输入缓冲区大小，输出私钥长度，arg = 0, ptr2 = NULL.
 *      - ECC算法特有操作
 *          - PKC_ECC_ECDHKEY  进行密钥交换
 *				- arg为对方公钥长度,ptr为对方的公钥(z||x||y, z = "压缩类型如\x04"), ptr1为生成密钥数据,ptr2为密钥数据长度
 *      - SM2算法特有操作
 *          - PKC_GEN_SM2_ZA  生成SM2签名验证时用户标识
 *				- arg为散列类型(推荐使用HALG_SM3),ptr为char指针指向数据, ptr1为char指针存放数据,ptr2为存放数据长度
 *          - PKC_SM2_EXCNHANGEKEY  进行密钥交换
 *				- arg为生成密钥位长度(如128位),ptr为输入参数(客户端ZA长度(2字节) + 服务端ZA长度(2字节) + 对方公钥长度(2字节) + 自己随机值长度(2字节) + 对方随机值长度(2字节) + 各参数数据(公钥格式为z||x||y, z = "压缩类型如\x04".)),
 *				- ptr1为输入数据长度,ptr2为输出缓冲区(大小不小于生成密钥位长度)
 */
HAPI int pkcCtrl(PKCContext *ctx, int type, int arg, void *ptr, void *ptr1, void *ptr2);

/** 增加随机数SEED
 * @param [in] buf 数据
 * @param [in] bufl 数据长度
 * @return 成功返回0
 */
HAPI void randSeed(const void *buf, int bufl);

/** 取得随机数
 * @param [out] buf 存放产生的随机数
 * @param [in] num 随机数长度
 * @return 成功返回0
 */
HAPI int randBytes(unsigned char *buf, int num);


/** 加密库初始化
 * @return 成功返回0
 */
HAPI int hcryptInit();

/** 加密库初清除
 */
HAPI void hcryptEnd();

/** 释放内存
 * @param [in] p 内存指针
 */
HAPI void hcryptFree(void *p);

/** 创建PKC上下文
 * @param [in] pszTokenID 设备标识符
 * @param [in] pszPwd 密码
 * @param [in] pkcctx PKC上下文
 * @return 成功返回0
 * @warning 返回的加密上下文获取到的算法为HALG_RSA(需要修改)
 */
HAPI int tokenCreatePKCContext(const char *pszTokenID, const char *pszPwd, PKCContext **pkcctx);

/** 创建硬件对称加密算法上下文
 * @param [in] nConvAlg 硬件加密算法
 * @param [in] pszTokenID 硬件ID
 * @param [in] pszPwd 硬件访问密码
 * @param [in] convctx 对称加密算法上下文
 * @return 成功返回0
 */
HAPI int tokenCreateCONVContext(int nConvAlg, const char *pszTokenID, const char *pszPwd, CONVContext **convctx);

/** 创建硬件对称加密算法上下文
 * @param [in] nConvAlg 硬件加密算法
 * @param [in] pTokenRef 硬件上下文(TokenContext)
 * @param [in] convctx 对称加密算法上下文
 * @return 成功返回0
 */
HAPI int tokenCreateCONVContextEx(int nConvAlg, void *pTokenRef, CONVContext **ppConvCtx);

#ifdef __cplusplus
}
#endif

#endif

