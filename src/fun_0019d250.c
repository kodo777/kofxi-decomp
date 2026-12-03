#include "symbols.h"
extern unsigned char side_getBattleWinnerType(void);
extern signed char g_9bda08;
extern unsigned short g_9bda88;

/* scene_getBattleOutcome 0x19D250, 480 bytes */
/* desc: returns the code (0..8) for what follows a battle, which the after-battle state switches on to pick the next scene */
int scene_getBattleOutcome(void)
{
    int a;
    int v;
    unsigned char i;
    unsigned char r;

    if (g_sceneId == 0x102) {
        return 1;
    }
    a = sides_getCpuMask() & 3;
    i = 0;
    for (i = 0; i < 4; i++) {
        if (g_9bdb10 & (1 << i)) {
            break;
        }
    }
    if (a != 0) {
        r = side_getBattleWinnerType();
        if (g_1d4d918 & 0x10000) {
        } else {
            switch (r) {
            case 0:
                if (g_9bda08 == 7) {
                    v = 6;
                } else {
                    v = 1;
                }
                return v;
            case 1:
                return 1;
            case 2:
                return 1;
            }
        }
        switch (r) {
        case 0:
            if (g_9bda08 == 7) {
                v = 6;
            } else {
                v = 1;
            }
            return v;
        case 1:
            return 1;
        case 2:
            return 1;
        }
    }
    if (sides_getB06Mask() & 0xFF) {
        return 2;
    }
    if (g_gameMode == 1 || g_gameMode == 3 || g_gameMode == 5) {
        side_activateBoth();
        return 8;
    }
    side_checkScoreRankings();
    side_checkStreakRankings();
    if (g_9bda88 & 3) {
        return 7;
    }
    return 4;
}
