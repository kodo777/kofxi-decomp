#include "symbols.h"

extern void FUN_0018dda0(int a, int b);

/* FUN_00166240 0x166240, 128 bytes */
void FUN_00166240(unsigned char a, unsigned char b)
{
    switch (b) {
    case 0:
        FUN_0018dda0(a, 0);
        break;
    case 1:
        FUN_0018dda0(a, 1);
        break;
    case 2:
        FUN_0018dda0(a, 2);
        break;
    case 3:
        FUN_0018dda0(a, 3);
        break;
    }
}
