#ifndef _DES_H
#define _DES_H

#define DESKEY_LENGTH	16

class CDes
{
public:
	CDes(char* szKey, unsigned int nLen);  
	virtual ~CDes();
	void InitKey(char* szKey, unsigned int nLen);	
	void Packet3Des0(char* abyte0, unsigned int nLen, bool flag);
	void Packet3Des1(char* abyte0, unsigned int nLen, bool flag);
private:	
	void FuncArraycopy(char *abyte0, bool flag);
	void FuncI(char* abyte0, bool flag);  
	void FuncI(unsigned int* ai, unsigned int* ai1);
	void FuncI(unsigned int* ai, char* abyte0, unsigned int i);
	void FuncI(char* abyte0, unsigned int i, unsigned int* ai);	
	void FuncI(char* abyte0, unsigned int i, char* abyte1, unsigned int j);	

	void FuncC(unsigned int* ai);
	void FuncB(unsigned int* ai);
	void FuncZ(char* abyte0, unsigned int i, char* abyte1, unsigned int j);
	bool FuncZ(char* abyte0, unsigned int nLen, bool flag);
public:
	char m_szKey[DESKEY_LENGTH];
private: 
	static const short BYTE_BIT[8];
	static const unsigned int BIG_BYTE[24];
	static const byte PC1[];
	static const char TOTAL_ROTATIONS[];
	static const char J[];
	static const unsigned int S[];
	static const unsigned int A[];
	static const unsigned int E[];
	static const unsigned int G[];
	static const unsigned int H[];
	static const unsigned int K[];
	static const unsigned int L[];
	static const unsigned int M[];

private:
	unsigned int arraycopy[32];
	unsigned int I[32];
	unsigned int Z[32];
	bool N;
	unsigned int O[64];
	unsigned int P[64];	
};
#endif
