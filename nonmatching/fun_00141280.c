/* NON-MATCHING best attempt: best 99.5%: only register allocation differs in the c<4 counter (target lbu v1/slti at; ours lbu a0/slti v1). Tried shared f/c local, unsigned char local, !(f<4), >=4 order */
#include "symbols.h"

/* FUN_00141280 0x141280, 192 bytes */
int FUN_00141280(int unused, int a, char *p)
{
    int f;
    if (a % 3 == 2) {
        f = *(int *)(p + 0x48c);
        if ((f & 0x80000) || (f & 0x100000) || (f & 0x200000)) {
            *(int *)(p + 0x214) = 1;
            *(unsigned char *)(p + 0x260) = 0;
            return 1;
        }
    }
    if (*(short *)(p + 0x20c) == 0) {
        unsigned char c;
        *(int *)(p + 0x214) = 1;
        c = *(unsigned char *)(p + 0x260);
        f = c;
        if (!(f < 4)) {
            *(int *)(p + 0x214) = 1;
            *(unsigned char *)(p + 0x260) = 0;
            return 1;
        }
        *(unsigned char *)(p + 0x260) = f + 1;
    }
    if (*(int *)(p + 0x490) & 0x2000) {
        *(int *)(p + 0x214) = 1;
        *(unsigned char *)(p + 0x260) = 0;
        return 1;
    }
    return 0;
}
