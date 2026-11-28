#include "symbols.h"
float FUN_003128d0(int a);
float FUN_00312900(int a);

/* FUN_003128d0 0x3128D0, 48 bytes */
float FUN_003128d0(int a)
{
    return g_trigTable360[(a + 0x7FFF + 0xCA1) % 360];
}
/* FUN_00312900 0x312900, 48 bytes */
float FUN_00312900(int a)
{
    return g_trigTable360[(a + 0x7FFF + 0xCFB) % 360];
}
