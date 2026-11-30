/* NON-MATCHING best attempt: best 85.9%: parked tier 20261126 (3 att): optsweep hint is wrong for this row, '#pragma no_branch_likely on' gives 78.2% (target uses bc1tl/bnezl; drop it); plain local 'u8 base=1' -> 85.9% (folded to addiu +1); static inline add8(u8 x,u8 y){return y+x;} called add8(v*2,1) -> 85.9% (folded). Target has sll a0=v*2 and daddiu a1,zero,1 in arg regs, and andi v0,v1 copies v on both paths, so a non-inlined-looking arg pass of (v*2, 1): untried: an inline with more params/statements, the 1 coming from a global const/enum or a struct field, a u64/long arg, the union{u32 w; bits} return */
#include "symbols.h"

extern float rand_gameUnitFloat(void);

static inline unsigned char add8(unsigned char x, unsigned char y)
{
    return y + x;
}

/* FUN_0014ddf0 0x14DDF0, 176 bytes */
unsigned int FUN_0014ddf0(unsigned int a)
{
    unsigned char v = (unsigned char)(4.0f * rand_gameUnitFloat());
    if (v >= 4) {
        v = 0;
    }
    return (a & ~0xFFF) | (add8(v * 2, 1) | 0x100);
}
