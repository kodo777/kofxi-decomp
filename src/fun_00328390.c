#include "symbols.h"

extern unsigned short *director_getCtrlSlot(int a, int b);

/* director_ctrlOpSetSlotSize 0x328390, 64 bytes */
/* desc: Control opcode that sets the width and height words of the script's slot. */
int director_ctrlOpSetSlotSize(unsigned short *a0, short *a1)
{
    unsigned short *p = director_getCtrlSlot((unsigned short)a1[9], a1[10]);
    p[6] = a0[0];
    p[7] = a0[1];
    return 2;
}
