/* NON-MATCHING best attempt: best 96.8%: only diff is addiu s0,zero,0x30 vs target daddiu (64-bit const in s0 held across call). int c=0x30; c+=FUN_0014d2a0(*b) gets the schedule; long/long long/pointer/register variants gave sign-extend noise or folded the constant */
#include "symbols.h"

extern int FUN_0014d2a0(unsigned short *p);

/* FUN_0014dda0 0x14DDA0, 80 bytes */
int FUN_0014dda0(int a, unsigned short **b)
{
    int c = 0x30;
    c += FUN_0014d2a0(*b);
    return (a & ~0xFFF) | ((c & 0xFF) | 0x100);
}
