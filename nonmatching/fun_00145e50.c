/* NON-MATCHING best attempt: best 99.3%: #pragma opt_propagation off (push/pop) + struct view of p (short x,y; u8 fl at 0x8c), fl local loaded first: fixes lbu fl->a1 first (94.8 -> 99.3%). Left: x/y registers swapped (target x->a0, y->v1; ours x->v1, y->a0). Declaring y before x only swaps load order (99.4%), not the binding. Without the pragma the struct view is identical to the old 94.8%. Try: permuter from this file, or opt_common_subs off together with opt_propagation off, x/y as short locals under the pragma. */
#include "symbols.h"

typedef struct {
    short x;
    short y;
    char pad[136];
    unsigned char fl;
} Pos145e50;

extern Pos145e50 *actor_getOwnerActor(char *obj);
extern void bullet_initHoming(char *a, int b);

/* FUN_00145e50 0x145E50, 368 bytes */
#pragma push
#pragma opt_propagation off
int FUN_00145e50(int unused, char *obj, int arg)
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
