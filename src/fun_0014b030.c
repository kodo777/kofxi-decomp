#include "symbols.h"

extern unsigned char g_9bdb53[];
extern unsigned char g_9bdc9d[];
extern unsigned char g_9bdd9b[];
extern unsigned char g_9bdee5[];
extern void FUN_0014b090(int a, int b);

/* fun_0014b030 0x14B030, 96 bytes */
void FUN_0014b030(void)
{
    FUN_0014b090(g_9bdc9d[g_9bdb53[0] << 5], 0);
    FUN_0014b090(g_9bdee5[g_9bdd9b[0] << 5], 1);
}
