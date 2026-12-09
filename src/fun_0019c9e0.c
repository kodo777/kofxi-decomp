#include "symbols.h"

extern char *side_getPointActor(int p);

/* fun_0019c9e0 0x19C9E0, 112 bytes */
/* desc: Writes 0x647 and 600 into the indexed 8-byte entry at actor+0x100, sets bit 0x8000000 at 0x498, copies the point actor's
 * +0xDC into +0xE0 and clears +0xE8. */
void actor_setEntry100Type647Dur600(char *a, unsigned short b)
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
