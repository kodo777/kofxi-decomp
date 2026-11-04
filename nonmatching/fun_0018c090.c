/* NON-MATCHING best attempt: best 67.9%: target tests c==3,2,1,0 in descending order with separate blocks for 0/default; CW sorts switch ascending (beqz first) and merges identical 0/default arms. Tried switch (case orders, break/return), if-chains, nested default if */
#include "symbols.h"

extern int FUN_0018e020(int, int, int);

/* FUN_0018c090 0x18C090, 144 bytes */
short FUN_0018c090(int a, int b, int c)
{
    switch (c) {
    case 3:
        return 0;
    case 2:
        return 0;
    case 1:
        return (short)FUN_0018e020(a, b, 7);
    case 0:
        return (short)FUN_0018e020(a, b, 6);
    default:
        return (short)FUN_0018e020(a, b, 6);
    }
}
