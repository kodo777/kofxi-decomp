/* NON-MATCHING best attempt: best 91.6%: target keeps a hoisted sign-extended zero short (dsll32/dsra32 of zero, v1) OR'd into the +0xc/+0xe fields in the 3-entry loop (CW folds my z=0 / (short)(m&0) away; ours 64 bytes short); callQueueB_push loop needs sltu bool and short temps; reg alloc of loop vars (a3/a2/a0) differs. Used unsigned int temps (srl), temp for byte1 read. */
#include "symbols.h"

extern unsigned short FUN_0015ed00(unsigned short **pp);
extern void FUN_0015c5b0(char *p);
extern unsigned short *FUN_0018e360(unsigned short a, unsigned char b, unsigned char c);
extern unsigned short g_361cf8[];
typedef int (*Fn15f6d0)(unsigned char *, void *, int);
extern Fn15f6d0 g_vecFnTable[16];
#define g_361d20 g_vecFnTable
#define g_361da0_ ((Fn15f6d0 *)g_361da0)

/* FUN_0015f6d0 0x15F6D0, 2768 bytes */
int FUN_0015f6d0(char *a, int b, char *c, char *d, char *e, int f, char *g)
{
    unsigned char *cur;
    unsigned char m;
    int i;
    unsigned int w;
    short s;
    short z;
    unsigned short *t;
    unsigned int hi;

    *(unsigned short *)(a + 0xe) = 0;
    *(unsigned short *)(a + 0x10) = 0;
    cur = (unsigned char *)(b + *(int *)a);
    *(unsigned char *)(a + 0x15) = *cur++;
    w = *cur++;
    *(unsigned short *)(a + 0xe) |= (w << 8) & 0xe000;
    if (*(unsigned short *)(a + 0xe) & 0x2000) {
        *(int *)(a + 4) = *(int *)a;
    }
    *(unsigned char *)(a + 0x16) = *cur++;
    *(unsigned char *)(a + 0x17) = *cur++;
    *(unsigned char *)(a + 0x18) = *cur++;
    *(unsigned char *)(a + 0x19) = *cur++;
    *(unsigned char *)(a + 0x1a) = *cur++;
    *(unsigned char *)(a + 0x1b) = *cur++;
    *(unsigned char *)(a + 0x1c) = *cur++;
    *(unsigned char *)(a + 0x1d) = *cur++;
    *(unsigned char *)(a + 0x1e) = *cur++;
    *(unsigned char *)(a + 0x1f) = *cur++;
    cur++;
    m = 1;
    if (*(unsigned char *)(a + 0x1e) & 0x10) m |= 2;
    if (*(unsigned char *)(a + 0x1e) & 0x20) m |= 4;
    {
        char *q = c;
        z = (short)(m & 0);
        for (i = 0; i < 3; i++, q += 40) {
            if (m & (1 << i)) {
                *(unsigned char *)(q + 0x11) = 0;
                *(unsigned char *)(q + 0x11) = 1;
                *(unsigned char *)(q + 0x15) = 0;
                w = *(unsigned short *)cur; cur += 2;
                *(unsigned char *)(q + 0x12) = 0;
                *(unsigned char *)(q + 0x12) |= (w >> 10) & 3;
                *(unsigned char *)(q + 0x12) |= ((w >> 12) & 0xf) << 4;
                s = (short)(w & 0x3ff);
                s = z | s;
                *(short *)(q + 0xc) = 0;
                *(short *)(q + 0xc) = s;
                if (s & 0x200) *(short *)(q + 0xc) = s | -1024;
                w = *(unsigned short *)cur; cur += 2;
                s = (short)(w & 0x3ff);
                *(short *)(q + 0xe) = 0;
                s = z | s;
                *(short *)(q + 0xe) = s;
                if (s & 0x200) *(short *)(q + 0xe) = s | -1024;
                *(short *)(q + 0xe) = -*(short *)(q + 0xe);
                w = *(unsigned short *)cur; cur += 2;
                *(unsigned char *)(q + 0x15) |= (w >> 10) & 3;
                *(unsigned char *)(q + 0x18) = (w >> 12) & 0xf;
                *(unsigned short *)(q + 8) = w & 0x3ff;
            }
        }
    }
    *(unsigned short *)(a + 0x10) = *(unsigned short *)cur; cur += 2;
    {
        char *q = e;
        for (i = 0; i < 4; i++, q += 10) {
            if (*(unsigned char *)(a + 0x1c) & (1 << i)) {
                w = FUN_0015ed00((unsigned short **)&cur);
                *(unsigned char *)(q + 4) = (w >> 8) & 0x7f;
                *(unsigned char *)(q + 5) = ((w >> 15) & 1) << 2;
                *(unsigned char *)(q + 6) = w & 0x3f;
                *(unsigned char *)(q + 5) |= (w >> 6) & 3;
                w = *(unsigned short *)cur; cur += 2;
                *(short *)(q + 0) = (signed char)(w >> 8);
                *(short *)(q + 2) = (signed char)w;
                *(short *)(q + 0) *= 2;
                *(short *)(q + 2) *= 2;
                w = *(unsigned short *)cur; cur += 2;
                *(unsigned char *)(q + 7) = w >> 8;
                *(unsigned char *)(q + 8) = w;
                *(unsigned char *)(q + 9) = -1;
            }
        }
    }
    {
        char *q = e + 40;
        for (i = 4; i < 6; i++, q += 10) {
            if (*(unsigned char *)(a + 0x1c) & (1 << i)) {
                w = *(unsigned short *)cur; cur += 2;
                *(unsigned char *)(q + 4) = w >> 8;
                *(unsigned char *)(q + 6) = w;
                *(unsigned char *)(q + 5) = 0;
                w = *(unsigned short *)cur; cur += 2;
                *(short *)(q + 0) = (signed char)(w >> 8);
                *(short *)(q + 2) = (signed char)w;
                *(short *)(q + 0) *= 2;
                *(short *)(q + 2) *= 2;
                w = *(unsigned short *)cur; cur += 2;
                *(unsigned char *)(q + 7) = w >> 8;
                *(unsigned char *)(q + 8) = w;
                *(unsigned char *)(q + 9) = -1;
            }
        }
    }
    for (i = 0; i < 3; i++, c += 40) {
        if (*(unsigned char *)(c + 0x11)) {
            if (*(int *)(a + 8) & 0x180) {
                cur += ((Fn15f6d0)g_361d20[*(unsigned char *)(c + 0x18)])(cur, c + 0x18, 0);
            } else {
                cur += ((Fn15f6d0)g_361d20[*(unsigned char *)(c + 0x18)])(cur, c + 0x18, 1);
            }
        }
    }
    {
        unsigned char hiN = (*(unsigned short *)(a + 0x10) & 0xf0) >> 4;
        unsigned char loN = *(unsigned short *)(a + 0x10) & 0xf;
        if (*(int *)(a + 8) & 0x4800) {
            cur += g_361da0_[hiN](cur, d, 0);
            cur += g_361da0_[loN](cur, d, 0);
        } else {
            cur += g_361da0_[hiN](cur, d, 1);
            cur += g_361da0_[loN](cur, d, 2);
        }
    }
    if (*(unsigned short *)(a + 0x10) & 0x4000) {
        do {
            short x, y, x2, y2;
            w = *(unsigned short *)cur; cur += 2;
            hi = *(unsigned short *)cur; cur += 2;
            x = (w & 0xff00) >> 7;
            y = (w & 0xff) * 2;
            x2 = (hi & 0x8000) >> 15;
            y2 = (hi & 0x4000) >> 14;
            x = x | x2;
            y = y | y2;
            if (x & 0x100) x = x | -256;
            if (y & 0x100) y = y | -256;
            x = x * 2;
            y = y * 2;
            callQueueB_push(f, hi, x, y);
        } while (!!(hi & 0x2000));
    }
    if (*(unsigned short *)(a + 0x10) & 0x8000) {
        do {
            w = *(unsigned short *)cur; cur += 2;
            hi = *(unsigned short *)cur; cur += 2;
            callQueueA_push(f, w | (hi << 16));
        } while (hi & 0x8000);
    }
    FUN_0015c5b0(g);
    t = FUN_0018e360(*(unsigned short *)(g + 0xea), 0, *(unsigned char *)(a + 0x16) & 7);
    if (t == 0) t = g_361cf8;
    w = t[0];
    *(unsigned char *)(e + 0x40) = w >> 8;
    *(unsigned char *)(e + 0x42) = 0;
    w = t[1];
    *(short *)(e + 0x3c) = (signed char)((w >> 8) & 0xff);
    *(short *)(e + 0x3e) = (signed char)(w & 0xff);
    *(short *)(e + 0x3c) *= 2;
    *(short *)(e + 0x3e) *= 2;
    w = t[2];
    *(unsigned char *)(e + 0x43) = w >> 8;
    *(unsigned char *)(e + 0x44) = w;
    w = *(unsigned short *)(a + 0xe) & 0xc000;
    if (w == 0) {
        *(int *)a = (int)cur - b;
    } else {
        if (w == 0x8000) *(int *)(a + 4) = *(int *)a;
        *(int *)a = *(int *)(a + 4);
    }
    *(unsigned char *)(e + 0x8a) = *(unsigned char *)(a + 0x1d) & 0x3f;
    *(unsigned char *)(e + 0x8a) |= *(unsigned char *)(a + 0x1b) & 0xc0;
    *(unsigned char *)(e + 0x8d) = (*(unsigned char *)(a + 0x1b) >> 6) & 3;
    *(unsigned char *)(e + 0x8d) |= (*(unsigned char *)(a + 0x1e) >> 4) & 0xc;
    *(unsigned char *)(e + 0x8c) = *(unsigned char *)(a + 0x18);
    *(unsigned char *)(e + 0x8e) = *(unsigned char *)(a + 0x1b) & 0xf;
    if (*(unsigned char *)(a + 0x1b) & 0x10) *(unsigned short *)(e + 0x90) |= 8;
    else *(unsigned short *)(e + 0x90) &= 0xfff7;
    if (*(unsigned char *)(a + 0x1f) & 0x10) *(unsigned short *)(e + 0x90) |= 0x40;
    else *(unsigned short *)(e + 0x90) &= 0xffbf;
    if (*(int *)(g + 0x498) & 0x4000) {
        if (*(unsigned char *)(a + 0x19) & 2) *(int *)(g + 0x49c) &= ~0x20000;
        else *(int *)(g + 0x49c) |= 0x20000;
    } else {
        *(int *)(g + 0x49c) &= ~0x20000;
    }
    if (*(unsigned char *)(a + 0x19) & 2) *(int *)(g + 0x498) |= 0x4000;
    else *(int *)(g + 0x498) &= ~0x4000;
    *(int *)(g + 0x49c) &= ~0xc00;
    if (*(unsigned char *)(a + 0x16) & 0x80) *(int *)(g + 0x49c) |= 0x400;
    if (*(unsigned char *)(a + 0x16) & 8) *(int *)(g + 0x49c) |= 0x800;
    if (*(unsigned char *)(a + 0x19) & 0x40) {
        *(unsigned char *)(e + 5) |= 0x20;
        *(unsigned char *)(e + 0xf) |= 0x20;
        *(unsigned char *)(e + 0x19) |= 0x20;
        *(unsigned char *)(e + 0x23) |= 0x20;
        *(unsigned char *)(e + 0x2d) |= 0x20;
        *(unsigned char *)(e + 0x37) |= 0x20;
    } else {
        *(unsigned char *)(e + 5) &= 0xdf;
        *(unsigned char *)(e + 0xf) &= 0xdf;
        *(unsigned char *)(e + 0x19) &= 0xdf;
        *(unsigned char *)(e + 0x23) &= 0xdf;
        *(unsigned char *)(e + 0x2d) &= 0xdf;
        *(unsigned char *)(e + 0x37) &= 0xdf;
    }
    if (*(unsigned char *)(a + 0x19) & 1) *(unsigned char *)(g + 0x8c) ^= 2;
    return 0;
}
