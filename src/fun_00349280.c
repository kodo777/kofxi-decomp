#include "symbols.h"

extern int FUN_001a3420(int, int, int);
extern int FUN_00342af0(int, unsigned char, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_00343580(void *);
extern void FUN_00349390(void);
extern void FUN_0034a940(void);
extern void FUN_00349950(void);
extern int g_1dfbe88;

/* FUN_00349280 0x349280, 272 bytes */
void FUN_00349280(void)
{
    unsigned int pad = FUN_001a3420(3, 2, 0) & 0xFFFF;
    unsigned short b;
    int r = FUN_00342af0(3, g_1de4378, pad) & 0xFF;
    b = pad;
    g_1de4378 = r;
    if (b & 0x4000) {
        FUN_0014e3f0(0x13E, 0);
        FUN_00343580(FUN_00349390);
    } else if (b & 0x2000) {
        FUN_0014e3f0(0x126, 0);
        switch (g_1de4378) {
        case 0:
            g_1dfbe88 = 0;
            FUN_00343580(FUN_0034a940);
            break;
        case 1:
            g_1dfbe88 = 1;
            FUN_00343580(FUN_00349950);
            break;
        case 2:
            g_1dfbe88 = 2;
            FUN_00343580(FUN_00349950);
            break;
        }
    }
}
