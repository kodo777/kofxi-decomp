#include "symbols.h"

extern int com_checkRangeOpDone(int a, int b, int c);
extern void com_replayPreviousOp(int a, int b, int c);

/* fun_00140ab0 0x140AB0, 96 bytes */
/* desc: Script op setup that keeps replaying the previous action op while the range check for operand 6 is not yet met. */
void com_startRangeWaitOp(int a, int b)
{
    if (com_checkRangeOpDone(6, a, b) == 0) {
        com_replayPreviousOp(a, b, 1);
    }
}
