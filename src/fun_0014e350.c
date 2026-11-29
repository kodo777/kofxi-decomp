#include "symbols.h"
int FUN_001b9370(int a);
void FUN_001ba088(int a, int b);
int FUN_001ba138(int a);
void FUN_001bb010(int a, int b);

extern int g_8fe4c0;

/* snd_stepBgmFadeOut 0x14E350, 160 bytes */
/* desc: lowers the BGM player volume by 5 per call, stops it and returns 1 when silent */
int snd_stepBgmFadeOut(void)
{
    if (FUN_001b9370(g_8fe4c0) == 3) {
        long v =FUN_001ba138(g_8fe4c0);
        FUN_001ba088(g_8fe4c0, v - 5);
        if (v < -800) {
            FUN_001bb010(g_8fe4c0, 1);
            return 1;
        }
        return 0;
    }
    FUN_001bb010(g_8fe4c0, 1);
    return 1;
}
