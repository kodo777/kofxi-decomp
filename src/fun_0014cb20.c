#include "symbols.h"
void FUN_001b4a30(int a, int b);
void FUN_001bb010(int a, int b);
void FUN_001bc0e0(int a, void (*f)(void));

extern int g_8fe4c0;
void snd_setBgmTrackVolume(void);
void FUN_005072c0(void);

/* FUN_0014cb20 0x14CB20, 96 bytes */
void FUN_0014cb20(void)
{
    snd_setBgmTrackVolume();
    FUN_001bb010(g_8fe4c0, 1);
    FUN_001b4a30(g_8fe4c0, 0);
    FUN_001bc0e0(g_8fe4c0, FUN_005072c0);
    FUN_001bb010(g_8fe4c0, 0);
}
