#include "symbols.h"
#include "camera.h"

typedef struct O1577F0 { char pad[0x1c]; struct R1577F0 *c; } O1577F0;
typedef struct S1577F0 {
    short x;
    short y;
    float f;
    unsigned char b8;
    char pad9[0x48 - 9];
    int w48;
    int w4c;
    char pad50[0x8c - 0x50];
    unsigned char b8c;
    char pad8d[0x9c - 0x8d];
    char name[0xdc - 0x9c];
    unsigned dc;
    char pade0[0xea - 0xe0];
    short ea;
    char padec[0xf2 - 0xec];
    unsigned short f2;
    char padf4[0x266 - 0xf4];
    unsigned short cnt;
    char pad268[0x270 - 0x268];
    unsigned flags;
    unsigned short w274;
    char pad276[0x490 - 0x276];
    unsigned f490;
    char pad494[0x5dc - 0x494];
    struct O1577F0 *o;
    short s5e0;
    char pad5e2[0x5e8 - 0x5e2];
    void *p5e8;
} S1577F0;
typedef struct R1577F0 { char pad[0x10]; S1577F0 *p; } R1577F0;

extern R1577F0 *fx_createEffectTask(void *, int, void *, int, int, int);
extern void actor_requestSpriteAnim(int, void *);
extern void gfx_initSpriteWorkWithData(void *, void *, void *);
extern void *charRes_get(int);
extern char s_3636e8[];
extern char D_35EBC0[];

/* fx_opRespawnPastBottom 0x1577F0, 400 bytes */
/* desc: Effect script op that, once the effect is below the screen, spawns a successor 0x400 higher and ends the current one. */
int fx_opRespawnPastBottom(int a0, S1577F0 *self)
{
    R1577F0 *c = self->o->c;
    S1577F0 *s = c->p;
    R1577F0 *r;
    S1577F0 *t;
    self->flags &= ~0x400;
    if (!(s->f490 & 0x2000) || self->cnt-- == 0) {
        stage_setEnabled(1);
        return 1;
    }
    if ((*(short *)&g_cam.scrollY) + 0x2e0 < self->y) {
        r = fx_createEffectTask(c, 0, fx_scriptTask, 0, 0, 0);
        if (r) {
            t = r->p;
            t->ea = 0x31;
            gfx_initSpriteWorkWithData(t->name, s_3636e8, charRes_get(0x31));
            actor_requestSpriteAnim(self->w274, (char *)t + 0x268);
            t->dc = s->dc & 0x3f;
            t->dc = t->dc | 0x10000;
            t->p5e8 = D_35EBC0;
            t->b8c = s->b8c;
            t->x = self->x;
            t->y = self->y - 0x400;
            t->w48 = self->w48;
            t->w4c = self->w4c;
            t->f2 = 0xffff;
            t->s5e0 = 0;
            t->b8 = 10;
            t->f = gfx_nextObjDepth(t->dc, t->b8);
            t->flags |= 0x400;
            t->cnt = self->cnt + 1;
        }
        return 1;
    }
    return 0x80;
}

/* FUN_00157970 0x157970, 8 bytes */
int FUN_00157970(void)
{
    return 0;
}
