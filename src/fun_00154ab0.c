/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define scene_setCurrent scene_setCurrent_shared_h
#define pad_checkPauseRequest pad_checkPauseRequest_shared_h
#define side_join side_join_shared_h
#include "symbols.h"
#undef scene_setCurrent
#undef pad_checkPauseRequest
#undef side_join

/* scene_setCurrent takes the scene function here: the original passes function addresses (an int cast changes the code) */
extern int scene_setCurrent(void *fn);
extern int pad_checkPauseRequest(unsigned char port);
extern void side_join(unsigned char side);
extern int g_9bda48;
extern signed char g_9bda08;
extern unsigned char g_9bdaf8;
extern unsigned char g_9e9730;

void scene_WinQuoteExit(void);
void scene_ReturnToTitleExit(void);
void scene_TitleMenu(int p);

/* scene_dispatch 0x154AB0, 3280 bytes */
/* desc: Per-frame scene dispatch on the pads: pause requests during a fight, and a newly joined player (start on an idle pad)
 * interrupting the attract, title, select, continue and result scenes with the right exit and next scene. */
void scene_dispatch(void)
{
    unsigned char i;
    unsigned char m = 0;
    int r;
    unsigned short hi;
    for (i = 0; i < g_9bdaa0; i++) {
        r = pad_checkPauseRequest(i);
        if (r == 0) {
            continue;
        }
        hi = g_sceneId & 0xFF00;
        if (g_gameMode == 14) {
            if (hi != 0x300) {
                return;
            }
            if (g_sceneId != 0x303) {
                return;
            }
            if (g_9bd9d0 == 0xFF) {
                return;
            }
            if (!(g_1d4d918 & 4)) {
                return;
            }
            if (g_1d4d918 & 0x20180) {
                break;
            }
            pause_open();
            return;
        }
        switch (hi) {
        case 0:
            switch (g_sceneId) {
            case 0:
            case 1:
                break;
            case 2:
                if (m != 1) {
                    if (r & 1) {
                        scene_setNext(scene_TitleMenu);
                        m = 1;
                    } else {
                        scene_setNext(scene_Id200);
                        m = 2;
                    }
                    if (g_9bd9d0 != 0xFF) {
                        side_hideEntryPrompts();
                        scene_setCurrent(scene_ReturnToTitleExit);
                    }
                }
                break;
            case 4:
                if (m != 1) {
                    if (r & 1) {
                        scene_setNext(scene_TitleMenu);
                        m = 1;
                    } else {
                        scene_setNext(scene_Id200);
                        m = 2;
                    }
                    if (g_9bd9d0 != 0xFF) {
                        side_hideEntryPrompts();
                        scene_setCurrent(scene_Id04Exit);
                    }
                }
                break;
            case 3:
            case 5:
            case 6:
            case 7:
                break;
            case 8:
                if (m != 1) {
                    if (r & 1) {
                        scene_setNext(scene_TitleMenu);
                        m = 1;
                    } else {
                        scene_setNext(scene_Id200);
                        m = 2;
                    }
                    if (g_9bd9d0 != 0xFF) {
                        side_hideEntryPrompts();
                        scene_setCurrent(scene_TitleToDemoExit);
                    }
                }
                break;
            }
            break;
        case 0x100:
            switch (g_sceneId) {
            case 0x100:
                if (m != 1) {
                    if (r & 1) {
                        scene_setNext(scene_TitleMenu);
                        m = 1;
                        if (g_9bd9d0 != 0xFF) {
                            side_hideEntryPrompts();
                            scene_setCurrent(scene_AttractTitleExit);
                        }
                    } else {
                        scene_setNext(scene_Id200);
                        scene_setNext((SceneFn)scene_MainMenu_C);
                        m = 2;
                        if (g_9bd9d0 != 0xFF) {
                            side_hideEntryPrompts();
                            scene_setCurrent(scene_AttractTitleExit);
                        }
                    }
                }
                break;
            case 0x104:
                if (m != 1) {
                    if (r & 1) {
                        scene_setNext(scene_TitleMenu);
                        m = 1;
                        if (g_9bd9d0 != 0xFF) {
                            g_9bda48 = 0;
                            side_hideEntryPrompts();
                            scene_setCurrent(scene_OrderSelectExit);
                        }
                    } else {
                        scene_setNext(scene_Id200);
                        m = 2;
                        if (g_9bd9d0 != 0xFF) {
                            g_9bda48 = 0;
                            side_hideEntryPrompts();
                            scene_setCurrent(scene_OrderSelectExit);
                        }
                    }
                }
                break;
            case 0x102:
                if (m != 1) {
                    if (r & 1) {
                        scene_setNext(scene_TitleMenu);
                        m = 1;
                        if (g_9bd9d0 != 0xFF) {
                            g_9bda48 = 0;
                            side_hideEntryPrompts();
                            scene_setCurrent(scene_GamePlayNextRoundLoop);
                        }
                    } else {
                        scene_setNext(scene_Id200);
                        m = 2;
                        if (g_9bd9d0 != 0xFF) {
                            g_9bda48 = 0;
                            side_hideEntryPrompts();
                            scene_setCurrent(scene_GamePlayNextRoundLoop);
                        }
                    }
                }
                break;
            case 0x103:
                if (m != 1) {
                    if (r & 1) {
                        scene_setNext(scene_TitleMenu);
                        m = 1;
                        if (g_9bd9d0 != 0xFF) {
                            side_hideEntryPrompts();
                            scene_setCurrent(scene_AttractRankingExit);
                        }
                    } else {
                        scene_setNext(scene_Id200);
                        m = 2;
                        if (g_9bd9d0 != 0xFF) {
                            side_hideEntryPrompts();
                            scene_setCurrent(scene_AttractRankingExit);
                        }
                    }
                }
                break;
            case 0x101:
            case 0x105:
                break;
            case 0x106:
                if (m != 1) {
                    if (r & 1) {
                        scene_setNext(scene_TitleMenu);
                        m = 1;
                    } else {
                        scene_setNext(scene_Id200);
                        m = 2;
                    }
                }
                break;
            }
            break;
        case 0x200:
            switch (g_sceneId) {
            case 0x201:
                g_9bdae0 |= 2;
                scene_setNext((SceneFn)scene_MainMenu_C);
                if (g_9bd9d0 != 0xFF) {
                    scene_setCurrent(scene_TitleMenuExit);
                }
                break;
            case 0x202:
                break;
            }
            break;
        case 0x300:
            if (g_gameMode == 6) {
                if (!(g_9bdb10 & (1 << i))) {
                    break;
                }
            }
            if (g_gameMode == 7) {
                if (!(g_9bdb10 & (1 << i))) {
                    break;
                }
            }
            if (g_gameMode == 8) {
                if (!(g_9bdb10 & (1 << i))) {
                    break;
                }
                if ((g_9e95c0 == 9) && (g_9e9730 != i)) {
                    break;
                }
            }
            if (g_gameMode == 13) {
                if (!(g_9bdb10 & (1 << i))) {
                    break;
                }
            }
            if (g_gameMode == 14) {
                if (!(g_9bdb10 & (1 << i))) {
                    break;
                }
            }
            switch (g_sceneId & 0xFFFF) {
            case 0x302:
                if (r == 5) {
                    if (!(g_9bdb10 & (1 << i))) {
                        side_join(i);
                        side_incContinueCount(i);
                        g_9bdaf8 = 0;
                        g_9bdaf8 |= 1 << i;
                        scene_setNext(FUN_00193980);
                        if (g_9bd9d0 != 0xFF) {
                            g_9bda48 = 0;
                            side_hideEntryPrompts();
                            scene_setCurrent(scene_OrderSelectExit);
                        }
                    }
                }
                break;
            case 0x303:
                if (r == 5) {
                    if (!(g_9bdb10 & (1 << i))) {
                        gfx_setFadeColors(0xFF0000, 0xFF0000, 0xFF0000);
                        side_join(i);
                        side_incContinueCount(i);
                        g_9bdaf8 = 0;
                        g_9bdaf8 |= 1 << i;
                        scene_setNext(FUN_00193980);
                        if (g_9bd9d0 != 0xFF) {
                            g_9bda48 = 0;
                            side_hideEntryPrompts();
                            scene_setCurrent(scene_GamePlayNextRoundLoop);
                        }
                    } else if (((g_9bd9d0 != 0xFF) && (g_1d4d918 & 4)) && (!(g_1d4d918 & 0x20180))) {
                        pause_open();
                    }
                }
                break;
            case 0x307:
                if (r == 5) {
                    switch (g_9bda08) {
                    case 0:
                        break;
                    case 10:
                        if (!(g_9bdb10 & (1 << i))) {
                            side_join(i);
                            side_incContinueCount(i);
                            g_9bdaf8 = 0;
                            g_9bdaf8 |= 1 << i;
                            g_9bda08 = 8;
                            scene_setNext(FUN_00193980);
                            if (g_9bd9d0 != 0xFF) {
                                side_hideEntryPrompts();
                                scene_setCurrent(FUN_00329560);
                            }
                        }
                        break;
                    case 11:
                        if (!(g_9bdb10 & (1 << i))) {
                            side_join(i);
                            side_incContinueCount(i);
                            g_9bdaf8 = 0;
                            g_9bdaf8 |= 1 << i;
                            g_9bda08 = 6;
                            scene_setNext(FUN_00193980);
                            if (g_9bd9d0 != 0xFF) {
                                side_hideEntryPrompts();
                                scene_setCurrent(FUN_00329310);
                            }
                        }
                        break;
                    case 12:
                        if (!(g_9bdb10 & (1 << i))) {
                            side_join(i);
                            side_incContinueCount(i);
                            g_9bdaf8 = 0;
                            g_9bdaf8 |= 1 << i;
                            g_9bda08 = 7;
                            scene_setNext(FUN_00193980);
                            if (g_9bd9d0 != 0xFF) {
                                side_hideEntryPrompts();
                                scene_setCurrent(FUN_0017b3d0);
                            }
                        }
                        break;
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 8:
                    case 9:
                    case 13:
                    case 14:
                    case 15:
                    case 16:
                        break;
                    }
                }
                break;
            case 0x308:
                if (r == 5) {
                    if (!(g_9bdb10 & (1 << i))) {
                        side_join(i);
                        side_incContinueCount(i);
                        g_9bda48 = 0;
                        g_9bdaf8 = 0;
                        g_9bdaf8 |= 1 << i;
                        scene_setNext(FUN_00193980);
                        if (g_9bd9d0 != 0xFF) {
                            side_hideEntryPrompts();
                            scene_setCurrent(scene_WinQuoteExit);
                        }
                    }
                }
                break;
            case 0x300:
            case 0x309:
                if (r == 5) {
                    if (!(g_9bdb10 & (1 << i))) {
                        side_join(i);
                        side_incContinueCount(i);
                        side_flushPending();
                    }
                }
                break;
            case 0x301:
                if (r == 5) {
                    if (!(g_9bdb10 & (1 << i))) {
                        side_join(i);
                        side_incContinueCount(i);
                        side_flushPending();
                        menu_resetSelectTimers();
                    }
                }
                break;
            case 0x304:
                if (r == 5) {
                    if (!(g_9bdb10 & (1 << i))) {
                        side_join(i);
                        side_incContinueCount(i);
                        side_setOtherEntryPrompt(i);
                        scene_setNext(scene_CntDemoB);
                        if (g_9bd9d0 != 0xFF) {
                            side_hideEntryPrompts();
                            scene_setCurrent(scene_ContinueExit);
                        }
                    }
                }
                break;
            case 0x305:
            case 0x306:
            case 0x30A:
            case 0x30B:
            case 0x30C:
            case 0x30D:
            case 0x30E:
            case 0x30F:
                break;
            }
            break;
        case 0xFF00:
            break;
        }
    }
    side_entryPollDoneStub();
    side_saveEntryStates();
}
