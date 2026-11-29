#include "symbols.h"

extern int com_tryRecoveryRollDir4(int a);
extern int com_tryRecoveryRollDir8(int a);

/* com_tryRecoveryRoll 0x13C750, 64 bytes */
/* desc: Tries the two directional two-button roll inputs in turn and returns whether either was issued. */
int com_tryRecoveryRoll(int a)
{
    if (com_tryRecoveryRollDir4(a) != 0) {
        return 1;
    }
    return com_tryRecoveryRollDir8(a) != 0;
}
