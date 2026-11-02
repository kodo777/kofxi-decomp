#include "symbols.h"

extern void FUN_0014dfb0(int a, unsigned char b, int c);
extern unsigned char g_415ce0;

/* FUN_0014e130 0x14E130, 80 bytes */
void FUN_0014e130(void)
{
    g_415ce0 = g_415ce0 & 1;
    FUN_0014dfb0(0x13E, g_415ce0 + 24, 1);
    g_415ce0 = g_415ce0 + 1;
}
