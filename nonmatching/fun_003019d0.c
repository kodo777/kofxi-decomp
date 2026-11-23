/* NON-MATCHING best attempt: best 93.1%: FUN_00301ac0 takes no args (a0 there is leftover slot*4; dropping the arg 79.8->93.1). Shape: int arg0, local 'unsigned char slot = arg0'. Remaining diff: ours re-emits 'andi v1,s1,0xff' before the two g_1cb0ce0/cb0 stores and schedules addiu s2+0x400 later. Worse: uchar param (extra s3 copy), int slot=arg0&0xff (CSEs slot*4), byte-offset stores. */
#include "symbols.h"

/* FUN_003019d0 0x3019D0, 240 bytes */
void FUN_003019d0(int arg0, int arg1)
{
    unsigned char slot = arg0;

    FUN_001014c8(g_1cc2180 + slot * 0x60, (short)((slot << 9) + 0x3480), 4, 0x13, 0, 0, 0x100, 0x200);
    FUN_001014c8(g_1cc1e80 + slot * 0x60, (short)(slot * 4 + 0x3e80), 1, 0, 0, 0, 0x10, 0x10);
    g_1cb0ce0[slot] = arg1;
    g_1cb0cb0[slot] = arg1 + 0x400;
    FUN_00301ac0();
    FUN_00302020();
}
