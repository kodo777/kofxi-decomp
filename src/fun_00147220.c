#include "symbols.h"
extern void FUN_003046e0(float a, int col, int z, float *v, int n, float b);

extern short *actor_getOwnerActor(char *obj);
extern void actor_requestScriptJump(char *obj, unsigned short a);

/* desc: Script command that jumps when the facing-relative x distance to the owner passes the signed limit, with a debug draw. */
int bullet_cmdJumpIfOwnerXDistance(unsigned short *p, char *obj)
{
    unsigned short a = p[0];
    short d = (short)(p[1] * *(float *)(obj + 0x90));
    short e;
    short *q = actor_getOwnerActor(obj);
    if (!(*(unsigned char *)(obj + 0x8c) & 2)) {
        e = *(short *)obj - *q;
    } else {
        e = *q - *(short *)obj;
    }
    if (d < 0) {
        if (e <= d) actor_requestScriptJump(obj, a);
    } else {
        if (e >= d) actor_requestScriptJump(obj, a);
    }
    if (g_9ba208 & 0x800) {
        float v[10];
        v[0] = *(short *)obj;
        v[2] = *(short *)obj;
        v[8] = *(short *)obj;
        v[4] = *(short *)obj + d;
        v[6] = *(short *)obj + d;
        v[1] = *(short *)(obj + 2);
        v[7] = *(short *)(obj + 2);
        v[9] = *(short *)(obj + 2);
        v[3] = *(short *)(obj + 2) + d;
        v[5] = *(short *)(obj + 2) + d;
        FUN_003046e0(1.0f, 0xffff00, 0, v, 5, *(float *)(obj + 4));
    }
    return 2;
}
