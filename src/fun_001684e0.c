/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define actor_canRequestGuardCancel FUN_0018acd0_shared_h
#define actor_isOpponentBeyondButtonRange actor_isOpponentBeyondButtonRange_shared_h
#include "symbols.h"
#include "actor.h"
#include "settings.h"
#undef actor_canRequestGuardCancel
#undef actor_isOpponentBeyondButtonRange

/* a command table entry, 24 bytes */
typedef struct {
    unsigned short h00;
    unsigned short h02;
    unsigned short h04;
    char pad6[2];
    char b08;
    short h0a;
    short h0c;
    short h0e;
    short h10;
    unsigned char b12;
    int i14;
} Spec1684e0;
void pad_resetSlot(int port, int mode);
unsigned short pad_getSlotBufferedInput(int port, int which, int back);
unsigned char side_getCancelShiftTarget(Actor *o, int n);
unsigned char side_getShiftTarget(Actor *o, int n);
unsigned char side_getGuardCancelShiftTarget(Actor *o, int n);
int actor_canRequestGuardCancel(Actor *o, int n);
unsigned char FUN_0018e400(int n, int pl, unsigned short ch);
unsigned char actor_isOpponentBeyondButtonRange(Actor *o, unsigned short b);
unsigned short actor_getUnsealedMoveCancel(Actor *o, unsigned short m);

/* actor_checkCommandList 0x1684E0, 2048 bytes */
/* desc: Scans a command list for the first entry whose input, gauge cost and conditions hold, charges the gauges and returns the
 * move, or 0xFFFF. */
