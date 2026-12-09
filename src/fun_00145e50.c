#pragma opt_rebuildconditionals off
#include "symbols.h"

typedef struct {
    short x;
    short y;
    char pad[136];
    unsigned char fl;
} Pos145e50;

extern Pos145e50 *actor_getOwnerActor(char *obj);
extern void bullet_initHoming(char *a, int b);

/* bullet_cmdStartHomingToOwner 0x145E50, 368 bytes */
#pragma push
#pragma opt_propagation off
/* desc: Script command that sets the homing target to the owner position plus the facing-scaled offset and initialises homing. */
int bullet_cmdStartHomingToOwner(int unused, char *obj, int arg)
{
    Pos145e50 *p = actor_getOwnerActor(obj);
    unsigned char fl = p->fl;
    int x = p->x;
    int y = p->y;
    if (fl & 2)
        x = (short)(x + *(short *)(obj + 132) * *(float *)(obj + 144));
    else
        x = (short)(x - *(short *)(obj + 132) * *(float *)(obj + 144));
    if (fl & 1)
        y = (short)(y + *(short *)(obj + 134) * *(float *)(obj + 148));
    else
        y = (short)(y - *(short *)(obj + 134) * *(float *)(obj + 148));
    *(short *)(obj + 136) = x;
    *(short *)(obj + 138) = y;
    bullet_initHoming(obj, arg);
    return 0;
}
#pragma pop
