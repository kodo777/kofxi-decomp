#include "symbols.h"
#include "challenge.h"

void FUN_003536a0(void);

/* FUN_00354360 0x354360, 144 bytes */
void FUN_00354360(void)
{
    FUN_0015c2f0();
    FUN_00156380((int)FUN_0030da70);
    FUN_0014b030();
    FUN_0033ba10();
    FUN_003536a0();
    if (g_challenge.b00 == 0x13) {
        g_challenge.b0a = 0xC;
        FUN_0013b720();
    }
    FUN_00305940();
    g_9bdad8 = 1 << (g_9e9720 ^ 1);
}
