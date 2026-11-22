/* NON-MATCHING best attempt: best 85.9%: target keeps const 1 in a1 (daddiu a1,zero,1) and does addu a1+(u8)(v*2). Retry 20261122 (3 att): bitfield struct by value {lo:8,hi:4,rest:20} -> goes through stack (a.hi=1 does emit daddiu reg,zero,1, so a bitfield store of const 1 is a lead: try a union{u32 w; struct bits} local returned as .w); lo=v*2; lo+=1 -> 81.8%; nested static inlines mk(a,u8 base,u8 x)/sel(a,u8 i) with base=1 -> 81.8% (folded). Code below is the 85.9% attempt. */
#include "symbols.h"

extern float FUN_0019f230(void);

/* FUN_0014ddf0 0x14DDF0, 176 bytes */
unsigned int FUN_0014ddf0(unsigned int a)
{
    unsigned char v = (unsigned char)(4.0f * FUN_0019f230());
    if (v >= 4) {
        v = 0;
    }
    return (a & ~0xFFF) | ((unsigned char)(1 + (unsigned char)(v * 2)) | 0x100);
}
