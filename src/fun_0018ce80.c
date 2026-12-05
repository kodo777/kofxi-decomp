#include "symbols.h"

extern int versus_clampedDiff(int a);
extern void side_clampStockGauge(int a, int b, int c);

/* actor_applyPendingStockGains 0x18CE80, 400 bytes */
/* desc: Moves the actor's pending gauge gains into its side's two stock gauges and clamps each result. */
void actor_applyPendingStockGains(Actor *o)
{
    int i;
    int j;
    char *row = ((char *)o) + 0x4a6;
    int side;
    char *sp;
    side = (unsigned char)((o->id & 0xc) >> 2);
    sp = (char *)&g_sides[0] + side * 0x248;

    for (i = 0; i < 2; i++) {
        short *p;
        for (j = 0, p = (short *)row; j < 3; j++) {
            if (i == 0) {
                if (g_gameMode == 13 && versus_clampedDiff(side) >= 5) {
                    p[0x34 / 2] = 0;
                }
                if (!(o->restrictFlags & 0x4000000)) {
                    *(int *)(sp + 0x38) += p[0x34 / 2];
                } else {
                    if (p[0x34 / 2] <= 0) {
                        *(int *)(sp + 0x38) += p[0x34 / 2];
                    }
                }
                p[0x34 / 2] = 0;
            } else {
                if (g_gameMode == 13 && versus_clampedDiff(side) >= 3) {
                    p[0x34 / 2] = 0;
                }
                *(int *)(sp + 0x38) += p[0x34 / 2];
                p[0x34 / 2] = 0;
            }
            side_clampStockGauge(i, j, side);
            p++;
        }
        row += 6;
        sp += 4;
    }
}
