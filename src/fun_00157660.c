#include "symbols.h"
#include "camera.h"

typedef struct O157660 { char pad[0x1c]; struct R157660 *c; } O157660;
typedef struct S157660 {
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
    char pad276[0x498 - 0x276];
    unsigned f498;
    char pad49c[0x5dc - 0x49c];
    struct O157660 *o;
    short s5e0;
    char pad5e2[0x5e8 - 0x5e2];
    void *p5e8;
} S157660;
typedef struct R157660 { char pad[0x10]; S157660 *p; } R157660;

extern R157660 *FUN_00164aa0(void *, int, void *, int, int, int);
extern void FUN_0015c600(void);
extern void FUN_0015ef60(int, void *);
extern float FUN_0012f9c0(unsigned, unsigned char);
extern void FUN_00305010(void *, void *, void *);
extern void *charRes_get(int);
extern char s_3636e8[];
extern char D_35EBB8[];

/* FUN_00157660 0x157660, 400 bytes */
int FUN_00157660(int a0, S157660 *self)
{
    R157660 *c = self->o->c;
    S157660 *s = c->p;
    R157660 *r;
    S157660 *t;
    self->flags &= ~0x400;
    if ((s->f498 & 0x20) || self->cnt-- == 0)
        return 1;
    if (self->y < (*(short *)&g_cam.scrollY) - 0x100) {
    r = FUN_00164aa0(c, 0, FUN_0015c600, 0, 0, 0);
    if (r) {
        t = r->p;
        t->ea = 0x31;
        FUN_00305010(t->name, s_3636e8, charRes_get(0x31));
        FUN_0015ef60(self->w274, (char *)t + 0x268);
        t->dc = s->dc & 0x3f;
        t->dc = t->dc | 0x10000;
        t->p5e8 = D_35EBB8;
        t->b8c = s->b8c;
        if (t->b8c & 2)
            t->x = self->x - 0x150;
        else
            t->x = self->x + 0x150;
        t->y = self->y + 0x400;
        t->w48 = self->w48;
        t->w4c = self->w4c;
        t->f2 = 0xffff;
        t->s5e0 = 0;
        t->b8 = 10;
        t->f = FUN_0012f9c0(t->dc, t->b8);
        t->flags |= 0x400;
        t->cnt = self->cnt + 1;
    }
    return 1;
    }
    return 0x80;
}
