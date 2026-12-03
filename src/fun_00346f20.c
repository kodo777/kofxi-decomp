#include "symbols.h"
extern void FUN_0020f2d8(int, int, int, int, int, int, int, int, int, int);

extern int g_1ddead0;
extern int g_3d40a0;
extern int FUN_0020f2a8(int);
extern void FUN_002099d0(SceneFn);
extern void net_awaitStatusChange(void *, int, int, int);

/* net_getSessionState 0x346F20 */
/* desc: returns the status of the session object currently pointed to by g_1ddeab8 */
int net_getSessionState(void)
{
    return FUN_0020f2a8(g_1ddeab8);
}

/* 0x346F30 */
void func_00346F30(void)
{
    int r = net_getSessionState();
    int *p;
    switch (r) {
    case 0:
        p = (int *)g_1ddead0;
        FUN_0020f2d8(g_1ddeab8, g_3d40a0, (int)p, p[0x100 / 4], p[0x104 / 4], 180, p[0x108 / 4], 1024, p[0x10c / 4], 8192);
        net_awaitStatusChange((void *)net_getSessionState, r, 6000, 2);
        break;
    case 1:
        FUN_002099d0(g_92f78c);
        break;
    case -2:
        net_abortSession(13);
        break;
    case 2:
    case 3:
    case 4:
        break;
    case -1:
    case 5:
        net_abortSession(15);
        break;
    }
}
