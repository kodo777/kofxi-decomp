#include "symbols.h"

extern unsigned int pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern int g_1ddfe50;
extern char D_34D910[];
extern void FUN_002099d0(void *);

/* FUN_0034d820 0x34D820, 240 bytes */
void D_34D820(void)
{
    int pad = pad_readButtons(3, 0, 0) & 0xFFFF;
    if (pad & 0xA0) {
        FUN_0014e3f0(0x125, 0);
        g_1de4378 = (g_1de4378 != 0) ^ 1;
    }
    if (pad & 0x2000) {
        int buf[4];
        FUN_001272d8(buf, 0, 16);
        buf[0] = g_1dedd80;
        buf[2] = 0;
        buf[1] = 2;
        buf[3] = 6;
        if (g_1de4378 != 0) {
            FUN_0014e3f0(0x13E, 0);
        } else {
            FUN_0014e3f0(0x126, 0);
            g_1ddfe50 = 0;
        }
        task_setOrCreate(FUN_00344030, 1);
        FUN_002099d0(D_34D910);
    }
}
