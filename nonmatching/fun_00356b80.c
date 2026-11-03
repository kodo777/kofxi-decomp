/* NON-MATCHING best attempt: best 84.2%: switch(0/1) structure matches; ours hoists lbu g_1dfbed2 above sh to g_1dfbf0c[] (target stores first, then reloads). Tried if/else, switch, ++, volatile casts on counter/array/index, global volatile g_1dfbed2 */
#include "symbols.h"

/* FUN_00356b80 0x356B80, 160 bytes */
int FUN_00356b80(void)
{
    switch (g_1dfbed2) {
    case 0:
        g_1dfbf0a = 15;
        g_1dfbf0c[*(volatile unsigned char *)&g_9e9720] = 0;
        g_1dfbed2 = g_1dfbed2 + 1;
        break;
    case 1:
        if (g_1d4d918 & 0x80) {
            return 2;
        }
        if (g_1d4d918 & 0x40000) {
            return 1;
        }
        break;
    }
    return 0;
}
