#include "symbols.h"
#include "../include/scene.h"

extern unsigned char g_9bda50;
extern unsigned int g_411d18;
extern char s_3de8c0[];
extern int director_isCtrlDone(int a, int b);

/* hud_koMessageTask 0x191DD0, 960 bytes */
/* desc: Task created with the KO name that shows the knockout message control and then creates the round winner task. */
void hud_koMessageTask(Task *t)
{
    HudCtrlWork *w = t->work;
    switch (w->state) {
    case 0:
        switch (g_9bda50) {
        case 0:
            switch (g_sides[0].b2b) {
            case 0: w->state = 0x10; break;
            case 1: w->state = 0x20; break;
            case 2: w->state = 0x30; break;
            case 3: w->state = 0x40; break;
            }
            break;
        case 1:
            switch (g_sides[1].b2b) {
            case 0: w->state = 0x10; break;
            case 1: w->state = 0x20; break;
            case 2: w->state = 0x30; break;
            case 3: w->state = 0x40; break;
            }
            break;
        case 2:
        case 3:
        default:
            w->state = 0x50;
            break;
        }
        g_92f348 |= 0x20;
        g_sides[0].h12 |= 0x800;
        g_sides[1].h12 |= 0x800;
        g_411d18 |= 1;
        slots_resetGlobals();
        break;
    case 0x10:
        director_createCtrlTask(0x35, 1, 2);
        if (g_gameMode != 7) director_createCtrlTask(9, 1, 2);
        w->ctrlId = 9;
        w->state = 0x60;
        break;
    case 0x20:
        director_createCtrlTask(0x35, 1, 2);
        if (g_gameMode != 7) director_createCtrlTask(11, 1, 2);
        w->ctrlId = 11;
        w->state = 0x60;
        break;
    case 0x30:
        director_createCtrlTask(0x35, 1, 2);
        if (g_gameMode != 7) director_createCtrlTask(12, 1, 2);
        w->ctrlId = 12;
        w->state = 0x60;
        break;
    case 0x40:
        director_createCtrlTask(0x35, 1, 2);
        if (g_gameMode != 7) director_createCtrlTask(13, 1, 2);
        w->ctrlId = 13;
        w->state = 0x60;
        break;
    case 0x50:
        director_createCtrlTask(0x35, 1, 2);
        if (g_gameMode != 7) director_createCtrlTask(10, 1, 2);
        w->ctrlId = 10;
        w->state = 0x60;
        break;
    case 0x60:
        if (director_isCtrlDone(w->ctrlId, 2)) {
            w->state = 0x70;
            g_sides[0].h12 |= 0x1000;
            g_sides[1].h12 |= 0x1000;
            g_92f348 &= 0xffdf;
            g_411d18 &= ~1;
        }
        break;
    case 0x70:
        if (g_1d4d918 & 0x20000) {
            char *q = task_create(hud_roundWinnerTask, s_3de8c0, 0x39, 3, 0)->work;
            q[1] = 0;
            g_1d4d918 |= 0x10;
            task_destroy(t);
        }
        break;
    }
}
