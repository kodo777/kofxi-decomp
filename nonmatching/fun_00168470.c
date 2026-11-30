/* NON-MATCHING best attempt: best 99.8% (saved). retry2 tried: ushort r + early return (34%), if/else r=0 (95.2%), if(r){if(call)r=0;}else return 0; return r (95.6%: first beqzl v0=0 now MATCHES, but inner if becomes beqzl v0,+move v0,s0 instead of beqz/nop/move s0,zero). Combine: need else-return outer with a non-likely inner branch (try temp for call result, or r as ushort in that shape) */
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
            r = 0;
        }
        return r;
    }
    return 0;
}
