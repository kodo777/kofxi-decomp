#include "symbols.h"
extern unsigned short *actor_getCharBattleTableEntry(unsigned short a, unsigned char b, unsigned char c);
extern unsigned short g_361d00[];
extern void FUN_0015c5b0(char *p);
extern unsigned short g_361cf8[];
typedef int (*Fn15f6d0)(unsigned char *, void *, int);
extern Fn15f6d0 g_vecFnTable[16];
#define g_361d20 g_vecFnTable
#define g_361da0_ ((Fn15f6d0 *)g_361da0)

/* actor_tickAnimScript 0x15F340, 912 bytes */
/* desc: Advances the animation frame timer and decodes the next frame when the duration expires. */
int actor_tickAnimScript(char *p, int a1)
{
    char *s1 = p + 0x268;
    char *s0;
    unsigned short *e;
    unsigned short w;
    unsigned int t;
    int v;

    *(int *)(p + 0x270) &= ~0x30;
    callQueueB_clear();
    callQueueA_clear(p);
    v = *(int *)(s1 + 8);
    if (!(v & 0x49200)) {
      if (!(v & 0x200000)) {
        *(unsigned char *)(s1 + 0x19) &= 0x72;
        s0 = p + 0x314;
        if (*(unsigned short *)(s1 + 0x20) != 0xFFFF) {
            e = actor_getCharBattleTableEntry(*(unsigned short *)(p + 0xea), 1, *(unsigned short *)(s1 + 0x20));
            if (e == 0) {
                e = g_361d00;
            }
            t = e[0];
            *(unsigned char *)(s0 + 0x2c) = t >> 8;
            *(unsigned char *)(s0 + 0x2e) = t;
            *(unsigned char *)(s0 + 0x2d) = 0;
            t = e[1];
            *(short *)(s0 + 0x28) = (signed char)((t >> 8) & 0xff);
            *(short *)(s0 + 0x2a) = (signed char)(t & 0xff);
            *(short *)(s0 + 0x28) *= 2;
            *(short *)(s0 + 0x2a) *= 2;
            t = e[2];
            *(unsigned char *)(s0 + 0x2f) = t >> 8;
            *(unsigned char *)(s0 + 0x30) = t;
            *(unsigned char *)(s0 + 0x31) = *(unsigned short *)(s1 + 0x20);
        } else {
            signed char c = *(signed char *)(s0 + 0x31);
            if (c >= 0 && c < 4) {
                *(unsigned char *)(s1 + 0x1d) &= 0xEF;
                *(unsigned char *)(s0 + 0x8a) &= 0xEF;
            }
        }
        if (*(unsigned char *)(s1 + 0x14) >= *(unsigned char *)(s1 + 0x15)) {
            if (*(int *)(s1 + 8) & 8) {
                actor_clearBoxFlagBits12((unsigned short *)(p + 0x314));
                *(unsigned char *)(s1 + 0x14) = 0;
                *(unsigned char *)(s1 + 0x12) = 0;
                if (*(unsigned short *)(s1 + 0xe) & 0xC000) {
                    *(unsigned char *)(s1 + 0x12) = 0;
                    *(unsigned char *)(s1 + 0x13) += 1;
                }
                *(int *)(s1 + 8) &= ~8;
                *(int *)(s1 + 8) |= 0x10;
                *(int *)(p + 0x494) &= 0xFF810000 | 0xFFFF;
            } else {
                *(unsigned char *)(s1 + 0x14) = 0;
                *(unsigned char *)(s1 + 0x12) += 1;
                if (*(unsigned short *)(s1 + 0xe) & 0xC000) {
                    *(unsigned char *)(s1 + 0x12) = 0;
                    *(unsigned char *)(s1 + 0x13) += 1;
                }
            }
            *(int *)(s1 + 8) |= 0x20;
            actor_decodeAnimFrame(s1, actor_getCharScriptBase(*(unsigned short *)(p + 0xea)), p + 0x29c, p, p + 0x314, a1, p);
            actor_clearBoxFlagBit0((unsigned short *)(p + 0x314));
        }
        if (*(unsigned short *)(s1 + 0x20) != 0xFFFF) {
            *(unsigned short *)(s1 + 0x20) = 0xFFFF;
            *(unsigned char *)(s1 + 0x1d) |= 0x10;
            *(unsigned char *)(s0 + 0x8a) |= *(unsigned char *)(s1 + 0x1d) & 0x10;
        }
        if ((*(unsigned char *)(s1 + 0x22) ^ *(unsigned char *)(s1 + 0x1b)) & 0x20) {
            if (*(unsigned char *)(s1 + 0x1b) & 0x20) {
                FUN_0012fdf0(*(unsigned *)(p + 0xdc), 1);
            } else {
                FUN_0012fdf0(*(unsigned *)(p + 0xdc), 0);
            }
        }
        *(unsigned char *)(s1 + 0x22) = *(unsigned char *)(s1 + 0x1b);
        if (*(unsigned short *)(s1 + 0xe) & 0x40) {
            *(unsigned char *)(s1 + 0x14) += 5;
        } else {
            *(unsigned char *)(s1 + 0x14) += 1;
        }
        if (*(int *)(p + 0x494) & 0x08000000) {
            *(int *)(s1 + 8) |= 0x200000;
        }
      } else {
        *(int *)(s1 + 8) = v & 0xFFDFFFFF;
      }
    }
    w = *(unsigned short *)(s1 + 0xe);
    if ((w & 0xC000) && *(unsigned char *)(s1 + 0x14) >= *(unsigned char *)(s1 + 0x15)) {
        *(unsigned short *)(s1 + 0xe) = w | 0x80;
        if ((*(unsigned short *)(s1 + 0xe) & 0xC000) == 0xC000) {
            *(int *)(s1 + 8) |= 0x880;
        }
    } else {
        *(unsigned short *)(s1 + 0xe) &= 0xFF7F;
    }
    return 0;
}
/* actor_decodeAnimFrame 0x15F6D0, 2768 bytes */
/* desc: Decodes one animation script frame record into the animation work and collision boxes. */
int actor_decodeAnimFrame(char *a, int b, char *c, char *d, char *e, int f, char *g)
{
    unsigned char *cur;
    unsigned char m;
    int i;
    unsigned int w;
    short s;
    short z;
    unsigned short *t;
    unsigned int hi;
    int more;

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
    m = 1;
    if (*(unsigned char *)(a + 0x1e) & 0x10) m |= 2;
    if (*(unsigned char *)(a + 0x1e) & 0x20) m |= 4;
    {
        char *q;
        for (i = 0, q = c; i < 3; i++, q += 40) {
            *(unsigned char *)(q + 0x11) = 0;
            if (m & (1 << i)) {
                *(unsigned char *)(q + 0x11) = 1;
                *(unsigned char *)(q + 0x15) = 0;
                w = *(unsigned short *)cur; cur += 2;
                *(unsigned char *)(q + 0x12) = 0;
                *(unsigned char *)(q + 0x12) |= (w >> 10) & 3;
                *(unsigned char *)(q + 0x12) |= ((w >> 12) & 0xf) << 4;
                *(short *)(q + 0xc) = 0;
                *(short *)(q + 0xc) |= (short)(w & 0x3ff);
                if (*(short *)(q + 0xc) & 0x200) *(short *)(q + 0xc) |= 0xfc00;
                w = *(unsigned short *)cur; cur += 2;
                *(short *)(q + 0xe) = 0;
                *(short *)(q + 0xe) |= (short)(w & 0x3ff);
                if (*(short *)(q + 0xe) & 0x200) *(short *)(q + 0xe) |= 0xfc00;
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
        char *q;
        for (i = 0, q = e; i < 4; i++, q += 10) {
            if (*(unsigned char *)(a + 0x1c) & (1 << i)) {
                w = actor_readScriptU16((unsigned short **)&cur);
                *(unsigned char *)(q + 4) = (w >> 8) & 0x7f;
                *(unsigned char *)(q + 5) = ((w >> 15) & 1) << 2;
                *(unsigned char *)(q + 6) = w & 0x3f;
                *(unsigned char *)(q + 5) |= (w >> 6) & 3;
                w = *(unsigned short *)cur; cur += 2;
                *(short *)(q + 0) = (signed char)((w >> 8) & 0xff);
                *(short *)(q + 2) = (signed char)(w & 0xff);
                *(short *)(q + 0) *= 2;
                *(short *)(q + 2) *= 2;
                w = *(unsigned short *)cur; cur += 2;
                *(unsigned char *)(q + 7) = w >> 8;
                *(unsigned char *)(q + 8) = w;
                *(signed char *)(q + 9) = -1;
            }
        }
    }
    {
        char *q;
        for (i = 4, q = e + 40; i < 6; i++, q += 10) {
            if (*(unsigned char *)(a + 0x1c) & (1 << i)) {
                w = *(unsigned short *)cur; cur += 2;
                *(unsigned char *)(q + 4) = w >> 8;
                *(unsigned char *)(q + 6) = w;
                *(unsigned char *)(q + 5) = 0;
                w = *(unsigned short *)cur; cur += 2;
                *(short *)(q + 0) = (signed char)((w >> 8) & 0xff);
                *(short *)(q + 2) = (signed char)(w & 0xff);
                *(short *)(q + 0) *= 2;
                *(short *)(q + 2) *= 2;
                w = *(unsigned short *)cur; cur += 2;
                *(unsigned char *)(q + 7) = w >> 8;
                *(unsigned char *)(q + 8) = w;
                *(signed char *)(q + 9) = -1;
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
            x = (w & 0xff00) >> 7;
            y = (w & 0xff) * 2;
            hi = *(unsigned short *)cur; cur += 2;
            x2 = (hi & 0x8000) >> 15;
            y2 = (hi & 0x4000) >> 14;
            x |= x2;
            y |= y2;
            if (x & 0x100) x |= -256;
            if (y & 0x100) y |= -256;
            x = x * 2;
            y = y * 2;
            callQueueB_push(f, hi, x, y);
            more = (hi & 0x2000) != 0;
        } while (more);
    }
    if (*(unsigned short *)(a + 0x10) & 0x8000) {
        do {
            w = *(unsigned short *)cur; cur += 2;
            hi = *(unsigned short *)cur; cur += 2;
            callQueueA_push(f, w | (hi << 16));
            more = (hi & 0x8000) != 0;
        } while (more);
    }
    FUN_0015c5b0(g);
    t = actor_getCharBattleTableEntry(*(unsigned short *)(g + 0xea), 0, *(unsigned char *)(a + 0x16) & 7);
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
    if (w != 0) {
        if (w == 0x8000) *(int *)(a + 4) = *(int *)a;
        *(int *)a = *(int *)(a + 4);
    } else {
        *(int *)a = (int)cur - b;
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
