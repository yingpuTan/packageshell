#ifndef INC_HOOKS_H
#define INC_HOOKS_H

#define KICK_3RD_DLL_REFUSE 0		// 不允许
#define KICK_3RD_DLL_ALLOW	1		// 允许
#define KICK_3RD_DLL_PROMPT	2		// 提示

void SetupHooksEx(HWND hWndHookRecv);
void SetupHooks(HINSTANCE hInstance, DWORD nThreadID, const char *pszDllName);
void UnHooks();

int SetupAPIHooks();
void RemoveAPIHooks();

#endif
