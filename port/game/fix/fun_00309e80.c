/* port: FUN_00309e80 (0x309E80, asm-only row; nonmatching/fun_00309e80.c is CodeWarrior asm): unless the count at p+44 is
   negative, the quadword at 0x3C0720 goes to the slots at p+32/+80/+128 of n 144-byte packets (a do-while on n). */
#include "symbols.h"
void FUN_00309e80(char *p, int n)
{
    __int128 q;
    if (*(int *)(p + 44) < 0) return;
    q = *(__int128 *)0x3C0720;
    do {
        *(__int128 *)(p + 32) = q;
        *(__int128 *)(p + 80) = q;
        *(__int128 *)(p + 128) = q;
        p += 144;
    } while (--n != 0);
}
