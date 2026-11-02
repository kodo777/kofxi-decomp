#include "symbols.h"

extern void FUN_0033ac10(void);

/* fun_0033a950 0x33A950, 96 bytes */
void FUN_0033a950(void)
{
    int i, j;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            if (g_sides[i].member[j].s08 >= 0) {
                g_sides[i].member[j].s08 = 0x70;
                *(short *)&g_sides[i].member[j].pad0a[0] = 0x70;
            }
        }
    }
    FUN_0033ac10();
}
