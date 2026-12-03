#include "symbols.h"

/* net_categorySelectDraw 0x34B230, 208 bytes */
/* desc: Draw task of the category screen showing the six category counts. */
void net_categorySelectDraw(void)
{
    int i;
    FUN_0020a460();
    FUN_0020e910(g_1dedd90 + 4, s_3d7720, s_3d7b50);
    FUN_0020e310(s_3d7720, s_3d7950);
    for (i = 0; i < 6; i++) {
        int v = g_1de42c0[i];
        if (v >= 0) {
            FUN_0020e500(v, 4, s_3d7720, (unsigned short *)(s_3d7c30 + i * 16));
        } else {
            FUN_0020e500(0, 4, s_3d7720, (unsigned short *)(s_3d7c30 + i * 16));
        }
    }
}
