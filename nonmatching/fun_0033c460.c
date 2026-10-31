/* NON-MATCHING best attempt: best 78.8%: scalar u8 globals + u16 param; target hoists andi a2=arg&0xffff / a1=arg&0xff into the store sequence and loop-2 pointer setup order differs; tried int/u16/u8 locals, volatile array */
#include "symbols.h"

/* FUN_0033c460 0x33C460, 176 bytes */
void FUN_0033c460(unsigned short arg)
{
    int i;
    unsigned char *p;
    unsigned short *t;

    g_1dde890 = 0;
    g_1dde891 = 0;
    g_1dde892 = 0;
    g_1dde893 = 0;
    g_1dde894 = 0;
    g_1dde895 = 0;
    t = g_3d33d2;
    for (i = 1; i < 9; i++) {
        if ((unsigned char)arg == *t) {
            g_1dde890 = i;
        }
        t++;
    }
    p = &g_1dde891;
    t = g_3d33b8;
    for (i = 0; i < 7; i++) {
        if (arg & *t) {
            *p = i;
            p++;
        }
        t++;
    }
}
