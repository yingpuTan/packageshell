 #include "stdafx.h"
#include "des.h"
#include "des_h.h"
////////////////////////////////////////////////////////////
//初始化用到的函数
const short CDes::BYTE_BIT[8] = {
		128, 64, 32, 16, 8, 4, 2, 1
};
const unsigned int CDes::BIG_BYTE[24] = {
		0x800000, 0x400000, 0x200000, 0x100000, 0x80000, 0x40000, 0x20000, 0x10000, 32768, 16384, 
		8192, 4096, 2048, 1024, 512, 256, 128, 64, 32, 16, 8, 4, 2, 1
};
const byte CDes::PC1[] = {
		56, 48, 40, 32, 24, 16, 8, 0, 57, 49, 
		41, 33, 25, 17, 9, 1, 58, 50, 42, 34,         
		26, 18, 10, 2, 59, 51, 43, 35, 62, 54,         
		46, 38, 30, 22, 14, 6, 61, 53, 45, 37,         
		29, 21, 13, 5, 60, 52, 44, 36, 28, 20,         
		12, 4, 27, 19, 11, 3    
};
const char CDes::TOTAL_ROTATIONS[] = {        
	1, 2, 4, 6, 8, 10, 12, 14, 15, 17,         		
		19, 21, 23, 25, 27, 28
};
const char CDes::J[] = {
	13, 16, 10, 23, 0, 4, 2, 27, 14, 5,         
		20, 9, 22, 18, 11, 3, 25, 7, 15, 6,         
		26, 19, 12, 1, 40, 51, 30, 36, 46, 54,         
		29, 39, 50, 44, 32, 47, 43, 48, 38, 55,         
		33, 52, 45, 41, 49, 35, 28, 31
};

const unsigned int CDes::S[] = {        
	0x1010400, 0, 0x10000, 0x1010404, 0x1010004, 0x10404, 4, 0x10000, 1024, 0x1010400,         
		0x1010404, 1024, 0x1000404, 0x1010004, 0x1000000, 4, 1028, 0x1000400, 0x1000400, 0x10400,         
		0x10400, 0x1010000, 0x1010000, 0x1000404, 0x10004, 0x1000004, 0x1000004, 0x10004, 0, 1028,         
		0x10404, 0x1000000, 0x10000, 0x1010404, 4, 0x1010000, 0x1010400, 0x1000000, 0x1000000, 1024,         
		0x1010004, 0x10000, 0x10400, 0x1000004, 1024, 4, 0x1000404, 0x10404, 0x1010404, 0x10004,         
		0x1010000, 0x1000404, 0x1000004, 1028, 0x10404, 0x1010400, 1028, 0x1000400, 0x1000400, 0,         
		0x10004, 0x10400, 0, 0x1010004
};

