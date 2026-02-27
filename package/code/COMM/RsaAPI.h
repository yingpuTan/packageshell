
#ifndef INC_RSA_API_H
#define INC_RSA_API_H

#ifdef __cplusplus
extern "C"
{
#endif //__cplusplus

void Rx_GetRSAKeySize(unsigned int *pnPubKeySize, unsigned int *pnPrivKeySize);
BOOL Rx_GenerateRSAKey(void *pvPubKey, void *pvPrivKey, int nKeySize);
BOOL Rx_DigestPacket(unsigned char *pszPacket, unsigned long nPacketLen, unsigned char *pszDigest);
BOOL Rx_SignPacket(unsigned char *pszPacket, unsigned long nPacketLen, unsigned char *pszSignature, unsigned int *pnSignLen, void *pvRSAKey);
BOOL Rx_VerifyPacketSignature(unsigned char *pszPacket, unsigned long nPacketLen, unsigned char *pszSignature, void *pvRSAKey);
BOOL Rx_EncryptPacket(unsigned char *pszInput, unsigned int nInput, 
	unsigned char *pszOutput, unsigned int *pnOutput, void *pvRSAKey);
BOOL Rx_DecryptPacket(unsigned char *pszInput, unsigned int nInput, 
	unsigned char *pszOutput, unsigned int *pnOutput, void *pvRSAKey);

#ifdef _RSAKEY
void PacketDes(const char *pszSrc, char  *pszDest, long * nLen, const char *pszKey, int nMode);
void Packet3Des(const char *pszSrc, char  *pszDest, long * nLen, const char *pszKey1, const char *pszKey2, int nMode);
void MakeMac(unsigned char *pszBuffer, long nLen, unsigned char *pszMac);
void CreateKey1(unsigned char *pszKey, unsigned char *pszAccount);

//产生RSA密钥对
//pszPubKey:存放公钥的缓冲区，最小长度 514
//pszPrivKey:存放私钥的缓冲区，最小长度 1440。私钥的前16个字节为私钥的摘要。
BOOL GenerateRsaKeyPair(char *pszPubKey, char *pszPrivKey);

//产生RSA密钥对并加密
//输入 
//pszPassword: 加密私钥用的DES密钥。
//bRaw:指明密钥的格式
//		TRUE：任意字符串。
//		FALSE：用MD5算法计算过的，16字节长度的字符串。
//pszPubKey:存放公钥的缓冲区，最小长度 514
//pszPrivKey:存放私钥的缓冲区，最小长度 1440。私钥的前16个字节为私钥的摘要。
//
//输出
//成功与否
BOOL GenerateRsaKeyPairAndDES(const char *pszPassword, BOOL bRaw, char *pszPubKey, char *pszPrivKey);

//验证RSA密钥对
//
//输入 
//pszPassword: 加密私钥用的DES密钥。
//bRaw:指明密钥的格式
//		TRUE：任意字符串。
//		FALSE：用MD5算法计算过的，16字节长度的字符串。
//pszPrivKey:存放私钥的缓冲区，最小长度 1440。私钥的前16个字节为私钥的摘要。
//
//输出：输入密码是否正确
//
BOOL VerifyRsaPrivKey(const char *pszPassword, BOOL bRaw, char *pszPrivKey);

//验证数字签名
//输入 
//pszPacket: 需要验证的数据。
//nPacketLen：需要验证的数据长度
//pszSignature：输入的数字签名。最小长度128
//pvRSAKey：解密签名用的公钥。
//
//输出：是否正确
//
BOOL VerifyPacketSignature(unsigned char *pszPacket, unsigned long nPacketLen, 
						 unsigned char *pszSignature, void *pvRSAKey);

//做数字签名
//输入 
//pszPacket: 需要签名的数据。
//nPacketLen：需要签名的数据长度
//pszSignature：输出的数字签名。最小长度128
//pvRSAKey：签名用的私钥。
//
//输出：是否正确
//
BOOL SignPacket(unsigned char *pszPacket, unsigned long nPacketLen, 
				  unsigned char *pszSignature, unsigned int *pnSignLen, void *pvRSAKey);
//解密RSA数据包
//输入 
//pszInput: 需要解密的数据。
//nInput：需要解密的数据长度
//pszOutput：输出数据缓冲区。最小长度128
//pnOutput：输出数据长度
//pvRSAKey：解密用的私钥。
//
//输出：是否正确
//
BOOL DecryptPacket(unsigned char *pszInput, unsigned int nInput, 
	unsigned char *pszOutput, unsigned int *pnOutput, void *pvRSAKey);

//加密RSA数据包
//pvRSAKey：加密用的公钥。
BOOL EncryptPacket(unsigned char *pszInput, unsigned int nInput, 
	unsigned char *pszOutput, unsigned int *pnOutput, void *pvRSAKey);
//DES加密或解密数据包
//输入 
//pszSrc: 源数据。
//pszDest：目的数据
//nLen：	数据长度
//pszKey1：DES密钥，8字节
//pszKey2：DES密钥，8字节
//nMode：
//1 解密  0 加密
//输出：无
//
void SPacket3Des(const char* pszSrc, char* pszDest, long* nLen, 
				 const char *pszKey1, const char *pszKey2, int nMode);

void SDes_CBC(const char* pszSrc, char* pszDest, long* nLen, 
				 const char *pszKey1, const char *pszKey2, int nMode);
//取摘要
//输入 
//pszPacket: 源数据。
//nPacketLen：	数据长度
//pszDigest：摘要
BOOL DigestPacket(unsigned char *pszPacket, unsigned long nPacketLen, unsigned char *pszDigest);
#endif

#ifdef __cplusplus
}
#endif //__cplusplus

#endif // INC_RSA_API_H
