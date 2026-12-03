#include "symbols.h"

typedef struct T158480 {
    short x; short y; char p0[0x88]; unsigned char f8c; char p1[0x4f]; unsigned dc; char p2[0x12];
    unsigned short fF2; char p3[0x4ec]; short f5e0; char p4[6]; void *f5e8;
} T158480;
typedef struct O158480 { char pad[0x10]; T158480 *p; } O158480;
typedef struct A158480 { short a; char pad[6]; short b; char pad2[6]; unsigned char c; } A158480;

extern O158480 *fx_createEffectTask(O158480 *, int, void *, int, int, int);
extern int actor_requestSpriteAnim(unsigned char a, void *b);
extern char D_35E930[];

/* fx_cmdSpawnOptionalEffect 0x158480, 336 bytes */
/* desc: When settings flag 1 is set, spawns a script effect with animation 26 to 28 at the given position, facing like its owner. */
O158480 *fx_cmdSpawnOptionalEffect(int a0, O158480 *o, A158480 *a)
{
    if (g_settings.flags & 1) {
        O158480 *r;
        unsigned char c;
        short y;
        T158480 *s;
        short x;
        s = o->p;
        x = a->a;
        y = a->b;
        c = a->c;
        r = fx_createEffectTask(o, 0, fx_scriptTask, 0, 0, 0);
        if (r) {
            int k = c & 3;
            T158480 *t = r->p;
            unsigned char id;
            unsigned d;
            switch (k) {
            case 0:
            case 1:
            case 2:
                id = (k + 26) & 0xff;
                break;
            default:
                id = 26;
                break;
            }
            actor_requestSpriteAnim(id & 0xff, (char *)t + 0x268);
            d = s->dc & 0x3f;
            t->dc = d;
            d |= 0x40000;
            t->dc = d;
            t->f5e8 = D_35E930;
            t->f8c &= 0xfd;
            t->f8c |= s->f8c & 2;
            t->x = x;
            t->y = y;
            t->fF2 = 0xffff;
            t->f5e0 = 0;
        }
        return r;
    }
    return 0;
}

/* fx_cmdSetPendingCode 0x1585B0, 32 bytes */
