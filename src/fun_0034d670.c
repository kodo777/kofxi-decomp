#include "symbols.h"

extern void *FUN_00127120(void *d, const void *s, int n);
void FUN_0034d6c0(void);

/* FUN_0034d670 0x34D670, 76 bytes: sends request 0x3520 with the 32-byte name (as FUN_00348680) */
void FUN_0034d670(void)
{
    char buf[32];
    FUN_00127120(buf, g_1dedda0, 32);
    FUN_0020fe58(g_1ddeab8, 13600, buf, 32);
    net_setAwaitReplyNext((void *)FUN_0034d6c0);
}
