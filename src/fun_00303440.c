#include "symbols.h"

extern int g_1cb0c68;
extern void FUN_00341c70(void);
extern void FUN_00303260(void);

/* FUN_00303440 0x303440, 64 bytes */
void FUN_00303440(void)
{
    if (g_gameMode == 10) {
        FUN_00341c70();
    }
    FUN_00303260();
    g_1cb0c68 = 0;
}
