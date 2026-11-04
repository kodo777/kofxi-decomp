#include "symbols.h"

extern int FUN_00143850(char *p, unsigned short v);
extern short FUN_0018a250(unsigned char x);
extern int math_compareOp(int a, int b, int op);

/* FUN_00148040 0x148040, 144 bytes */
int FUN_00148040(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    short c = a[1];
    unsigned short op = a[2];
    short r = FUN_0018a250((*(unsigned int *)(b + 0xdc) & 0xc) >> 2);
    if ((unsigned short)math_compareOp(r, c, op)) {
        FUN_00143850(b, v);
    }
    return 3;
}
