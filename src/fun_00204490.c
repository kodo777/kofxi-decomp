#include "symbols.h"
#include "menuctx.h"

/* FUN_00204490 0x204490, 128 bytes */
extern unsigned short g_39a160[];
extern char s_399c80[];
extern void FUN_00204480(int a0, int a1, char *a2);

void FUN_00204490(void)
{
    int i;
    for (i = 0; i < 8; i++) {
        unsigned short *p = &g_39a160[(i + 30) * 2];
        FUN_00204480(p[0], p[1], s_399c80 + (*(unsigned char *)((char *)g_menuCtx + i + 0x4F1) + 0x54) * 12);
    }
}
