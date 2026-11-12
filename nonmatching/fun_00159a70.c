/* NON-MATCHING best attempt: best 96.9%: switch layout matches (cases written ascending, 81 falls into default); remaining: case 78-80 scheduling (target addiu v0,v1,-43 before lbu v1,298 vs ours lbu first) and missing tail andi a0,0xff; tried int/uchar k and a, if-chain, casts, uchar param */
#include "symbols.h"

typedef struct S159A70 { char pad[0x8c]; unsigned char f8c; char pad1[0xdc - 0x8d]; unsigned dc; char pad2[0xf2 - 0xe0]; unsigned short f2; char pad3[0x268 - 0xf4]; char f268[0x298 - 0x268]; unsigned char f298; char pad4[0x5e0 - 0x299]; short f5e0; char pad5[6]; void *f5e8; } S159A70;
typedef struct O159A70 { char pad[0x10]; S159A70 *p; } O159A70;

extern int FUN_001563d0(S159A70 *, short *, short *);
extern O159A70 *FUN_00164aa0(O159A70 *, int, void *, int, int, int);
extern void FUN_0015c600(void);
extern void FUN_0015ef60(unsigned char, void *);
extern void FUN_0014e3f0(int, int);
extern void FUN_0015c820(O159A70 *, short, short);
extern char g_35e9a0[];

/* FUN_00159a70 0x159A70, 480 bytes */
O159A70 *FUN_00159a70(int a0, O159A70 *o, short *q)
{
    O159A70 *r;
    S159A70 *s = o->p;
    short x = q[0];
    short px = x;
    short y = q[4];
    short py = y;
    if (!FUN_001563d0(s, &px, &py)) return 0;
    r = FUN_00164aa0(o, 0, FUN_0015c600, 0, 0, 0);
    if (r) {
        int k = a0 & 0xff;
        S159A70 *t = r->p;
        unsigned d;
        unsigned char a;
        switch (k) {
        case 41:
        case 42:
        case 43:
            a = (unsigned char)(k - 6);
            break;
        case 78:
        case 79:
        case 80:
            a = (unsigned char)(k - 43);
            t->f298 += 3;
            break;
        case 81:
            t->f298 += 3;
        default:
            a = 39;
            break;
        }
        FUN_0015ef60(a, t->f268);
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
    FUN_0015c820(r, x, y);
    return r;
}
