/* NON-MATCHING best attempt: best 94.1%: target copies arg a0 into s0 before the switch and keeps switch value in a0; ours loads switch value into a1 and copies s0 only in case 0. Tried u8 param, register local, local st copy, if/case reorder, (unsigned char) casts */
#include "symbols.h"

extern signed char g_9bd9a0;
extern char g_3d0a18[];
extern char g_403ec8[];
extern char g_1dc7010[];
extern char g_1dc0410[];
int FUN_0018e810(int a);
void FUN_0018efc0(int a, char *b, char *c, char *d, int e);
void FUN_003036d0(char *a);
int FUN_00303610(char *a);

/* FUN_00321490 0x321490, 320 bytes */
int FUN_00321490(int a)
{
    int st = g_9bd9a0;
    switch (st) {
    case 0:
        if (FUN_0018e810((unsigned char)a)) {
            FUN_0018efc0((unsigned char)a, g_3d0a18, g_1dc7010, g_1dc0410, 0x4000);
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
