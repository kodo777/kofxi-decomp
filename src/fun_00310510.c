#include "symbols.h"

/* scene_GamePlayAddWinBonus 0x310510, 288 bytes */
/* desc: Adds bonus values to the winning side's totals from the member's remaining value and a counter. */
void scene_GamePlayAddWinBonus(int *p, int mul)
{
    int n;
    short *e = ((short (*)[16])((char *)p + 0x154))[((unsigned char *)p)[0x28]];

    p[0x54 / 4] += (*e * 100 / 112) * 300;
    if (*e == 112) {
        p[0x5C / 4] += 0x493E0;
    }
    p[0x58 / 4] += 100000;
    n = g_9bda60.seconds;
    if (n >= 90) {
        mul = 1000;
    } else if (n >= 80) {
        mul = 600;
    } else if (n >= 60) {
        mul = 400;
    } else if (n >= 40) {
        mul = 300;
    } else if (n >= 20) {
        mul = 2000;
    } else if (n >= 0) {
        mul = 100;
    }
    p[0x60 / 4] += n * mul;
}
