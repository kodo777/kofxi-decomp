/* NON-MATCHING best attempt: best 61.6%: structure recovered (two nested switches on a2[4]/a2[3], g_sides[].b07%4 flag switch, 8-entry jump table at 0x3dd290); regalloc differs (target s0=r->p, s1=obj->p, s3=obj, s2=a2; ours s0=obj->p), switch test order 0,3,2,1 of b07%4 not reproduced, jump table for c switch not emitted, s0->dc double store scheduling differs. Tried: decl order, if(r){} wrapper (worse), case reorder */
#include "symbols.h"
#include "scene.h"

typedef struct E157980 { unsigned short a; short pad; int b; short c; short d; } E157980;
typedef struct S157980 {
    short x;
    short y;
    char pad4[0x8c - 4];
    unsigned char b8c;
    char pad8d[0xdc - 0x8d];
    unsigned dc;
    char pade0[0xf2 - 0xe0];
    unsigned short f2;
    char padf4[0x268 - 0xf4];
    char w268[0x59c - 0x268];
    unsigned char b59c;
    char pad59d[0x5a0 - 0x59d];
    int w5a0;
    char pad5a4[0x5a8 - 0x5a4];
    unsigned char b5a8;
    char pad5a9[0x5ac - 0x5a9];
    E157980 ent[1];
    char pad5b8[0x5e0 - 0x5b8];
    short s5e0;
    char pad5e2[0x5e8 - 0x5e2];
    void *p5e8;
} S157980;
typedef struct R157980 { char pad[0x10]; S157980 *p; } R157980;

extern R157980 *FUN_00164aa0(void *, int, void *, int, int, int);
extern void FUN_0015c600(void);
extern void FUN_0015ef60(int, void *);
extern int FUN_0018a010(unsigned);
extern char D_35E918[];

typedef struct E9b4088 { int v; int pad[8]; } E9b4088;
extern E9b4088 g_9b4088[];

/* FUN_00157980 0x157980, 1472 bytes */
R157980 *FUN_00157980(int a0, R157980 *obj, long long *a2)
{
    S157980 *s0;
    S157980 *s1 = 0;
    R157980 *r;
    short x, y;
    unsigned char c, t2, t1;
    unsigned short v;
    unsigned short ev;
    int i;

    if (obj) {
        s1 = obj->p;
        FUN_0018a010(s1->dc);
        s1->w5a0 = -1;
        if ((s1->b59c & 1) && s1->b5a8 > 0) {
            for (i = 0; i < s1->b5a8; i++)
                FUN_0015c870(s1->ent[i].a, s1->ent[i].b, s1->ent[i].c, s1->ent[i].d);
        }
        FUN_0015c870(0x105, FUN_00189f20(s1->dc), 0);
    }
    r = FUN_00164aa0(obj, 0, FUN_0015c600, 0, 0, 0);
    if (!r) return r;
    s0 = r->p;
    x = a2[0];
    y = a2[1];
    c = a2[2];
    t2 = a2[3];
    t1 = a2[4];
    s0->b8c &= ~2;
    s0->b8c |= s1->b8c & 2;
    switch (g_sides[(s1->dc & 0xc) >> 2].b07 % 4) {
    case 0:
        s0->b8c ^= 2;
        break;
    case 2:
        s0->b8c ^= 2;
        s0->b8c ^= 1;
        break;
    case 1:
        break;
    case 3:
        s0->b8c ^= 1;
        break;
    }
    switch (t1) {
    case 4:
        FUN_0015ef60(8, s0->w268);
        g_9b4088[(s1->dc & 0xc) >> 2].v = 0x10f;
        FUN_0015c870(0x106, obj, 0, 0x10e);
        break;
    case 3:
    case 2:
    case 1:
        v = c & 3;
        if (v == 3)
            FUN_0015ef60(2, s0->w268);
        else
            FUN_0015ef60(v, s0->w268);
        g_9b4088[(s1->dc & 0xc) >> 2].v = 0x112;
        FUN_0015c870(0x106, obj, 0, 0x10d);
        break;
    default:
        switch (t2) {
        case 4:
        case 2:
        case 0:
            v = c & 3;
            if (v == 3)
                FUN_0015ef60(2, s0->w268);
            else
                FUN_0015ef60(v, s0->w268);
            switch (c) {
            case 0: ev = 0x101; break;
            case 1: ev = 0x103; break;
            case 2: ev = 0x103; break;
            case 3: ev = 0x109; break;
            case 4: ev = 0x105; break;
            case 5: ev = 0x107; break;
            case 6: ev = 0x107; break;
            case 7: ev = 0x109; break;
            default: ev = 0x101; break;
            }
            g_9b4088[(s1->dc & 0xc) >> 2].v = 0x10f;
            FUN_0015c870(0x106, obj, 0, ev);
            break;
        case 3:
            v = c & 3;
            if (v == 3)
                FUN_0015ef60(2, s0->w268);
            else
                FUN_0015ef60(v, s0->w268);
            switch (c % 4) {
            case 3: case 2: case 1: ev = 0x12d; break;
            case 0: ev = 0x12c; break;
            }
            g_9b4088[(s1->dc & 0xc) >> 2].v = 0x10f;
            FUN_0015c870(0x106, obj, 0, ev);
            break;
        case 1:
            v = c & 3;
            if (v == 3)
                FUN_0015ef60(6, s0->w268);
            else
                FUN_0015ef60(v + 4, s0->w268);
            FUN_0015c870(0x103, obj, x, y, c);
            switch (c % 4) {
            case 3: case 2: case 1: ev = 0x10b; break;
            case 0: ev = 0x10a; break;
            }
            g_9b4088[(s1->dc & 0xc) >> 2].v = 0x10f;
            FUN_0015c870(0x106, obj, 0, ev);
            break;
        }
        break;
    }
    s0->x = x;
    s0->y = y;
    s0->dc = s1->dc & 0x3f;
    s0->dc = (s1->dc & 0x3f) | 0x40000;
    s0->p5e8 = D_35E918;
    s0->f2 = 0xffff;
    s0->s5e0 = 0;
    return r;
}
