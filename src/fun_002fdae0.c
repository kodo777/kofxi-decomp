#include "symbols.h"

extern void FUN_002099d0(void *);
extern unsigned char g_1cb0c40;
extern void *g_1dfbe80;

/* FUN_002fdae0 0x2FDAE0, 96 bytes */
void FUN_002fdae0(void)
{
    g_1cb0c40 |= 1;
    (*(volatile unsigned short *)&g_1dfbe90)--;
    if ((*(volatile unsigned short *)&g_1dfbe90) == 0) {
        FUN_002099d0(g_1dfbe80);
    }
}
