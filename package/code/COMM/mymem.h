#ifndef INC_MYMEM_H
#define INC_MYMEM_H

HGLOBAL MyGlobalAlloc(UINT fuAlloc, DWORD cbAlloc);
void *MyGlobalLock(HGLOBAL hMem);
BOOL MyGlobalUnlock(HGLOBAL hMem);
HGLOBAL MyGlobalFree(HGLOBAL hglb);
void *MyGlobalAllocPtr(UINT fuAlloc, DWORD cbAlloc);
BOOL MyGlobalFreePtr(void *p);

#define GlobalAlloc(flags, cb) MyGlobalAlloc(flags, cb)
#define GlobalLock(hMem) MyGlobalLock(hMem)
#define GlobalUnlock(hMem) MyGlobalUnlock(hMem)
#define GlobalFree(hMem) MyGlobalFree(hMem)

#ifdef GlobalAllocPtr
#undef GlobalAllocPtr
#endif
#ifdef GlobalFreePtr
#undef GlobalFreePtr
#endif

#define GlobalAllocPtr(flags, cb) MyGlobalAllocPtr(flags, cb)
#define GlobalFreePtr(p) MyGlobalFreePtr(p)

#endif
