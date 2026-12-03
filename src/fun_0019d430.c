#include "symbols.h"
#include "challenge.h"

extern void scene_gotoNext(int a);
extern void side_keepWinnerStub(unsigned short a);
extern void side_dropOut(unsigned short a);
extern void net_rematchAfterBattle();
extern void net_resultPrepare();
extern unsigned char side_getBattleWinnerType(void);
extern void scene_CharaSelect(int p);
extern signed char g_9bda08;

/* scene_dispatchAfterBattle 0x19D430, 784 bytes */
/* desc: scene state that switches on the battle outcome code and moves to the matching next scene (win quote, continue, game over,
 * name entry and so on) */
void scene_dispatchAfterBattle(int p)
{
    unsigned short r;
    unsigned short s;
    unsigned short x;
    unsigned char m;

    side_hideEntryPrompts();
    sides_getCpuMask();
    if (g_sceneId == 0x102) {
        scene_gotoNext(p);
        side_deactivateAll();
        return;
    }
    r = scene_getBattleOutcome();
    if (g_gameMode == 13 || g_gameMode == 14) {
        switch (r) {
        case 1:
        case 2:
            if (g_gameMode == 14) {
                if (side_getBattleWinnerType() != 0) {
                    net_rematchAfterBattle();
                    return;
                }
            } else {
                scene_change(net_resultPrepare, p);
                return;
            }
            break;
        case 4:
            if (g_gameMode == 14) {
                scene_change(net_rematchAfterBattle, p);
                return;
            }
            scene_change(net_resultPrepare, p);
            return;
        }
    }
    switch (r) {
    case 0:
        scene_change(scene_GamePlay, p);
        break;
    case 1:
        if (g_gameMode == 7 && g_challenge.b00 == 8) {
            scene_change(scene_LeaderSelect, p);
        } else {
            scene_change(scene_WinQuote_A, p);
        }
        break;
    case 2:
        m = sides_getB06Mask();
        x = 1;
        s = 0;
        if (m & 1) {
            s = x;
            x = 0;
        }
        side_keepWinnerStub(x);
        side_dropOut(s);
        scene_change(scene_WinQuote_B, p);
        break;
    case 3:
        scene_change(scene_Continue, p);
        side_deactivateAll();
        side_setContinueStates();
        break;
    case 4:
        scene_change(scene_GameOver, p);
        side_deactivateAll();
        side_setGameOverStates();
        break;
    case 5:
        scene_change(scene_WinQuote_A, p);
        break;
    case 6:
        scene_change(scene_Id307_A, p);
        g_9bda08 = 13;
        break;
    case 7:
        scene_change(scene_NameEntry, p);
        side_deactivateAll();
        break;
    case 8:
        scene_change(scene_CharaSelect, p);
        break;
    case 9:
        scene_change(scene_LeaderSelect, p);
        break;
    default:
        scene_change(scene_WinQuote_A, p);
        break;
    }
}
