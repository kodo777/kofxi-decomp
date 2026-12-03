#include "symbols.h"

/* net_drawEntryTableWide 0x34B6C0, 432 bytes */
extern unsigned short g_1dfbe92;
extern char *g_3d4070;
extern char s_3d7ec0[], s_3d8250[], s_3d8300[], s_3d8380[], s_3d83b0[];
extern void FUN_0020e370(int, int, int, char *, char *);
extern void FUN_0020e440(int, int, char *, char *);
extern void FUN_0020de20(int, int, int, char *);
extern void FUN_0020dda0(int, int, char *);

/* desc: Draws the 20-row g_3d4070 table with a different, five-column layout. */
void net_drawEntryTableWide(void)
{
    int i;
    int off, j, y;
    int v = g_1dfbe92;
    FUN_0020a460();
    FUN_0020a660(5, 0);
    FUN_0020e310(s_3d7ec0, s_3d8250);
    FUN_0020e910(v, s_3d7ec0, s_3d8300);
    FUN_0020e370(20, 0, 16, s_3d7ec0, s_3d8380);
    i = 0;
    off = 0;
    j = 0;
    y = 0x68;
    for (; i < 20; i++) {
        char *p = g_3d4070 + off;
        if (*(int *)(p + 0x40) != 0) {
            if (*(int *)(p + 0x50) != 0) {
                FUN_0020e440(0, j, s_3d7ec0, s_3d83b0);
            }
            FUN_0020de20(3, 0x40, y, g_3d4070 + off + 0x78);
            FUN_0020dda0(0x80, y, g_3d4070 + off + 0x58);
            FUN_0020de20(5, 0x110, y, g_3d4070 + off + 0xB8);
            FUN_0020de20(5, 0x170, y, g_3d4070 + off + 0xD8);
            FUN_0020de20(6, 0x1E0, y, g_3d4070 + off + 0x98);
        }
        off += 0x118;
        j += 16;
        y += 16;
    }
}
