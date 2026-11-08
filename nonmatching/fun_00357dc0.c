/* NON-MATCHING best attempt: best ~85%: control flow matches; case 0 store scheduling differs (target keeps beqz nop, no delay-slot li 12, lw ee4 early). Tried switch vs if-chain, volatile ed2/ee4/ee8, ed2++ */
#include "symbols.h"

extern volatile unsigned char g_1dfbed2;
extern int g_1dfbee4;
extern int g_1dfbee8;
extern short g_1dfbf0c[];
extern short g_1dfbf02;
extern int FUN_003114d0(void);

/* FUN_00357dc0 0x357DC0, 256 bytes */
int FUN_00357dc0(void)
{
    switch (g_1dfbed2) {
    case 0:
        g_1dfbee8 = 12;
        g_1dfbee4 = g_1dfbee4 | 0x800 | 0x08000000;
        g_1dfbf0c[g_9e9720] = 56;
        g_1dfbed2++;
        break;
    case 1:
        if (g_1d4d918 & 0x80) {
            if (g_9e9720 == FUN_003114d0()) {
                g_1dfbf02 = 0x400;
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
