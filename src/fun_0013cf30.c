#include "symbols.h"

extern void FUN_00140740(int a, void *o);

/* com_doGuardCancel 0x13CF30, 112 bytes */
/* desc: Performs the cancel action previously chosen and stored at offset 0x240. */
void com_doGuardCancel(char *o)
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
