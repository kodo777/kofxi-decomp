#include "symbols.h"

extern int menu_isCharaUnavailable();   /* K&R-style, as its definition (0x131E40) */

#define T(i, k) (((unsigned char *)g_35c550)[(unsigned short)(i) * 10 + (k)])

#define R(i, k) (((unsigned char *)g_35c550)[(i) * 10 + (k)])

#define STEP(a, b)                    \
    do {                              \
        x = T(s0, a);                 \
        s0 = x;                       \
        if (s1 == x) {                \
            x = R(R(x, a), b);        \
            s0 = x;                   \
            s1 = x;                   \
        }                             \
    } while (menu_isCharaUnavailable(player, x, 0))

/* scene_CharaSelectMoveCursor 0x132290, 832 bytes */
/* desc: Returns the new chara id after a cursor step, random pick or alternate toggle, skipping unavailable characters. */
unsigned int scene_CharaSelectMoveCursor(int player, unsigned short id, int mode)
{
    unsigned short s1 = id;
    unsigned int s0 = id;
    unsigned int x;

    switch (mode) {
    case 0:
        STEP(6, 9);
        break;
    case 1:
        STEP(7, 9);
        break;
    case 2:
        STEP(8, 7);
        break;
    case 3:
        STEP(9, 7);
        break;
    case 4:
        do {
            s0 = (unsigned short)(48.0f * rand_unitFloat());
        } while (menu_isCharaUnavailable(player, s0, 1));
        break;
    case 5:
        /* the real 2D declaration (unsigned char g_35c550[][10]) makes CW
           fold the field offset into the symbol (g+9, g+7) here */
        for (;;) {
            s0 = T(s0, 9);
            if (s1 == s0) {
                s0 = g_35c550[g_35c550[s0][9]][7];
                break;
            }
            if (!menu_isCharaUnavailable(player, s0, 1))
                break;
        }
        break;
    }
    return s0;
}
