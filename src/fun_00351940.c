#include "symbols.h"

extern int g_1dfbe80;                 /* 0x1DFBE80 */
extern void FUN_00350d80(void);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00351970(void);

/* FUN_00351940 0x351940, 48 bytes */
void FUN_00351940(int a0)
{
    g_1dfbe80 = a0;
    FUN_00350d80();
    FUN_002099d0(FUN_00351970);
}