const unsigned int CDes::A[] = {        
	0x80108020, 0x80008000, 32768, 0x108020, 0x100000, 32, 0x80100020, 0x80008020, 0x80000020, 0x80108020,         
		0x80108000, 0x80000000, 0x80008000, 0x100000, 32, 0x80100020, 0x108000, 0x100020, 0x80008020, 0,         
		0x80000000, 32768, 0x108020, 0x80100000, 0x100020, 0x80000020, 0, 0x108000, 32800, 0x80108000,         
		0x80100000, 32800, 0, 0x108020, 0x80100020, 0x100000, 0x80008020, 0x80100000, 0x80108000, 32768,         
		0x80100000, 0x80008000, 32, 0x80108020, 0x108020, 32, 32768, 0x80000000, 32800, 0x80108000,         
		0x100000, 0x80000020, 0x100020, 0x80008020, 0x80000020, 0x100020, 0x108000, 0, 0x80008000, 32800,         
		0x80000000, 0x80100020, 0x80108020, 0x108000
};
const unsigned int CDes::E[] = {
	520, 0x8020200, 0, 0x8020008, 0x8000200, 0, 0x20208, 0x8000200, 0x20008, 0x8000008, 
        0x8000008, 0x20000, 0x8020208, 0x20008, 0x8020000, 520, 0x8000000, 8, 0x8020200, 512, 
        0x20200, 0x8020000, 0x8020008, 0x20208, 0x8000208, 0x20200, 0x20000, 0x8000208, 8, 0x8020208, 
        512, 0x8000000, 0x8020200, 0x8000000, 0x20008, 520, 0x20000, 0x8020200, 0x8000200, 0, 
        512, 0x20008, 0x8020208, 0x8000200, 0x8000008, 512, 0, 0x8020008, 0x8000208, 0x20000, 
        0x8000000, 0x8020208, 8, 0x20208, 0x20200, 0x8000008, 0x8020000, 0x8000208, 520, 0x8020000, 
        0x20208, 8, 0x8020008, 0x20200
};
const unsigned int CDes::G[] = {
		0x802001, 8321, 8321, 128, 0x802080, 0x800081, 0x800001, 8193, 0, 0x802000, 
        0x802000, 0x802081, 129, 0, 0x800080, 0x800001, 1, 8192, 0x800000, 0x802001, 
        128, 0x800000, 8193, 8320, 0x800081, 1, 8320, 0x800080, 8192, 0x802080, 
        0x802081, 129, 0x800080, 0x800001, 0x802000, 0x802081, 129, 0, 0, 0x802000, 
        8320, 0x800080, 0x800081, 1, 0x802001, 8321, 8321, 128, 0x802081, 129, 
        1, 8192, 0x800001, 8193, 0x802080, 0x800081, 8193, 8320, 0x800000, 0x802001, 
        128, 0x800000, 8192, 0x802080
};
const unsigned int CDes::H[] = {
		256, 0x2080100, 0x2080000, 0x42000100, 0x80000, 256, 0x40000000, 0x2080000, 0x40080100, 0x80000, 
        0x2000100, 0x40080100, 0x42000100, 0x42080000, 0x80100, 0x40000000, 0x2000000, 0x40080000, 0x40080000, 0, 
        0x40000100, 0x42080100, 0x42080100, 0x2000100, 0x42080000, 0x40000100, 0, 0x42000000, 0x2080100, 0x2000000, 
        0x42000000, 0x80100, 0x80000, 0x42000100, 256, 0x2000000, 0x40000000, 0x2080000, 0x42000100, 0x40080100, 
        0x2000100, 0x40000000, 0x42080000, 0x2080100, 0x40080100, 256, 0x2000000, 0x42080000, 0x42080100, 0x80100, 
        0x42000000, 0x42080100, 0x2080000, 0, 0x40080000, 0x42000000, 0x80100, 0x2000100, 0x40000100, 0x80000, 
        0, 0x40080000, 0x2080100, 0x40000100
};
const unsigned int CDes::K[] = {
		0x20000010, 0x20400000, 16384, 0x20404010, 0x20400000, 16, 0x20404010, 0x400000, 0x20004000, 0x404010, 
        0x400000, 0x20000010, 0x400010, 0x20004000, 0x20000000, 16400, 0, 0x400010, 0x20004010, 16384, 
        0x404000, 0x20004010, 16, 0x20400010, 0x20400010, 0, 0x404010, 0x20404000, 16400, 0x404000, 
        0x20404000, 0x20000000, 0x20004000, 16, 0x20400010, 0x404000, 0x20404010, 0x400000, 16400, 0x20000010, 
        0x400000, 0x20004000, 0x20000000, 16400, 0x20000010, 0x20404010, 0x404000, 0x20400000, 0x404010, 0x20404000, 
        0, 0x20400010, 16, 16384, 0x20400000, 0x404010, 16384, 0x400010, 0x20004010, 0, 
        0x20404000, 0x20000000, 0x400010, 0x20004010
};
const unsigned int CDes::L[] = {
		0x200000, 0x4200002, 0x4000802, 0, 2048, 0x4000802, 0x200802, 0x4200800, 0x4200802, 0x200000, 
        0, 0x4000002, 2, 0x4000000, 0x4200002, 2050, 0x4000800, 0x200802, 0x200002, 0x4000800, 
        0x4000002, 0x4200000, 0x4200800, 0x200002, 0x4200000, 2048, 2050, 0x4200802, 0x200800, 2, 
        0x4000000, 0x200800, 0x4000000, 0x200800, 0x200000, 0x4000802, 0x4000802, 0x4200002, 0x4200002, 2, 
        0x200002, 0x4000000, 0x4000800, 0x200000, 0x4200800, 2050, 0x200802, 0x4200800, 2050, 0x4000002, 
        0x4200802, 0x4200000, 0x200800, 0, 2, 0x4200802, 0, 0x200802, 0x4200000, 2048, 
        0x4000002, 0x4000800, 2048, 0x200002
};
const unsigned int CDes::M[] = {
		0x10001040, 4096, 0x40000, 0x10041040, 0x10000000, 0x10001040, 64, 0x10000000, 0x40040, 0x10040000, 
        0x10041040, 0x41000, 0x10041000, 0x41040, 4096, 64, 0x10040000, 0x10000040, 0x10001000, 4160, 
        0x41000, 0x40040, 0x10040040, 0x10041000, 4160, 0, 0, 0x10040040, 0x10000040, 0x10001000, 
        0x41040, 0x40000, 0x41040, 0x40000, 0x10041000, 4096, 64, 0x10040040, 4096, 0x41040, 
        0x10001000, 64, 0x10000040, 0x10040000, 0x10040040, 0x10000000, 0x40000, 0x10001040, 0, 0x10041040, 
        0x40040, 0x10000040, 0x10040000, 0x10001000, 0x10001040, 0, 0x10041040, 0x41000, 0x41000, 4160, 
        4160, 0x40040, 0x10000000, 0x10041000
};
void CDes::FuncC(unsigned int* ai)
{
	memcpy(ai, arraycopy, 32 * sizeof(unsigned int));//	I(ai);
	memcpy(ai + 32, I, 32 * sizeof(unsigned int));
}

