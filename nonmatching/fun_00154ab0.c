/* NON-MATCHING best attempt: best 91.7% (saved attempt unchanged): parked retry 2026-11-26, 3 attempts: (1) optsweep hint push/opt_returnloopdepthinstatementvalue on/pop on the saved attempt = 86.6% objdiff (worse, though fewer words differ); (2) same but dropping opt_common_subs off = 84.1%: g_sceneId/g_gameMode now load once and the andi 0xffff before switch indices are gone (matches target), but CW CSEs andi(i,0xff) into an extra saved reg s0 at the loop top (frame 0x50 vs 0x40, s-regs shifted) and calls take s0; target passes s1 (i) directly to calls and redoes andi a0,s1,0xff only before each sllv; (3) + opt_propagation off = 84.0%, no change. Next: keep common_subs ON and find a source shape that stops the andi(i) CSE for the 1<<i bit tests only (e.g. a separate u8/int copy or macro for the shift operand, different i type), case 0x200 store order still differs */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define scene_AttractRankingExit FUN_00130130_shared_h
#define scene_OrderSelectExit FUN_001395b0_shared_h
#define scene_ContinueExit FUN_00170ae0_shared_h
#define FUN_0017b3d0 FUN_0017b3d0_shared_h
#define FUN_0017baa0 FUN_0017baa0_shared_h
#define scene_AttractTitleExit FUN_0017bca0_shared_h
#define FUN_00193980 FUN_00193980_shared_h
#define scene_GamePlayNextRoundLoop FUN_00310dd0_shared_h
#define FUN_00329310 FUN_00329310_shared_h
#define FUN_00329560 FUN_00329560_shared_h
#define scene_TitleToDemoExit FUN_003297d0_shared_h
#define scene_CntDemoB scene_CntDemoB_shared_h
#define scene_Id200 scene_Id200_shared_h
#define scene_MainMenu_C scene_MainMenu_C_shared_h
#define side_flushPending side_flushPending_shared_h
#include "symbols.h"
#undef scene_AttractRankingExit
#undef scene_OrderSelectExit
#undef scene_ContinueExit
#undef FUN_0017b3d0
#undef FUN_0017baa0
#undef scene_AttractTitleExit
#undef FUN_00193980
#undef scene_GamePlayNextRoundLoop
#undef FUN_00329310
#undef FUN_00329560
#undef scene_TitleToDemoExit
#undef scene_CntDemoB
#undef scene_Id200
#undef scene_MainMenu_C
#undef side_flushPending
extern int side_flushPending();   /* called undeclared in this attempt */

extern unsigned char g_9bdaf8;
extern int g_9bda48;
extern signed char g_9bda08;
extern unsigned char g_9e9730;
void scene_ReturnToTitleExit(int);
void FUN_0017baa0(int);
void scene_OrderSelectExit(int);
void scene_GamePlayNextRoundLoop(int);
void scene_AttractRankingExit(int);
void FUN_00329560(int);
void FUN_00329310(int);
void FUN_0017b3d0(int);
void scene_WinQuoteExit(int);
void scene_ContinueExit(int);
void scene_AttractTitleExit(int);
void scene_TitleToDemoExit(int);
void FUN_00193980(int);
void scene_TitleMenu(int);
void scene_Id200(int);
void scene_MainMenu_C(int);
void scene_CntDemoB(int);

