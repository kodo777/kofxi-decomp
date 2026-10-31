#include "symbols.h"

extern unsigned char g_9bdb10;

/* FUN_0019eaf0 0x19EAF0, 64 bytes */
void FUN_0019eaf0(void)
{
    g_sides[0].b0a = 1;
    g_sides[1].b0a = 1;
    g_9bdb10 |= 3;
    g_sides[0].b50 = 0;
    g_sides[1].b50 = 0;
}
