#include "symbols.h"

extern int FUN_0013e280(int, int);
extern void FUN_0013faf0(int, void *);
extern void FUN_00140740(int a, void *o);

/* FUN_0013d420 0x13D420, 160 bytes */
void FUN_0013d420(char *o)
{
    switch (FUN_0013e280(3, 3)) {
    case 0:
        *(int *)(o + 0x23c) |= 0x400;
        FUN_0013faf0(2, o);
        *(int *)(o + 0x238) &= ~0x40;
        break;
    case 1:
        *(int *)(o + 0x214) = 1;
        FUN_00140740(3, o);
        break;
    case 2:
        *(int *)(o + 0x214) = 1;
        FUN_00140740(4, o);
        break;
    }
}
