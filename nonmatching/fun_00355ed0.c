/* NON-MATCHING best attempt: best 99.7%: image byte-identical with g_sides[i].i3c/flags0c (one symbol keeps the store before the load). Only relocation names differ: D_009BDB8C/D_009BDB5C vs g_sides+0x3c/+0xc. 100% needs both aliases removed from calib/symbols.tsv, but matched fun_00355c40 still uses D_009BDB5C, so switch it to g_sides first. Mixed g_sides store + D_009BDB5C load loses the match (97.5%, store goes back into the delay slot). */
#include "symbols.h"
#include "scene.h"

extern unsigned char g_1dfbed2;
extern int g_1dfbee0;
extern int g_1dfbee4;
extern int g_1dfbee8;
extern int g_1dfbef4;
extern short g_1dfbf0a;
extern short g_9bda62;
extern short g_9bda64;
extern int FUN_0018a040(int);

/* FUN_00355ed0 0x355ED0, 304 bytes */
int FUN_00355ed0(void)
{
    int i;
    int r;
    switch (g_1dfbed2) {
    case 0:
        g_1dfbee4 |= 0x40;
        g_1dfbee8 = 7;
        g_1dfbf0a = -1;
        g_9bda64 = -1;
        g_9bda62 = -1;
        g_1dfbef4 = 0;
        g_1dfbed2 += 1;
        break;
    case 1:
        i = g_9e9720 ^ 1;
        g_sides[i].i3c = 0xE0;
        if (g_sides[i].flags0c & 0x100) {
            g_1dfbee0 |= 0x20;
            return 0;
        }
        r = FUN_0018a040(i);
        if ((g_1dfbee0 & 0x20) && (*(unsigned int *)(r + 0x494) & 1)) {
            return 1;
        }
        break;
    }
    return 0;
}