void CDes::FuncArraycopy(char* abyte0, bool flag)
{
	bool aflag[56];
	bool aflag1[56];

	for(unsigned int k = 0; k < 56; k++)
	{
		byte byte0 = PC1[k];
		unsigned int k2 = byte0 & 0x7;
		aflag[k] = (abyte0[byte0 >> 3] & BYTE_BIT[k2]) != 0;
	}
	
	for(unsigned int i = 0; i < 16; i++)
	{
		unsigned int l2;
		if(!flag)
			l2 = (15 - i) << 1;
		else
			l2 = i << 1;
		unsigned int i3 = l2 + 1;
		arraycopy[l2] = arraycopy[i3] = 0;
		for(unsigned int l = 0; l < 28; l++)
		{
			unsigned int l1 = l + TOTAL_ROTATIONS[i];
			if(l1 < 28)
				aflag1[l] = aflag[l1];
			else
				aflag1[l] = aflag[l1 - 28];
		}
		
		for(unsigned int i1 = 28; i1 < 56; i1++)
		{
			unsigned int i2 = i1 + TOTAL_ROTATIONS[i];
			if(i2 < 56)
				aflag1[i1] = aflag[i2];
			else
				aflag1[i1] = aflag[i2 - 28];
		}
		
		for(unsigned int j1 = 0; j1 < 24; j1++)
		{
			if(aflag1[J[j1]])
				arraycopy[l2] |= BIG_BYTE[j1];
			if(aflag1[J[j1 + 24]])
				arraycopy[i3] |= BIG_BYTE[j1];
		}
		
	}
	
	for(unsigned int j = 0; j < 32; j += 2)
	{
		unsigned int k1 = arraycopy[j];
		unsigned int j2 = arraycopy[j + 1];
		arraycopy[j] = (k1 & 0xfc0000) << 6 | (k1 & 0xfc0) << 10 | (j2 & 0xfc0000) >> 10 | (j2 & 0xfc0) >> 6;
		arraycopy[j + 1] = (k1 & 0x3f000) << 12 | (k1 & 0x3f) << 16 | (j2 & 0x3f000) >> 4 | j2 & 0x3f;
	}
	
	N = false;	
}

