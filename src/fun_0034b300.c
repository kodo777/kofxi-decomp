#include "symbols.h"

extern char g_3d4420[];
extern int g_3d4520;
extern int g_1dedddc0[];
extern void FUN_002099d0(void (*fn)(void));

/* net_categoryEnterReply 0x34B300, 80 bytes */
/* desc: Stores the server address from the reply and connects to it. */
void net_categoryEnterReply(void)
{
    int p;

    p = (int)g_1dedddc0;
    FUN_00129f70(g_3d4420, p + 12);
    g_3d4520 = *(int *)(p + 0x4c);
    FUN_002099d0(FUN_0034e010);
}
