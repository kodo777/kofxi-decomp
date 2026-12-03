#include "symbols.h"

typedef struct Obj {
    short x;
    short y;
    char pad0[0x8c - 4];
    unsigned char flags;
    char pad1[0xdc - 0x8d];
    int st;
    char pad2[0xf2 - 0xe0];
    unsigned short f2;
    char pad3[0x268 - 0xf4];
    int sub;
    char pad4[0x5e0 - 0x26c];
    short s5e0;
    char pad5[0x5e8 - 0x5e2];
    int w5e8;
} Obj;

typedef struct Par {
    char pad[0x10];
    Obj *obj;
} Par;

extern int fx_applyFacingOffset(Obj *, short *, short *);
extern Par *fx_createEffectTask(Par *, int, void *, int, int, int);
extern void actor_requestSpriteAnim(int, int *);
extern void fx_addFollowObject(Par *, int, int);

/* fx_cmdSpawnOptionalFollowEffect 0x159790, 416 bytes */
/* desc: When settings flag 1 is set, spawns a follow script effect whose animation is derived from command numbers 31 to 38. */
Par *fx_cmdSpawnOptionalFollowEffect(int k, Par *par, short *p)
{
    unsigned char t;
    int s4;
    int s3;
    Obj *s2;
    short x;
    short y;

    if (g_settings.flags & 1) {
    s2 = par->obj;
    s4 = p[0];
    x = s4;
    s3 = p[4];
    y = s3;
    if (!fx_applyFacingOffset(s2, &x, &y)) return 0;
    par = fx_createEffectTask(par, 0, fx_scriptTask, 0, 0, 0);
    if (par) {
        Obj *q = par->obj;
        unsigned char kind = k;
        switch (kind) {
        case 31: case 32: case 33:
            t = kind - 5;
            break;
        case 34: case 35: case 36:
            t = kind - 8;
            break;
        case 37: case 38:
            t = kind + 4;
            break;
        }
        actor_requestSpriteAnim(t, &q->sub);
        q->st = s2->st & 0x3f;
        q->st = q->st | 0x10000;
        q->w5e8 = (int)g_35e990;
        q->flags &= 0xfd;
        q->flags |= s2->flags & 2;
        q->x = x;
        q->y = y;
        q->f2 = 0xffff;
        q->s5e0 = 0;
    }
    fx_addFollowObject(par, s4, s3);
    return par;
    }
    return 0;
}
