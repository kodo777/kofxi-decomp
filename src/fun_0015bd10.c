#include "symbols.h"
#include "camera.h"

typedef struct S15C170 {
    short f0;               /* 0x0 */
    short f2;               /* 0x2 */
    float f4;               /* 0x4 */
    unsigned char b8;       /* 0x8 */
    char pad9[0x8c - 9];
    unsigned char b8c;      /* 0x8C */
    char pad8d[0xdc - 0x8d];
    unsigned dc;            /* 0xDC */
    char pade0[0xf2 - 0xe0];
    unsigned short f2f2;    /* 0xF2 */
    char padf4[0x266 - 0xf4];
    short f266;             /* 0x266 */
    char f268[0x5e0 - 0x268];
    short f5e0;             /* 0x5E0 */
    char pad5e2[6];
    void *f5e8;             /* 0x5E8 */
} S15C170;

extern Task *fx_createEffectTask(Task *, int, void *, short, short, void *);
extern void actor_requestSpriteAnim(int, void *);
extern void actor_runParamLoader(int, int, int, int, void *);
extern char g_35ec10[];
extern char g_35ec20[];

/* FUN_0015bd10 0x15BD10, 512 bytes */
Task *FUN_0015bd10(int a0, Task *o)
{
    Task *r;
    Task *r2;
    S15C170 *s = ((S15C170 *)o->work);
    short y = (g_cam.viewTop + g_cam.viewBottom) / 2;
    short x = (short)((g_cam.viewLeft + g_cam.viewRight) / 2) - 480;
    r = fx_createEffectTask(o, 0, fx_scriptTask, 0, 0, s);
    if (r) {
        S15C170 *t = ((S15C170 *)r->work);
        unsigned d;
        actor_requestSpriteAnim(0xAD, t->f268);
        d = s->dc & 0x3f;
        t->dc = d;
        d |= 0x1000;
        t->dc = d;
        t->f5e8 = g_35ec20;
        t->f0 = x;
        t->f2 = y;
        t->f266 = 15;
        t->f2f2 = 0xffff;
        t->f5e0 = 0;
        t->b8 = 10;
        t->f4 = gfx_nextObjDepth(t->dc, t->b8);
        t->b8c &= 0xfd;
        actor_runParamLoader(1, 3, 0xf000, 0, t);
        actor_runParamLoader(2, 1, 0, 0, t);
        *(unsigned *)((char *)t + 0x270) |= 0x4000;
    }
    r2 = fx_createEffectTask(o, 0, fx_scriptSimpleTask, 0, 0, s);
    if (r2) {
        S15C170 *u = ((S15C170 *)r2->work);
        unsigned d2 = s->dc & 0x3f;
        u->dc = d2;
        u->dc = d2 | 0x1000;
        u->f5e8 = g_35ec10;
        fx_setScreenColor(1);
        u->f2f2 = 0xffff;
        u->f5e0 = 0;
        u->f266 = 0x50;
    }
    return r;
}
