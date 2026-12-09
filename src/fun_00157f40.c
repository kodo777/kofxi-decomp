#include "symbols.h"
#include "sidework.h"

typedef struct S157f40 {
    short x;
    short y;
    char pad4[0x8c - 4];
    unsigned char b8c;
    char pad8d[0xdc - 0x8d];
    unsigned dc;
    char pade0[0xea - 0xe0];
    unsigned short ea;
    char padec[0xf2 - 0xec];
    unsigned short f2;
    char padf4[0x268 - 0xf4];
    int w268;
    char pad26c[0x5e0 - 0x26c];
    unsigned short s5e0;
    char pad5e2[0x5e8 - 0x5e2];
    void *p5e8;
    char pad5ec[0x60a - 0x5ec];
    unsigned short h60a;
} S157f40;
typedef struct P157f40 {
    short x;
    char pad2[6];
    short y;
    char pad0a[6];
    unsigned char b10;
    char pad11[7];
    unsigned char b18;
} P157f40;

extern Task *fx_createEffectTask(void *, int, void *, int, int, int);
extern void actor_requestSpriteAnim(int, void *);
extern void FUN_0014e3f0(int, void *);
extern char D_35E920[];

/* fx_cmdSpawnSideSlotEffect 0x157F40, 736 bytes */
/* desc: Spawns a script effect (anim 0x48 or 15 to 17 with a sound), ends the effect held in the side's first slot and stores the
 * new one there. */
Task *fx_cmdSpawnSideSlotEffect(int a0, Task *c, P157f40 *p)
{
    Task *r;
    S157f40 *s = ((S157f40 *)c->work);
    r = fx_createEffectTask(c, 0, fx_scriptTask, 0, 0, 0);
    if (r) {
        S157f40 *t = ((S157f40 *)r->work);
        unsigned char k = p->b18;
        short x = p->x;
        short y = p->y;
        unsigned char b = p->b10;
        switch (k) {
        case 1: {
            Task *o;
            actor_requestSpriteAnim(0x48, &t->w268);
            FUN_0014e3f0(309, 0);
            o = (Task *)g_sideWork[(s->dc & 0xc) >> 2].i00;
            if (o) {
                S157f40 *q = ((S157f40 *)o->work);
                unsigned h = q->h60a;
                if (h & 0x100) {
                    if ((h & 0xff) == 1)
                        q->s5e0 |= 0x8000;
                }
                g_sideWork[(s->dc & 0xc) >> 2].i00 = 0;
            }
            break;
        }
        default:
            if ((b & 3) == 3)
                actor_requestSpriteAnim(17, &t->w268);
            else
                actor_requestSpriteAnim((unsigned short)((b & 3) + 15), &t->w268);
            if (s->ea == 0x1c) {
                FUN_0014e3f0(769, s);
            } else {
                switch (b) {
                case 0: FUN_0014e3f0(286, 0); break;
                case 1: FUN_0014e3f0(286, 0); break;
                case 2: FUN_0014e3f0(287, 0); break;
                case 3: FUN_0014e3f0(287, 0); break;
                case 4: FUN_0014e3f0(286, 0); break;
                case 5: FUN_0014e3f0(286, 0); break;
                case 6: FUN_0014e3f0(287, 0); break;
                case 7: FUN_0014e3f0(287, 0); break;
                }
            }
        }
        t->x = x;
        t->y = y;
        t->dc = s->dc & 0x3f;
        t->dc = t->dc | 0x40000;
        t->p5e8 = D_35E920;
        t->b8c &= 0xfd;
        t->b8c |= s->b8c & 2;
        t->f2 = 0xffff;
        t->s5e0 = 0;
    }
    g_sideWork[(s->dc & 0xc) >> 2].i00 = (int)r;
    return r;
}
