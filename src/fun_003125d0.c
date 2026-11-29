#include "symbols.h"
extern void FUN_002099d0(void (*fn)(void));

/* net_authEnterError 0x3125D0, 96 bytes */
/* desc: Records the error number, formatting the sub code message for error 10, and switches to the error state. */
void net_authEnterError(int a, int b)
{
    if (a == 10) {
        FUN_0020eb80(b);
        g_1dfbe90 = -b;
    } else {
        g_1dfbe90 = 0;
    }
    FUN_002099d0(net_authErrorInit);
}
