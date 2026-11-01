#include "symbols.h"

extern void FUN_001284a8(char *, ...);
extern char s_3dcdb8[];
extern unsigned short g_415cf8;

/* FUN_0014a9c0 0x14A9C0, 64 bytes */
void FUN_0014a9c0(void)
{
    FUN_001284a8(s_3dcdb8);
    g_415cf8 += 1;
}
