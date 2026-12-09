#include "symbols.h"

typedef struct Obj {
    char pad0[4];
    float f4;
    unsigned char b8;
    char pad9[0xdc - 9];
    unsigned flags;
} Obj;

extern int side_getExtraTaskByIndex(unsigned a, unsigned char b);
extern Obj *bullet_create(int, int, void *, void *, int, int, void *);
extern void bullet_startPendingAttackAnim(Obj *);
extern void FUN_00141cf0();

/* bullet_createFromCommand 0x142520, 688 bytes */
/* desc: Creates a bullet for the create-bullet script commands and initialises its action id, position and palette variant. */
int bullet_createFromCommand(short a0, int a1, unsigned short a2, int a3, int t0, char t1, char *t2)
{
    int v;
    Obj *o;
    int *r;
    int *s;
    unsigned fl = *(unsigned *)(t2 + 220);
    if (fl & 0x1e08000) {
        s = (int *)side_getExtraTaskByIndex(fl, *(unsigned char *)(t2 + 1521));
        if (a1) {
            r = (int *)bullet_create((int)s, 0x400000, bullet_commandControlTask, FUN_00141cf0, a3, t0, t2);
        } else {
            r = (int *)bullet_create((int)s, 0x200000, bullet_commandControlTask, FUN_00141cf0, a3, t0, t2);
        }
    } else {
        s = side_getMemberTask(fl);
        if (a1) {
            r = (int *)bullet_create((int)s, 0x800, bullet_commandControlTask, FUN_00141cf0, a3, t0, t2);
        } else {
            r = (int *)bullet_create((int)s, 0x400, bullet_commandControlTask, FUN_00141cf0, a3, t0, t2);
        }
    }
    if (r != 0) {
    o = (Obj *)r[4];
    *(short *)((char *)o + 0xf0) = a0;
    *(int *)((char *)o + 0x3f0) = (short)a3;
    *(int *)((char *)o + 0x3f4) = (short)t0;
    *(char *)((char *)o + 0x5f0) = t1;
    switch (a2) {
    case 0:
        if (*(unsigned *)(t2 + 220) & 0x300) o->b8 = 1;
        else o->b8 = ((unsigned char *)t2)[8];
        o->f4 = gfx_nextObjDepth(*(unsigned *)((char *)o + 220), o->b8);
        break;
    case 1:
        if (*(unsigned *)(t2 + 220) & 0x300) o->b8 = 130;
        else o->b8 = ((unsigned char *)t2)[8] | 0x80;
        o->f4 = gfx_nextObjDepth(*(unsigned *)((char *)o + 220), o->b8);
        break;
    case 2: o->b8 = 3; o->f4 = gfx_nextObjDepth(*(unsigned *)((char *)o + 220), o->b8); break;
    case 3: o->b8 = 4; o->f4 = gfx_nextObjDepth(*(unsigned *)((char *)o + 220), o->b8); break;
    case 4: o->b8 = 5; o->f4 = gfx_nextObjDepth(*(unsigned *)((char *)o + 220), o->b8); break;
    case 5: o->b8 = 6; o->f4 = gfx_nextObjDepth(*(unsigned *)((char *)o + 220), o->b8); break;
    }
    *(unsigned *)((char *)o + 0x4a0) |= 0x20;
    bullet_startPendingAttackAnim(o);
    *(char *)((char *)o + 0x3e8) = 0;
    *(unsigned char *)((char *)o + 0x3e9) = *(unsigned char *)((char *)((int *)s)[4] + 0x3e8);
    return 1;
    }
    return 0;
}
