/* NON-MATCHING best attempt: best 99.5%: only slti result reg differs (target at, ours v0); tried nested/early-return/|| forms, int vs uchar arg, local temp, range compare */
#include "symbols.h"

extern int g_9bd170;
extern unsigned char g_9bd078;

/* FUN_001963b0 0x1963B0, 96 bytes */
int FUN_001963b0(int a0, unsigned char a1)
{
    if (g_9bd170 & 0xC00) {
        return -1;
    }
    if ((unsigned char)(a1 - 15) >= 14) {
        if (g_9bd078 & 4) {
            return 0;
        }
    }
    return -1;
}
