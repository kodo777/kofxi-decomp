#include "symbols.h"

extern unsigned short *director_getCtrlSlot(int a, int b);

/* director_ctrlOpSetSignal 0x3283D0, 64 bytes */
/* desc: Control opcode that writes the slot's per-frame signal value, which callers can poll. */
int director_ctrlOpSetSignal(unsigned short *a0, unsigned char *a1)
{
    unsigned short *p = director_getCtrlSlot(*(unsigned short *)(a1 + 18), *(short *)(a1 + 20));
    p[8] = *a0;
    return 1;
}
