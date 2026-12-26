/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_9e8b10 g_9e8b10_shared_h
#define g_9e8af0 g_9e8af0_shared_h
#include "symbols.h"
#include "scene.h"
#include "practice.h"
#undef g_9e8b10
#undef g_9e8af0

typedef struct {
    unsigned char b00;
    unsigned char b01;
    unsigned short h02;
    int i04;
    int i08;
} Gate1a28b0;
typedef struct {
    int i00;
    signed char pad04[156];
} Rec1a28b0;
extern Rec1a28b0 g_9be8c0[];
extern Gate1a28b0 g_9e8af0[];
extern signed char g_9cb290[][0xE612];
extern signed char g_9e8b10[][0x4B4];
extern unsigned short g_keyFuncButtons[];
extern unsigned short g_3663f0[];
extern unsigned char g_9cb250[][9];
extern unsigned char g_9e9730;
unsigned short pad_mapKeyConfigButtons(unsigned char, unsigned short);
unsigned short pad_readButtons(int, int, unsigned short);

/* pad_mapKeyConfigButtons 0x1A28B0, 1008 bytes */
/* desc: Maps the raw pad bits of player pl through the key configuration (functions 1..11 to g_keyFuncButtons); function 12 newly
 * pressed opens the input-record playback where allowed (practice/record or the training case); the d-pad bits are copied as is. */
unsigned short pad_mapKeyConfigButtons(unsigned char pl, unsigned short pad)
{
    unsigned short bits;
    unsigned short trg;
    unsigned short i;
    unsigned short n;
    unsigned char f;
    bits = 0;
    if (pl >= 2) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        if (pad & g_3663f0[i]) {
            switch (g_9cb250[pl][i]) {
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
                bits |= g_keyFuncButtons[g_9cb250[pl][i]];
                break;
            case 0:
            case 12:
                break;
            }
        }
    }
    for (trg = pad_readButtons(pl, 0, 0), i = 0; i < 8; i++) {
        if (trg & g_3663f0[i]) {
            switch (g_9cb250[pl][i]) {
            case 12:
                if (g_9e9478 & 0xFF000000) {
                    break;
                }
                if (g_9bd590) {
                    break;
                }
                if (g_gameMode == 14) {
                    break;
                }
                if (g_9bd9d0 == 0xFF) {
                    break;
                }
                if (!(g_1d4d918 & 4)) {
                    break;
                }
                if (g_1d4d918 & 0x20100) {
                    break;
                }
                n = g_sides[pl].member[g_sides[pl].b03].m01;
                f = 0;
                if (g_sides[pl].b0a == 1) {
                    f = 1;
                } else if ((g_gameMode == 8) && (g_practice.o0 == 1)) {
                    f = 1;
                }
                if ((g_gameMode == 8) && (g_9e95c0 == 9)) {
                    if (pl == g_9e9730) {
                        g_9e8af0[pl].b00 = 3;
                        g_9e8af0[pl].h02 = 0;
                        g_9e8af0[g_9e9730].i08 = (int)g_9e8b10[pl];
                    }
                } else {
                    if (f) {
                        g_9e8af0[pl].b00 = 3;
                        g_9e8af0[pl].h02 = 0;
                        g_9e8af0[pl].i04 = (int)(g_9cb290[pl] + (n * 0x4B2));
                    }
                    pad = 0;
                }
                break;
            }
        }
    }
    if (pad & 0x10) {
        bits |= 1;
    }
    if (pad & 0x40) {
        bits |= 2;
    }
    if (pad & 0x80) {
        bits |= 4;
    }
    if (pad & 0x20) {
        bits |= 8;
    }
    g_9be8c0[pl].i00 = 1;
    return bits;
}
