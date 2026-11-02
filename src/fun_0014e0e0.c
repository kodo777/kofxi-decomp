#include "symbols.h"

extern void FUN_0014dfb0(int a, unsigned char b, int c);
extern unsigned char g_415cd8;

/* FUN_0014e0e0 0x14E0E0, 80 bytes */
void FUN_0014e0e0(void)
{
    g_415cd8 = g_415cd8 & 1;
    FUN_0014dfb0(0x13F, g_415cd8 + 22, 0);
    g_415cd8 = g_415cd8 + 1;
}
