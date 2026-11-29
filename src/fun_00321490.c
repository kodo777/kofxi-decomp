#include "symbols.h"

extern signed char g_9bd9a0;
extern char g_3d0a18[];
extern char g_403ec8[];
extern char g_1dc7010[];
extern char g_1dc0410[];
int FUN_0018e810(unsigned char a);

/* FUN_00321490 0x321490, 320 bytes */
int FUN_00321490(int a)
{
    int st = g_9bd9a0;
    switch (st) {
    case 0:
        if (FUN_0018e810(a)) {
            FUN_0018efc0((unsigned char)a, (int *)g_3d0a18, g_1dc7010, g_1dc0410, (char *)0x4000);
            g_9bd9a0++;
        }
        break;
    case 1:
        FUN_003036d0(g_3d0a18);
        g_9bd9a0++;
        break;
    case 2:
        if (g_3663c0 == -1) {
            g_9bd9a0 = st + 1;
        }
        break;
    case 3:
        if (FUN_00303610(g_403ec8)) {
            g_9bd9a0++;
        }
        break;
    case 4:
        g_9bd9a0 = 0;
        return 1;
    default:
        g_9bd9a0 = 0;
        break;
    }
    return 0;
}
