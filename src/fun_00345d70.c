#include "symbols.h"

extern int g_1dfbe80;                 /* 0x1DFBE80 */
extern int g_1dfbe84;                 /* 0x1DFBE84 */
extern int g_1dfbe88;                 /* 0x1DFBE88 */
extern unsigned short g_1dfbe92;      /* 0x1DFBE92 */
extern void FUN_00345cf0(void);
extern void FUN_002099d0(void (*fn)(void));

/* FUN_00345d70 0x345D70, 64 bytes */
void FUN_00345d70(int a0, int a1, short a2, short a3)
{
    g_1dfbe80 = a0;
    g_1dfbe84 = a1;
    g_1dfbe90 = a2;
    g_1dfbe92 = a3;
    g_1dfbe88 = g_92f788;
    FUN_002099d0(FUN_00345cf0);
}
