#include "symbols.h"

typedef struct Obj {
    char pad0[4];
    float f4;
    unsigned char b8;
    char pad9[0xdc - 9];
    unsigned flags;
} Obj;

extern int side_getExtraTaskByIndex(unsigned a, unsigned char b);
extern Obj *fx_createEffectTask(int, int, void *, int, int, void *);
extern void bullet_startPendingAnim(Obj *);
extern void FUN_00141cf0();

/* fx_createActorEffectTask 0x1422C0, 608 bytes */
/* desc: Creates an effect task for an actor or extra object, sets its position values and starts the requested animation. */
int fx_createActorEffectTask(short a0, int a1, unsigned short a2, int a3, int t0, char *t1)
{
    int v;
    Obj *o;
    int *r;
    unsigned fl = *(unsigned *)(t1 + 220);
    if (fl & 0x1e08000) {
        v = side_getExtraTaskByIndex(fl, *(unsigned char *)(t1 + 1521));
        if (a1) {
            r = (int *)fx_createEffectTask(v, 0x1000000, FUN_00141cf0, a3, t0, t1);
        } else {
            r = (int *)fx_createEffectTask(v, 0x800000, FUN_00141cf0, a3, t0, t1);
        }
    } else {
        v = (int)side_getMemberTask(fl);
        if (a1) {
            r = (int *)fx_createEffectTask(v, 0x2000, FUN_00141cf0, a3, t0, t1);
        } else {
            r = (int *)fx_createEffectTask(v, 0x1000, FUN_00141cf0, a3, t0, t1);
        }
    }
    if (r != 0) {
    o = (Obj *)r[4];
    *(short *)((char *)o + 0xf0) = a0;
    *(int *)((char *)o + 0x3f0) = (short)a3;
    *(int *)((char *)o + 0x3f4) = (short)t0;
    switch (a2) {
    case 0:
        if (*(unsigned *)(t1 + 220) & 0x300) o->b8 = 1;
        else o->b8 = ((unsigned char *)t1)[8];
        o->f4 = gfx_nextObjDepth(*(unsigned *)((char *)o + 220), o->b8);
        break;
    case 1:
        if (*(unsigned *)(t1 + 220) & 0x300) o->b8 = 130;
        else o->b8 = ((unsigned char *)t1)[8] | 0x80;
        o->f4 = gfx_nextObjDepth(*(unsigned *)((char *)o + 220), o->b8);
        break;
    case 2: o->b8 = 3; o->f4 = gfx_nextObjDepth(*(unsigned *)((char *)o + 220), o->b8); break;
    case 3: o->b8 = 4; o->f4 = gfx_nextObjDepth(*(unsigned *)((char *)o + 220), o->b8); break;
    case 4: o->b8 = 5; o->f4 = gfx_nextObjDepth(*(unsigned *)((char *)o + 220), o->b8); break;
    case 5: o->b8 = 6; o->f4 = gfx_nextObjDepth(*(unsigned *)((char *)o + 220), o->b8); break;
    }
    bullet_startPendingAnim(o);
    return 1;
    }
    return 0;
}
