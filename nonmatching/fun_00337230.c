/* NON-MATCHING best attempt: best 98.9%: 4 bytes long; k=g_practice.o1 (switch var, unsigned) lands in a2 (target a3), o0 in a1 (target a2), and li 7 in v1 (target a1), which shifts case-1 regs and one extra insn in the o4/o2 chain. Done: rodata 0x404bf0-0x404c6c, case body order 9,10,1..6,8,7, case9 as (x<132&&x>124)||x>252||x==0 -> call 0. Untried: o0 as a local, volatile k, other o2!=7 forms */
#include "symbols.h"

extern int FUN_00171ab0(int a);
extern void FUN_0016a220(int a, int b, int c, int d);
extern void FUN_00337cb0(int a, char *o);
extern void FUN_00140740(int a, char *o);
extern int FUN_0018a040(int a);
extern int FUN_001a3420(int a, int b, int c);
extern int FUN_00128ef8(void);

#define OI(off) (*(int *)(o + (off)))
#define OU(off) (*(unsigned int *)(o + (off)))

/* FUN_00337230 0x337230, 2688 bytes */
void FUN_00337230(char *o)
{
    unsigned int k;
    unsigned int x;
    int s0;
    unsigned int f;
    int t;
    int *p;

    s0 = FUN_00171ab0(OI(0xdc));
    k = g_practice.o1;
    switch (k) {
    case 9:
        if (g_practice.o2 == 2 || g_practice.o2 == 4) {
            x = *(unsigned char *)&g_9bda70;
            if ((x < 132 && x > 124) || x > 252 || x == 0) {
                FUN_0016a220(s0, 0, 0, 1);
            } else {
                FUN_0016a220(s0, 4, 0, 1);
            }
        } else {
            FUN_0016a220(s0, 4, 0, 1);
        }
        break;
    case 10:
        FUN_0016a220(s0, 8, 0, 1);
        break;
    case 1:
        if (g_practice.o0 == 0 && k < 2) {
            if (g_practice.o4 == 1 || g_practice.o4 == 3) {
                if (g_practice.o2 != 7) {
                    FUN_0016a220(s0, 0, 0, 1);
                    break;
                }
            }
        }
        if (g_practice.o0 == 0) {
            if (k < 2) {
                if (g_practice.o4 == 2) {
                    if (g_practice.o2 != 7) {
                        if (g_1dde8d8 > 0) {
                            FUN_0016a220(s0, 0, 0, 1);
                        } else {
                            FUN_0016a220(s0, 6, 0, 1);
                        }
                        break;
                    }
                }
            }
        }
        FUN_0016a220(s0, 6, 0, 1);
        break;
    case 2:
        FUN_0016a220(s0, 2, 0, 1);
        break;
    case 3:
        if (!(g_9bda70 & 0x7f)) {
            OI(0x214) = 1;
            FUN_00337cb0(1, o);
        }
        break;
    case 4:
        if (!(g_9bda70 & 0x7f)) {
            OI(0x214) = 1;
        }
        FUN_00337cb0(7, o);
        break;
    case 5:
        if (!(g_9bda70 & 0x7f)) {
            if (!(OI(0x490) & 0x2000)) {
                OI(0x214) = 1;
            }
        }
        FUN_00337cb0(10, o);
        break;
    case 6:
        FUN_0016a220(s0, 9, 0, 1);
        break;
    case 8:
        FUN_0016a220(s0, 36, 0, 1);
        break;
    case 7:
        f = OU(0x48c);
        if ((f & 0x80000) || (f & 0x100000) || (f & 0x200000)) {
            FUN_0016a220(s0, 4, 0, 1);
        } else {
            FUN_0016a220(s0, 35, 0, 1);
        }
        break;
    }

    p = g_sides[g_9e9748].memberPtr[g_sides[g_9e9748].b03];
    if (g_practice.o1 == 0 && *(short *)(p[4] + 0x4fe) != 0) {
        FUN_0016a220(s0, 4, 0, 1);
    }
    if (g_practice.oA == 0 && g_practice.o1 == 0 && FUN_001a3420(g_9e9748, 1, 1)) {
        FUN_0016a220(s0, 4, 0, 1);
    }

    if (g_practice.o4 == 4) {
        switch (g_practice.o1) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 9: case 10:
            if (OI(0x494) & 1) {
                if (((OU(0x538) & 0xf0000) >> 16) != 8) {
                    FUN_0018a040(g_9e9748 ^ 1);
                    if (OI(0x490) & 0x2000) {
                        t = OI(0x1c);
                        if (t < 0) {
                            if (*(short *)(o + 2) > 543) {
                                f = OU(0x23c);
                                if (!(f & 1)) {
                                    if (t < 0) {
                                        OU(0x23c) = f | 1;
                                        FUN_0016a220(s0, 0, 0x300, 1);
                                    }
                                }
                                OI(0x208) = 0;
                                if (!(g_9bda70 & 3)) {
                                    OU(0x23c) = OU(0x23c) & ~1;
                                }
                            }
                        }
                    }
                }
            }
            break;
        }
    } else if (g_practice.o4 == 5) {
        if (OI(0x494) & 0x400) {
            OI(0x214) = 1;
            FUN_00140740(6, o);
        }
        OI(0x208) = 0;
    } else if (g_practice.o4 == 6) {
        if (OI(0x494) & 0x400) {
            OI(0x214) = 1;
            FUN_00140740(7, o);
        }
        OI(0x208) = 0;
    }

    switch (g_practice.o1) {
    case 2: case 3: case 4: case 5: case 6:
        break;
    default:
        if (g_9bda70 & 0x7f) return;
        break;
    }

#define CASE_BODY(THR, ARG1, ARG2)                                         \
    switch (g_practice.o1) {                                               \
    case 2: case 3: case 4: case 6:                                        \
        if (OI(0x490) & 0x2000) {                                          \
            if (OI(0x1c) < 0 && *(short *)(o + 2) >= (THR))                \
                FUN_0016a220(s0, 0, ARG2, 1);                              \
        }                                                                  \
        break;                                                             \
    case 5:                                                                \
        if ((OI(0x490) & 0x2000) && OI(0x214) == 1)                        \
            FUN_0016a220(s0, 0, ARG2, 1);                                  \
        break;                                                             \
    default:                                                               \
        FUN_0016a220(s0, 0, ARG2, 1);                                      \
        break;                                                             \
    }

    switch (g_practice.o2) {
    case 1:
        CASE_BODY(544, 0, 256)
        break;
    case 2:
        CASE_BODY(524, 0, 1024)
        break;
    case 3:
        CASE_BODY(544, 0, 512)
        break;
    case 4:
        CASE_BODY(544, 0, 2048)
        break;
    case 5:
        OU(0x23c) = OU(0x23c) | 0x20000;
        *(short *)(o + 0x24c) = 0;
        *(short *)(o + 0x228) = 0;
        if ((unsigned)(2.0 * FUN_00128ef8() / 2147483648.0)) {
            FUN_0016a220(s0, 4, 1024, 1);
        } else {
            FUN_0016a220(s0, 4, 2048, 1);
        }
        break;
    case 6:
        if ((unsigned)(2.0 * FUN_00128ef8() / 2147483648.0)) {
            FUN_0016a220(s0, 0, 2560, 1);
        } else {
            FUN_0016a220(s0, 0, 1280, 1);
        }
        break;
    }
}
