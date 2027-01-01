#include "symbols.h"
extern int com_isAttackInRange(int a, int b);

/* com_isMemberAttackInRange 0x183570, 144 bytes */
/* desc: Tests whether any of a side's three member actors passes the attack range check against the given actor. */
int com_isMemberAttackInRange(int arg0, int arg1)
{
    int i;
    for (i = 0; i < 3; i++) {
        int *p = g_sides[arg1].memberPtr[i];
        if (p != 0 && com_isAttackInRange(p[4], arg0) != 0) {
            return 1;
        }
    }
    return 0;
}
