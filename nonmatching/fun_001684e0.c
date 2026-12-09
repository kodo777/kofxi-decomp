/* NON-MATCHING best attempt: best 61.1%: length now matches (2044 = 2044): the e->mask check needs 'unsigned short m = e->a4 | e->mask; if (~m & q)' (gives target's or/andi/not/and; the inline ~(a|b)&q was nor, 2 words short). The optsweep pragma no_branch_likely is WRONG for this row: target uses beqzl/bnezl, the pragma drops to 58.2% and breaks the 0x2000..0x200 tail blocks. Left: regalloc only. Target spills the call(2)&0x3F00 value (sq 0xb0) and keeps mA/mB in stack slots 0xe0/0xf0, s0=mask s1=ow s2=s2 s3=e s7=ii; ours keeps the call(2) value in s7 (a block-local t2 temp gave identical code), s0=e s3=ow s6=ii, frame 0x100 vs 0x110. Next: permuter (register-only now), or local declaration order */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define pad_checkSlotCommand FUN_00167260_shared_h
#define actor_isOpponentBeyondButtonRange FUN_00168d60_shared_h
#define actor_getPadSlot FUN_00171ab0_shared_h
#define side_getCommandShiftTarget FUN_0018a7a0_shared_h
#define actor_isAirborneAboveHeight FUN_0018ac80_shared_h
#define FUN_0018acd0 FUN_0018acd0_shared_h
#define side_getGaugeValue FUN_0018cc20_shared_h
#include "symbols.h"
#undef pad_checkSlotCommand
#undef actor_isOpponentBeyondButtonRange
#undef actor_getPadSlot
#undef side_getCommandShiftTarget
#undef actor_isAirborneAboveHeight
#undef FUN_0018acd0
#undef side_getGaugeValue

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

extern int actor_getPadSlot(int a);
extern unsigned short FUN_00171ff0(int a, int b, int c);
extern int pad_checkSlotCommand(int a, int b, int c);
extern int FUN_00168470(char *p, int a);
extern int actor_isOpponentBeyondButtonRange(char *p, int a);
extern void FUN_00171810(int a, int b);
extern int actor_isAirborneAboveHeight(char *p);
extern int side_getCommandShiftTarget(char *p, int a);
extern int FUN_0018a8c0(char *p, int a);
extern int side_getShiftTarget(char *p, int a);
extern int FUN_0018ab50(char *p, int a);
extern int FUN_0018acd0(char *p, int a);
extern short side_getGaugeValue(int a, int b);
extern int FUN_0018e400(int a, int b, unsigned short c);

/* FUN_001684e0 0x1684E0, 2048 bytes */
int FUN_001684e0(char *self, XEnt *e0, int n, int skipcnt)
{
    unsigned char s2 = 255;
    short extra = 0;
    int ow;
    unsigned int k;
    unsigned short cnt;
    unsigned short i;
    unsigned short j;
    unsigned short mA;
    unsigned short mB;
    unsigned short mask;
    XEnt *e;
    int t;

    k = (*(unsigned int *)(self + 0xDC) & 0xC) >> 2;
    ow = actor_getPadSlot(*(int *)(self + 0xDC));
    if (*(short *)(self + 0x4FE) != 0) {
        return 0xFFFF;
    }
    if (skipcnt) {
        cnt = 1;
    } else {
        cnt = FUN_00171ff0(ow, 5, 0);
    }
    if (!(*(unsigned int *)(self + 0x498) & 0x2000)) {
        *(unsigned int *)(self + 0x498) &= ~0xC00;
    }
    for (i = 0; i < cnt; i++) {
        unsigned short ii = i;
        e = e0;
        {
            unsigned short t2;
            mask = FUN_00171ff0(ow, 8, ii) & 0x3F00;
            t2 = FUN_00171ff0(ow, 2, ii) & 0x3F00;
            mB = mask | (FUN_00171ff0(ow, 1, ii) & 0xFF);
            mA = t2 | (FUN_00171ff0(ow, 1, ii) & 0xFF);
        }
        for (j = 0; j < n; j++) {
            mask = (e->flags & 0x10000) ? mB : mA;
            if (e->id) {
                if (!pad_checkSlotCommand(ow, e->id, 0)) { e++; continue; }
            } else if (!g_settings.arcadeMode && ii >= 3) {
                e++; continue;
            }
            if (e->flags) {
                if (e->flags & 1) { if (!actor_isAirborneAboveHeight(self)) { e++; continue; } }
                if (e->flags & 2) { if (!actor_isAirborneAboveHeight(self)) { e++; continue; } }
                if (e->flags & 4) { s2 = side_getCommandShiftTarget(self, 0); if (s2 == 255) { e++; continue; } }
                if (e->flags & 8) { s2 = side_getCommandShiftTarget(self, 1); if (s2 == 255) { e++; continue; } }
                if (e->flags & 0x10) { s2 = FUN_0018a8c0(self, 0); if (s2 == 255) { e++; continue; } }
                if (e->flags & 0x20) { s2 = FUN_0018a8c0(self, 1); if (s2 == 255) { e++; continue; } }
                if (e->flags & 0x40) { s2 = side_getShiftTarget(self, 0); if (s2 == 255) { e++; continue; } }
                if (e->flags & 0x80) { s2 = side_getShiftTarget(self, 1); if (s2 == 255) { e++; continue; } }
                if (e->flags & 0x100) { s2 = FUN_0018ab50(self, 0); if (s2 == 255) { e++; continue; } }
                if (e->flags & 0x200) { s2 = FUN_0018ab50(self, 1); if (s2 == 255) { e++; continue; } }
                if (e->flags & 0x400) { if (actor_isOpponentBeyondButtonRange(self, e->mask) & 0xFF) { e++; continue; } }
                if (e->flags & 0x800) { if ((actor_isOpponentBeyondButtonRange(self, e->mask) & 0xFF) != 1) { e++; continue; } }
                if (e->flags & 0x2000) { if (!FUN_0018acd0(self, 0)) { e++; continue; } }
                if (e->flags & 0x4000) { if (!FUN_0018acd0(self, 0)) { e++; continue; } }
                if (e->flags & 0x8000) { if (!FUN_0018acd0(self, 0)) { e++; continue; } }
            }
            {
                short c1 = side_getGaugeValue(k, 0);
                short c2 = side_getGaugeValue(k, 1);
                if (c1 >= e->minA && c2 >= e->minE && e->mask == (e->mask & mask)) {
                    if (e->mask) {
                        unsigned short q = FUN_00171ff0(ow, 1, ii) & 0x3F00;
                        unsigned short m = e->a4 | e->mask;
                        if (~m & q) { e++; continue; }
                    }
                    if (e->flags & 0x40000) {
                        mask = 1;
                    } else {
                        mask = FUN_00168470(self, e->a0);
                    }
                    if (mask) {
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
                            return (mask << 16) | (e->a0 + extra);
                        }
                    }
                }
            }
            e++;
        }
    }
    return 0xFFFF;
}
