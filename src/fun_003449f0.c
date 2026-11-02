#include "symbols.h"

extern char s_4050a0[];
extern void FUN_001a81e8(char *s, int b);
extern void FUN_00345b20(int);
extern void FUN_00344a30(int);

/* FUN_003449f0 0x3449F0, 64 bytes */
void FUN_003449f0(void)
{
    FUN_001a81e8(s_4050a0, 0);
    FUN_00156350((int)FUN_00345b20, (SceneFn)FUN_00344a30);
}
