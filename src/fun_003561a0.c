#include "symbols.h"
#include "challenge.h"
#include "scene.h"

extern int side_judgeMatchWinner(void);
extern unsigned char g_3d986b;

/* challenge_judgeExtendComboEitherMark 0x3561a0, 704 bytes */
/* desc: Challenge step handler that, after either of the w10 marks 0x10000000 or 0x20000000, requires the combo count to rise
 * further. */
int challenge_judgeExtendComboEitherMark(void)
{
    int i;
    unsigned char b;
    switch ((*(unsigned char *)&g_challenge.step)) {
    case 0:
        (*(unsigned char *)&g_challenge.step) += 1;
        break;
    case 1:
        i = g_9e9720;
        g_sides[i].i38 = 560;
        g_sides[i].i3c = 224;
        if ((g_challenge.w10 & 0x10000000) || (g_challenge.w10 & 0x20000000)) {
            g_challenge.w24 = g_sides[i].b07;
            g_challenge.w10 |= 0x10;
            (*(unsigned char *)&g_challenge.step) += 1;
        }
        if (g_sides[i].h24 + g_sides[i].h26 >= 2) {
            return 2;
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
            return 2;
        }
        break;
    case 2:
        i = g_9e9720;
        g_sides[i].i38 = 560;
        g_sides[i].i3c = 224;
        b = g_sides[i].b07;
        if ((int)g_challenge.w24 < b) {
            (*(unsigned char *)&g_challenge.step) += 1;
            if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
                return 1;
            }
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
            return 2;
        }
        if (b == 0) {
            (*(unsigned char *)&g_challenge.step) = 0;
        }
        break;
    case 3:
        i = g_9e9720;
        if (g_sides[i].b07 == 0) {
            return 1;
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
            return 1;
        }
        break;
    }
    return 0;
}
