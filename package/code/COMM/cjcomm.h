#ifndef _CJCOMM_H
#define _CJCOMM_H

typedef BOOL (WINAPI *PF_INITCONVERSION)(const char * pszProfile = NULL);
typedef BOOL (WINAPI *PF_CONVERSIONSETUP)();
typedef void (WINAPI *PF_EXITCONVERSION)();
typedef BOOL (WINAPI *PF_DOCONVERSION)();
typedef CString(WINAPI *PF_GETLASTERRORMSG)();

#endif	