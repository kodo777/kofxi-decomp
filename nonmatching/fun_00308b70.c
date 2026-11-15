/* NON-MATCHING best attempt: best 86.8%: structure/offsets right (3x-unrolled 103ac8 loops, __int128 out ptr with out++, g_nodes2 first test, sq zero stores). Diffs: s0/s4 swapped (target s=s0,out=s4; out loaded first), (n<<16)>>2>>6 folds to >>8 in ours, out[4] 64-bit constant building order (y<<37 / 0x20000000<<32 or'ing), z[] init order. Tried decl order permutations, t=r->tex local, ternary x/y. */
#include "symbols.h"

#pragma pack(1)
typedef struct { char pad; int v; } Unal308b70;
#pragma pack()

typedef struct T308b70 { char pad[0x60]; unsigned int idx; } T308b70;
typedef struct R308b70 {
    char p0[0x11c];
    unsigned int cnt;
    char p1[4];
    unsigned short *i0;
    unsigned short *i1;
    char p2[0x24];
    char *base0;
    char p3[4];
    char *base1;
    char p4[0x20];
    T308b70 *tex;
} R308b70;
typedef struct S308b70 {
    char pad[0x10];
    R308b70 *r;
    char pad2[0xa0];
    __int128 *b4;
    __int128 *b8;
    char pad3[4];
} S308b70;

extern S308b70 g_nodes307c60[];
extern int g_nodes2_307c60;
extern char s_4035e0[];
extern void FUN_001284a8(char *, int);

#define Q(i) (((unsigned long long *)out)[i])

void FUN_00308b70(void)
{
    unsigned int n, x, y;
    unsigned int i;
    T308b70 *t;
    __int128 *out;
    unsigned short *a;
    unsigned short *b;
    R308b70 *r;
    S308b70 *s;
    unsigned int z[4];

    out = (__int128 *)g_1d31e58;
    z[0] = 0;
    z[1] = 0;
    z[2] = 0;
    z[3] = 0;
    s = g_nodes307c60;
    if (g_nodes2_307c60 != 0) {
        do {
            s->b4 = out;
            r = s->r;
            out++;
            t = r->tex;
            if (t != 0 && t->idx != -1) {
                Q(0) = 0x1000000000000004ULL;
                Q(1) = 14;
                Q(2) = 0;
                Q(3) = 63;
                n = t->idx;
                x = (n < 7) ? ((((n << 16) >> 2) >> 6) + 13440) : 15232;
                y = (n < 7) ? ((((n << 10) >> 2) >> 6) + 16000) : 16028;
                if (r->base1) {
                    if (g_1d33ba0[n] == 8)
                        Q(4) = x | 0x2000000621310000ULL | ((unsigned long long)y << 37);
                    else
                        Q(4) = x | 0x2000000621410000ULL | ((unsigned long long)y << 37);
                } else {
                    if (g_1d33ba0[n] == 8)
                        Q(4) = x | 0x200000062131000eULL | ((unsigned long long)y << 37);
                    else
                        Q(4) = x | 0x200000062141000eULL | ((unsigned long long)y << 37);
                }
                Q(5) = 6;
                Q(6) = 0;
                Q(7) = 20;
                Q(8) = 5;
                Q(9) = 8;
                out += 5;
            }
            if (r->base1) {
                Q(0) = r->cnt | (unsigned long long)(__int128)0x90adc00000008000ULL;
                Q(1) = 0x0000000513513513ULL;
                out++;
                s->b8 = out;
                a = r->i0;
                b = r->i1;
                if (a == 0) {
                    r->cnt = 0;
                } else {
                    for (i = 0; i < r->cnt; i++) {
                        FUN_00103ac8(out++, r->base0 + *a++ * 16);
                        FUN_00103ac8(out++, r->base1 + *b++ * 16);
                        FUN_00103ac8(out++, z);
                        FUN_00103ac8(out++, r->base0 + *a++ * 16);
                        FUN_00103ac8(out++, r->base1 + *b++ * 16);
                        FUN_00103ac8(out++, z);
                        FUN_00103ac8(out++, r->base0 + *a++ * 16);
                        FUN_00103ac8(out++, r->base1 + *b++ * 16);
                        FUN_00103ac8(out++, z);
                    }
                }
            } else {
                Q(0) = r->cnt | 0x60a9c00000008000ULL;
                Q(1) = 0x535353;
                out++;
                s->b8 = out;
                a = r->i0;
                if (a == 0) {
                    r->cnt = 0;
                } else {
                    for (i = 0; i < r->cnt; i++) {
                        FUN_00103ac8(out++, r->base0 + *a++ * 16);
                        FUN_00103ac8(out++, z);
                        FUN_00103ac8(out++, r->base0 + *a++ * 16);
                        FUN_00103ac8(out++, z);
                        FUN_00103ac8(out++, r->base0 + *a++ * 16);
                        FUN_00103ac8(out++, z);
                    }
                }
            }
            *s->b4 = 0;
            *(unsigned int *)s->b4 = ((unsigned int)((char *)out - ((char *)s->b4 + 16)) >> 4) + 0x10000000;
            s++;
            *out = 0;
            *(unsigned int *)out = 0x70000000;
            out++;
        } while (s->r != 0);
    }
    if ((int)out > g_1d31e58 + 0x180000)
        ((Unal308b70 *)0)->v = 1;
    FUN_001284a8(s_4035e0, (int)out - g_1d31e58);
}
