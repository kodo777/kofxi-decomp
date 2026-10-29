/* NON-MATCHING best attempt: 79.8%: same instruction count; ours CSEs slot*4 into s1 (sll s1,s1,2) and schedules differently, target recomputes sll v0/a0 from s1 each time. Tried int/uchar param, array index vs byte offset, shifts vs mul */
#include "symbols.h"

/* FUN_003019d0 0x3019D0, 240 bytes */
void FUN_003019d0(unsigned char slot, int arg1)
{
    FUN_001014c8(g_1cc2180 + slot * 0x60, (short)((slot << 9) + 0x3480), 4, 0x13, 0, 0, 0x100, 0x200);
    FUN_001014c8(g_1cc1e80 + slot * 0x60, (short)(slot * 4 + 0x3e80), 1, 0, 0, 0, 0x10, 0x10);
    g_1cb0ce0[slot] = arg1;
    g_1cb0cb0[slot] = arg1 + 0x400;
    FUN_00301ac0(slot * 4);
    FUN_00302020();
}
