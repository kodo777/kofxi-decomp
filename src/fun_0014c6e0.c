#include "symbols.h"
extern void FUN_0014b8a0(int, int);
extern unsigned char FUN_0014c760(void);
extern void FUN_001284a8(char *);
extern void FUN_001b3fa8(void);

/* fun_0014c6e0 0x14C6E0, 128 bytes */
/* desc: Runs the per-frame sound update: bank loading, option changes and sound slot upkeep. */
void snd_updateFrame(void)
{
    FUN_0014b8a0(0, 0);
    snd_stepMatchBankLoad();
    snd_applySoundOptions();
    if (FUN_0014c760() != 14) {
        FUN_001284a8(s_3dcf10);
    }
    if (g_415d10 != 0) {
        g_415d10 -= 1;
    }
    FUN_001b3fa8();
}
