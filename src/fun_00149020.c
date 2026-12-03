#include "symbols.h"

typedef struct { short x; short y; char pad[0x88]; unsigned char flags; char p2[3]; float fx; float fy; } FA;
typedef struct { short x; short y; char pad[0x44]; int a; int b; } FB;
extern FA *actor_getOwnerActor(void *);
extern FB *side_getMemberExtraWork(int, int);

/* desc: Script command that, on the first frame, positions a side member's extra work at a facing-relative offset from the owning
 * object. */
int bullet_cmdSetMemberExtraPos(short *arg0, char *arg1)
{
    unsigned short s1; short s2; short s0; FA *a; FB *b;
    if (((unsigned char *)arg1)[0x438] & 2) {
        s1 = arg0[0]; s2 = arg0[1]; s0 = arg0[2];
        a = actor_getOwnerActor(arg1);
        b = side_getMemberExtraWork(*(int *)(arg1 + 0xdc), s1 & 0xff);
        if (a->flags & 2) b->x = a->x + s2 * a->fx; else b->x = a->x - s2 * a->fx;
        if (a->flags & 1) b->y = a->y + s0 * a->fy; else b->y = a->y - s0 * a->fy;
        b->a = 0; b->b = 0;
    }
    return 3;
}
