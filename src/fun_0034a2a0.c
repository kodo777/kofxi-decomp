#include "symbols.h"

/* net_recentListSelectDraw 0x34A2A0, 448 bytes */
extern char s_3d6f70[], s_3d7170[], s_3d71e0[], s_3d7270[], s_3d7300[], s_3d7320[], s_3d7340[];
extern void FUN_0020e370(int, int, int, char *, char *);
extern void FUN_0020eaa0(int, int, int, int, char *, char *);
extern void FUN_0020e990(char *, char *, int, int, int);
extern void FUN_0020dda0(int, int, char *);

/* desc: Draws the 20-entry recent list with names and flags for net_recentListSelectLoop. */
void net_recentListSelectDraw(void)
{
    int i;
    int off, j;
    int y;
    FUN_0020a460();
    FUN_0020e310(s_3d6f70, s_3d7170);
    FUN_0020e370(20, 0, 16, s_3d6f70, s_3d71e0);
    FUN_0020eaa0(g_1de4378 % 20, 20, 0, 16, s_3d6f70, s_3d7270);
    i = 0;
    off = 0;
    j = 0;
    y = 0x68;
    {
        for (; i < 20; i++) {
            unsigned char *p = (unsigned char *)g_3d4098 + off;
            if (*p != 0) {
                FUN_0020e990(s_3d6f70, s_3d7300, p[1] & 1, 0, j);
                FUN_0020e990(s_3d6f70, s_3d7320, ((unsigned char *)(g_3d4098 + off))[1] & 2, 0, j);
                FUN_0020a660(5, 0);
                FUN_0020dda0(0x60, y, g_3d4098 + off + 2);
            } else {
                FUN_0020e990(s_3d6f70, s_3d7300, 0, 0, j);
                FUN_0020e990(s_3d6f70, s_3d7320, 0, 0, j);
            }
            off += 0x22;
            j += 16;
            y += 16;
        }
    }
    FUN_0020e910(g_1de4378, s_3d6f70, s_3d7340);
}
