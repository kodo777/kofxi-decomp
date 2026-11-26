/* NON-MATCHING best attempt: best 75.9%: parked retry 2026-11-26 (3 attempts): opt_propagation off on p=&g[g_cnt++] 75.7% and on n/off-before-store 75.7% (byte-identical to no pragma: source order of idx*17 vs counter store is normalised away), static inline setEnt(&g[g_cnt++],...) 71.7% (drops s0 use, 164 bytes). Target keeps idx*17 in s0 computed before the counter sw and defers lw 0x30/lbu 0x28(sp) into v1. Untried: opt_common_subs off, schedule/peephole pragmas, int (*)[17] row view, volatile counter */
/* NON-MATCHING best attempt: best 75.9%: retry (3 attempts): p=&g[g_cnt++] 75.7%, p=&g[g_cnt]; g_cnt++ 75.7% (identical code: ours does sll/addu idx*17 after the counter store, target before, into s0), direct g[n].field per store 0% (CW builds a separate lui/addiu address per field, 396 bytes). */
/* NON-MATCHING best attempt: best 75.9%: stores/offsets match, but target computes idx*17 (sll/addu into s0) before the counter store and keeps base in t9 with separate sll/addu, and defers lw 0x30(sp)/lbu 0x28(sp); ours schedules these differently. Tried struct array index, int* idx*17, n/off locals, base local */
#include "symbols.h"

typedef struct {
    int x0;
    int x1;
    int x2;
    int x3;
    int y0;
    int y1;
    int y2;
    int y3;
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    int g;
    unsigned char h0;
    unsigned char h1;
    unsigned char h2;
    unsigned char h3;
    int i;
} RectEnt;
extern int g_1cb0c68;
extern RectEnt g_1cb0d00[];

/* FUN_00302ea0 0x302EA0, 176 bytes */
void FUN_00302ea0(int a0, int a1, int a2, int a3, int t0, int t1, int t2, int t3, int s0, unsigned char s1, int s2, unsigned char s3)
{
    RectEnt *p;
    int n;
    int x1 = a0 + a3;
    int y1 = a1 + t0;
    int off;
    RectEnt *base = g_1cb0d00;
    n =g_1cb0c68;
    off = n * 17;
    g_1cb0c68 = n + 1;
    p = (RectEnt *)((char *)base + off * 4);
    p->x1 = a0; p->x0 = a0;
    p->x3 = x1; p->x2 = x1;
    p->y2 = a1; p->y0 = a1;
    p->y3 = y1; p->y1 = y1;
    p->a = a3; p->b = t0; p->c = t1; p->d = t2; p->e = t3;
    p->f = s0; p->g = a2;
    p->h1 = s3; p->h0 = s3;
    p->i = s2;
    p->h2 = s1;
    (void)0;
}
