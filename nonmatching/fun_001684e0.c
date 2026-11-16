/* NON-MATCHING best attempt: best 50.3%: structure compiles (entry loop w/ flag-checks, XEnt 0x18 stride) but regalloc/frame differ (ours 0x100 frame vs target 0x110; target spills mask u16 via sq 0xb0 and keeps loop idx s4 + u16 copy s7, s2=255 init early); FUN_00171ff0 returns u16, k must be unsigned (srl). Tried ii copy, int/unsigned k, v1/v2 temps */
#include "symbols.h"

typedef struct XEnt {
    unsigned short a0;
    unsigned short mask;
    unsigned short a4;
    unsigned short pad6;
    signed char b8;
    char pad9;
    short minA;
    short c;
    short minE;
    short d;
    unsigned char id;
    char pad13;
    unsigned int flags;
} XEnt;

extern int FUN_00171ab0(int a);
extern unsigned short FUN_00171ff0(int a, int b, int c);
extern int FUN_00167260(int a, int b, int c);
extern int FUN_00168470(char *p, int a);
extern int FUN_00168d60(char *p, int a);
extern void FUN_00171810(int a, int b);
extern int FUN_0018ac80(char *p);
extern int FUN_0018a7a0(char *p, int a);
extern int FUN_0018a8c0(char *p, int a);
extern int FUN_0018a9f0(char *p, int a);
extern int FUN_0018ab50(char *p, int a);
extern int FUN_0018acd0(char *p, int a);
extern short FUN_0018cc20(int a, int b);
extern int FUN_0018e400(int a, int b, unsigned short c);

