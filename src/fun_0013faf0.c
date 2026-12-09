#include "symbols.h"
#include "challenge.h"
extern char *side_getPointActor(int id);
extern void pad_feedSlotCommand(int a, int b, int c, int d);
extern int com_isMemberAttackInRange(char *a, int side);
extern int com_isExtraAttackInRange(char *a, int side);
extern int com_isSlotAttackInRange(char *a, int side);
extern void com_getThreatRangeBand(char *a, char *b);
extern void com_getThreatRangeLimit(char *a, char *b);
extern void com_inputGuardByHeight(char *a, char *b);

#define K482(p) (*(unsigned short *)((p) + 0x482))

/* com_applyGuardInput 0x13FAF0, 2144 bytes */
/* desc: Feeds the guard input to the computer or dummy controller according to the mode and incoming threat. */
void com_applyGuardInput(int mode, char *a)
{
    int i;
    char *q;
    char *o;
    unsigned int side;
    char *tgt;
    int hit;
    int r;
    signed char ch;
    char *p;
    signed char m;

    hit = 0;
    tgt = 0;
    r = actor_getPadSlot(*(int *)(a + 0xdc));
    o = side_getPointActor(*(int *)(a + 0xdc));
    if (o == 0) {
        return;
    }
    side = (*(unsigned int *)(o + 0xdc) & 0xc) >> 2;
    if (mode == 1) {
        pad_feedSlotCommand(r, 6, 0, 1);
    }
    if (g_gameMode == 8) {
        m = *(signed char *)((char *)&g_sides[0].b03 + g_9e9748 * 0x248);
        ch = *(signed char *)((char *)&g_sides[0].member[0].m01 + g_9e9748 * 0x248 + m * 0x20);
        p = (char *)((int **)((char *)&g_sides[0].memberPtr + g_9e9748 * 0x248))[m][4];
    }
    if (g_gameMode == 7) {
        m = *(signed char *)((char *)&g_sides[0].b03 + g_9e9720 * 0x248);
        ch = *(signed char *)((char *)&g_sides[0].member[0].m01 + g_9e9720 * 0x248 + m * 0x20);
        p = (char *)((int **)((char *)&g_sides[0].memberPtr + g_9e9720 * 0x248))[m][4];
    }
    if (com_isMemberAttackInRange(a, side)) {
        g_1dde8d0 = 5;
        tgt = o;
        hit = 1;
        if (g_gameMode == 7 || g_gameMode == 8) {
            if (ch == 30) {
                if (K482(p) == 134 || K482(p) == 135) {
                    hit = 0;
                    g_1dde8d0 = 0;
                }
            }
        }
    } else {
        if (g_gameMode == 8 && g_practice.o0 == 0 && (g_practice.o1 == 0 || g_practice.o1 == 1)
            && (g_practice.o4 == 1 || g_practice.o4 == 3 || g_practice.o4 == 5 || g_practice.o4 == 6)) {
            if (g_1dde8d0 > 0) {
                g_1dde8d0 = g_1dde8d0 - 1;
                hit = 1;
                tgt = o;
            } else if (ch == 1) {
                if (K482(p) == 142 || K482(p) == 143) {
                    hit = 1;
                    g_1dde8d0 = 5;
                    tgt = o;
                }
            } else if (ch == 38) {
                if (K482(p) == 133 || K482(p) == 134) {
                    hit = 1;
                    g_1dde8d0 = 5;
                    tgt = o;
                }
            } else if (ch == 41) {
                if (K482(p) == 164 || K482(p) == 158 || K482(p) == 156) {
                    hit = 1;
                    tgt = o;
                    g_1dde8d0 = 5;
                }
            }
        } else if (g_gameMode == 8 && g_practice.o0 == 0 && (g_practice.o1 == 0 || g_practice.o1 == 1)
                   && g_practice.o4 == 2 && g_1dde8d8 > 0 && g_1dde8d0 > 0) {
            g_1dde8d0 = g_1dde8d0 - 1;
            hit = 1;
            tgt = o;
        }
        if (g_gameMode == 7 && (g_challenge.flags & 0x80)) {
            if (g_1dde8d0 > 0) {
                g_1dde8d0 = g_1dde8d0 - 1;
                tgt = o;
                hit = 1;
            } else if (ch == 1) {
                if (K482(p) == 142 || K482(p) == 143) {
                    hit = 1;
                    g_1dde8d0 = 5;
                    tgt = o;
                }
            } else if (ch == 38) {
                if (K482(p) == 133 || K482(p) == 134) {
                    hit = 1;
                    g_1dde8d0 = 5;
                    tgt = o;
                }
            } else if (ch == 41) {
                if (K482(p) == 164 || K482(p) == 158 || K482(p) == 156) {
                    g_1dde8d0 = 5;
                    tgt = o;
                    hit = 1;
                }
            }
        }
    }
    if (com_isExtraAttackInRange(a, side)) {
        for (i = 0; i < 6; i++) {
            if (g_sides[side].wa8[i] != 0 && (q = (char *)((int *)g_sides[side].wa8[i])[4]) != 0
                && (*(unsigned int *)(q + 0x490) & 1)) {
                com_getThreatRangeBand(a, q);
                com_getThreatRangeLimit(a, q);
                g_1dde8d0 = 5;
                tgt = q;
                hit = 1;
            }
        }
    }
    if (com_isSlotAttackInRange(a, side)) {
        for (i = 0; i < (g_settings.arcadeMode == 1 ? 8 : 16); i++) {
            if (g_sides[side].w100[i] != 0 && (q = (char *)((int *)g_sides[side].w100[i])[4]) != 0
                && (*(unsigned int *)(q + 0x490) & 1)) {
                com_getThreatRangeBand(a, q);
                com_getThreatRangeLimit(a, q);
                g_1dde8d0 = 5;
                tgt = q;
                hit = 1;
            }
        }
    }
    if (g_gameMode == 7 && (g_challenge.flags & 0x80)) {
        if (K482(p) == 63 && !(*(unsigned int *)(a + 0x490) & 0x2000)) {
            mode = 1;
        } else if (ch == 11) {
            if (K482(p) == 127 || K482(p) == 128 || K482(p) == 112 || K482(p) == 113) mode = 1;
        } else if (ch == 39) {
            if ((K482(p) == 69 || K482(p) == 70) && !(*(unsigned int *)(a + 0x490) & 0x2000)) mode = 1;
        } else if (ch == 37) {
            if (K482(p) == 110 || K482(p) == 111) mode = 1;
        } else if (ch == 17) {
            if (K482(p) == 62) mode = 1;
        } else if (ch == 3) {
            if (K482(p) == 64) mode = 1;
        } else if (ch == 20) {
            if (K482(p) == 71) mode = 1;
        } else if (ch == 45) {
            if (K482(p) == 71) mode = 1;
        } else if (ch == 42) {
            if (K482(p) == 123 || K482(p) == 124) mode = 1;
        }
    }
    com_setGuardTarget(a, tgt);
    if (hit) {
        *(unsigned int *)(a + 0x238) |= 0x40;
        switch (mode) {
        case 0:
            *(unsigned int *)(a + 0x23c) &= ~0x80;
            pad_feedSlotCommand(r, 8, 0, 1);
            break;
        case 1:
            *(unsigned int *)(a + 0x23c) &= ~0x80;
            pad_feedSlotCommand(r, 7, 0, 1);
            break;
        case 2:
            *(unsigned int *)(a + 0x23c) |= 0x80;
            com_inputGuardByHeight(a, tgt);
            break;
        }
        if (*(short *)(a + 0x20c) != 0) {
            *(short *)(a + 0x20c) = 1;
        }
        *(short *)(a + 0x22a) = *(short *)(a + 0x228);
        *(short *)(a + 0x228) = 0;
    }
}
