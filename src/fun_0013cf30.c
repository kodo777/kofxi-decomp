#include "symbols.h"

extern void FUN_00140740(int a, void *o);

/* FUN_0013cf30 0x13CF30, 112 bytes */
void FUN_0013cf30(char *o)
{
    switch (*(short *)(o + 0x240)) {
    case 0:
        *(int *)(o + 0x214) = 1;
        FUN_00140740(8, o);
        break;
    case 1:
        *(int *)(o + 0x214) = 1;
        FUN_00140740(6, o);
        break;
    case 2:
        *(int *)(o + 0x214) = 1;
        FUN_00140740(7, o);
        break;
    }
}