/* FUN_001684e0 0x1684E0, 2048 bytes */
int FUN_001684e0(char *self, XEnt *e0, int n, int skipcnt)
{
    unsigned int s2 = 255;
    short extra = 0;
    int ow;
    unsigned int k;
    int cnt;
    unsigned short i;
    unsigned short j;
    unsigned short mA;
    unsigned short mB;
    unsigned short mask;
    unsigned short r;
    XEnt *e;
    int t;

    k = (*(unsigned int *)(self + 0xDC) & 0xC) >> 2;
    ow = FUN_00171ab0(*(int *)(self + 0xDC));
    if (*(short *)(self + 0x4FE) != 0) {
        return 0xFFFF;
    }
    if (skipcnt) {
        cnt = 1;
    } else {
        cnt = FUN_00171ff0(ow, 5, 0);
    }
    cnt = (unsigned short)cnt;
    if (!(*(unsigned int *)(self + 0x498) & 0x2000)) {
        *(unsigned int *)(self + 0x498) &= ~0xC00;
    }
    for (i = 0; i < cnt; i++) {
        unsigned short v1;
        unsigned short x;
        unsigned short ii = i;
        e = e0;
        x = FUN_00171ff0(ow, 8, ii) & 0x3F00;
        v1 = FUN_00171ff0(ow, 2, ii) & 0x3F00;
        mB = x | (FUN_00171ff0(ow, 1, ii) & 0xFF);
        mA = v1 | (FUN_00171ff0(ow, 1, ii) & 0xFF);
        for (j = 0; j < n; j++, e++) {
            mask = (e->flags & 0x10000) ? mB : mA;
            if (e->id) {
                if (!FUN_00167260(ow, e->id, 0)) continue;
            } else if (!g_settings.opt0 && ii >= 3) {
                continue;
            }
            if (e->flags) {
                if (e->flags & 1) { if (!FUN_0018ac80(self)) continue; }
                if (e->flags & 2) { if (!FUN_0018ac80(self)) continue; }
                if (e->flags & 4) { s2 = FUN_0018a7a0(self, 0) & 0xFF; if (s2 == 255) continue; }
                if (e->flags & 8) { s2 = FUN_0018a7a0(self, 1) & 0xFF; if (s2 == 255) continue; }
                if (e->flags & 0x10) { s2 = FUN_0018a8c0(self, 0) & 0xFF; if (s2 == 255) continue; }
                if (e->flags & 0x20) { s2 = FUN_0018a8c0(self, 1) & 0xFF; if (s2 == 255) continue; }
                if (e->flags & 0x40) { s2 = FUN_0018a9f0(self, 0) & 0xFF; if (s2 == 255) continue; }
                if (e->flags & 0x80) { s2 = FUN_0018a9f0(self, 1) & 0xFF; if (s2 == 255) continue; }
                if (e->flags & 0x100) { s2 = FUN_0018ab50(self, 0) & 0xFF; if (s2 == 255) continue; }
                if (e->flags & 0x200) { s2 = FUN_0018ab50(self, 1) & 0xFF; if (s2 == 255) continue; }
                if (e->flags & 0x400) { if (FUN_00168d60(self, e->mask) & 0xFF) continue; }
                if (e->flags & 0x800) { if ((FUN_00168d60(self, e->mask) & 0xFF) != 1) continue; }
                if (e->flags & 0x2000) { if (!FUN_0018acd0(self, 0)) continue; }
                if (e->flags & 0x4000) { if (!FUN_0018acd0(self, 0)) continue; }
                if (e->flags & 0x8000) { if (!FUN_0018acd0(self, 0)) continue; }
            }
            {
                short c1 = FUN_0018cc20(k, 0);
                short c2 = FUN_0018cc20(k, 1);
                if (c1 < e->minA) continue;
                if (c2 < e->minE) continue;
            }
            if (e->mask != (e->mask & mask)) continue;
            if (e->mask) {
                unsigned short q = FUN_00171ff0(ow, 1, ii) & 0x3F00;
                if (~(e->a4 | e->mask) & q) continue;
            }
            if (e->flags & 0x40000) {
                r = 1;
            } else {
                r = FUN_00168470(self, e->a0);
            }
            if (r) {
                FUN_00171810(ow, e->b8);
                *(short *)(self + 0x4DA) -= e->c;
                *(short *)(self + 0x4E0) -= e->d;
                if (e->flags & 0x1000) {
                    extra = FUN_0018e400(1, *(int *)(self + 0xDC), *(unsigned short *)(self + 0xEA)) & 0xFF;
                }
                t = e->flags;
                if (t & 3) {
                    if (t & 1) *(unsigned int *)(self + 0x498) |= 0x400;
                    if (e->flags & 2) *(unsigned int *)(self + 0x498) |= 0x800;
                } else if (t & 0x2000) {
                    *(short *)(self + 0x39A) = *(signed char *)(self + 0x57D) + 3;
                    *(short *)(self + 0x39C) = *(signed char *)(self + 0x57D) + 3;
                    *(unsigned int *)(self + 0x4A0) |= 1;
                } else if (t & 0x4000) {
                    *(short *)(self + 0x39A) = *(signed char *)(self + 0x57D) + 3;
                    *(short *)(self + 0x39C) = *(signed char *)(self + 0x57D) + 3;
                    *(unsigned int *)(self + 0x4A0) |= 2;
                } else if (t & 0x8000) {
                    *(short *)(self + 0x39A) = *(signed char *)(self + 0x57D) + 3;
                    *(short *)(self + 0x39C) = *(signed char *)(self + 0x57D) + 3;
                    *(unsigned int *)(self + 0x4A0) |= 4;
                } else if (t & 0x100) {
                    *(short *)(self + 0x39A) = *(signed char *)(self + 0x57D) + 3;
                    *(short *)(self + 0x39C) = *(signed char *)(self + 0x57D) + 3;
                    *(unsigned int *)(self + 0x4A0) |= 8;
                } else if (t & 0x200) {
                    *(short *)(self + 0x39A) = *(signed char *)(self + 0x57D) + 3;
                    *(short *)(self + 0x39C) = *(signed char *)(self + 0x57D) + 3;
                    *(unsigned int *)(self + 0x4A0) |= 0x10;
                } else {
                    *(unsigned char *)(self + 0x507) = s2;
                    return (r << 16) | (e->a0 + extra);
                }
            }
        }
    }
    return 0xFFFF;
}
