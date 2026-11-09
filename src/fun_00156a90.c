#include "symbols.h"

extern unsigned short FUN_0018ae50(int a);
extern void FUN_0018aea0(int a, unsigned short v);
extern unsigned short FUN_0018ade0(int a);
extern void side_setH12(int a, unsigned short v);

/* FUN_00156a90 0x156A90, 336 bytes */
void FUN_00156a90(int a, signed char n)
{
    switch (n) {
    case 0:
        FUN_0018aea0(a, FUN_0018ae50(a) | 8);
        side_setH12(a, FUN_0018ade0(a) | 4);
        break;
    case 1:
        FUN_0018aea0(a, FUN_0018ae50(a) | 0x10);
        side_setH12(a, FUN_0018ade0(a) & 0xfffb);
        break;
    case 2:
        FUN_0018aea0(a, FUN_0018ae50(a) | 0x80);
        side_setH12(a, FUN_0018ade0(a) | 0x80);
        break;
    case 3:
        FUN_0018aea0(a, FUN_0018ae50(a) | 0x100);
        side_setH12(a, FUN_0018ade0(a) | 0x100);
        break;
    }
}
