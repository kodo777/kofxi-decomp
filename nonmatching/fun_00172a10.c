/* NON-MATCHING best attempt: best 96.5%: optsweep pragma (push / opt_addtogetherconstantpartsoftreeexpressions off / pop) took 94.4% -> 96.5%, same length; built with --rodata 0x363630 0x3636e8. Prologue and body match except: (1) ring writes 0x1730a8/0x173114/0x173154: target loads index into a0 first and computes idx*4 + p (addu a0,a0,s4), ours p + idx*4 with a0/a1 swapped; also the else-if addu v1,v1,s4. The pragma caused this (it matched without it). Writing idx + p->r1 / p->a1A + p->r1 changed nothing. (2) tail 0x172fa8-0x173030: target stores p->a4 right after p->a2 and loads p->a4/p->a2 for a6 before the hb[1]/ha[1] stores; ours sinks the p->a4 store and loads after. Taking p->a4/p->a2 into temps c/d before the stores gave identical code (96.5%). Moving the ha/hb pointers + n=0 before prev=p->a4 gave 96.4% (worse). Next: try the pragma only around a split (or a different opt_ pragma) so the ring part stays as before; try s5 stored via p->a4 = s5 before p->a2 = prev, or prev kept in p->a2 directly */
#define g_padSlots g_padSlots_symbols_h
#include "symbols.h"
#undef g_padSlots

typedef struct {
    unsigned short a, b;
} Ring;

typedef struct {
    unsigned short a0, a2, a4, a6, a8, aA, aC, aE, a10, a12, a14, a16, a18;
    unsigned short a1A;
    Ring r1[64];
    unsigned short a11C;
    Ring r2[64];
    unsigned short a21E;
    unsigned short a220, a222;
    unsigned short a224[4];
    char pad[0x22E - 0x22C];
} Slot172a10;

typedef struct {
    unsigned short a0, a2, a4, a6;
} In172a10;

extern Slot172a10 g_padSlots[];
extern Slot172a10 g_charTbl[];
extern unsigned short g_9b48a0[][2];
extern unsigned short g_9b489e[][2];

