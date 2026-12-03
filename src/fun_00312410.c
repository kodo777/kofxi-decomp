#include "symbols.h"
extern int FUN_002741e8(void);
extern void FUN_0011c188(int);
extern void FUN_002099d0(void (*fn)(void));
extern char g_1da29d0[];
extern char g_1da29c0[];

/* net_authBootInit 0x312410, 128 bytes */
/* desc: Initialises the auth library, clears its buffers and enters net_authStatusLoop. */
void net_authBootInit(void)
{
    net_authInitLibrary();
    FUN_0011c188(0);
    if (FUN_002741e8() != 0) {
        *(int *)1 = 1;
    }
    FUN_001272d8(g_1da29d0, 0, 16);
    FUN_001272d8(g_1da29c0, 0, 16);
    FUN_002099d0(net_authStatusLoop);
    net_authStatusLoop();
}
