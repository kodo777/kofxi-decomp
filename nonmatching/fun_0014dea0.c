/* NON-MATCHING attempt (code below is the 79.4% opt_propagation-off shape, structurally closer). 82.2% variant, no pragma:
   unsigned char v = 2.0f * rand_gameUnitFloat(); return ((unsigned char)(10 + (v >= 2 ? 0 : v)) | 0x100) | (a & ~0xFFF);
   Notes: best 82.2%.Parked 20261125 (3 att): optsweep peephole off + if-clamp int k -> 79.0%, + saved ternary -> 77.6% (extra andi v0/v1 pair, still addiu 10); opt_propagation off + 'int b = 10; if (k>=2) k=0; b+k' -> 79.4%: keeps 10 in v1 and emits addu (the K difference fixed) but li is single addiu not daddiu in bnezl delay slot + else arm, result in v1 not a0, final and/andi/ori order differs. Next: combine opt_propagation off with b declared in each arm / ternary form / peephole off together */
#include "symbols.h"

extern float rand_gameUnitFloat(void);

#pragma push
#pragma opt_propagation off
/* FUN_0014dea0 0x14DEA0, 176 bytes */
unsigned int FUN_0014dea0(unsigned int a)
{
    unsigned char v = 2.0f * rand_gameUnitFloat();
    int k = v;
    int b = 10;
    if (k >= 2) {
        k = 0;
    }
    return (a & ~0xFFF) | ((unsigned char)(b + k) | 0x100);
}
#pragma pop
