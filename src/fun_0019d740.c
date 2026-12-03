#include "symbols.h"
extern void FUN_0034d4d0(int p);
extern unsigned char side_getBattleWinnerType(void);
extern unsigned short scene_getDispatchChoiceStub(void);
extern void side_keepWinnerStub(unsigned char a);
extern void side_dropOut(unsigned char a);
extern void save_startAutoSaveFlow(void);
extern void FUN_00350740(int p);
extern void scene_GalleryReturnFromDemo(int p);
extern void scene_TitleMenu(int p);
extern signed char g_9bda08;
extern signed char g_9bd9f8;
extern unsigned short g_9bda88;

/* scene_dispatchNext 0x19D740, 5024 bytes: scene exit dispatcher on g_sceneId */
/* desc: scene exit dispatcher that picks the next scene from the current scene id, game mode and route progress */
void scene_dispatchNext(int p)
{
    int m;
    int i;
    unsigned char s;
    unsigned char j;
    unsigned char bits;
    unsigned char x;
    unsigned char k;
    unsigned char y;
    unsigned char t;
    unsigned char b;
    unsigned short id;

    side_hideEntryPrompts();
    m = sides_getCpuMask() & 3;
    for (k = 0; k < 4; k++) {
        if (!(m & (1 << k))) {
            break;
        }
    }
    i = k;
    id = g_sceneId;
    if (g_gameMode == 13 || g_gameMode == 14) {
        switch (id) {
        case 0x308:
            scene_change(FUN_0034d4d0, p);
            return;
        case 0x30a:
            scene_change(FUN_00350740, p);
            return;
        }
    }
    switch (id) {
    case 1:
        switch (scene_getDispatchChoiceStub()) {
        case 0:
            scene_change(scene_TitleMenu, p);
            return;
        case 1:
            scene_change(scene_Id200, p);
            return;
        case 2:
            scene_change(scene_AttractRanking, p);
            return;
        default:
            scene_change(scene_AttractRanking, p);
            return;
        }
    case 5:
        switch (scene_getDispatchChoiceStub()) {
        case 0:
            if (g_9e9718) {
                scene_change(scene_NewChallenger, p);
                return;
            }
            scene_setCurrentAndNext((int)save_startAutoSaveFlow, scene_TitleMenu);
            return;
        case 1:
            scene_change(scene_Id200, p);
            return;
        case 2:
            scene_change(scene_AttractRanking, p);
            return;
        default:
            scene_change(scene_AttractRanking, p);
            return;
        }
    case 7:
        switch (scene_getDispatchChoiceStub()) {
        case 0:
            scene_change(scene_TitleMenu, p);
            return;
        case 1:
            scene_change(scene_Id200, p);
            return;
        case 2:
            scene_change(scene_ReturnToTitle, p);
            return;
        default:
            scene_change(scene_ReturnToTitle, p);
            return;
        }
    case 0x304:
        scene_change(scene_GameOver, p);
        side_deactivateAll();
        side_setGameOverStates();
        break;
    case 0x305:
        scene_change(scene_CharaSelect, p);
        break;
    case 0x306:
        scene_change(scene_GameOverExit, p);
        break;
    case 0x307:
        switch (g_9bda08) {
        case 0:
            g_9bda08 = 0;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            scene_change(scene_LeaderSelect, p);
            return;
        case 9:
            scene_change(scene_LeaderSelect, p);
            return;
        case 10:
            g_9bda08 = 8;
            scene_change(scene_LeaderSelect, p);
            return;
        case 11:
            g_9bda08 = 6;
            scene_change(scene_LeaderSelect, p);
            return;
        case 12:
            g_9bda08 = 7;
            scene_change(scene_LeaderSelect, p);
            return;
        case 13:
            g_9bda08 = 14;
            scene_change(scene_Id307_C, p);
            return;
        case 14:
            if (g_gameMode == 10) {
                scene_change(scene_GalleryReturnFromDemo, p);
                slots_resetGlobals();
                side_deactivateAll();
                return;
            }
            g_9bda08 = 15;
            scene_change(scene_Id307_D, p);
            return;
        case 15:
            if (g_gameMode == 10) {
                scene_change(scene_GalleryReturnFromDemo, p);
                slots_resetGlobals();
                side_deactivateAll();
                return;
            }
            if (g_gameMode == 0 || g_gameMode == 4) {
                scene_GalleryUnlockOpponentChara();
            }
            g_9bda08 = 16;
            scene_change(scene_Id307_E, p);
            return;
        case 16:
            side_checkScoreRankings();
            side_checkStreakRankings();
            if (g_9bda88 & 3) {
                scene_change(scene_NameEntry, p);
                side_deactivateAll();
                return;
            }
            scene_change(scene_GameOver, p);
            side_deactivateAll();
            side_setGameOverStates();
            return;
        }
    case 0x308:
        if (m == 0) {
            if (g_gameMode == 1 || g_gameMode == 3 || g_gameMode == 5) {
                side_activateBoth();
                scene_change(scene_CharaSelect, p);
                return;
            }
            b = sides_getB06Mask();
            x = 1;
            if (b & 1) {
                x = 0;
            }
            if (g_9bda18 == -1 || g_sides[x].h14 < g_9bda18) {
                if (g_9bd9f8 == 3) {
                    switch (side_pickRouteEvent(x)) {
                    case 0:
                        scene_change(scene_LeaderSelect, p);
                        return;
                    case 1:
                        g_9bda08 = 1;
                        break;
                    case 2:
                        g_9bda08 = 2;
                        break;
                    case 3:
                        g_9bda08 = 3;
                        break;
                    case 4:
                        g_9bda08 = 4;
                        break;
                    case 5:
                        g_9bda08 = 5;
                        break;
                    default:
                        scene_change(scene_LeaderSelect, p);
                        return;
                    }
                    scene_change(FUN_00193980, p);
                    return;
                } else if (g_9bd9f8 == 4) {
                    switch (g_9bda08) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                        g_9bda08 = 10;
                        scene_change(scene_Id307_G, p);
                        return;
                    case 6: case 7: case 8: case 9: case 10: case 11:
                    case 12: case 13: case 14: case 15: case 16:
                    default:
                        g_9bda08 = 8;
                        scene_change(scene_LeaderSelect, p);
                        return;
                    }
                } else if (g_9bd9f8 == 6) {
                    switch (g_9bda08) {
                    case 0:
                    case 8:
                        g_9bda08 = 11;
                        scene_change(scene_Id307_F, p);
                        return;
                    case 1: case 2: case 3: case 4: case 5: case 6: case 7:
                    case 9: case 10: case 11: case 12: case 13: case 14:
                    case 15: case 16:
                    default:
                        g_9bda08 = 6;
                        scene_change(scene_LeaderSelect, p);
                        return;
                    }
                } else if (g_9bd9f8 == 7) {
                    switch (g_9bda08) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                        g_9bda08 = 7;
                        scene_change(scene_LeaderSelect, p);
                        return;
                    case 6:
                        g_9bda08 = 12;
                        scene_change(scene_Id307_B, p);
                        return;
                    case 7: case 8: case 9: case 10: case 11:
                    case 12: case 13: case 14: case 15: case 16:
                    default:
                        g_9bda08 = 7;
                        scene_change(scene_LeaderSelect, p);
                        return;
                    }
                } else {
                    scene_change(scene_LeaderSelect, p);
                    return;
                }
            }
            side_checkScoreRankings();
            side_checkStreakRankings();
            if (g_9bda88 & 3) {
                scene_change(scene_NameEntry, p);
                side_deactivateAll();
                return;
            }
            scene_change(scene_GameOver, p);
            side_deactivateAll();
            side_setGameOverStates();
            return;
        }
        switch (side_getBattleWinnerType()) {
        case 0:
            if (g_9bd9f8 == 3) {
                switch (side_pickRouteEvent(i)) {
                case 0:
                    scene_change(scene_LeaderSelect, p);
                    return;
                case 1:
                    g_9bda08 = 1;
                    break;
                case 2:
                    g_9bda08 = 2;
                    break;
                case 3:
                    g_9bda08 = 3;
                    break;
                case 4:
                    g_9bda08 = 4;
                    break;
                case 5:
                    g_9bda08 = 5;
                    break;
                default:
                    scene_change(scene_LeaderSelect, p);
                    return;
                }
                scene_change(FUN_00193980, p);
                return;
            } else if (g_9bd9f8 == 4) {
                switch (g_9bda08) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    g_9bda08 = 10;
                    scene_change(scene_Id307_G, p);
                    return;
                case 6: case 7: case 8: case 9: case 10: case 11:
                case 12: case 13: case 14: case 15: case 16:
                default:
                    g_9bda08 = 8;
                    scene_change(scene_LeaderSelect, p);
                    return;
                }
            } else if (g_9bd9f8 == 6) {
                switch (g_9bda08) {
                case 0:
                case 8:
                    g_9bda08 = 11;
                    scene_change(scene_Id307_F, p);
                    return;
                case 1: case 2: case 3: case 4: case 5: case 6: case 7:
                case 9: case 10: case 11: case 12: case 13: case 14:
                case 15: case 16:
                default:
                    g_9bda08 = 6;
                    scene_change(scene_LeaderSelect, p);
                    return;
                }
            } else if (g_9bd9f8 == 7) {
                switch (g_9bda08) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    g_9bda08 = 7;
                    scene_change(scene_LeaderSelect, p);
                    return;
                case 6:
                    g_9bda08 = 12;
                    scene_change(scene_Id307_B, p);
                    return;
                case 7: case 8: case 9: case 10: case 11:
                case 12: case 13: case 14: case 15: case 16:
                default:
                    g_9bda08 = 7;
                    scene_change(scene_LeaderSelect, p);
                    return;
                }
            } else {
                scene_change(scene_LeaderSelect, p);
                return;
            }
        case 1:
        case 2:
            side_checkScoreRankings();
            side_checkStreakRankings();
            if (g_9bda88 & 3) {
                if (g_gameMode == 6) {
                    g_9bec44++;
                    unlock_queueByGameCount();
                }
                scene_change(scene_NameEntry, p);
                side_deactivateAll();
                return;
            }
            if (g_settings.flags & 4) {
                scene_change(scene_Continue, p);
                side_deactivateAll();
                side_setContinueStates();
                return;
            }
            scene_change(scene_GameOver, p);
            side_deactivateAll();
            side_setGameOverStates();
            return;
        }
    case 0x309:
        scene_change(scene_CharaSelect, p);
        break;
    case 0x30a:
        bits = 0;
        for (j = 0; j < 4; j++) {
            if (!(g_9bdb10 & (1 << j))) {
                bits |= (unsigned char)(1 << j);
            }
        }
        if ((bits & 3) && (unsigned)(g_9bda08 - 1) < 5) {
            scene_change(scene_LeaderSelect, p);
            return;
        }
        scene_change(scene_CharaSelect, p);
        break;
    case 0x30b:
        scene_change(scene_LeaderSelect, p);
        break;
    case 0x30c:
        g_9bda88 = 0;
        if ((g_settings.flags & 4) && g_9bda08 < 12) {
            if ((g_9bdb00 & 3) == 3) {
                scene_change(scene_GameOver, p);
                side_deactivateAll();
                side_setGameOverStates();
                return;
            }
            if (g_9bda18 != -1) {
                if (!(g_sides[0].h14 < g_9bda18)) {
                    scene_change(scene_GameOver, p);
                    side_deactivateAll();
                    side_setGameOverStates();
                    return;
                }
                if (!(g_sides[1].h14 < g_9bda18)) {
                    scene_change(scene_GameOver, p);
                    side_deactivateAll();
                    side_setGameOverStates();
                    return;
                }
            }
            scene_change(scene_Continue, p);
            side_deactivateAll();
            side_setContinueStates();
            return;
        }
        scene_change(scene_GameOver, p);
        side_deactivateAll();
        side_setGameOverStates();
        break;
    case 0x30d:
        scene_change(scene_LeaderSelect, p);
        break;
    case 0x30e:
        scene_change(scene_CharaSelect, p);
        break;
    case 0x30f:
        if (m == 0) {
            if (g_prevSceneId != 0x308) {
                scene_change(scene_GameOver, p);
                side_deactivateAll();
                side_setGameOverStates();
                return;
            }
            b = sides_getB06Mask();
            y = 1;
            t = 0;
            if (b & 1) {
                t = y;
                y = 0;
            }
            if (g_9bda18 == -1 || g_sides[y].h14 < g_9bda18) {
                side_keepWinnerStub(y);
                side_dropOut(t);
                scene_change(scene_LeaderSelect, p);
                return;
            }
            side_checkScoreRankings();
            side_checkStreakRankings();
            if (g_9bda88 & 3) {
                scene_change(scene_NameEntry, p);
                side_deactivateAll();
                return;
            }
            scene_change(scene_GameOver, p);
            side_deactivateAll();
            side_setGameOverStates();
            return;
        }
        switch (side_getBattleWinnerType()) {
        case 0:
            if (g_9bd9f8 == 4) {
                switch (g_9bda08) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    g_9bda08 = 10;
                    scene_change(scene_Id307_G, p);
                    return;
                case 6: case 7: case 8: case 9: case 10: case 11:
                case 12: case 13: case 14: case 15: case 16:
                default:
                    g_9bda08 = 8;
                    scene_change(scene_LeaderSelect, p);
                    return;
                }
            } else if (g_9bd9f8 == 6) {
                switch (g_9bda08) {
                case 0:
                case 8:
                    g_9bda08 = 11;
                    scene_change(scene_Id307_F, p);
                    return;
                case 1: case 2: case 3: case 4: case 5: case 6: case 7:
                case 9: case 10: case 11: case 12: case 13: case 14:
                case 15: case 16:
                default:
                    g_9bda08 = 6;
                    scene_change(scene_LeaderSelect, p);
                    return;
                }
            } else if (g_9bd9f8 == 7) {
                switch (g_9bda08) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    g_9bda08 = 7;
                    scene_change(scene_LeaderSelect, p);
                    return;
                case 6:
                    g_9bda08 = 12;
                    scene_change(scene_Id307_B, p);
                    return;
                case 7: case 8: case 9: case 10: case 11:
                case 12: case 13: case 14: case 15: case 16:
                default:
                    g_9bda08 = 7;
                    scene_change(scene_LeaderSelect, p);
                    return;
                }
            } else {
                scene_change(scene_LeaderSelect, p);
                return;
            }
        case 1:
        case 2:
            side_checkScoreRankings();
            side_checkStreakRankings();
            if (g_9bda88 & 3) {
                scene_change(scene_NameEntry, p);
                side_deactivateAll();
                return;
            }
            if (g_settings.flags & 4) {
                scene_change(scene_Continue, p);
                side_deactivateAll();
                side_setContinueStates();
                return;
            }
            scene_change(scene_GameOver, p);
            side_deactivateAll();
            side_setGameOverStates();
            return;
        }
    default:
        scene_change(scene_GameOver, p);
        side_deactivateAll();
        side_setGameOverStates();
        break;
    }
}
