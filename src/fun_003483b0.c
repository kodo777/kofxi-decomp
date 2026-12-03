#include "symbols.h"

extern char *g_3d4060;
extern void FUN_0020df80(void *a, void *b);

/* net_serverSelectDraw 0x3483B0, 416 bytes */
/* desc: Draw task of the server selection screen with its five named entry rows. */
void net_serverSelectDraw(void)
{
    int i;
    int off;
    char *a;
    char *b;
    int y;
    char *c;

    FUN_0020a460();
    if (g_1de4378 < 10) {
        FUN_0020e910(g_1de4378 % 5, s_3d53d0, s_3d5670);
    } else {
        FUN_0020e910(g_1de4378, s_3d53d0, s_3d5670);
    }
    FUN_0020e910(g_1de4378, s_3d53d0, s_3d56f0);
    FUN_0020e310(s_3d53d0, s_3d5580);
    i = 0;
    off = 0;
    a = s_3d57e0;
    b = s_3d5830;
    y = 96;
    c = s_3d5880;
    for (; i < 5; i++) {
        if (g_3d4060[off] != 72) {
            FUN_0020df80(s_3d53d0, a);
            FUN_0020df80(s_3d53d0, b);
        } else {
            FUN_0020a660(3, 5 - i);
            FUN_0020db00(160, y, g_3d4060 + off + 64);
            FUN_0020df80(s_3d53d0, c);
        }
        off += 96;
        a += 16;
        b += 16;
        y += 56;
        c += 16;
    }
}
