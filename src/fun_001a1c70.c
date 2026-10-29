#include "symbols.h"

extern void FUN_00301fd0(void);
extern void FUN_00341080(void);
extern void FUN_0033ba10(void);

/* FUN_001a1c70 0x1A1C70, 160 bytes */
void FUN_001a1c70(void)
{
    g_gameMode = GM_ARCADE;
    g_9e9738 = 0;
    g_9e9770 = 0;
    g_9e9758 = 0;
    g_9e9750 = 0;
    g_9e9760 = 0;
    g_9be4a0 = 0;
    g_9be498 = 0;
    g_9e9748 = 0;
    g_9bd590 = 0;
    g_9e95c0 = 0;
    g_9e95c8 = 0;
    FUN_00301fd0();
    FUN_00341080();
    FUN_0033ba10();
    g_9bda58[0] = 0;
    g_9bda58[1] = 0;
}
