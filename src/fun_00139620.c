#include "symbols.h"
extern void scene_OrderSelectPickedCtrlTask(void);
extern void FUN_0013a500(void);
extern int director_isCtrlDone(int a, int b);
extern void gfx_setFadeColors();

extern char s_3dc650[];
extern char s_3dc688[];
extern volatile unsigned char g_4158b0;
extern int g_415898;
extern unsigned short g_415960;
extern short g_415968;
extern short g_41596a;
extern short g_415970;
extern short g_415972;
extern Task *g_415c00;
extern Task *g_415c04;
extern Task *g_415c14;
extern Task *g_415c08[2];
extern Task *g_415c10[2];
extern Task *g_415c18[2];

/* scene_OrderSelectDirectorTask 0x139620, 1840 bytes */
/* desc: task created with the name "OrderDirector"; state machine driving the order select screen */
void scene_OrderSelectDirectorTask(void)
{
    int i;
    int n;
    Task *t;
    char *d;

    switch (g_4158b0) {
    case 0:
        if (g_settings.playStyle == 1 || g_settings.playStyle == 3) {
            g_4158b0 = 3;
            break;
        }
        director_createCtrlTask(90, 1, 0);
        g_4158b0++;
    case 1:
        if (!director_isCtrlDone(90, 0))
            break;
        g_4158b0++;
    case 2:
        {
            {
                switch (g_sides[0].b05) {
                case 1:
                    director_createCtrlTask(10, 1, 0);
                    director_createCtrlTask(83, 1, 0);
                    g_415898 = 83;
                    break;
                case 2:
                    director_createCtrlTask(11, 1, 0);
                    director_createCtrlTask(84, 1, 0);
                    g_415898 = 84;
                    break;
                case 3:
                    director_createCtrlTask(12, 1, 0);
                    director_createCtrlTask(85, 1, 0);
                    g_415898 = 85;
                    break;
                }
                switch (g_sides[1].b05) {
                case 1:
                    director_createCtrlTask(39, 1, 0);
                    director_createCtrlTask(86, 1, 0);
                    break;
                case 2:
                    director_createCtrlTask(40, 1, 0);
                    director_createCtrlTask(87, 1, 0);
                    break;
                case 3:
                    director_createCtrlTask(41, 1, 0);
                    director_createCtrlTask(88, 1, 0);
                    break;
                }
                g_4158b0++;
            }
        }
    case 3:
        {
            {
                if (director_isCtrlDone(g_415898, 0)) {
                    if (g_gameMode == 13)
                        net_resetTimeout();
                    t = task_create(scene_OrderSelectPickedCtrlTask, s_3dc650, 10, 12, 0);
                    d = t->work;
                    d[0] = 0;
                    d[1] = 0;
                    *(int *)(d + 4) = 0;
                    g_415c10[(unsigned char)d[0]] = t;
                    t = task_create(scene_OrderSelectPickedCtrlTask, s_3dc650, 10, 12, 0);
                    d = t->work;
                    d[0] = 1;
                    d[1] = 0;
                    *(int *)(d + 4) = 0;
                    g_415c10[(unsigned char)d[0]] = t;
                    t = task_create(FUN_0013a500, s_3dc688, 11, 5, 0);
                    d = t->work;
                    d[0] = 0;
                    d[1] = 0;
                    d[2] = 0;
                    d[3] = 0;
                    d[4] = 0;
                    g_415c18[(unsigned char)d[0]] = t;
                    t = task_create(FUN_0013a500, s_3dc688, 11, 5, 0);
                    d = t->work;
                    d[0] = 1;
                    d[1] = 0;
                    d[2] = 0;
                    d[3] = 0;
                    d[4] = 0;
                    g_415c18[(unsigned char)d[0]] = t;
                    ((char *)g_415c00->work)[1] = -1;
                    ((char *)g_415c04->work)[1] = -1;
                    g_4158b0++;
                }
            }
        }
        break;
    case 4:
        if (g_gameMode == 13) {
            g_415972--;
            if (g_415972 < 0) {
                g_415972 = 60;
                g_415970--;
            }
            if (g_415970 < 0) {
                g_415960 = 1;
                g_415970 = 0;
            }
        }
        for (i = 0; i < 2; i++) {
            char *src = g_415c18[i]->work;
            char *dst = g_415c08[i]->work;
            dst[1] = src[1];
            switch (src[1]) {
            case 0: dst[1] = 0; break;
            case 1: dst[1] = 16; break;
            case 2: dst[1] = 32; break;
            case 3: dst[1] = 48; break;
            }
        }
        n = 0;
        for (i = 0; i < 2; i++) {
            if (((char *)g_415c10[i]->work)[1] == 50)
                n++;
        }
        if (n == 2)
            g_4158b0++;
        break;
    case 5:
        if (g_settings.playStyle == 1 || g_settings.playStyle == 3) {
            g_41596a = 60;
            g_415968 = 0;
            g_4158b0 = 7;
        } else {
            d = g_415c10[0]->work;
            d[1] = 64;
            d = g_415c14->work;
            d[1] = 64;
            g_4158b0++;
        }
        break;
    case 6:
        n = 0;
        for (i = 0; i < 2; i++) {
            if (((char *)g_415c10[i]->work)[1] == 80)
                n++;
        }
        if (n == 2) {
            g_41596a = 60;
            g_415968 = 0;
            g_4158b0++;
        }
        break;
    case 7:
        g_41596a--;
        if (g_41596a < 0) {
            g_41596a = 60;
            g_415968--;
        }
        if (g_415968 < 0) {
            g_415960 = 1;
            g_415968 = 0;
        }
        if (g_415960)
            g_4158b0++;
        break;
    case 8:
        snd_startFade0();
        director_createCtrlTask(62, 1, 0);
        g_4158b0++;
    case 9:
        if (!director_isCtrlDone(62, 0))
            break;
        g_4158b0++;
        gfx_setFadeColors(0, 0, 0);
    case 10:
        g_4158a8 = 1;
        break;
    }
}
