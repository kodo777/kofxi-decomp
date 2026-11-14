/* NON-MATCHING best attempt: best 97.9% (FUN_00156d50 100%, FUN_00156fc0 94.2%): fixed float part with one unsigned c reused for cnt and *a0 plus '*p += c/100.0f'. Left: (1) a0[1]==1 test compiles to bnel, target beql with lw 0x5dc in delay + b to shared lhu (nested if, &&, empty-then if/else all give bnel; old if/else with c= in both arms gave beql but duplicated lhu); (2) target keeps self (a1) live: dc loaded to v1 not a1, *a0 in a2 not v0 (3rd param c had no effect). Try permuter / goto-based shape */
#include "symbols.h"
#include "sidework.h"

typedef struct S156d50 {
    short x;
    short y;
    char pad0[0xdc - 4];
    unsigned dc;
    char pad1[0xf2 - 0xe0];
    unsigned short f2;
    char pad2[0xf7 - 0xf4];
    unsigned char bf7;
    char pad3[0x266 - 0xf8];
    unsigned short cnt;
    int f268;
    char pad5[0x270 - 0x26c];
    unsigned f270;
    unsigned char b274;
    char pad6[0x292 - 0x275];
    unsigned short w292;
    char pad7[0x298 - 0x294];
    unsigned char b298;
    char pad8[0x498 - 0x299];
    unsigned f498;
    char pad8b[0x5dc - 0x49c];
    struct O156d50 *o;
    unsigned short f5e0;
    char pad9[0x5e8 - 0x5e2];
    void *p5e8;
} S156d50;
typedef struct R156d50 { char pad[0x10]; S156d50 *p; } R156d50;
typedef struct O156d50 { char pad[0x1c]; R156d50 *c; } O156d50;

extern R156d50 *FUN_00164aa0(int, int, void *, int, int, int);
extern void FUN_0015c600(void);
extern int FUN_0015ef60(unsigned char, int *);
extern char D_35E8C0[];

/* FUN_00156d50 0x156D50, 976 bytes */
int FUN_00156d50(int a0, S156d50 *self)
{
    O156d50 *o = self->o;
    S156d50 *s = o->c->p;
    int *slot = (int *)((char *)&g_sideWork[0].i0c + ((s->dc & 0xc) >> 2) * 0x24);
    if ((int)o != *slot) {
        self->f5e0 |= 0x8000;
        return 1;
    }
    if (self->bf7 != s->w292 - 1) {
        *slot = 0;
        return 1;
    }
    if (self->f270 & 0x49200) {
        return 0x80;
    }
    {
        self->cnt = self->cnt - 1;
        if (self->cnt == 0) {
        R156d50 *r = FUN_00164aa0(0, 0, FUN_0015c600, 0, 0, 0);
        if (r) {
            S156d50 *t = r->p;
            unsigned d;
            unsigned char a;
            unsigned char b;
            unsigned short u;
            FUN_0015ef60(self->b274, &t->f268);
            d = s->dc & 0x3f;
            t->dc = d;
            t->dc = d | 0x10000;
            t->p5e8 = D_35E8C0;
            t->b298 = self->b298;
            a = 80.0f * rand_unitFloat();
            t->x = s->x + a - 40;
            b = 60.0f * rand_unitFloat();
            t->y = s->y - b - 40;
            t->f2 = 0xffff;
            t->f5e0 = 0;
            u = 16.0f * rand_unitFloat();
            self->cnt = u + 1;
        }
        }
    }
    return 0x80;
}

extern unsigned char g_9b4070;
#define g_9bd9c0f (*(float *)&g_9bd9c0)

/* FUN_00156fc0 0x156FC0 */
int FUN_00156fc0(unsigned char *a0, S156d50 *self)
{
    unsigned c;
    float *p;
    float f;
    if (a0[1] == 1) {
        if (self->o->c->p->f498 & 0x20) {
            return 3;
        }
    }
    c = self->cnt;
    if (c) {
        if (self->f270 & 0x49200) {
            return 0x80;
        }
        self->cnt = c - 1;
        if ((int)self->cnt <= 0) {
            return 3;
        }
    }
    p = (float *)((char *)&g_9b4070 + 12 + ((self->dc & 0xc) >> 2) * 0x24);
    c = *a0;
    if (c) {
        *p += c / 100.0f;
        if (!(*p < 1.0f)) {
            *p = 1.0f;
            if (g_9bd9c0f < 1.0f) {
                g_9bd9c0f = 1.0f;
            }
            return 3;
        }
    }
    if (g_9bd9c0f < *p) {
        g_9bd9c0f = *p;
    }
    return 0x80;
}
