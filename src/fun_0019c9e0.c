#include "symbols.h"

extern char *side_getPointActor(int p);

/* fun_0019c9e0 0x19C9E0, 112 bytes */
void FUN_0019c9e0(char *a, unsigned short b)
{
    char *o;
    int off = b << 3;
    char *p = (char *)(off + (int)a);
    *(short *)(p + 256) = 1607;
    *(short *)(p + 260) = 600;
    *(int *)(a + 1176) |= 0x8000000;
    o = side_getPointActor(*(int *)(a + 220));
    *(int *)(a + 224) = *(int *)(o + 220);
    *(short *)(a + 232) = 0;
}

/* desc: ORs 0x70 into the actor word at 0x49C. */
void actor_setFlags49cMask70(char *a)
{
    *(int *)(a + 1180) |= 0x70;
}
