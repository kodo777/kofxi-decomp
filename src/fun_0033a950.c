#include "symbols.h"

/* fun_0033a950 0x33A950, 96 bytes */
/* desc: Refills the two health values of every present member to 0x70 and then resets their other per-member values. */
void practice_resetMemberHealth(void)
{
    int i, j;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            if (g_sides[i].member[j].s08 >= 0) {
                g_sides[i].member[j].s08 = 0x70;
                g_sides[i].member[j].s0a = 0x70;
            }
        }
    }
    practice_resetMemberSubValues();
}
