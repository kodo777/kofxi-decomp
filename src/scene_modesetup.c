#include "symbols.h"

extern unsigned char g_9bda98;
extern unsigned char g_9bdaa0;
extern unsigned char g_92f338;
extern unsigned char g_9bda08;
extern unsigned char g_9bd9f8;
extern int           g_9bda10;
extern unsigned char g_9cb270;
extern unsigned char g_9cb273;
extern unsigned char g_9cb274;

extern void side_flushPending(void);
extern void side_setReady(void);
extern void FUN_001507e0(void);
extern void FUN_00130980(int);
extern void FUN_00130840(int);
extern void gfx_setFadeColors(int, int, int);
extern int  FUN_00342e60(void);
extern void FUN_00130e30(int);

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
        g_settings.opt0 = g_9cb270;
        g_settings.opt3 = g_9cb273;
        break;
    case GM_PRACTICE:
        g_settings.playStyle = 0;
        g_settings.opt0 = g_9cb270;
        g_settings.opt3 = g_9cb273;
        break;
    case GM_SINGLE_PLAY:
    case GM_SINGLE_PLAY_VS:
        g_settings.playStyle = 1;
        g_settings.opt0 = g_9cb270;
        g_settings.opt4 = g_9cb274;
        g_settings.opt3 = g_9cb273;
        break;
    case GM_TEAM_PLAY:
    case GM_TEAM_PLAY_VS:
        g_settings.playStyle = 2;
        g_settings.opt0 = g_9cb270;
        g_settings.opt3 = g_9cb273;
        break;
    case GM_ENDLESS:
    case GM_NETWORK_14:
        g_settings.flags &= ~SETF_2;
        g_settings.playStyle = 3;
        g_settings.opt0 = g_9cb270;
        g_settings.opt3 = 0;
        break;
    case GM_NETWORK_13:
        switch (FUN_00342e60()) {
        case 0:
        case 1:
            g_settings.playStyle = 0;
            g_settings.opt0 = 1;
            g_settings.opt3 = 1;
            break;
        case 2:
            g_settings.playStyle = 0;
            g_settings.opt0 = 0;
            g_settings.opt3 = 1;
            break;
        case 3:
            g_settings.playStyle = 2;
            g_settings.opt0 = 0;
            g_settings.opt3 = 1;
            break;
        case 4:
            g_settings.playStyle = 1;
            g_settings.opt0 = 0;
            g_settings.opt4 = 1;
            g_settings.opt3 = 1;
            break;
        }
        break;
    }
    FUN_001507e0();
    FUN_00130980(0);
    FUN_00130840(1);
    gfx_setFadeColors(0, 0, 0);
    setSceneId(0x300);
    scene_change(FUN_00130e30, p);
}
