/* NON-MATCHING best attempt: best 95.3%: (short)0 fixed by store-forwarding 'g->fE = 0; g->fE |= (short)(u & 0xFFF);' and 'g->on = 1'; table calls advance p in BYTES ((char*)p + ret); separate g=e copy for loop 1, e reused in loop 2; decl order p,q64,e,q4c fixed s-reg order. Left: loop-1 temp regs (target t0-t2 / a0=g,a2=i; ours a4/a5, move order), srl >>15 'more' scheduled before sb f14, sra 10/12 and s7/s8 swapped (tried swapping a/b decls), table-call chains use s1 for p instead of s4 (p not kept in one reg), tail do-while needs sltu (bool flag var?) and the fC&0xC000 if/else is inverted (beqzl: try 'if (fC & 0xC000) save; else p' order) */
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

typedef int (*PFn)(unsigned short *, void *, int);

extern PFn g_361d60[];
extern PFn g_361dd0[];
extern PFn g_361de0[];
extern PFn g_3d0cc0[];
extern int g_1dc0388;
extern void FUN_0014e3f0(int, int);

#define ADV(call) p = (unsigned short *)((char *)p + (call))

/* FUN_0032a250 0x32A250, 1264 bytes */
int FUN_0032a250(char *a0)
{
    unsigned short *p;
    char *q64 = a0 + 100;
    E32A *e = (E32A *)(a0 + 316);
    char *q4c = a0 + 76;
    S32A *s;
    unsigned short h;
    int i, more;
    E32A *g;
    int b, a, c, d, f;
    p = ((S32A *)(a0 + 292))->p;
    h = *p;
    p += 1;
    *(unsigned short *)(a0 + 304) = h & 0xE000;
    s = (S32A *)(a0 + 292);
    if (*(unsigned short *)(a0 + 304) & 0x2000)
        s->save = s->p;
    s->f13 = h;
    more = 1;
    g = e;
    for (i = 0; i < 6; i++, g++) {
        g->on = 0;
        if (more) {
            unsigned int t, u;
            g->on = 1;
            t = p[0];
            g->f8 = t & 0xFF;
            g->f14 = (t >> 12) & 3;
            g->f16 = (t >> 8) & 0xF;
            u = p[1];
            g->f15 = (u >> 14) & 3;
            g->fE = 0;
            g->fE |= (short)(u & 0xFFF);
            more = (t >> 15) & 1;
            if (g->fE & 0x800)
                g->fE |= ~0xFFF;
            g->f10 = 0;
            g->f10 |= (short)(p[2] & 0xFFF);
            p += 3;
            if (g->f10 & 0x800)
                g->f10 |= ~0xFFF;
        }
    }
    s->fE = *p;
    p += 1;
    a = (s->fE >> 10) & 3;
    b = (s->fE >> 12) & 3;
    c = (s->fE >> 8) & 3;
    d = (s->fE >> 4) & 0xF;
    f = s->fE & 0xF;
    for (i = 0; i < 6; i++, e++) {
        if (e->on) {
            if (s->f8 & 0x180)
                ADV(g_361d60[e->f16](p, &e->f16, 0));
            else
                ADV(g_361d60[e->f16](p, &e->f16, 1));
        }
    }
    if (s->f8 & 0x800)
        ADV(g_361dd0[b](p, q64, 0));
    else
        ADV(g_361dd0[b](p, q64, 1));
    if (s->f8 & 0x800) {
        ADV(g_361de0[a](p, q4c, 0));
        ADV(g_361de0[c](p, q4c, 0));
    } else {
        ADV(g_361de0[a](p, q4c, 1));
        ADV(g_361de0[c](p, q4c, 2));
    }
    if (s->f8 & 0x800) {
        ADV(g_3d0cc0[d](p, a0, 0));
        ADV(g_3d0cc0[f](p, a0, 0));
    } else {
        ADV(g_3d0cc0[d](p, a0, 1));
        ADV(g_3d0cc0[f](p, a0, 2));
    }
    if (s->fE & 0x8000) {
        unsigned short w;
        do {
            int v;
            w = p[1];
            v = p[0] | (w << 16);
            p += 2;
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
        } while ((w & 0x8000) != 0);
    }
    if (!(s->fC & 0xC000))
        s->p = p;
    else
        s->p = s->save;
    return 0;
}
