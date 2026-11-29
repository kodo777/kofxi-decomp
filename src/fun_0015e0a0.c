#include "symbols.h"

extern unsigned char g_9b4130;
extern unsigned char g_9b4138;
extern short g_9b4140;
extern unsigned char g_9b4148;
extern int g_9b4150;
extern int g_9b4154;
extern int g_9b416c;
extern unsigned char g_9b4170;
extern unsigned char g_9b4171;
extern unsigned char g_9b4172;
extern unsigned char g_9b4173;
extern unsigned char g_9b4174;
extern signed char g_9bd9f8;
extern unsigned char g_9bdb10;
extern int director_isCtrlDone(int a, int b);
extern int side_getOpponentIndex(int);
extern unsigned short pad_getSlotInput(int a, int b);

/* scene_WinQuoteDirectorLoop 0x15E0A0, 1200 bytes */
/* desc: phase machine on g_9b4130 used with the win quote scenes; sets g_9b4138 when finished */
void scene_WinQuoteDirectorLoop(void)
{
    unsigned short r;

    switch (g_9b4130) {
    case 0:
        side_setReady();
        director_resetSlots();
        if (g_9b4170 == 3) {
            director_createCtrlTask(0, 1, 0);
        } else {
            director_createCtrlTask(6, 1, 0);
        }
        director_createCtrlTask(4, 1, 0);
        director_createCtrlTask(8, 1, 0);
        switch (g_9b4148) {
        case 0:
            if (g_9b4150 == 1) {
                director_createCtrlTask(1, 1, 0);
            } else {
                director_createCtrlTask(5, 1, 0);
            }
            break;
        case 1:
            director_createCtrlTask(2, 1, 0);
            g_9b4171 = 0;
            if (g_settings.b06 != 0)
            switch (g_settings.b06) {
            case 1:
                if (g_9b416c >= 10) {
                    director_createCtrlTask(3, 1, 0);
                    g_9b4171 = 1;
                }
                break;
            case 2:
                if (g_9b416c >= 20) {
                    director_createCtrlTask(3, 1, 0);
                    g_9b4171 = 1;
                }
                break;
            case 3:
                if (g_9b416c >= 30) {
                    director_createCtrlTask(3, 1, 0);
                    g_9b4171 = 1;
                }
                break;
            case 4:
                if (g_9b416c > 0) {
                    director_createCtrlTask(3, 1, 0);
                    g_9b4171 = 1;
                }
                break;
            }
            break;
        case 2:
            director_createCtrlTask(5, 1, 0);
            break;
        }
        switch (g_9b4170) {
        case 3:
            if (g_9b4174 >= 41) {
                director_createCtrlTask(89, 1, 0);
            } else {
                director_createCtrlTask(g_9b4174 + 89, 1, 0);
            }
        case 2:
            if (g_9b4173 >= 41) {
                director_createCtrlTask(49, 1, 0);
            } else {
                director_createCtrlTask(g_9b4173 + 49, 1, 0);
            }
        case 1:
            if (g_9b4172 >= 41) {
                director_createCtrlTask(9, 1, 0);
            } else {
                director_createCtrlTask(g_9b4172 + 9, 1, 0);
            }
            break;
        }
        g_9b4130 = 1;
        return;
    case 1:
        if (g_9b4150 == 1) {
            if (g_9bd9f8 != 7) {
                if (g_9b4171 == 0) {
                    side_clearReady(side_getOpponentIndex(g_9b4154));
                }
            } else {
                side_setReady();
            }
        }
        if (director_isCtrlDone(4, 0) != 0) {
            g_9b4130 = 10;
        }
        if (g_9b4140 < 0) {
            r = 0;
            if (g_9bdb10 & 1) {
                r = pad_getSlotInput(0, 2);
            } else if (g_9bdb10 & 2) {
                r = pad_getSlotInput(1, 2);
            } else if (g_9bdb10 & 4) {
                r = pad_getSlotInput(2, 2);
            } else if (g_9bdb10 & 8) {
                r = pad_getSlotInput(3, 2);
            }
            if (r & 0x1f00) {
                g_9b4130 = 10;
            }
        } else {
            g_9b4140 = g_9b4140 - 1;
        }
        break;
    case 10:
        snd_startFade0();
        director_createCtrlTask(7, 1, 0);
        g_9b4130 = g_9b4130 + 1;
    case 11:
        if (director_isCtrlDone(7, 0) != 0) {
            g_9b4130 = 32;
            return;
        }
        break;
    case 32:
        g_9b4138 = 1;
        return;
    }
}
