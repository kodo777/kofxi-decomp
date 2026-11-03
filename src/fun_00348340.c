#include "symbols.h"

extern char *g_3d4060;
void FUN_003473d0(void);
void FUN_0020d910(unsigned short *dst, unsigned short *src);

/* fun_00348340 0x348340, 112 bytes */
void FUN_00348340(void)
{
    int buf[9];

    FUN_001272d8(buf, 0, 36);
    buf[0] = g_1de4378 + 1;
    FUN_0020d910((unsigned short *)&buf[1], (unsigned short *)(g_3d4060 + 0x220));
    FUN_0020fe58(g_1ddeab8, 0x4220, buf, 36);
    FUN_00347260(FUN_003473d0);
}
