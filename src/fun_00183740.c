#include "symbols.h"

extern int com_isMemberAttackInRange(int a, int b);
extern int com_isExtraAttackInRange(int a, int b);
extern int com_isSlotAttackInRange(int a, int b);

/* fun_00183740 0x183740, 112 bytes */
/* desc: Combines the member, extra and slot attack range checks. */
int com_isAnyAttackInRange(int a, int b)
{
    if (com_isMemberAttackInRange(a, b)) {
        return 1;
    }
    if (com_isExtraAttackInRange(a, b)) {
        return 1;
    }
    return com_isSlotAttackInRange(a, b) != 0;
}
