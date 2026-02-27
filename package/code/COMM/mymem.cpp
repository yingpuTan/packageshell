
#include "stdafx.h"

HGLOBAL MyGlobalAlloc(UINT fuAlloc, DWORD cbAlloc)
{
	char *p = new char[cbAlloc];
	memset(p, 0, cbAlloc);
	return (HGLOBAL)p;
}

void *MyGlobalLock(HGLOBAL hMem)
{
	return (void *)hMem;
}

BOOL MyGlobalUnlock(HGLOBAL hMem)
{
	return TRUE;
}

HGLOBAL MyGlobalFree(HGLOBAL hglb)
{
	delete [] (char *)hglb;
	return NULL;
}

void *MyGlobalAllocPtr(UINT fuAlloc, DWORD cbAlloc)
{
	char *p = new char[cbAlloc];
	memset(p, 0, cbAlloc);
	return p;
}

BOOL MyGlobalFreePtr(void *p)
{
	delete [] (char *)p;
	return TRUE;
}


