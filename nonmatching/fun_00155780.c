/* NON-MATCHING best attempt: best 59.2%: LEAD: wrapping the body in a static inline helper(unsigned char s) called as helper(side) from void f(int side) makes CW emit the target's arg copy (move sN,a0 then andi 0xff), i.e. the s1 copy is an inlined u8 param. Attempt 3 nested a second inline (body after the call, param u8 -> target's move v0,s0) but CW refused the nested inline and emitted a call (21.5%). Next: one inline impl(unsigned char s) holding the whole body incl. FUN_0019f740(s) (no nested inline), body uses s directly or an int copy; struct fields by g_sides[s].x and (char*)&g_sides[0].pad4c + s*0x248. int side & 0xFF with plain body = 54.9%. */
#define FUN_00155780 FUN_00155780_symbols_h
#include "symbols.h"
#include "scene.h"
#undef FUN_00155780

extern unsigned char g_9bd9d8;
extern void FUN_0019f740(int a);
extern void FUN_001307e0(int a, int b);
extern void FUN_0014e0e0(void);

static inline void FUN_00155780_body(unsigned char s)
{
    int bit;
    bit = 1 << s;
    g_9bdb10 |= (unsigned char)bit;
    g_9bdb08 |= (unsigned char)bit;
    g_9bdab8[s] = 1;
    g_9bdaf0 &= ~(bit | (bit << 2));
    g_sides[s].b0a = 1;
    g_sides[s].i44 = 0;
    g_sides[s].i48 = 0;
    *(int *)((char *)&g_sides[0].pad4c + s * 0x248) = 0;
    g_sides[s].h14 = 0;
    g_9bb828[s] = 0xFF;
    g_9bb820[s] = 0xFF;
}

/* FUN_00155780 0x155780, 320 bytes */
static inline void FUN_00155780_impl(unsigned char s)
{
    FUN_0019f740(s);
    FUN_00155780_body(s);
    FUN_001307e0(0, 0);
    g_9bd9d8 = 0;
    FUN_0014e0e0();
}

void FUN_00155780(int side)
{
    FUN_00155780_impl(side);
}
