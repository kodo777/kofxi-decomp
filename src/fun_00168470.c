/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define actor_isMoveSealed FUN_001667f0_shared_h
#include "symbols.h"
#undef actor_isMoveSealed

extern int actor_getMoveCancelCondition(int, int, int);
extern int actor_isMoveSealed(int, int, int, int);

/* fun_00168470 0x168470, 112 bytes */
/* desc: Returns the cancel condition for a move, or 0 when there is none or actor_isMoveSealed rejects the move. */
int actor_getUnsealedMoveCancel(int a0, int a1)
{
    int r = actor_getMoveCancelCondition(a0, a1, 0) & 0xFFFF;

    if (r != 0) {
        if (actor_isMoveSealed(a0, a1, r, 0) != 0) {
            return 0;
        }
        return r;
    }
    return 0;
}
