/* NON-MATCHING best attempt: best 88.7%: target is CW partial unroll (x6 + 1 remainder via sll/addu) of a 7-iteration short[7] clear at b+0x24; natural for/do-while index loops (int or short i) over 7 are FULLY unrolled by CW (79.3%), and a 24-element rolled for loop unrolls x8 (14.4%); full-unroll is refused in target, so the loop body must be costlier or the count hidden; untried: struct-typed b, 2D/nested loop, pointer-compare loop, #pragma opt_unroll_loops */
#include "symbols.h"

/* FUN_00141b90 0x141B90, 224 bytes */
void FUN_00141b90(char *p)
{
    unsigned short c = 0xFFFF;
    char *b;
    int i;
    short *q;

    *(unsigned short *)(p + 0xF2) = c;
    b = p + 0x3F0;
    *(char *)(p + 0x438) = 3;
    i = 0;
    *(int *)(p + 0x3F8) = 0;
    q = (short *)b;
    *(int *)(p + 0x3FC) = 0;
    *(short *)(p + 0x42E) = 0;
    *(short *)(p + 0x430) = 0;
    *(short *)(p + 0x432) = 0;
    *(short *)(p + 0x434) = 0;
    *(short *)(p + 0x436) = 0;
    do {
        q[18] = 0;
        i += 6;
        q[19] = 0;
        q[20] = 0;
        q[21] = 0;
        q[22] = 0;
        q[23] = 0;
        q += 6;
    } while (i < 7);
    *(short *)(b + i * 2 + 0x24) = 0;
    *(int *)(b + 0x20) = 0;
    *(short *)(b + 0x7C) = 0;
    *(short *)(b + 0x4C) = 0;
    *(short *)(b + 0x4E) = 0;
    *(short *)(b + 0x50) = 0;
    *(short *)(b + 0x52) = 0;
    *(short *)(b + 0x54) = 0;
    *(short *)(b + 0x56) = 0;
    *(short *)(b + 0x58) = 0;
    *(short *)(b + 0x5A) = 0;
    *(short *)(b + 0x5C) = 0;
    *(short *)(b + 0x5E) = 0;
    *(short *)(b + 0x60) = 0;
    *(short *)(b + 0x62) = 0;
    *(short *)(b + 0x64) = 0;
    *(short *)(b + 0x66) = 0;
    *(short *)(b + 0x68) = 0;
    *(short *)(b + 0x6A) = 0;
    *(short *)(b + 0x6C) = 0;
    *(short *)(b + 0x6E) = 0;
    *(short *)(b + 0x70) = 0;
    *(short *)(b + 0x72) = 0;
    *(short *)(b + 0x74) = 0;
    *(short *)(b + 0x76) = 0;
    *(short *)(b + 0x78) = 0;
    *(short *)(b + 0x7A) = 0;
}
