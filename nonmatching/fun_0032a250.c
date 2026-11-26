/* NON-MATCHING best attempt: best 98.7%: fixed (95.3->98.7) by: p as char* with plain 'p += tbl[i](p,..)' chains (no casts, no temp: fixes all s4/s1/s2 p splits), b computed before a (fixes sra 10/12 + s7/s8), tail 'more=1; while(more){...; more=(w&0x8000)!=0;}' (sltu), if (fC&0xC000) save else p (beqzl), 'u=p[2]' loaded before 'g->f10=0', 'more=(t>>15)&1' placed between f8 and f14 stores, 'for (i=0, g=e; ...)' (move order). Left: loop-1 temps shown as t0/t1/t2 in target vs a4/a5/a6 in ours (19 words; same pattern, maybe only naming or real reg diff), and switch head schedules 'or a0,a1,a0' before beq instead of in its delay slot after 'addiu s4,4' (try computing v after p += 4, or v as unsigned). Tried: '&= 1' split of more (folded back) */
/* NON-MATCHING best attempt: best 72.2%: loop-invariant (short)0 (dsll32/dsra32 zero, kept in v0 and OR-ed in) is constant-folded in ours (tried short z=0, (short)0 inline, z=(short)(0<<16)); also local ptr reg order (target s6=a0+0x64,s3=a0+0x13c,s2=a0+0x4c,s4=p) and a1 'more' flag/v1 copy of on differ; rest of structure (tables, switch, tail) untested past the first loop */
#include "symbols.h"

typedef struct E32A {
    unsigned char on;
    char pad1[7];
    short f8;
    char padA[4];
    short fE;
    short f10;
    char pad12[2];
    unsigned char f14, f15, f16;
    char pad17[17];
} E32A;

typedef struct S32A {
    unsigned short *p;
    unsigned short *save;
    unsigned short f8;
    char padA[2];
    unsigned short fC;
    unsigned short fE;
    unsigned char f10, f11, f12, f13;
} S32A;

typedef int (*PFn)(char *, void *, int);

extern PFn g_361d60[];
extern PFn g_361dd0[];
extern PFn g_361de0[];
extern PFn g_3d0cc0[];
extern int g_1dc0388;
extern void FUN_0014e3f0(int, int);

#define H(k) (((unsigned short *)p)[k])

/* FUN_0032a250 0x32A250, 1260 bytes */
int FUN_0032a250(char *a0)
{
    char *p, *q;
    char *q64 = a0 + 100;
    E32A *e = (E32A *)(a0 + 316);
    char *q4c = a0 + 76;
    S32A *s;
    unsigned short h;
    int i, more;
    E32A *g;
    int b, a, c, d, f;
    p = (char *)((S32A *)(a0 + 292))->p;
    h = H(0);
    p += 2;
    *(unsigned short *)(a0 + 304) = h & 0xE000;
    s = (S32A *)(a0 + 292);
    if (*(unsigned short *)(a0 + 304) & 0x2000)
        s->save = s->p;
    s->f13 = h;
    more = 1;
    for (i = 0, g = e; i < 6; i++, g++) {
        g->on = 0;
        if (more) {
            unsigned int t, u;
            g->on = 1;
            t = H(0);
            g->f8 = t & 0xFF;
            more = (t >> 15) & 1;
            g->f14 = (t >> 12) & 3;
            g->f16 = (t >> 8) & 0xF;
            u = H(1);
            g->f15 = (u >> 14) & 3;
            g->fE = 0;
            g->fE |= (short)(u & 0xFFF);
            if (g->fE & 0x800)
                g->fE |= ~0xFFF;
            u = H(2);
            g->f10 = 0;
            g->f10 |= (short)(u & 0xFFF);
            p += 6;
            if (g->f10 & 0x800)
                g->f10 |= ~0xFFF;
        }
    }
    s->fE = H(0);
    p += 2;
    b = (s->fE >> 12) & 3;
    a = (s->fE >> 10) & 3;
    c = (s->fE >> 8) & 3;
    d = (s->fE >> 4) & 0xF;
    f = s->fE & 0xF;
    for (i = 0; i < 6; i++, e++) {
        if (e->on) {
            if (s->f8 & 0x180)
                p += g_361d60[e->f16](p, &e->f16, 0);
            else
                p += g_361d60[e->f16](p, &e->f16, 1);
        }
    }
    if (s->f8 & 0x800)
        p += g_361dd0[b](p, q64, 0);
    else
        p += g_361dd0[b](p, q64, 1);
    if (s->f8 & 0x800) {
        p += g_361de0[a](p, q4c, 0);
        p += g_361de0[c](p, q4c, 0);
    } else {
        p += g_361de0[a](p, q4c, 1);
        p += g_361de0[c](p, q4c, 2);
    }
    if (s->f8 & 0x800) {
        p += g_3d0cc0[d](p, a0, 0);
        p += g_3d0cc0[f](p, a0, 0);
    } else {
        p += g_3d0cc0[d](p, a0, 1);
        p += g_3d0cc0[f](p, a0, 2);
    }
    if (s->fE & 0x8000) {
        unsigned short w;
        more = 1;
        while (more) {
            int v;
            w = H(1);
            v = H(0) | (w << 16);
            p += 4;
            switch (*(unsigned char *)(a0 + 708) & 4) {
            case 0:
                FUN_0014e3f0(v, (int)a0);
                break;
            case 1:
                if (g_1dc0388)
                    FUN_0014e3f0(v, (int)a0);
                break;
            case 2:
                if (!g_1dc0388)
                    FUN_0014e3f0(v, (int)a0);
                break;
            }
            more = (w & 0x8000) != 0;
        }
    }
    if (s->fC & 0xC000)
        s->p = s->save;
    else
        s->p = (unsigned short *)p;
    return 0;
}
