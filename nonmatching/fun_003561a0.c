/* NON-MATCHING best attempt: best 68.8%: re-scored alone after the row split 2026-11-17 */
#include "symbols.h"
#include "challenge.h"
#include "scene.h"

extern int FUN_003114d0(void);
extern unsigned char g_3d986b;

/* FUN_00356000 0x356000, 400 bytes */
int FUN_003561a0(void)
{
    switch ((*(unsigned char *)&g_challenge.step)) {
    case 0:
        (*(unsigned char *)&g_challenge.step) += 1;
        break;
    case 1:
        g_sides[g_9e9720].i38 = 560;
        g_sides[g_9e9720].i3c = 224;
        if ((g_challenge.w10 & 0x10000000) || (g_challenge.w10 & 0x20000000)) {
            g_challenge.w24 = g_sides[g_9e9720].b07;
            g_challenge.w10 |= 0x10;
            (*(unsigned char *)&g_challenge.step) += 1;
        }
        if (g_sides[g_9e9720].h24 + g_sides[g_9e9720].h26 >= 2) {
            return 2;
        }
        if (g_1d4d918 & 0x80) {
            return 2;
        }
        if (g_1d4d918 & 0x40000) {
            return 2;
        }
        break;
    case 2:
        g_sides[g_9e9720].i38 = 560;
        g_sides[g_9e9720].i3c = 224;
        if (g_challenge.w24 < g_sides[g_9e9720].b07) {
            (*(unsigned char *)&g_challenge.step) += 1;
            if (g_1d4d918 & 0x80) {
                return 1;
            }
            if (g_1d4d918 & 0x40000) {
                return 1;
            }
        }
        if (g_1d4d918 & 0x80) {
            return 2;
        }
        if (g_1d4d918 & 0x40000) {
            return 2;
        }
        if (g_sides[g_9e9720].b07 == 0) {
            (*(unsigned char *)&g_challenge.step) = 0;
        }
        break;
    case 3:
        if (g_sides[g_9e9720].b07 == 0) {
            return 1;
        }
        if (g_1d4d918 & 0x80) {
            return 1;
        }
        if (g_1d4d918 & 0x40000) {
            return 1;
        }
        break;
    }
    return 0;
}
