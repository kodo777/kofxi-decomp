/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_9bea20 g_9bea20_shared_h
#include "symbols.h"
#undef g_9bea20

/* per-port button state, 12 bytes (port 1 at 0x9BEA2C) */
typedef struct {
    unsigned short cur;         /* 0x0 buttons held, active high */
    unsigned short press;       /* 0x2 newly pressed */
    unsigned short prev;        /* 0x4 last frame's cur */
    unsigned short rep;         /* 0x6 cur on a change and then every 5th frame after 24 */
    short repCount;             /* 0x8 */
    short holdTime;             /* 0xA */
} PadState1a2570;
extern PadState1a2570 g_9bea20[];
extern unsigned char g_9bea08[][4];
extern unsigned char g_9e9600[][4][32];
int FUN_0011d378(int, int, void *);
int FUN_001a2570(unsigned char, unsigned char);

/* FUN_001a2570 0x1A2570, 832 bytes */
/* desc: Reads controller q of port p (digital buttons; the stick folded into direction bits when the reading is 0xFF) into the
 * port's button state: held, pressed, and the repeat (directions only outside the menu case); returns 0 when the read fails or the
 * controller type changed. */
int FUN_001a2570(unsigned char p, unsigned char q)
{
    unsigned short lo = 0;
    int ok = 1;
    unsigned short hi = 0;
    PadState1a2570 *k = &g_9bea20[p];
    unsigned char *b = g_9e9600[p][q];
    unsigned short m;
    if (FUN_0011d378(p, q, b) == 0) {
        ok = 0;
    } else if (b[0] == 0) {
        if (g_9bea08[p][q] == 7) {
            if (g_9e9600[p][q][7] < 0x30) {
                m = 0x10;
            } else if (g_9e9600[p][q][7] > 0xC0) {
                m = 0x40;
            } else {
                m = 0;
            }
            if (g_9e9600[p][q][6] < 0x30) {
                m |= 0x80;
            } else if (g_9e9600[p][q][6] > 0xC0) {
                m |= 0x20;
            }
            lo = g_9e9600[p][q][2];
            if (lo == 0xFF) {
                lo = m ^ 0xFF;
            }
        } else {
            lo = g_9e9600[p][q][2];
        }
        hi = g_9e9600[p][q][3] << 8;
    }
    if (g_9bea08[p][q] != g_9e9600[p][q][1] >> 4) {
        ok = 0;
    }
    k->prev = k->cur;
    k->cur = lo | hi;
    k->cur ^= 0xFFFF;
    k->press = (k->prev ^ 0xFFFF) & k->cur;
    if (g_gameMode == 8 && g_9e95c0 == 9) {
        if (k->prev ^ k->cur) {
            k->holdTime = 0;
            k->repCount = 0;
            k->rep = k->cur;
        } else {
            k->rep = 0;
            if (k->holdTime < 24) {
                k->holdTime++;
            } else if (k->repCount < 4) {
                k->repCount++;
            } else {
                k->rep = k->cur;
                k->repCount = 0;
            }
        }
    } else {
        if ((k->prev ^ k->cur) & 0xF0) {
            k->holdTime = 0;
            k->repCount = 0;
            k->rep = k->cur;
        } else {
            k->rep = 0;
            if (k->holdTime < 24) {
                k->holdTime++;
            } else if (k->repCount < 4) {
                k->repCount++;
            } else {
                k->rep = k->cur;
                k->repCount = 0;
            }
        }
        k->rep &= 0xF0;
    }
    return ok;
}