int actor_checkCommandList(Actor *o, Spec1684e0 *tbl, int n, int now)
{
    unsigned short a46;
    unsigned short a44;
    unsigned short a42;
    unsigned short cur;
    unsigned short j;
    unsigned short i;
    unsigned short cnt;
    Spec1684e0 *p;
    unsigned short mask;
    short s24;
    short g22;
    short g20;
    unsigned char r19;
    char c18;
    short v16;
    int pl;
    int port;
    int m;
    int res;

    mask = 0;
    r19 = 255;
    v16 = 0;
    pl = (o->id & 12) >> 2;
    port = actor_getPadSlot(o->id);
    if (o->timer) {
        return 0xFFFF;
    }
    if (now) {
        cnt = 1;
    } else {
        cnt = pad_getSlotBufferedInput(port, 5, 0);
    }
    if (!(o->flags498 & 8192)) {
        o->flags498 &= ~0xC00;
    }
    for (j = 0; j < cnt; j++) {
        p = tbl;
        a44 = pad_getSlotBufferedInput(port, 8, j) & 0x3F00;
        a42 = pad_getSlotBufferedInput(port, 2, j) & 0x3F00;
        a44 |= (unsigned char)pad_getSlotBufferedInput(port, 1, j);
        a42 |= (unsigned char)pad_getSlotBufferedInput(port, 1, j);
        for (i = 0; i < n; i++) {
            if (p->i14 & 0x10000) {
                a46 = a44;
            } else {
                a46 = a42;
            }
            if (p->b12) {
                if (!pad_checkSlotCommand(port, p->b12, 0)) {
                    p++;
                    continue;
                }
            } else if (!g_settings.arcadeMode && j > 2) {
                p++;
                continue;
            }
            if (p->i14) {
                if (p->i14 & 1 && !actor_isAirborneAboveHeight(o)) {
                    p++;
                    continue;
                }
                if (p->i14 & 2 && !actor_isAirborneAboveHeight(o)) {
                    p++;
                    continue;
                }
                if (p->i14 & 4 && (r19 = side_getCommandShiftTarget(o, 0)) == 255) {
                    p++;
                    continue;
                }
                if (p->i14 & 8 && (r19 = side_getCommandShiftTarget(o, 1)) == 255) {
                    p++;
                    continue;
                }
                if (p->i14 & 16 && (r19 = side_getCancelShiftTarget(o, 0)) == 255) {
                    p++;
                    continue;
                }
                if (p->i14 & 32 && (r19 = side_getCancelShiftTarget(o, 1)) == 255) {
                    p++;
                    continue;
                }
                if (p->i14 & 64 && (r19 = side_getShiftTarget(o, 0)) == 255) {
                    p++;
                    continue;
                }
                if (p->i14 & 128 && (r19 = side_getShiftTarget(o, 1)) == 255) {
                    p++;
                    continue;
                }
                if (p->i14 & 256 && (r19 = side_getGuardCancelShiftTarget(o, 0)) == 255) {
                    p++;
                    continue;
                }
                if (p->i14 & 512 && (r19 = side_getGuardCancelShiftTarget(o, 1)) == 255) {
                    p++;
                    continue;
                }
                if (p->i14 & 1024 && (actor_isOpponentBeyondButtonRange(o, p->h02) & 0xFF)) {
                    p++;
                    continue;
                }
                if (p->i14 & 2048 && actor_isOpponentBeyondButtonRange(o, p->h02) != 1) {
                    p++;
                    continue;
                }
                if (p->i14 & 8192 && !actor_canRequestGuardCancel(o, 0)) {
                    p++;
                    continue;
                }
                if (p->i14 & 16384 && !actor_canRequestGuardCancel(o, 0)) {
                    p++;
                    continue;
                }
                if (p->i14 & 0x8000 && !actor_canRequestGuardCancel(o, 0)) {
                    p++;
                    continue;
                }
            }
            g20 = side_getGaugeValue(pl, 0);
            g22 = side_getGaugeValue(pl, 1);
            if (g20 >= p->h0a) {
                if (g22 >= p->h0e) {
                    if ((a46 & p->h02) == p->h02) {
                        if (p->h02) {
                            cur = pad_getSlotBufferedInput(port, 1, j) & 0x3F00;
                            mask = p->h04 | p->h02;
                            if (~mask & cur) {
                                p++;
                                continue;
                            }
                        }
                        if (p->i14 & 0x40000) {
                            m = 1;
                        } else {
                            m = actor_getUnsealedMoveCancel(o, p->h00);
                        }
                        if (m) {
                            pad_resetSlot(port, p->b08);
                            o->stockGain0 -= p->h0c;
                            o->stockGain1 -= p->h10;
                            if (p->i14 & 4096) {
                                v16 = FUN_0018e400(1, o->id, o->charId);
                            }
                            res = m << 16 | p->h00 + v16;
                            if (p->i14 & 3) {
                                if (p->i14 & 1) {
                                    o->flags498 |= 1024;
                                }
                                if (p->i14 & 2) {
                                    o->flags498 |= 2048;
                                }
                            } else if (p->i14 & 8192) {
                                o->hitCheckTimer = o->hitStopValue + 3;
                                o->catchCheckTimer = o->hitStopValue + 3;
                                o->guardCancelFlags |= 1;
                            } else if (p->i14 & 16384) {
                                o->hitCheckTimer = o->hitStopValue + 3;
                                o->catchCheckTimer = o->hitStopValue + 3;
                                o->guardCancelFlags |= 2;
                            } else if (p->i14 & 0x8000) {
                                o->hitCheckTimer = o->hitStopValue + 3;
                                o->catchCheckTimer = o->hitStopValue + 3;
                                o->guardCancelFlags |= 4;
                            } else if (p->i14 & 256) {
                                o->hitCheckTimer = o->hitStopValue + 3;
                                o->catchCheckTimer = o->hitStopValue + 3;
                                o->guardCancelFlags |= 8;
                            } else if (p->i14 & 512) {
                                o->hitCheckTimer = o->hitStopValue + 3;
                                o->catchCheckTimer = o->hitStopValue + 3;
                                o->guardCancelFlags |= 16;
                            } else {
                                o->shiftMemberIndex = r19;
                                return res;
                            }
                        }
                    }
                }
            }
            p++;
        }
    }
    return 0xFFFF;
}
