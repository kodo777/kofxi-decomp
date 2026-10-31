/* NON-MATCHING best attempt: best 90.9%: reg alloc differs (target keeps i<20 slti result in v0 and masks a0 in place, uses explicit return-0 blocks); tried if/else nesting, early returns, int a & 0xff, result var */
#include "symbols.h"

extern int g_3dcb6c[];

/* FUN_0013e750 0x13E750, 160 bytes */
int FUN_0013e750(unsigned char a, int i)
{
    if (i == 0) {
        if (g_3dcb70[i] >= a) {
            return 1;
        }
    } else if (i < 20 && g_3dcb6c[i] < a && g_3dcb70[i] >= a) {
        return 1;
    }
    return 0;
}
