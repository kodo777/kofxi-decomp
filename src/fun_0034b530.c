#include "symbols.h"

/* net_drawEntryTable 0x34B530, 400 bytes */
extern unsigned short g_1dfbe92;
extern char *g_3d4070;
extern char s_3d7ec0[], s_3d80f0[], s_3d8180[], s_3d8230[];
extern void FUN_0020e370(int, int, int, char *, char *);
extern void FUN_0020e440(int, int, char *, char *);
extern void FUN_0020de20(int, int, int, char *);
extern void FUN_0020dda0(int, int, char *);
extern char s_3d8200[];

/* desc: Draws a 20-row table of text columns from the g_3d4070 records. */
void net_drawEntryTable(void)
{
    int i;
    int off, j, y;
    int v = g_1dfbe92;
    FUN_0020a460();
    FUN_0020a660(5, 0);
    FUN_0020e310(s_3d7ec0, s_3d80f0);
    FUN_0020e910(v, s_3d7ec0, s_3d8180);
    FUN_0020e370(20, 0, 16, s_3d7ec0, s_3d8200);
    i = 0;
    off = 0;
    j = 0;
    y = 0x68;
    for (; i < 20; i++) {
        char *p = g_3d4070 + off;
        if (*(int *)(p + 0x40) != 0) {
            if (*(int *)(p + 0x50) != 0) {
                FUN_0020e440(0, j, s_3d7ec0, s_3d8230);
            }
            FUN_0020de20(3, 0x60, y, g_3d4070 + off + 0x78);
            FUN_0020dda0(0xB0, y, g_3d4070 + off + 0x58);
            FUN_0020de20(6, 0x150, y, g_3d4070 + off + 0xF8);
            FUN_0020de20(6, 0x1C0, y, g_3d4070 + off + 0x98);
        }
        off += 0x118;
        j += 16;
        y += 16;
    }
}
