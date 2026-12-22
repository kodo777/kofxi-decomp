/* NON-MATCHING best attempt: best 98.9%: only the swc1 f4 store after first gfx_nextObjDepth is scheduled 3 insns later than target (before the next fx_createEffectTask arg setup); nested if(r){..if(r2){..}else{delete;return 0}; 59c check after the else} + return 0 got layout right. Tried float temp, r2=0 init, dead r2=0 store. */
#include "symbols.h"

typedef struct S15a2b0 {
    short x;
    short y;
    float f4;
    unsigned char f8;
    char pad0[0x8c - 9];
    unsigned char f8c;
    char pad1[0x9c - 0x8d];
    char name[0xdc - 0x9c];
    unsigned dc;
    char pad2[0xea - 0xe0];
    short ea;
    char pad3[0xf2 - 0xec];
    unsigned short f2;
    char pad4[0x268 - 0xf4];
    int f268;
    char pad5[0x59c - 0x26c];
    unsigned char f59c;
    char pad6[0x5e0 - 0x59d];
    short f5e0;
    char pad7[0x5e8 - 0x5e2];
    void *f5e8;
} S15a2b0;
typedef struct A15a2b0 { short a; char pad[6]; short b; } A15a2b0;

extern char g_35e9e8[];
extern char s_3636e8[];
extern int fx_applyFacingOffset(S15a2b0 *, short *, short *);
extern Task *fx_createEffectTask(Task *, int, void *, int, int, int);
extern int actor_requestSpriteAnim(unsigned short, int *);
extern void fx_addFollowObject(Task *, int, int);
extern void FUN_0014e3f0(int, int);
extern void fx_deleteTask(Task *);
extern void gfx_initSpriteWorkWithData(void *, void *, void *);
extern void *charRes_get(int);

/* FUN_0015a2b0 0x15A2B0, 752 bytes */
Task *FUN_0015a2b0(int k, Task *o, A15a2b0 *a)
{
    Task *r;
    Task *r2 = 0;
    S15a2b0 *s = ((S15a2b0 *)o->work);
    S15a2b0 *t;
    int sx = a->a;
    int sy;
    short x = sx;
    short y;
    unsigned d;
    unsigned char kk;
    sy = a->b;
    y = sy;
    if (!fx_applyFacingOffset(s, &x, &y))
        return 0;
    r = fx_createEffectTask(o, 0, fx_scriptTask, 0, 0, 0);
    if (r) {
        kk = k;
        t = ((S15a2b0 *)r->work);
        if (kk == 74) {
            actor_requestSpriteAnim(67, &t->f268);
        } else {
            t->ea = 0x31;
            gfx_initSpriteWorkWithData(t->name, s_3636e8, charRes_get(0x31));
            actor_requestSpriteAnim((kk - 58) * 3, &t->f268);
        }
        t->f5e8 = g_35e9e8;
        d = s->dc & 0x3f;
        t->dc = d;
        t->dc = d | 0x10000;
        t->f8c = t->f8c & 0xfd;
        t->f8c = t->f8c | (unsigned char)(s->f8c & 2);
        t->f2 = 0xffff;
        t->f5e0 = 0;
        t->x = x;
        t->y = y;
        t->f8 = 10;
        t->f4 = gfx_nextObjDepth(t->dc, t->f8);
        r2 = fx_createEffectTask(o, 0, fx_scriptTask, 0, 0, 0);
        if (r2) {
            t = ((S15a2b0 *)r2->work);
            if (kk == 74) {
                actor_requestSpriteAnim(68, &t->f268);
            } else {
                t->ea = 0x31;
                gfx_initSpriteWorkWithData(t->name, s_3636e8, charRes_get(0x31));
                actor_requestSpriteAnim((kk - 58) * 3 + 1, &t->f268);
            }
            t->f5e8 = g_35e9e8;
            d = s->dc & 0x3f;
            t->dc = d;
            t->dc = d | 0x10000;
            t->f8c = t->f8c & 0xfd;
            t->f8c = t->f8c | (unsigned char)(s->f8c & 2);
            t->f2 = 0xffff;
            t->f5e0 = 0;
            t->x = x;
            t->y = y;
            t->f8 = 9;
            t->f4 = gfx_nextObjDepth(t->dc, t->f8);
            fx_setScreenColor(0);
        } else {
            fx_deleteTask(r);
            return 0;
        }
        if (!(s->f59c & 4))
            FUN_0014e3f0((kk - 23) | 0x100, 0);
        fx_addFollowObject(r, sx, sy);
        fx_addFollowObject(r2, sx, sy);
        return r;
    }
    return 0;
}
