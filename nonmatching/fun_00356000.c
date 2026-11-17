/* NON-MATCHING best attempt: split from the 0x356000 row 2026-11-17 (re-scored after the split); attempt notes of the old row: best 91.4 pct: FUN_00356000 case 0 scheduling differs (target computes step+1 and ori 0x100 before the b2c/h3a stores; tried split |=, temp for flags, temp for step+1). FUN_003561a0 (second function in range, 0x3561a0) reported MISSING by objdiff, untested; may need its own unit */
#include "symbols.h"
#include "challenge.h"
#include "scene.h"

extern int FUN_003114d0(void);
extern unsigned char g_3d986b;

/* FUN_00356000 0x356000, 400 bytes */
int FUN_00356000(void)
{
    switch ((*(unsigned char *)&g_challenge.step)) {
    case 0:
        {
            unsigned char n = (*(unsigned char *)&g_challenge.step) + 1;
            unsigned int t = g_challenge.flags | 0x100;
            g_challenge.b2c = g_3d986b;
            g_challenge.h3a = -1;
            g_challenge.flags = t | 0x200;
            (*(unsigned char *)&g_challenge.step) = n;
        }
        break;
    case 1:
        g_challenge.b08 = 1;
        (*(float *)&g_challenge.w04) = 600.0f;
        g_challenge.b0a = 12;
        g_challenge.flags |= 0x100;
        (*(unsigned char *)&g_challenge.step) += 1;
        break;
    case 2:
        if (g_9e9738 == 0) {
            if (g_sceneId == 0x303) {
                float f = *(float *)&g_challenge.w04 - 0.016666668f;
                *(float *)&g_challenge.w04 = f;
                if (f < 0.0f) {
                    *(float *)&g_challenge.w04 = 0.0f;
                    return 2;
                }
            }
            if (g_1d4d918 & 0x80) {
                if (g_9e9720 == FUN_003114d0()) {
                    if (--g_challenge.b0a == 0) {
                        g_challenge.h32 = 0x80;
                        return 1;
                    }
                    return 0;
                }
                return 2;
            }
        }
        break;
    }
    return 0;
}

/* FUN_003561a0 0x3561A0, 704 bytes */
