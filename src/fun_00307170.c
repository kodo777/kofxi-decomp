#include "symbols.h"

extern unsigned char g_9e9730;
extern unsigned short FUN_001a3420(int, int, int);
extern void FUN_0014e3f0(int, int);
extern int FUN_00336a10(int, int);
extern void FUN_003059e0(void *);
extern void FUN_003058e0(void);
extern void FUN_00312140(void);
extern void FUN_003121b0(void);
extern void FUN_003122a0(void);
extern char FUN_00306c90[];

/* FUN_00307170 0x307170, 480 bytes */
void FUN_00307170(void)
{
    int s = FUN_001a3420(g_9e9730, 0, 0) & 0xFFFF;
    if (s & 0x20) {
        FUN_0014e3f0(0x125, 0);
        FUN_00312140();
    } else if (s & 0x80) {
        FUN_0014e3f0(0x125, 0);
        FUN_003121b0();
    }
    FUN_003122a0();
    if (g_gameMode == 8) {
        if (s & 1) {
            FUN_0014e3f0(0x13E, 0);
            FUN_003058e0();
        } else if (FUN_00336a10(0x4000, (signed char)(g_9e9730 + 1)) != 0) {
            FUN_0014e3f0(0x13E, 0);
            FUN_003058e0();
        }
    } else if ((unsigned)(g_9e95c0 - 1) < 2) {
        if (s & 1) {
            FUN_0014e3f0(0x13E, 0);
            FUN_003058e0();
        } else if (FUN_00336a10(0x4000, (signed char)(g_9e9730 + 1)) != 0) {
            FUN_0014e3f0(0x13E, 0);
            FUN_003058e0();
        }
    } else {
        if (s & 8) {
            FUN_00305940();
        } else if (FUN_00336a10(0x4000, (signed char)(g_9e9730 + 1)) != 0) {
            FUN_0014e3f0(0x13E, 0);
            g_1dde818 = 0;
            FUN_003059e0(FUN_00306c90);
        }
    }
}
