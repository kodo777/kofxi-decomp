#include "symbols.h"

extern int side_countRemainingMembers(unsigned char side);
extern int math_compareOp(int a, int b, int op);
extern int FUN_00143850(char *p, unsigned short v);

/* fun_00147aa0 0x147AA0, 128 bytes */
int FUN_00147aa0(unsigned short *a, char *b)
{
    unsigned short v;
    int s = side_countRemainingMembers((*(unsigned int *)(b + 0xdc) & 0xc) >> 2);
    v = a[0];
    if ((unsigned short)math_compareOp(s, a[1], a[2])) {
        FUN_00143850(b, v);
    }
    return 3;
}
