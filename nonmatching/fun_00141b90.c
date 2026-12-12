/* NON-MATCHING best attempt: best 88.7%: STRUCTURE SOLVED, register-only now: the loop is 13 iterations, not 7 (i=0,6 -> 12 + 1 remainder clears b+0x24..0x3C); 'for (i = 0; i < 13; i++) ((short *)b)[i + 18] = 0;' gives the exact x6+remainder code, same size 216 bytes; left: b gets a1 and the loop pointer a2 (target b=a2, ptr=a1, b computed after li 3), remainder addu operand order (a1,v1 vs v1,a2); moving b = p+0x3F0 right before the loop changed nothing; next: drop local b (inline p+0x3F0), opt_common_subs off, struct-typed b, then permuter */
#include "symbols.h"

/* FUN_00141b90 0x141B90, 224 bytes */
void FUN_00141b90(char *p)
{
    unsigned short c = 0xFFFF;
    char *b;
    int i;

    *(unsigned short *)(p + 0xF2) = c;
    *(char *)(p + 0x438) = 3;
    *(int *)(p + 0x3F8) = 0;
    *(int *)(p + 0x3FC) = 0;
    *(short *)(p + 0x42E) = 0;
    *(short *)(p + 0x430) = 0;
    *(short *)(p + 0x432) = 0;
    *(short *)(p + 0x434) = 0;
    *(short *)(p + 0x436) = 0;
    b = p + 0x3F0;
    for (i = 0; i <= 12; i++) {
        ((short *)b)[i + 18] = 0;
    }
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

