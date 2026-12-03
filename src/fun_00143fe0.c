#include "symbols.h"

typedef struct { short x; short y; char pad[0x88]; unsigned char flags; } FA;
typedef struct {
    short x; short y;
    char p1[0x38];
    short px; short py;
    char p2[0x08];
    int vx; int vy;
    char p3[0x40];
    float sx; float sy;
    char p4[0x358];
    int ox; int oy;
    char p5[0x40];
    unsigned char fl;
} FB;
extern FA *actor_getOwnerActor(void *);

/* bullet_cmdMoveToOwner 0x143FE0, 400 bytes */
/* desc: Script command that places the object at a facing-relative offset from its owner and zeroes its velocity. */
int bullet_cmdMoveToOwner(unsigned short *arg0, FB *arg1)
{
    short s1; short s0; FA *a;
    s1 = arg0[0] * arg1->sx;
    s0 = arg0[1] * arg1->sy;
    a = actor_getOwnerActor(arg1);
    if (a->flags & 2) {
        arg1->x = a->x + (arg1->ox + s1);
        arg1->vx = 0;
    } else {
        arg1->x = a->x - (arg1->ox + s1);
        arg1->vx = 0;
    }
    if (a->flags & 1) {
        arg1->y = a->y + (arg1->oy + s0);
        arg1->vy = 0;
    } else {
        arg1->y = a->y - (arg1->oy + s0);
        arg1->vy = 0;
    }
    arg1->px = arg1->x;
    arg1->py = arg1->y;
    arg1->fl |= 0x80;
    return 2;
}
