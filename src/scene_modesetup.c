#include "symbols.h"

extern unsigned char g_9bda98;
extern unsigned char g_9bdaa0;
extern unsigned char g_92f338;
extern unsigned char g_9bda08;
extern unsigned char g_9bd9f8;
extern int           g_9bda10;
extern void side_setReady(void);
extern void menu_buildCharaUnlockMask(int);
extern void gfx_setFadeColors(int, int, int);
extern int  net_getMatchRule(void);

void scene_ModeSetup(int p)
{
    side_flushPending();
    side_setReady();
    g_9bda98 = 0;
    g_9bdaa0 = 2;
    g_92f338 = 0;
    g_9bda08 = 0;
    g_9bd9f8 = 0;
    g_9bda10 = 0;
    g_settings.flags |= SETF_2;
    switch (g_gameMode) {
    case GM_ARCADE:
    case GM_ARCADE_VS:
        g_settings.playStyle = 0;
        g_settings.arcadeMode = g_gameOpts.arcadeMode;
        g_settings.opt3 = g_gameOpts.o3;
        break;
    case GM_PRACTICE:
        g_settings.playStyle = 0;
        g_settings.arcadeMode = g_gameOpts.arcadeMode;
        g_settings.opt3 = g_gameOpts.o3;
        break;
    case GM_SINGLE_PLAY:
    case GM_SINGLE_PLAY_VS:
        g_settings.playStyle = 1;
        g_settings.arcadeMode = g_gameOpts.arcadeMode;
        g_settings.opt4 = g_gameOpts.o4;
        g_settings.opt3 = g_gameOpts.o3;
        break;
    case GM_TEAM_PLAY:
    case GM_TEAM_PLAY_VS:
        g_settings.playStyle = 2;
        g_settings.arcadeMode = g_gameOpts.arcadeMode;
        g_settings.opt3 = g_gameOpts.o3;
        break;
    case GM_ENDLESS:
    case GM_NETWORK_14:
        g_settings.flags &= ~SETF_2;
        g_settings.playStyle = 3;
        g_settings.arcadeMode = g_gameOpts.arcadeMode;
        g_settings.opt3 = 0;
        break;
    case GM_NETWORK_13:
        switch (net_getMatchRule()) {
        case 0:
        case 1:
            g_settings.playStyle = 0;
            g_settings.arcadeMode = 1;
            g_settings.opt3 = 1;
            break;
        case 2:
            g_settings.playStyle = 0;
            g_settings.arcadeMode = 0;
            g_settings.opt3 = 1;
            break;
        case 3:
            g_settings.playStyle = 2;
            g_settings.arcadeMode = 0;
            g_settings.opt3 = 1;
            break;
        case 4:
            g_settings.playStyle = 1;
            g_settings.arcadeMode = 0;
            g_settings.opt4 = 1;
            g_settings.opt3 = 1;
            break;
        }
        break;
    }
    stage_buildRandomOrder();
    menu_buildRandomTeams(0);
    menu_buildCharaUnlockMask(1);
    gfx_setFadeColors(0, 0, 0);
    setSceneId(0x300);
    scene_change(scene_ModeSetupLoop, p);
}
