/* NON-MATCHING best attempt: best 80.5%: tail-call arg li's (a2=4,a3=0x30) scheduled before the first sh in target; ours loads 0x203/0x12c first. Tried ptr math, array-of-short[4] (80.5% but +4 bytes), locals for 1. Unit also contains second func FUN_0019c6c0 (matches 100%) */
#include "symbols.h"

extern void array_setS16(short *arr, int idx, short val);
extern void FUN_00161f40(int, int, int, int, int, int);

/* FUN_0019c670 0x19C670, 176 bytes (two functions) */
void FUN_0019c670(char *a0, unsigned short a1)
{
    char *p = a0 + (a1 << 3);
    *(short *)(p + 0x100) = 0x203;
    *(short *)(p + 0x104) = 0x12C;
    *(unsigned char *)(a0 + 0xF7) = 1;
    *(int *)(a0 + 0x498) |= 0x40;
    FUN_00161f40(*(int *)(a0 + 0xDC), 1, 4, 0x30, 8, 1);
}

void FUN_0019c6c0(char *a0)
{
    *(unsigned char *)(a0 + 0xF7) = 1;
    *(int *)(a0 + 0x498) |= 0x40;
    *(int *)(a0 + 0x498) |= 0x20000000;
    array_setS16((short *)(a0 + 652), 0, 23);
    *(int *)(a0 + 0x49C) |= 0x4000000;
}
