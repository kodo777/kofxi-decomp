/* NON-MATCHING best attempt: best 74.3%: a1 base (u8 const 2) gets folded into case 7 (target keeps daddiu a1,2 before switch and addiu a1,1 at runtime); int a1 declared before call gives correct regs; tried uchar/int a1, decl order, switch vs if, separate switch temp */
#include "symbols.h"

extern unsigned char FUN_0014d580(int);

/* FUN_0014dab0 0x14DAB0, 208 bytes */
unsigned int FUN_0014dab0(unsigned int arg0, int *arg1)
{
    int a1;
    unsigned char a0 = FUN_0014d580(*arg1);
    unsigned char k = arg0;
    unsigned char v;
    a1 = 2;
    switch (k) {
    case 6:
        break;
    case 7:
        a1 = (unsigned char)(a1 + 1);
        break;
    }
    if (a0 != 0) {
        a0 = a0 - 1;
    }
    v = a0;
    switch (v) {
    case 0:
        break;
    case 1:
        a1 = (unsigned char)(a1 + (unsigned char)(a0 * 5));
        break;
    case 2:
        a1 = (unsigned char)(a1 + (unsigned char)(a0 * 5 + 3));
        break;
    }
    return (arg0 & ~0xFFF) | (a1 | 0x600);
}
