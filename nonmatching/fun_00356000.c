/* NON-MATCHING best attempt: best 91.4%: only case 0 differs (target: step+1, lw flags into t0, 'ori t0,t0,0x100' before lbu g_3d986b, later 'ori v0,t0,0x200'; two oris, no 0x300 fold). Tried 2026-11-22: flags|=0x100 ... flags|=0x200 as separate statements (=91.4%, same code); t=flags; t|=0x100; ...; t|=0x200 (96.2% by objdiff but folds to ori 0x300, 4 bytes short); single flags=flags|0x100|0x200 after the b2c/h3a stores (folds to 0x300, worse). Untried: static inline flag-setter helper, volatile on flags only, int (signed) flags type */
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
