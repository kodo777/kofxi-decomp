#include "symbols.h"

typedef struct S159A70 { char pad[0x8c]; unsigned char f8c; char pad1[0xdc - 0x8d]; unsigned dc; char pad2[0xf2 - 0xe0]; unsigned short f2; char pad3[0x268 - 0xf4]; char f268[0x298 - 0x268]; unsigned char f298; char pad4[0x5e0 - 0x299]; short f5e0; char pad5[6]; void *f5e8; } S159A70;

extern int fx_applyFacingOffset(S159A70 *, short *, short *);
extern Task *fx_createEffectTask(Task *, int, void *, int, int, int);
extern void actor_requestSpriteAnim(unsigned char, void *);
extern void FUN_0014e3f0(int, int);
extern void fx_addFollowObject(Task *, short, short);
extern char g_35e9a0[];

/* fx_cmdSpawnFollowAnim35to39 0x159A70, 480 bytes */
/* desc: Spawns a follow script effect at a facing-adjusted offset with animation 35 to 39 chosen from command numbers 41 to 43 and
 * 78 to 81, playing sound 0x114. */
Task *fx_cmdSpawnFollowAnim35to39(int a0, Task *o, short *q)
{
    Task *r;
    S159A70 *s = ((S159A70 *)o->work);
    short x = q[0];
    short px = x;
    short y = q[4];
    short py = y;
    if (!fx_applyFacingOffset(s, &px, &py)) return 0;
    r = fx_createEffectTask(o, 0, fx_scriptTask, 0, 0, 0);
    if (r) {
        int k = a0 & 0xff;
        S159A70 *t = ((S159A70 *)r->work);
        unsigned d;
        unsigned short a;
        switch (k) {
        case 41:
        case 42:
        case 43:
            a = (unsigned char)(k - 6);
            break;
        case 78:
        case 79:
        case 80:
            t->f298 += 3;
            a = (unsigned char)(k - 43);
            break;
        case 81:
            t->f298 += 3;
        default:
            a = 39;
            break;
        }
        actor_requestSpriteAnim(a, t->f268);
        d = s->dc & 0x3f;
        t->dc = d;
        d |= 0x10000;
        t->dc = d;
        t->f5e8 = g_35e9a0;
        t->f8c &= 0xfd;
        t->f8c |= s->f8c & 2;
        if (!(*((unsigned char *)s + 0x59c) & 4)) {
            FUN_0014e3f0(0x114, 0);
        }
        *(short *)t = px;
        *(short *)((char *)t + 2) = py;
        t->f2 = 0xffff;
        t->f5e0 = 0;
    }
    fx_addFollowObject(r, x, y);
    return r;
}
