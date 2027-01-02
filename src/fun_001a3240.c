/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_9cb258 g_9cb258_shared_h
#include "symbols.h"
#undef g_9cb258

/* a port's vibration record at 0x9BE8C0 (0xA0 bytes), as far as this function uses it */
typedef struct {
    char pad0[0x12];
    short level;                /* 0x12 */
    short time;                 /* 0x14 */
    char pad16[6];
    short decay;                /* 0x1C */
    char pad1e[0x82];
} Vib1a3240;

/* a port's vibration setting (9 bytes) */
typedef struct {
    unsigned char on;
    char pad1[8];
} VibOpt1a3240;

extern Vib1a3240 g_9be8c0[];
extern VibOpt1a3240 g_9cb258[];

/* pad_startDamageVibration 0x1A3240, 480 bytes */
/* desc: Starts a pad vibration on a side's port with strength, time and decay picked by damage / 4 (at most 4), unless the scene,
 * mode, practice setting, side or vibration option rules it out, and only if stronger than the current one. */
void pad_startDamageVibration(short lv, signed char p)
{
    Vib1a3240 *r;

    if (lv >= 0) {
        switch (g_sceneId & 0xFF00) {
        case 0x100:
            return;
        }
        if (g_gameMode == 8) {
            if (g_practice.o0 == 0) {
                if (p != g_9e9748) {
                    return;
                }
            } else if (g_practice.o0 == 2) {
                return;
            }
        } else {
            if (g_gameMode == 14) {
                if (p) {
                    return;
                }
                p = g_9e9480;
            } else if (g_sides[p].b0a == 2) {
                return;
            }
            if (g_9e9478 & 0xFF000000) {
                if (p != g_9e9490) {
                    return;
                }
                p = g_9e9480;
            }
        }
        r = &g_9be8c0[p];
        if (g_9cb258[p].on == 0) {
            return;
        }
        if (lv <= 1) {
            return;
        }
        lv = lv / 4;
        if (lv > 4) {
            lv = 4;
        }
        if (r->level < g_366408[lv]) {
            r->level = g_366408[lv];
            r->time = g_366418[lv];
            r->decay = g_366428[lv];
        }
    }
}
