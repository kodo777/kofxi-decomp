#include "symbols.h"

extern unsigned short g_1dfbe92;
extern unsigned short g_1dfbe94;
extern char *g_3d4060;
extern char s_3d4c60[];
extern char s_3d4e10[];
extern char s_3d5250[];
extern char s_3d5310[];
extern char s_3d51c0[];
extern void FUN_0020e230(char *, int, int, int, int, int, int, int, int);

/* net_nameEntryDraw 0x3477D0, 608 bytes */
/* desc: Per-frame draw of the text entry screen with cursor, typed string and character grid. */
void net_nameEntryDraw(void)
{
    unsigned short a = g_1dfbe90;
    unsigned short b = g_1dfbe92;
    unsigned short c = g_1dfbe94;
    int i, d, e;
    unsigned short x, y;

    FUN_0020a460();
    FUN_0020e310(s_3d4c60, s_3d4e10);
    e = (c << 5) + 296;
    FUN_0020e230(s_3d4c60, 27, e, 64, 0, 0, 4, 0, 128);
    FUN_0020e230(s_3d4c60, 28, e, 64, 0, 0, 4, 0, 128);
    i = b;
    if (i < 90) {
        if (i < 45) {
            x = (i % 5) * 32 + 200;
            y = (i / 5) * 32 + 128;
        } else {
            x = (i % 5) * 32 + 392;
            y = ((i - 45) / 5) * 32 + 128;
        }
        FUN_0020e230(s_3d4c60, 29, x, y, 0, 0, 5, 0, 128);
        FUN_0020e230(s_3d4c60, 30, x, y, 0, 0, 5, 0, 128);
    } else {
        d = i - 90;
        FUN_0020e910(d, s_3d4c60, s_3d5250);
        FUN_0020e910(d, s_3d4c60, s_3d5310);
    }
    FUN_0020a660(4, 0);
    FUN_0020db00(304, 64, g_3d4060 + 544);
    FUN_0020a660(5, 0);
    net_drawCharGrid(a);
    FUN_0020e310(s_3d4c60, s_3d51c0);
}
