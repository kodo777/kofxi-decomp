/* NON-MATCHING best attempt: best 97.4%: only lui/lbu order of g_1dfbed2 in case 0 differs; needs volatile g_1dfbed2; tried ++, x=x+1, temp */
#include "symbols.h"

extern volatile unsigned char g_1dfbed2;
extern short g_1dfbf0c[];
extern int FUN_003114d0(void);

/* FUN_00356800 0x356800, 192 bytes */
int FUN_00356800(void)
{
    switch (g_1dfbed2) {
    case 0:
        g_1dfbf0c[g_9e9720] = 0;
        {
            int t = g_1dfbed2 + 1;
            g_1dfbed2 = t;
        }
        break;
    case 1:
        if (g_1d4d918 & 0x80) {
            if (g_9e9720 == FUN_003114d0()) {
                return 1;
            }
            return 2;
        }
        if (g_1d4d918 & 0x40000) {
            return 2;
        }
        break;
    }
    return 0;
}
