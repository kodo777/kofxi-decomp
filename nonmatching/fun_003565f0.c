/* NON-MATCHING best attempt: best 91.1%: only ee4/ee8 global RMW ordering in case 1 differs (target: lw ee4, lw ee8, sw ee8, then ori 0x40 + sw ee4 after; ours stores ee4 before loading ee8). Tried separate |=, combined expr, temps, statement swaps; if/|| tails fixed with (a&0x80)||(a&0x40000) */
#include "symbols.h"

extern char *FUN_0018a040(int idx);
extern void array_setS16(short *arr, int idx, short val);
extern unsigned char g_1dfbed2;
extern unsigned char g_1dfbf00;
extern unsigned int g_1dfbee4;
extern unsigned int g_1dfbee8;

/* FUN_003565f0 0x3565F0, 528 bytes */
int FUN_003565f0(void)
{
    char *p;
    unsigned int t;

    switch (g_1dfbed2) {
    case 0:
        g_1dfbf00 = 1;
        g_1dfbed2 = g_1dfbed2 + 1;
        break;
    case 1:
        g_1dfbee4 = g_1dfbee4 | 0x01000000 | 0x40;
        g_1dfbee8 |= 1;
        g_sides[g_9e9720].i3c = 224;
        p = FUN_0018a040(g_9e9720);
        *(int *)(p + 1180) |= 0x60;
        array_setS16((short *)(p + 652), 0, 40);
        *(int *)(p + 1180) |= 0x200;
        if (g_sides[g_9e9720].b07 >= 15) {
            g_1dfbed2 = g_1dfbed2 + 1;
            if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 1;
            break;
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 2;
        break;
    case 2:
        if (g_sides[g_9e9720].b07 == 0) return 1;
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 1;
        break;
    }
    return 0;
}