/* FUN_00154ab0 0x154AB0, 3280 bytes */
#pragma opt_loop_invariants off
#pragma opt_common_subs off
void FUN_00154ab0(void)
{
    unsigned char i = 0;
    unsigned char last = 0;
    int r;
    int bit;
    unsigned short sid;
    unsigned short hi;
    unsigned char mode;

    for (; i < g_9bdaa0; i++) {
        r = pad_checkPauseRequest(i);
        if (!r)
            continue;
        sid = g_sceneId;
        mode = g_gameMode;
        hi = sid & 0xff00;
        if (mode == 14) {
            if (hi != 0x300)
                return;
            if (sid != 0x303)
                return;
            if (g_9bd9d0 == 255)
                return;
            if (!(g_1d4d918 & 4))
                return;
            if (g_1d4d918 & 0x20180)
                break;
            pause_open();
            return;
        }
        switch (hi) {
        case 0:
            switch (sid) {
            case 0:
            case 1:
            case 3:
            case 5:
            case 6:
            case 7:
                break;
            case 2:
                if (last == 1)
                    continue;
                if (r & 1) {
                    scene_setNext(scene_TitleMenu);
                    last = 1;
                } else {
                    scene_setNext(scene_Id200);
                    last = 2;
                }
                if (g_9bd9d0 == 255)
                    continue;
                side_hideEntryPrompts();
                scene_setCurrent((int)scene_ReturnToTitleExit);
                break;
            case 4:
                if (last == 1)
                    continue;
                if (r & 1) {
                    scene_setNext(scene_TitleMenu);
                    last = 1;
                } else {
                    scene_setNext(scene_Id200);
                    last = 2;
                }
                if (g_9bd9d0 == 255)
                    continue;
                side_hideEntryPrompts();
                scene_setCurrent((int)FUN_0017baa0);
                break;
            case 8:
                if (last == 1)
                    continue;
                if (r & 1) {
                    scene_setNext(scene_TitleMenu);
                    last = 1;
                } else {
                    scene_setNext(scene_Id200);
                    last = 2;
                }
                if (g_9bd9d0 == 255)
                    continue;
                side_hideEntryPrompts();
                scene_setCurrent((int)scene_TitleToDemoExit);
                break;
            }
            break;
        case 0x100:
            switch (sid - 0x100) {
            case 1:
            case 5:
                break;
            case 0:
                if (last == 1)
                    continue;
                if (r & 1) {
                    scene_setNext(scene_TitleMenu);
                    last = 1;
                    if (g_9bd9d0 == 255)
                        continue;
                    side_hideEntryPrompts();
                    scene_setCurrent((int)scene_AttractTitleExit);
                } else {
                    scene_setNext(scene_Id200);
                    scene_setNext(scene_MainMenu_C);
                    last = 2;
                    if (g_9bd9d0 == 255)
                        continue;
                    side_hideEntryPrompts();
                    scene_setCurrent((int)scene_AttractTitleExit);
                }
                break;
            case 4:
                if (last == 1)
                    continue;
                if (r & 1) {
                    scene_setNext(scene_TitleMenu);
                    last = 1;
                    if (g_9bd9d0 == 255)
                        continue;
                    g_9bda48 = 0;
                    side_hideEntryPrompts();
                    scene_setCurrent((int)scene_OrderSelectExit);
                } else {
                    scene_setNext(scene_Id200);
                    last = 2;
                    if (g_9bd9d0 == 255)
                        continue;
                    g_9bda48 = 0;
                    side_hideEntryPrompts();
                    scene_setCurrent((int)scene_OrderSelectExit);
                }
                break;
            case 2:
                if (last == 1)
                    continue;
                if (r & 1) {
                    scene_setNext(scene_TitleMenu);
                    last = 1;
                    if (g_9bd9d0 == 255)
                        continue;
                    g_9bda48 = 0;
                    side_hideEntryPrompts();
                    scene_setCurrent((int)scene_GamePlayNextRoundLoop);
                } else {
                    scene_setNext(scene_Id200);
                    last = 2;
                    if (g_9bd9d0 == 255)
                        continue;
                    g_9bda48 = 0;
                    side_hideEntryPrompts();
                    scene_setCurrent((int)scene_GamePlayNextRoundLoop);
                }
                break;
            case 3:
                if (last == 1)
                    continue;
                if (r & 1) {
                    scene_setNext(scene_TitleMenu);
                    last = 1;
                    if (g_9bd9d0 == 255)
                        continue;
                    side_hideEntryPrompts();
                    scene_setCurrent((int)scene_AttractRankingExit);
                } else {
                    scene_setNext(scene_Id200);
                    last = 2;
                    if (g_9bd9d0 == 255)
                        continue;
                    side_hideEntryPrompts();
                    scene_setCurrent((int)scene_AttractRankingExit);
                }
                break;
            case 6:
                if (last == 1)
                    continue;
                if (r & 1) {
                    scene_setNext(scene_TitleMenu);
                    last = 1;
                } else {
                    scene_setNext(scene_Id200);
                    last = 2;
                }
                break;
            }
            break;
        case 0x200:
            if (sid == 0x202)
                continue;
            if (sid != 0x201)
                continue;
            g_9bdae0 |= 2;
            scene_setNext(scene_MainMenu_C);
            if (g_9bd9d0 == 255)
                continue;
            scene_setCurrent((int)scene_TitleMenuExit);
            break;
        case 0x300:
            if (mode == 6 && !(g_9bdb10 & (1 << i)))
                continue;
            if (mode == 7 && !(g_9bdb10 & (1 << i)))
                continue;
            if (mode == 8) {
                if (!(g_9bdb10 & (1 << i)))
                    continue;
                if (g_9e95c0 == 9 && g_9e9730 != i)
                    continue;
            }
            if (mode == 13 && !(g_9bdb10 & (1 << i)))
                continue;
            if (mode == 14 && !(g_9bdb10 & (1 << i)))
                continue;
            switch (sid - 0x300) {
            case 5:
            case 6:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
                break;
            case 2:
                if (r != 5)
                    continue;
                bit = 1 << i;
                if (g_9bdb10 & bit)
                    continue;
                FUN_00155780(i);
                side_incContinueCount(i);
                g_9bdaf8 = 0;
                g_9bdaf8 |= bit;
                scene_setNext(FUN_00193980);
                if (g_9bd9d0 == 255)
                    continue;
                g_9bda48 = 0;
                side_hideEntryPrompts();
                scene_setCurrent((int)scene_OrderSelectExit);
                break;
            case 3:
                if (r != 5)
                    continue;
                bit = 1 << i;
                if (!(g_9bdb10 & bit)) {
                    gfx_setFadeColors(0xff0000, 0xff0000, 0xff0000);
                    FUN_00155780(i);
                    side_incContinueCount(i);
                    g_9bdaf8 = 0;
                    g_9bdaf8 |= bit;
                    scene_setNext(FUN_00193980);
                    if (g_9bd9d0 == 255)
                        continue;
                    g_9bda48 = 0;
                    side_hideEntryPrompts();
                    scene_setCurrent((int)scene_GamePlayNextRoundLoop);
                } else {
                    if (g_9bd9d0 == 255)
                        continue;
                    if (!(g_1d4d918 & 4))
                        continue;
                    if (g_1d4d918 & 0x20180)
                        continue;
                    pause_open();
                }
                break;
            case 7:
                if (r != 5)
                    continue;
                switch (g_9bda08) {
                case 0:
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
                case 10:
                    bit = 1 << i;
                    if (g_9bdb10 & bit)
                        continue;
                    FUN_00155780(i);
                    side_incContinueCount(i);
                    g_9bdaf8 = 0;
                    g_9bda08 = 8;
                    g_9bdaf8 |= bit;
                    scene_setNext(FUN_00193980);
                    if (g_9bd9d0 == 255)
                        continue;
                    side_hideEntryPrompts();
                    scene_setCurrent((int)FUN_00329560);
                    break;
                case 11:
                    bit = 1 << i;
                    if (g_9bdb10 & bit)
                        continue;
                    FUN_00155780(i);
                    side_incContinueCount(i);
                    g_9bdaf8 = 0;
                    g_9bda08 = 6;
                    g_9bdaf8 |= bit;
                    scene_setNext(FUN_00193980);
                    if (g_9bd9d0 == 255)
                        continue;
                    side_hideEntryPrompts();
                    scene_setCurrent((int)FUN_00329310);
                    break;
                case 12:
                    bit = 1 << i;
                    if (g_9bdb10 & bit)
                        continue;
                    FUN_00155780(i);
                    side_incContinueCount(i);
                    g_9bdaf8 = 0;
                    g_9bda08 = 7;
                    g_9bdaf8 |= bit;
                    scene_setNext(FUN_00193980);
                    if (g_9bd9d0 == 255)
                        continue;
                    side_hideEntryPrompts();
                    scene_setCurrent((int)FUN_0017b3d0);
                    break;
                }
                break;
            case 8:
                if (r != 5)
                    continue;
                bit = 1 << i;
                if (g_9bdb10 & bit)
                    continue;
                FUN_00155780(i);
                side_incContinueCount(i);
                g_9bda48 = 0;
                g_9bdaf8 = 0;
                g_9bdaf8 |= bit;
                scene_setNext(FUN_00193980);
                if (g_9bd9d0 == 255)
                    continue;
                side_hideEntryPrompts();
                scene_setCurrent((int)scene_WinQuoteExit);
                break;
            case 0:
            case 9:
                if (r != 5)
                    continue;
                if (g_9bdb10 & (1 << i))
                    continue;
                FUN_00155780(i);
                side_incContinueCount(i);
                side_flushPending();
                break;
            case 1:
                if (r != 5)
                    continue;
                if (g_9bdb10 & (1 << i))
                    continue;
                FUN_00155780(i);
                side_incContinueCount(i);
                side_flushPending();
                menu_resetSelectTimers();
                break;
            case 4:
                if (r != 5)
                    continue;
                if (g_9bdb10 & (1 << i))
                    continue;
                FUN_00155780(i);
                side_incContinueCount(i);
                side_setOtherEntryPrompt(i);
                scene_setNext(scene_CntDemoB);
                if (g_9bd9d0 == 255)
                    continue;
                side_hideEntryPrompts();
                scene_setCurrent((int)scene_ContinueExit);
                break;
            }
            break;
        case 0xff00:
            continue;
        }
    }
    FUN_001a0900();
    side_saveEntryStates();
}
