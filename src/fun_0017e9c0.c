#include "symbols.h"
extern void actor_clearBranchCallbacks(Actor *p);

/* fun_0017e9c0 0x17E9C0, 112 bytes */
/* desc: Clears the actor's work fields around 0x50C to 0x57F and its branch callbacks. */
void actor_clearBranchState(unsigned char *p)
{
    *(short *)(p + 0x50C) = 0;
    *(int *)(p + 0x510) = 0;
    *(int *)(p + 0x518) = 0;
    *(int *)(p + 0x51C) = 0;
    mem_setBytes(p + 0x520, 0, 16);
    *(int *)(p + 0x530) = 0;
    *(short *)(p + 0x534) = 0;
    *(int *)(p + 0x538) = 0;
    *(short *)(p + 0x53C) = 0;
    *(signed char *)(p + 0x57C) = -1;
    *(unsigned char *)(p + 0x57F) = 0;
    actor_clearBranchCallbacks((Actor *)p);
}
