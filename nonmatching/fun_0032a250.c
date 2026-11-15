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

/* FUN_0032a250 0x32A250, 1264 bytes */
int FUN_0032a250(char *a0)
{
    S32A *s = (S32A *)(a0 + 292);
    E32A *e = (E32A *)(a0 + 316);
    char *q4c = a0 + 76;
    char *q64 = a0 + 100;
    unsigned short *p = s->p;
    unsigned short h = *p;
    int i, more, a, b, c, d, f;
    short z;
    p += 1;
    z = (short)(0 << 16);
    *(unsigned short *)(a0 + 304) = h & 0xE000;
    if (*(unsigned short *)(a0 + 304) & 0x2000)
        s->save = s->p;
    s->f13 = h;
    more = 1;
    for (i = 0; i < 6; i++, e++) {
        e->on = 0;
        if (more) {
            unsigned int t, u;
            short x;
            e->on = more;
            t = p[0];
            e->f8 = t & 0xFF;
            e->f14 = (t >> 12) & 3;
            e->f16 = (t >> 8) & 0xF;
            u = p[1];
            e->f15 = (u >> 14) & 3;
            e->fE = 0;
            e->fE = z | (short)(u & 0xFFF);
            more = (t >> 15) & 1;
            if (e->fE & 0x800)
                e->fE |= ~0xFFF;
            e->f10 = 0;
            e->f10 = z | (short)(p[2] & 0xFFF);
            p += 3;
            if (e->f10 & 0x800)
                e->f10 |= ~0xFFF;
        }
    }
    s->fE = *p;
    p += 1;
    {
        b = (s->fE >> 10) & 3;
        a = (s->fE >> 12) & 3;
        c = (s->fE >> 8) & 3;
        d = (s->fE >> 4) & 0xF;
        f = s->fE & 0xF;
    }
    e = (E32A *)(a0 + 316);
    for (i = 0; i < 6; i++, e++) {
        if (e->on) {
            if (s->f8 & 0x180)
                p += g_361d60[e->f16](p, &e->f16, 0);
            else
                p += g_361d60[e->f16](p, &e->f16, 1);
        }
    }
    if (s->f8 & 0x800)
        p += g_361dd0[a](p, q64, 0);
    else
        p += g_361dd0[a](p, q64, 1);
    if (s->f8 & 0x800) {
        p += g_361de0[b](p, q4c, 0);
        p += g_361de0[c](p, q4c, 0);
    } else {
        p += g_361de0[b](p, q4c, 1);
        p += g_361de0[c](p, q4c, 2);
    }
    if (!(s->f8 & 0x800)) {
        p += g_3d0cc0[d](p, a0, 1);
        p += g_3d0cc0[f](p, a0, 2);
    } else {
        p += g_3d0cc0[d](p, a0, 0);
        p += g_3d0cc0[f](p, a0, 0);
    }
    if (s->fE & 0x8000) {
        unsigned short w;
        do {
            unsigned short lo = p[0];
            w = p[1];
            p += 2;
            switch (*(unsigned char *)(a0 + 708) & 4) {
            case 0:
                FUN_0014e3f0(lo | (w << 16), (int)a0);
                break;
            case 1:
                if (g_1dc0388)
                    FUN_0014e3f0(lo | (w << 16), (int)a0);
                break;
            case 2:
                if (!g_1dc0388)
                    FUN_0014e3f0(lo | (w << 16), (int)a0);
                break;
            }
        } while (w & 0x8000);
    }
    if (!(s->fC & 0xC000))
        s->p = p;
    else
        s->p = s->save;
    return 0;
}
