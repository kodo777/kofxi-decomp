#include "symbols.h"
extern int FUN_00128ef8(void);
extern void pad_feedSlotCommand(int a, int b, int c, int d);
extern void practice_updateDummyJump(int a, char *o);
extern void com_startComboOp(int a, char *o);
extern int side_getPointActorByIndex(int a);
extern int pad_readButtons(int a, int b, int c);

#define OI(off) (*(int *)(o + (off)))
#define OU(off) (*(unsigned int *)(o + (off)))

/* practice_applyDummyAction 0x337230, 2688 bytes */
/* desc: Feeds the practice dummy's inputs and states according to the selected dummy action options. */
void practice_applyDummyAction(char *o)
{
    unsigned int k;
    unsigned int x;
    int s0;
    unsigned int f;
    int t;
    char *q;

    s0 = actor_getPadSlot(OI(0xdc));
    k = g_practice.o1;
    switch (k) {
    case 9:
        if (g_practice.o2 == 2 || g_practice.o2 == 4) {
            x = *(unsigned char *)&g_9bda70;
            if ((x < 132 && x > 124) || x > 252 || x == 0) {
                pad_feedSlotCommand(s0, 0, 0, 1);
            } else {
                pad_feedSlotCommand(s0, 4, 0, 1);
            }
        } else {
            pad_feedSlotCommand(s0, 4, 0, 1);
        }
        break;
    case 10:
        pad_feedSlotCommand(s0, 8, 0, 1);
        break;
    case 1:
        if (g_practice.o0 == 0 && k < 2) {
            if (g_practice.o4 == 1 || g_practice.o4 == 3) {
                if (g_practice.o2 != 7) {
                    pad_feedSlotCommand(s0, 7, 0, 1);
                    break;
                }
            }
        }
        if (g_practice.o0 == 0) {
            if (k < 2) {
                if (g_practice.o4 == 2) {
                    if (g_practice.o2 != 7) {
                        if (g_1dde8d8 > 0) {
                            pad_feedSlotCommand(s0, 7, 0, 1);
                        } else {
                            pad_feedSlotCommand(s0, 6, 0, 1);
                        }
                        break;
                    }
                }
            }
        }
        pad_feedSlotCommand(s0, 6, 0, 1);
        break;
    case 2:
        pad_feedSlotCommand(s0, 2, 0, 1);
        break;
    case 3:
        if (!(g_9bda70 & 0x7f)) {
            OI(0x214) = 1;
            practice_updateDummyJump(1, o);
        }
        break;
    case 4:
        if (!(g_9bda70 & 0x7f)) {
            OI(0x214) = 1;
        }
        practice_updateDummyJump(7, o);
        break;
    case 5:
        if (!(g_9bda70 & 0x7f)) {
            if (!(OI(0x490) & 0x2000)) {
                OI(0x214) = 1;
            }
        }
        practice_updateDummyJump(10, o);
        break;
    case 6:
        pad_feedSlotCommand(s0, 9, 0, 1);
        break;
    case 8:
        pad_feedSlotCommand(s0, 36, 0, 1);
        break;
    case 7:
        f = OU(0x48c);
        if (!(f & 0x80000) && !(f & 0x100000) && !(f & 0x200000)) {
            pad_feedSlotCommand(s0, 35, 0, 1);
        } else {
            pad_feedSlotCommand(s0, 4, 0, 1);
        }
        break;
    }

    q = (char *)g_sides[g_9e9748].memberPtr[g_sides[g_9e9748].b03][4];
    if (g_practice.o1 == 0 && *(short *)(q + 0x4fe) != 0) {
        pad_feedSlotCommand(s0, 4, 0, 1);
    }
    if (g_practice.oA == 0 && g_practice.o1 == 0 && pad_readButtons(g_9e9748, 1, 1)) {
        pad_feedSlotCommand(s0, 4, 0, 1);
    }

    if (g_practice.o4 == 4) {
        switch (g_practice.o1) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 9: case 10:
            if (OI(0x494) & 1) {
                if (((OU(0x538) & 0xf0000) >> 16) != 8) {
                    side_getPointActorByIndex(g_9e9748 ^ 1);
                    if (OI(0x490) & 0x2000) {
                        t = OI(0x1c);
                        if (t < 0) {
                            if (*(short *)(o + 2) >= 544) {
                                f = OU(0x23c);
                                if (!(f & 1)) {
                                    if (t < 0) {
                                        OU(0x23c) = f | 1;
                                        pad_feedSlotCommand(s0, 0, 0x300, 1);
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
            com_startComboOp(6, o);
        }
        OI(0x208) = 0;
    } else if (g_practice.o4 == 6) {
        if (OI(0x494) & 0x400) {
            OI(0x214) = 1;
            com_startComboOp(7, o);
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
                pad_feedSlotCommand(s0, 0, ARG2, 1);                              \
        }                                                                  \
        break;                                                             \
    case 5:                                                                \
        if ((OI(0x490) & 0x2000) && OI(0x214) == 1)                        \
            pad_feedSlotCommand(s0, 0, ARG2, 1);                                  \
        break;                                                             \
    default:                                                               \
        pad_feedSlotCommand(s0, 0, ARG2, 1);                                      \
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
            pad_feedSlotCommand(s0, 4, 1024, 1);
        } else {
            pad_feedSlotCommand(s0, 4, 2048, 1);
        }
        break;
    case 6:
        if ((unsigned)(2.0 * FUN_00128ef8() / 2147483648.0)) {
            pad_feedSlotCommand(s0, 0, 2560, 1);
        } else {
            pad_feedSlotCommand(s0, 0, 1280, 1);
        }
        break;
    case 7:
        break;
    }
}
