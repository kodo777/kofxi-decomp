#include "symbols.h"

extern char D_3D5930[];
extern char s_3d61f0[], s_3d5bf0[], s_3d6330[], s_3d6380[], s_3d63b0[], s_3d63e0[];
extern char s_3d6290[], s_3d5f60[], s_3d6420[], s_3d6440[];
extern void FUN_0020e800(int a, char *b, char *c, int d);

/* net_optionMenuDraw 0x348bb0, 400 bytes */
/* desc: Display task for the option menu that is paired with net_optionMenuLoop. */
void net_optionMenuDraw(void)
{
    FUN_0020a460();
    if ((unsigned)(g_1dfbea9 - 1) < 2U) {
        FUN_0020e910(g_1de4378, D_3D5930, s_3d61f0);
        FUN_0020e310(D_3D5930, s_3d5bf0);
        FUN_0020e4c0(g_1dfbea8, D_3D5930, s_3d6330);
        FUN_0020e4c0(g_1dfbea9, D_3D5930, s_3d6380);
        FUN_0020e4c0(g_1dfbeaa, D_3D5930, s_3d63b0);
        FUN_0020e4c0(g_1dfbeab, D_3D5930, s_3d63e0);
    } else {
        FUN_0020e910(g_1de4378, D_3D5930, s_3d6290);
        FUN_0020e310(D_3D5930, s_3d5f60);
        FUN_0020e4c0(g_1dfbea8, D_3D5930, s_3d6330);
        FUN_0020e4c0(g_1dfbea9, D_3D5930, s_3d6380);
    }
    if (g_1de4378 == 1) {
        FUN_0020e790((int)D_3D5930, (unsigned short *)s_3d6420, 90);
        FUN_0020e800(g_1dfbea8, D_3D5930, s_3d6440, 90);
    }
}
