#include "symbols.h"

extern struct { unsigned char i; char pad[0x247]; } g_9bdb53[]; /* 0x9BDB53, stride 0x248 */
extern struct { unsigned char c[0x20]; char pad[0x228]; } g_9bdc9d[]; /* 0x9BDC9D, stride 0x248 */
extern unsigned char g_92f35b;

/* FUN_00307040 0x307040, 96 bytes */
int FUN_00307040(int side)
{
    int c =g_9bdc9d[side].c[g_9bdb53[side].i * 0x20];
    if (g_92f35b == 1) {
        c += 0x30;
    }
    return c;
}