#pragma push
#pragma opt_addtogetherconstantpartsoftreeexpressions off
/* FUN_00172a10 0x172A10, 1968 bytes */
void FUN_00172a10(int i)
{
    unsigned short a3 = 0, a2 = 0, s5 = 0;
    int tbl1[4][4] = { { 1, 2, 4, 8 }, { 2, 1, 4, 8 }, { 1, 2, 8, 4 }, { 2, 1, 8, 4 } };
    int tbl2[30] = { 0x100, 0x200, 0x400, 0x800, 0x1000, 0x100, 0x200, 0x400, 0x800, 0x1000,
                     0x100, 0x200, 0x400, 0x800, 0x1000, 0x100, 0x200, 0x400, 0x800, 0x1000,
                     0x100, 0x200, 0x400, 0x800, 0x1000, 0x100, 0x200, 0x400, 0x800, 0x1000 };
    unsigned short arr[5];
    unsigned short in1, in2, s2, t1;
    int k, t;
    Ring *e;
    unsigned short prev, *hb, *ha, n, idx;
    Slot172a10 *p = &g_padSlots[i];
    Slot172a10 *q = &g_charTbl[i];

    in1 = q->a4;
    if (in1 & 1) a3 |= 1;
    if (in1 & 2) a3 |= 2;
    if (p->a0 & 1) {
        if (in1 & 4) a3 |= 8;
        if (in1 & 8) a3 |= 4;
    } else {
        if (in1 & 4) a3 |= 4;
        if (in1 & 8) a3 |= 8;
    }
    t = 0;
    if (p->a0 & 2) t |= 1;
    if (p->a0 & 4) t |= 2;
    for (k = 0; k < 4; k++) {
        if (a3 & (1 << k)) s5 |= (unsigned short)tbl1[t][k];
    }
    arr[g_92ef30] = 0x100;
    arr[g_92ef32] = 0x200;
    arr[g_92ef34] = 0x400;
    arr[g_92ef36] = 0x800;
    arr[g_92ef38] = 0x1000;
    if (in1 & 0x100) a3 |= arr[0];
    if (in1 & 0x200) a3 |= arr[1];
    if (in1 & 0x400) a3 |= arr[2];
    if (in1 & 0x800) a3 |= arr[3];
    if (in1 & 0x1000) a3 |= arr[4];
    if (in1 & 0x2000) a3 |= 0x2000;
    if (in1 & 0x4000) a3 |= 0x4000;
    if (in1 & 0x8000) a3 |= 0x8000;
    in2 = q->a6;
    if (in2 & 0x100) a2 |= arr[0];
    if (in2 & 0x200) a2 |= arr[1];
    if (in2 & 0x400) a2 |= arr[2];
    if (in2 & 0x800) a2 |= arr[3];
    if (in2 & 0x1000) a2 |= arr[4];
    if (in2 & 0x2000) a2 |= 0x2000;
    if (in2 & 0x4000) a2 |= 0x4000;
    if (in2 & 0x8000) a2 |= 0x8000;
    s2 = a3;
    if (p->a0 & 8) {
        for (k = 0; k < 4; k++) {
            int m = 0x100 << k;
            if (a2 & m) p->a224[k] = 0x100 << ((int)(40.0f * rand_unitFloat()) & 3);
            if (s2 & m) s5 |= p->a224[k];
        }
        s5 |= s2 & 0x1000;
    } else {
        for (k = 0; k < 5; k++) {
            if (s2 & (0x100 << k)) s5 |= (unsigned short)tbl2[k];
        }
    }
    s5 |= s2 & 0x2000;
    s5 |= s2 & 0x4000;
    s5 |= s2 & 0x8000;
    if (s5 & 0x100) { if (p->aE < 0xffff) p->aE++; }
    if (s5 & 0x200) { if (p->a10 < 0xffff) p->a10++; }
    if (s5 & 0x400) { if (p->a12 < 0xffff) p->a12++; }
    if (s5 & 0x800) { if (p->a14 < 0xffff) p->a14++; }
    if (s5 & 0x1000) { if (p->a16 < 0xffff) p->a16++; }
    if (s5 & 0x2000) { if (p->a18 < 0xffff) p->a18++; }

    n = 0;
    prev = p->a4;
    p->a2 = prev;
    p->a4 = s5;
    t1 = s5 & (prev ^ s5);
    g_9b489e[i][1] = g_9b48a0[i][1];
    g_9b48a0[i][1] = t1 & 0x3f00;
    p->a6 = p->a4 & (p->a2 ^ p->a4);
    n |= g_9b48a0[i][0];
    n |= g_9b48a0[i][1];
    p->a8 = p->a2 & (p->a2 ^ p->a4);
    p->aC = 0;
    if (t1) p->aC = n;
    if ((p->a6 | p->a8) != 0) {
        p->a220 = 16;
        p->a222 = 0;
    }
    if (p->a222 == 0) p->aA = p->a4;
    else p->aA = 0;
    idx = p->a1A;
    if ((p->a2 ^ p->a4) != 0) {
        p->a1A = (unsigned short)(idx + 1) % 64;
        e = &p->r1[p->a1A];
        e->b = p->a4;
        e->a = 1;
    } else if (p->r1[idx].a < 0x8000) {
        p->r1[idx].a++;
    } else {
        p->a1A = (unsigned short)(idx + 1) % 64;
        e = &p->r1[p->a1A];
        e->b = p->a4;
        e->a = 1;
    }
    p->a11C = (unsigned short)(p->a11C + 1) % 64;
    e = &p->r2[p->a11C];
    e->b = p->a4;
    e->a = 1;
    p->a21E++;
    if (p->a21E >= 8) p->a21E = 7;
}
#pragma pop
