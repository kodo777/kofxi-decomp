#include "symbols.h"
extern int FUN_00183340(int a, int b);

/* com_isSlotAttackInRange 0x183690, 176 bytes */
/* desc: Tests whether any actor in a side's 8 or 16 object slots passes the attack range check against the given actor. */
int com_isSlotAttackInRange(int arg0, int arg1)
{
    int i = 0;
    int *q = (int *)&g_sides[arg1];
    for (; i < (g_settings.arcadeMode == 1 ? 8 : 16); q++, i++) {
        int *p = (int *)q[0x40];
        if (p != 0 && FUN_00183340(p[4], arg0) != 0) {
            return 1;
        }
    }
    return 0;
}
