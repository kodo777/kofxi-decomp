/* NON-MATCHING best attempt: best 97.6%: only s0/s4 swap left (target s=s0, out=s4; ours out=s0, s=s4). Fixed from 86.8%: out[4] is a GS TEX0-style or-chain x | 0x0000000621310000 | (u64)y<<37 | 0x2000000000000000 (cld term last, base1==0 branch uses 0xe<<32 not low 0xe), shifts as (n<<16)/4/64 (CW keeps srl 2; srl 6). Tried for(s=g;s->r;s++) and index g[j] loops (same swap, and lose the g_nodes2 reloc name), s assigned before out. Next: permuter on regalloc. */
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

    s = g_nodes307c60;
    out = (__int128 *)g_1d31e58;
    z[0] = 0;
    z[1] = 0;
    z[2] = 0;
    z[3] = 0;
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
                x = (n < 7) ? ((n << 16) / 4 / 64 + 13440) : 15232;
                y = (n < 7) ? ((n << 10) / 4 / 64 + 16000) : 16028;
                if (r->base1) {
                    if (g_1d33ba0[n] == 8)
                        Q(4) = (unsigned long long)x | 0x0000000621310000ULL | ((unsigned long long)y << 37) | 0x2000000000000000ULL;
                    else
                        Q(4) = (unsigned long long)x | 0x0000000621410000ULL | ((unsigned long long)y << 37) | 0x2000000000000000ULL;
                } else {
                    if (g_1d33ba0[n] == 8)
                        Q(4) = (unsigned long long)x | 0x0000000e21310000ULL | ((unsigned long long)y << 37) | 0x2000000000000000ULL;
                    else
                        Q(4) = (unsigned long long)x | 0x0000000e21410000ULL | ((unsigned long long)y << 37) | 0x2000000000000000ULL;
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
