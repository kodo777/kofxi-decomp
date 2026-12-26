/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_9e8af0 g_9e8af0_shared_h
#define g_sides g_sides_shared_h
#include "symbols.h"
#include "practice.h"
#include "challenge.h"
#undef g_9e8af0
#undef g_sides

/* g_sides (Side, include/scene.h) declared here with b03 and each member's 0x01 byte signed: the original reads both with lb (table indexes) */
typedef struct {
    unsigned char pad000[3];
    signed char b03;            /* 0x003 */
    unsigned char pad004[0x14C - 0x004];
    struct {
        unsigned char m00;
        signed char chara;      /* 0x01 */
        unsigned char pad02[30];
    } member[3];                /* 0x14C */
    unsigned char pad1ac[0x248 - 0x1AC];
} SideS33ae30;
extern SideS33ae30 g_sides[4];

/* the recorded-input playback state per side, 12 bytes */
typedef struct {
    unsigned char state;        /* 0x0 */
    short pos;                  /* 0x2 */
    signed char *rec;           /* 0x4 the recording played back */
    int i08;
} Play33ae30;
extern Play33ae30 g_9e8af0[];
extern signed char g_9cb290[][49][1202];
extern unsigned char g_9e9730;
signed char pad_readButtons(int, int, short);
void FUN_0033ae30(void);
void practice_handleSelectButton(int);

/* FUN_0033ae30 0x33AE30, 880 bytes */
/* desc: The pause/select button during a fight: outside practice it opens the pause menu for the side that pressed it, in practice it
 * goes to practice_handleSelectButton, and with the record option a held button starts recording or playing back the input. */
void FUN_0033ae30(void)
{
    signed char n;
    switch (g_gameMode) {
    case 13:
        return;
    }
    if (g_9e9738) {
        return;
    }
    if (g_9bd9d0 == 0xFF) {
        return;
    }
    if (g_1d4d918 & 4) {
        if (g_1d4d918 & 0x20180) {
            return;
        }
        if (g_gameMode != 8) {
            if ((g_gameMode == 7) && g_challenge.b0b) {
                return;
            }
            for (n = 0; n < 2; n++) {
                if ((g_9bdb10 & (1 << n)) && pad_readButtons(n, 0, 1)) {
                    g_9e95c0 = (n) ? (2) : (1);
                    pause_open();
                    break;
                }
            }
            return;
        } else if (g_gameMode == 8) {
            switch (g_practice.o0) {
            case 0:
                if (pad_readButtons(g_9e9748, 0, 1)) {
                    practice_handleSelectButton(g_9e9748);
                }
                break;
            case 1:
                if (pad_readButtons(0, 0, 1)) {
                    if (g_9e95c0 == 9) {
                        if (g_9e9730 == 0) {
                            practice_handleSelectButton(0);
                        }
                    } else {
                        practice_handleSelectButton(0);
                    }
                }
                if (pad_readButtons(1, 0, 1)) {
                    if (g_9e95c0 == 9) {
                        if (g_9e9730 == 1) {
                            practice_handleSelectButton(1);
                        }
                    } else {
                        practice_handleSelectButton(1);
                    }
                }
                break;
            case 2:
                break;
            }
            if (g_9e95c0 == 9) {
                return;
            }
            if (g_practice.o0) {
                return;
            }
            if (g_practice.o2 != 7) {
                return;
            }
            if (g_9e9738) {
                return;
            }
            switch (g_9bd590) {
            case 0:
                break;
            default:
                return;
            }
            if (g_9bda70 & 0x7F) {
                return;
            }
            n = g_9e9748 ^ 1;
            if (g_9e8af0[n].state) {
                return;
            }
            g_9e8af0[n].state = 3;
            g_9e8af0[n].pos = 0;
            g_9e8af0[n].rec = g_9cb290[n][g_sides[n].member[g_sides[n].b03].chara];
        }
    }
}
