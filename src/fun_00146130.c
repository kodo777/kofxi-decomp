#include "symbols.h"

typedef struct {
    short x;
    short y;
    char pad[136];
    unsigned char fl;
} Pos146130;

extern Pos146130 *actor_getOwnerActor(char *obj);
extern void bullet_updateHoming(char *obj, int b);

/* bullet_cmdUpdateHomingToOwner 0x146130, 368 bytes */
#pragma push
#pragma opt_propagation off
/* desc: Script command that sets the homing target to the owner position plus offset and steers toward it. */
int bullet_cmdUpdateHomingToOwner(int unused, char *obj, int b)
{
    Pos146130 *p = actor_getOwnerActor(obj);
    unsigned char fl = p->fl;
    short x = p->x;
    short y = p->y;
    if (fl & 2)
        x += *(short *)(obj + 132) * *(float *)(obj + 144);
    else
        x -= *(short *)(obj + 132) * *(float *)(obj + 144);
    if (fl & 1)
        y += *(short *)(obj + 134) * *(float *)(obj + 148);
    else
        y -= *(short *)(obj + 134) * *(float *)(obj + 148);
    *(short *)(obj + 136) = x;
    *(short *)(obj + 138) = y;
    bullet_updateHoming(obj, b);
    return 0;
}
#pragma pop