void CDes::FuncI(char abyte0[], bool flag)
{
	char abyte1[8];
	memcpy(abyte1, abyte0 + 8, 8);	
	FuncArraycopy(abyte1, !flag);
	memcpy(I, arraycopy, 32 * sizeof(unsigned int));//I(I);
	FuncArraycopy(abyte0, flag);
	memcpy(Z, arraycopy, 32 * sizeof(unsigned int));//I(Z);
	N = true;		
}
bool CDes::FuncZ(char* abyte0, unsigned int nLen, bool flag)
{
	if (abyte0 != NULL)
	{
		if (nLen == 16)//三重Des密钥
		{
			FuncI(abyte0, flag);
			return true;
		}
		if (nLen == 8)
        {
			FuncArraycopy(abyte0, flag);
			return true;
		}
	}
	return false;
}
///////////////////////////////////////
//加解密用到的函数
//
void CDes::FuncI(char* abyte0, unsigned int i, unsigned int* ai)
{
	ai[0] = (abyte0[i + 0] & 0xff) << 24;
	ai[0] |= (abyte0[i + 1] & 0xff) << 16;
	ai[0] |= (abyte0[i + 2] & 0xff) << 8;
	ai[0] |= abyte0[i + 3] & 0xff;
	ai[1] = (abyte0[i + 4] & 0xff) << 24;
	ai[1] |= (abyte0[i + 5] & 0xff) << 16;
	ai[1] |= (abyte0[i + 6] & 0xff) << 8;
	ai[1] |= abyte0[i + 7] & 0xff;
}

void CDes::FuncI(unsigned int* ai, char* abyte0, unsigned int i)
{
	abyte0[i + 0] = (char)(ai[0] >> 24 & 0xff);
	abyte0[i + 1] = (char)(ai[0] >> 16 & 0xff);
	abyte0[i + 2] = (char)(ai[0] >> 8 & 0xff);
	abyte0[i + 3] = (char)(ai[0] & 0xff);
	abyte0[i + 4] = (char)(ai[1] >> 24 & 0xff);
	abyte0[i + 5] = (char)(ai[1] >> 16 & 0xff);
	abyte0[i + 6] = (char)(ai[1] >> 8 & 0xff);
	abyte0[i + 7] = (char)(ai[1] & 0xff);
}

