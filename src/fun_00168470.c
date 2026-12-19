/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define actor_isMoveSealed FUN_001667f0_shared_h
#include "symbols.h"
#undef actor_isMoveSealed

extern int FUN_00164c60(int, int, int);
extern int actor_isMoveSealed(int, int, int, int);

/* fun_00168470 0x168470, 112 bytes */
int FUN_00168470(int a0, int a1)
{
    int r = FUN_00164c60(a0, a1, 0) & 0xFFFF;

    if (r != 0) {
        if (actor_isMoveSealed(a0, a1, r, 0) != 0) {
            return 0;
        }
        return r;
    }
    return 0;
}
