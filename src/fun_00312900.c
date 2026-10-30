#include "symbols.h"

/* FUN_00312900 0x312900, 48 bytes */
float FUN_00312900(int a)
{
    return g_trigTable360[(a + 0x7FFF + 0xCFB) % 360];
}
