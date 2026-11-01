#include "symbols.h"

extern short *FUN_0018de30(int a, int b);

/* FUN_0018e2e0 0x18E2E0, 48 bytes */
short FUN_0018e2e0(unsigned char a)
{
    short *p = FUN_0018de30(a, 11);
    if (p != 0) {
        return *p;
    }
    return 0;
}
