#ifndef  __SKINCOMM_H
#define	 __SKINCOMM_H

//#include "..\skin\WinXPButtonST.h"

enum SKCOL
{
	SKCOL_BKGROUD  = 1,
};

//初始化
void SK_InitializeHook ();
void SK_UninitializeHook();

//初始化MenuBar
void SK_UpdateMenuBar(CWnd* pWnd);

//设置颜色
void SK_SetColor(SKCOL type, COLORREF col);
COLORREF SK_GetColor(SKCOL type);
#endif

