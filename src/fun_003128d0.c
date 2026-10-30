#include "symbols.h"

/* FUN_003128d0 0x3128D0, 48 bytes */
float FUN_003128d0(int a)
{
    return g_trigTable360[(a + 0x7FFF + 0xCA1) % 360];
}
