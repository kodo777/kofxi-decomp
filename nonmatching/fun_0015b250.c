/* NON-MATCHING best attempt: best 97.6%: size identical (544); only diff: scheduler hoists 'lui a2,%hi(fx_scriptTask)' for the 2nd fx_createEffectTask above swc1 f4 / li 300 / sh 0x266 (target keeps it after them). Structure that gave 97.6%: if(r){...; if(r2){...} else {fx_deleteTask(r); return 0;} return r;} return 0; with int a0 reused as (a0&0xff)+8 and actor_requestSpriteAnim(unsigned short,..); tried r2=0 filler, early-return on r2 (worse), r=0 else (96.8%) */
#include "symbols.h"
#include "camera.h"

typedef struct T15B250 {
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
    char padf4[0x266 - 0xf4];
    short f266;             /* 0x266 */
    char f268[0x5e0 - 0x268];
    short f5e0;             /* 0x5E0 */
    char pad5e2[6];
    void *f5e8;             /* 0x5E8 */
} T15B250;

extern Task *fx_createEffectTask(Task *, int, void *, short, short, void *);
extern void actor_requestSpriteAnim(unsigned short, void *);
extern void gfx_initSpriteWorkWithData(void *, void *, void *);
extern void *charRes_get(int);
extern void fx_deleteTask(Task *);
extern char s_3636e8[];
extern char D_35EBC0[];

Task *FUN_0015b250(int a0, Task *o)
{
    T15B250 *s = ((T15B250 *)o->work);
    short x;
    short y;
    Task *r;
    Task *r2;
    T15B250 *t;
    unsigned d;
    x = g_cam.scrollX + 0x140;
    y = g_cam.scrollY.v + 0xe6;
    r = fx_createEffectTask(o, 0, fx_scriptTask, 0, 0, 0);
    if (r) {
        t = ((T15B250 *)r->work);
        t->ea = 0x31;
        gfx_initSpriteWorkWithData(t->name, s_3636e8, charRes_get(0x31));
        a0 = (a0 & 0xff) + 8;
        actor_requestSpriteAnim((unsigned short)a0, t->f268);
        d = s->dc & 0x3f;
        t->dc = d;
        d |= 0x10000;
        t->dc = d;
        t->f5e8 = D_35EBC0;
        t->b8c = s->b8c;
        *(short *)t = x;
        *(short *)((char *)t + 2) = y;
        t->f2 = 0xffff;
        t->f5e0 = 0;
        t->b8 = 10;
        t->f4 = gfx_nextObjDepth(t->dc, t->b8);
        t->f266 = 300;
        r2 = fx_createEffectTask(o, 0, fx_scriptTask, 0, 0, 0);
        if (r2) {
            t = ((T15B250 *)r2->work);
            t->ea = 0x31;
            gfx_initSpriteWorkWithData(t->name, s_3636e8, charRes_get(0x31));
            actor_requestSpriteAnim(a0, t->f268);
            d = s->dc & 0x3f;
            t->dc = d;
            d |= 0x10000;
            t->dc = d;
            t->f5e8 = D_35EBC0;
            t->b8c = s->b8c;
            *(short *)t = x;
            *(short *)((char *)t + 2) = y - 0x200;
            t->f2 = 0xffff;
            t->f5e0 = 0;
            t->b8 = 10;
            t->f4 = gfx_nextObjDepth(t->dc, t->b8);
            t->f266 = 300;
        } else {
            fx_deleteTask(r);
            return 0;
        }
        return r;
    }
    return 0;
}
