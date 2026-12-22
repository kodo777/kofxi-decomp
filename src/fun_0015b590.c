#include "symbols.h"

typedef struct T15B590 {
    char pad0[4];
    float f4;               /* 0x4 */
    unsigned char b8;       /* 0x8 */
    char pad9[0x8c - 9];
    unsigned char b8c;      /* 0x8C */
    char pad8d[0x9c - 0x8d];
    char name[0xdc - 0x9c];
    unsigned dc;            /* 0xDC */
    char pade0[0xea - 0xe0];
    unsigned short ea;      /* 0xEA */
    char padec[0xf2 - 0xec];
    unsigned short f2;      /* 0xF2 */
    char padf4[0x268 - 0xf4];
    char f268[0x5e0 - 0x268];
    short f5e0;             /* 0x5E0 */
    char pad5e2[6];
    void *f5e8;             /* 0x5E8 */
} T15B590;

extern Task *fx_createEffectTask(Task *, int, void *, short, short, void *);
extern void actor_requestSpriteAnim(int, void *);
extern void fx_addFollowObject(Task *, short, short);
extern void gfx_initSpriteWorkWithData(void *, void *, void *);
extern void *charRes_get(int);
extern char s_3636e8[];
extern char D_35EBD0[];

/* FUN_0015b590 0x15B590, 288 bytes */
Task *FUN_0015b590(int a0, Task *o, short *q)
{
    Task *r;
    T15B590 *s = ((T15B590 *)o->work);
    short x;
    short y;
    x = q[0];
    y = q[4];
    r = fx_createEffectTask(o, 0, fx_scriptTask, x, y, 0);
    if (r) {
        T15B590 *t = ((T15B590 *)r->work);
        unsigned d;
        t->ea = 0x31;
        gfx_initSpriteWorkWithData(t->name, s_3636e8, charRes_get(0x31));
        actor_requestSpriteAnim((unsigned short)((a0 & 0xff) + 6), t->f268);
        d = s->dc & 0x3f;
        t->dc = d;
        d |= 0x10000;
        t->dc = d;
        t->f5e8 = D_35EBD0;
        t->b8c = s->b8c;
        t->f2 = 0xffff;
        t->f5e0 = 0;
        t->b8 = 10;
        t->f4 = gfx_nextObjDepth(t->dc, t->b8);
        fx_addFollowObject(r, x, y);
        return r;
    }
    return 0;
}
