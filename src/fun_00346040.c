#include "symbols.h"
extern int FUN_002245e8(int a);
extern void FUN_00224c60(int a, int b, int c);

extern int g_3d40a0;
extern int g_3d41e0;
extern void net_awaitStatusChange(void (*fn)(void), int a, int b, int c);
extern void FUN_002099d0(SceneFn fn);

/* net_getConnState 0x346040, 16 bytes */
/* desc: returns the status of the connection object currently pointed to by g_3d40a0 */
int net_getConnState(void)
{
    return FUN_002245e8(g_3d40a0);
}

/* func_00346050 0x346050, 176 bytes */
void func_00346050(void)
{
    int r = net_getConnState();

    switch (r) {
    case 0:
    case 5:
        FUN_00224c60(g_3d40a0, g_3d40a8, g_3d41e0);
        net_awaitStatusChange((void (*)(void))net_getConnState, r, 3600, 1);
        break;
    case 1:
        FUN_002099d0(g_92f78c);
        break;
    case -1:
        net_abortSession(1);
        break;
    }
}
