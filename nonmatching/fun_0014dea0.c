/* NON-MATCHING best attempt: best 82.2%: target keeps const 10 in v1 (li in both if arms) and does addu a0,v1,a0 after clamp; ours folds to addiu. Retry 20261123 (3 att): union{u32 w; bitfield lo:8,hi:4,rest:20} local -> stack spill, 69.3%; ternary 10+(v>=2?0:v) -> 82.2% (best, code below; clamp leaves v in v1 not a0, bnez not bnezl); swapping or operands: no change. Untried: constant from a global/struct table field, loop/switch shapes */
#include "symbols.h"

extern float FUN_0019f230(void);

/* FUN_0014dea0 0x14DEA0, 176 bytes */
unsigned int FUN_0014dea0(unsigned int a)
{
    unsigned char v = 2.0f * FUN_0019f230();
    return ((unsigned char)(10 + (v >= 2 ? 0 : v)) | 0x100) | (a & ~0xFFF);
}
