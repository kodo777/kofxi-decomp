/* NON-MATCHING best attempt: best 96.6%: #pragma push/opt_propagation off/pop gives 96.6% (rest of the a4-a7 vs t0-t3 lines in objdiff are only register naming, same numbers); left: scheduling at the top, target does addiu a2,0x3480 + dsll32 t3 (zero-extend of (u32)(t+13440)) before lui 0x1000 and lui v1 %hi(g_1d4d950) sits between sq s2/sq s1, ours puts lui 0x1000 first; tried t+=13440 then (u64)t (94.5%, worse) and shift chain in place on unsigned a2 param (96.6%, same). Next: build the Q(32) value in a u64 local before Q(0), or swap Q(0)/Q(32) source order with explicit temps */
#include "symbols.h"

#define Q(o) (*(volatile long long *)(g_1d4d950 + (o)))
#define W(o) (*(volatile int *)(g_1d4d950 + (o)))

/* FUN_00311c00 0x311C00, 656 bytes */
#pragma push
#pragma opt_propagation off
void FUN_00311c00(int a0, int a1, unsigned int a2, int a3, int a4)
{
    a2 <<= 16;
    a2 >>= 1;
    a2 >>= 2;
    a2 >>= 6;
    Q(0) = 0x1000000000000004LL;
    Q(8) = 14;
    Q(16) = 0;
    Q(24) = 63;
    Q(32) = 0x2007100E21410000LL | (unsigned int)(a2 + 13440);
    Q(40) = 6;
    Q(48) = 0;
    Q(56) = 20;
    Q(64) = 5;
    Q(72) = 8;
    Q(80) = 0x60AB400000008001LL;
    Q(88) = 0x413413;
    W(96) = a3 << 4;
    W(100) = a4 << 4;
    W(104) = 0;
    W(108) = 0;
    W(112) = 255;
    W(116) = 128;
    W(120) = 128;
    W(124) = 128;
    W(128) = (a0 << 4) + 27648;
    W(132) = (a1 << 4) + 29184;
    W(136) = 0;
    W(140) = 0;
    W(144) = (a3 + 24) << 4;
    W(148) = (a4 + 24) << 4;
    W(152) = 0;
    W(156) = 0;
    W(160) = 255;
    W(164) = 128;
    W(168) = 128;
    W(172) = 128;
    W(176) = ((a0 + 24) << 4) + 27648;
    W(180) = ((a1 + 24) << 4) + 29184;
    W(184) = 0;
    W(188) = 0;
    g_1d4d950 += 192;
}
#pragma pop