void CDes::FuncI(unsigned int* ai, unsigned int* ai1)
{
	unsigned int l = ai[0];
	unsigned int k = ai[1];
	unsigned int j = (l >> 4 ^ k) & 0xf0f0f0f;
	k ^= j;
	l ^= j << 4;
	j = (l >> 16 ^ k) & 0xffff;
	k ^= j;
	l ^= j << 16;
	j = (k >> 2 ^ l) & 0x33333333;
	l ^= j;
	k ^= j << 2;
	j = (k >> 8 ^ l) & 0xff00ff;
	l ^= j;
	k ^= j << 8;
	k = (k << 1 | k >> 31 & 0x1) & 0xffffffff;
	j = (l ^ k) & 0xaaaaaaaa;
	l ^= j;
	k ^= j;
	l = (l << 1 | l >> 31 & 0x1) & 0xffffffff;
	unsigned int j1 = 0;
	for(unsigned int i1 = 0; i1 < 8; i1++)
	{
		j = k << 28 | k >> 4;
		j ^= ai1[j1];
		j1++;
		unsigned int i = L[j & 0x3f];
		i |= H[j >> 8 & 0x3f];
		i |= E[j >> 16 & 0x3f];
		i |= S[j >> 24 & 0x3f];
		j = k ^ ai1[j1];
		j1++;
		i |= M[j & 0x3f];
		i |= K[j >> 8 & 0x3f];
		i |= G[j >> 16 & 0x3f];
		i |= A[j >> 24 & 0x3f];
		l ^= i;
		j = l << 28 | l >> 4;
		j ^= ai1[j1];
		j1++;
		i = L[j & 0x3f];
		i |= H[j >> 8 & 0x3f];
		i |= E[j >> 16 & 0x3f];
		i |= S[j >> 24 & 0x3f];
		j = l ^ ai1[j1];
		j1++;
		i |= M[j & 0x3f];
		i |= K[j >> 8 & 0x3f];
		i |= G[j >> 16 & 0x3f];
		i |= A[j >> 24 & 0x3f];
		k ^= i;
	}
	
	k = k << 31 | k >> 1;
	j = (l ^ k) & 0xaaaaaaaa;
	l ^= j;
	k ^= j;
	l = l << 31 | l >> 1;
	j = (l >> 8 ^ k) & 0xff00ff;
	k ^= j;
	l ^= j << 8;
	j = (l >> 2 ^ k) & 0x33333333;
	k ^= j;
	l ^= j << 2;
	j = (k >> 16 ^ l) & 0xffff;
	l ^= j;
	k ^= j << 16;
	j = (k >> 4 ^ l) & 0xf0f0f0f;
	l ^= j;
	k ^= j << 4;
	ai[0] = k;
	ai[1] = l;
}
void CDes::FuncI(char* abyte0, unsigned int i, char* abyte1, unsigned int j)
{
	unsigned int ai[2];
	FuncI(abyte0, i, ai);
	FuncI(ai, arraycopy);
	FuncI(ai, I);
	FuncI(ai, Z);
	FuncI(ai, abyte1, j);		
}
void CDes::FuncB(unsigned int* ai)
{
	memcpy(arraycopy, ai, 32 * sizeof(unsigned int)); N = false;//	Z(ai);
	memcpy(I, ai + 32, 32 * sizeof(unsigned int));//	System.arraycopy(ai, 32, I, 0, 32);
	memcpy(Z, arraycopy, 32 * sizeof(unsigned int));	//I(Z);
	N = true;
}

void CDes::FuncZ(char* abyte0, unsigned int i, char* abyte1, unsigned int j)
{
	if(N)
		FuncI(abyte0, i, abyte1, j);
}

//初始化Des密钥
void CDes::InitKey(char* szKey, unsigned int nLen)
{
	if (szKey == NULL || nLen <= 0)
	{
		return;
	}
	memcpy(m_szKey, szKey, nLen);
	FuncZ(szKey, nLen, true);      	
	FuncC(O);        
	FuncZ(szKey, nLen, false);        	
	FuncC(P);
	
}

//初始化
CDes::CDes(char* szKey, unsigned int nLen)
{
	N = false;	
	InitKey(szKey, nLen);	
}

CDes::~CDes()
{
}

void CDes::Packet3Des0(char* abyte0, unsigned int nLen, bool bFlag)
{
	if(abyte0 == NULL)
		return;
	if(bFlag)
		FuncB(O);
	else
		FuncB(P);

	for(unsigned int k = 0; k < nLen / 8; k++)
		FuncZ(abyte0, k * 8, abyte0, k * 8);
}
void CDes::Packet3Des1(char* abyte0, unsigned int nLen, bool flag)
{//neng you hua
	DES_CBC_CTX ctx;
	DES_CBCInit( &ctx, (unsigned char*)m_szKey, (unsigned char*)m_szKey, (int)flag );
	DES_CBCUpdate( &ctx, (unsigned char*)abyte0, (unsigned char*)abyte0,  (UINT)nLen );
}
