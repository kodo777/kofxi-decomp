/* NON-MATCHING best attempt: best 63.8%: scheduling-only (target interleaves lui/addiu/addu of 3 bases; ours emits lui a0,lui v1 first). Parked retry also tried: inline a*0xA0 per store, halfword-array index (&g)[a*0x50], volatile casts on stores 2-3: all byte-identical 63.8%, the codegen is insensitive to these. Needs the struct pass (base likely 0x9be8c0, stride 0xA0, fields +0x12/+0x1c/+0x24). */
/* NON-MATCHING best attempt: 63.8% best: only instruction scheduling of the 3rd lui/addiu/addu differs (target interleaves lui v1 later). Tried store permutations, unsigned off, struct-array form (worse), inline a*0xA0 per store, halfword-array index (&g)[a*0x50], volatile casts on stores 2-3 (all identical 63.8%). */
#include "symbols.h"

/* FUN_001a3130 0x1A3130, 80 bytes */
void FUN_001a3130(unsigned char a)
{
    unsigned off = a * 0xA0;
    *(unsigned short *)((char *)&g_9be8d2 + off) = 0;
    *(unsigned short *)((char *)&g_9be8e4 + off) = 0;
    *(unsigned short *)((char *)&g_9be8dc + off) = 0;
}
