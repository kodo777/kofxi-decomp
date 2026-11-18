/* NON-MATCHING best attempt: best 0.6%: skeleton only. Row = 16-byte thunk (matches 100%, scene_change(FUN_0030e8d0,p)) + 4256-byte scene init at 0x30e8d0 (40 calls, 2 jump tables at 0x4036a0/0x403680, 4x player-slot loop with unrolled zeroing, fpu constants, many undeclared globals). Body not reconstructed; needs split into thunk + body and a struct-recovery pass first. */
#include "symbols.h"

void FUN_0030e8d0(int p);

/* FUN_0030e8c0 0x30E8C0: thunk, registers the scene function at 0x30E8D0 */
void FUN_0030e8c0(int p)
{
    scene_change(FUN_0030e8d0, p);
}

/* 0x30E8D0 scene init: skeleton only */
void FUN_0030e8d0(int p)
{
}
