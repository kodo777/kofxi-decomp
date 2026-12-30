#include "symbols.h"

/* Returns the sprite/glyph number shown for HUD element `id`; `def` when the id draws nothing new. */

typedef struct { short v[3]; signed char w[3]; char pad[3]; int t; } Rec16;
typedef struct { short v[3]; signed char w[3]; char pad; unsigned short t; } Rec12;
#define R16 ((Rec16 *)&g_92ee90)
#define R12 ((Rec12 *)&g_92ecd0)

extern unsigned char g_9b4172, g_9b4173, g_9b4174;
extern int g_9b4158, g_9b415c, g_9b4160, g_9b4164, g_9b4168, g_9b416c, g_9b4860;
extern short g_415970, g_415978;

#define DIGIT(x, n) math_getDecimalDigit(x, n)

#define SET(k, val) \
    case k: \
        r = val; \
        break;

#define MEMBER(k, s, f, lo, hi) \
    case k: { \
        int c = g_sides[s].member[g_sides[s].f].m01; \
        r = c + lo; \
        if (c >= 41) r = c + hi; \
        break; \
    }

#define NAME(k, g) \
    case k: \
        if (g == 14) { \
            switch (g_settings.b07) { \
            case 0: \
                r = g + 67; \
                break; \
            case 1: \
            case 2: \
            default: \
                r = 107; \
                break; \
            } \
        } else { \
            r = g + 67; \
            if (g >= 41) r = g + 196; \
        } \
        break;

#define D(k, x, n, add) SET(k, DIGIT(x, n) + add)

#define D6(k, x, add) \
    D(k, x, 0, add) D(k + 1, x, 1, add) D(k + 2, x, 2, add) D(k + 3, x, 3, add) D(k + 4, x, 4, add) D(k + 5, x, 5, add)
#define D8(k, x, add) D6(k, x, add) D(k + 6, x, 6, add) D(k + 7, x, 7, add)

#define VAL(k, x) \
    case k: \
        r = x >= 41 ? x + 495 : x + 1; \
        break;

#define VALS(k, A, i) VAL(k, A[i].v[0]) VAL(k + 1, A[i].v[1]) VAL(k + 2, A[i].v[2])

#define WID(k, x) SET(k, x + 41)

#define WIDS(k, A, i) WID(k, A[i].w[0]) WID(k + 1, A[i].w[1]) WID(k + 2, A[i].w[2])

#define TIME2(k, i) D(k, R12[i].t, 0, 89) D(k + 1, R12[i].t, 1, 89)

unsigned short FUN_003250e0(int id, unsigned short def) {
    unsigned short r = def;

    switch ((short)id) {
    SET(5, g_sides[0].b09 % 10 + 37)
    SET(6, g_sides[0].b09 / 10 % 10 + 37)
    SET(7, g_sides[1].b09 % 10 + 37)
    SET(8, g_sides[1].b09 / 10 % 10 + 37)
    case 9:
        r = g_9bda60.seconds % 10 + 21;
        if (g_9bda60.frames < 0) r = 177;
        break;
    case 10:
        r = g_9bda60.seconds / 10 % 10 + 21;
        if (g_9bda60.frames < 0) r = 176;
        break;
    MEMBER(11, 0, b28, 80, 121)
    MEMBER(12, 0, b29, 121, 128)
    MEMBER(13, 0, b2a, 121, 128)
    MEMBER(14, 1, b28, 80, 121)
    MEMBER(15, 1, b29, 121, 128)
    MEMBER(16, 1, b2a, 121, 128)
    NAME(17, g_9b4174)
    NAME(18, g_9b4173)
    NAME(19, g_9b4172)
    D6(20, g_9b4158, 15)
    D6(26, g_9b415c, 15)
    D6(32, g_9b4160, 15)
    D6(38, g_9b4164, 15)
    D8(44, g_9b4168, 15)
    D(52, g_9b416c, 0, 25)
    D(53, g_9b416c, 1, 25)
    VALS(54, R16, 0)
    VALS(57, R16, 1)
    VALS(60, R16, 2)
    VALS(63, R16, 3)
    VALS(66, R16, 4)
    VALS(69, R16, 5)
    VALS(72, R16, 6)
    VALS(75, R16, 7)
    VALS(78, R16, 8)
    VALS(81, R16, 9)
    WIDS(84, R16, 0)
    WIDS(87, R16, 1)
    WIDS(90, R16, 2)
    WIDS(93, R16, 3)
    WIDS(96, R16, 4)
    WIDS(99, R16, 5)
    WIDS(102, R16, 6)
    WIDS(105, R16, 7)
    WIDS(108, R16, 8)
    WIDS(111, R16, 9)
    D8(114, R16[0].t, 89)
    D8(122, R16[1].t, 89)
    D8(130, R16[2].t, 89)
    D8(138, R16[3].t, 89)
    D8(146, R16[4].t, 89)
    D8(154, R16[5].t, 89)
    D8(162, R16[6].t, 89)
    D8(170, R16[7].t, 89)
    D8(178, R16[8].t, 89)
    D8(186, R16[9].t, 89)
    VALS(194, R12, 0)
    VALS(197, R12, 1)
    VALS(200, R12, 2)
    VALS(203, R12, 3)
    VALS(206, R12, 4)
    VALS(209, R12, 5)
    VALS(212, R12, 6)
    VALS(215, R12, 7)
    VALS(218, R12, 8)
    VALS(221, R12, 9)
    WIDS(224, R12, 0)
    WIDS(227, R12, 1)
    WIDS(230, R12, 2)
    WIDS(233, R12, 3)
    WIDS(236, R12, 4)
    WIDS(239, R12, 5)
    WIDS(242, R12, 6)
    WIDS(245, R12, 7)
    WIDS(248, R12, 8)
    WIDS(251, R12, 9)
    TIME2(254, 0)
    TIME2(256, 1)
    TIME2(258, 2)
    TIME2(260, 3)
    TIME2(262, 4)
    TIME2(264, 5)
    TIME2(266, 6)
    TIME2(268, 7)
    TIME2(270, 8)
    TIME2(272, 9)
    D(274, g_9b4860, 0, 4)
    D(275, g_9b4860, 1, 4)
    SET(276, g_sides[0].i38 / 112 + 31)
    SET(277, g_sides[1].i38 / 112 + 31)
    case 278:
        switch (g_sides[0].i3c / 112) {
        case 1:
        case 2:
            r = 12;
            break;
        default:
            r = -1;
            break;
        }
        break;
    case 279:
        switch (g_sides[1].i3c / 112) {
        case 1:
        case 2:
            r = 12;
            break;
        default:
            r = -1;
            break;
        }
        break;
    SET(280, -1)
    case 282:
        if (g_sides[0].i3c / 112 != 2) {
            r = -1;
        } else {
            r = 13;
        }
        break;
    case 283:
        if (g_sides[1].i3c / 112 != 2) {
            r = -1;
        } else {
            r = 13;
        }
        break;
    SET(284, g_415978 + 10)
    D(285, g_415970, 0, 57)
    case 286: {
        int d = DIGIT(g_415970, 1);
        if (d != 0) {
            r = d + 57;
        } else {
            r = -1;
        }
        break;
    }
    D(287, g_9b4860, 0, 17)
    }
    return r;
}
