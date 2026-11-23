/* NON-MATCHING best attempt: best 89.2%: making c a reassigned uchar PARAM (FUN(unsigned a, unsigned char c){ c = 42; switch... c += 2/1 }) stops the constant folding (66.5% -> 89.2%; ushort local+casts and a static inline add helper still folded). Remaining: case compare order is target 4,3,2 vs ours 2,4,3, and the case-4 arm sits at the end (beql to join). Next: reorder case labels / if-chain with the param, or c as int param */
#include "symbols.h"

/* FUN_0014d9e0 0x14D9E0, 96 bytes */
unsigned FUN_0014d9e0(unsigned a, unsigned char c)
{
    c = 42;
    switch ((unsigned char)a) {
    case 4: c += 2; break;
    case 3: c += 1; break;
    case 2: break;
    }
    return (a & ~0xFFF) | (c | 0x200);
}
