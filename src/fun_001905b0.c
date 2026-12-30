#include "symbols.h"
#include "scene.h"

extern unsigned char g_9bd9d8;
extern int director_isCtrlDone(int a, int b);
extern void side_clampStockGauge(int a, int b, unsigned char c);


/* hud_stockCtrlTask 0x1905B0, 1616 bytes */
void hud_stockCtrlTask(Task *arg)
{
    int a[2][2] = {{0x3a, 0x3b}, {0x42, 0x43}};
    int b[2][2] = {{0x3c, 0x3f}, {0x44, 0x47}};
    int c[2][2] = {{0x3d, 0x40}, {0x45, 0x48}};
    int d[2][5] = {{0x3e, 0x41, 0, 0, 0}, {0x46, 0x49, 0, 0, 0}};
    HudStockWork *w = arg->work;
    int side = w->side;
    int flags = 0;
    int v38, v3c;

    if (g_sides[side].b0a == 1) {
        int f = g_9bd9d8;
        if (f & 2) {
            if ((g_sides[side].b40 & 3) == 3)
                g_sides[side].i38++;
            g_sides[side].b40++;
        }
        if (f & 4)
            g_sides[side].i3c = 0xe0;
    }
    side_clampStockGauge(0, 0, side);
    side_clampStockGauge(1, 0, side);
    v38 = g_sides[side].i38 / 112;
    v3c = g_sides[side].i3c / 112;
    if (w->powerStocks != v38) {
        w->powerStocks = v38;
        flags |= 1;
    }
    w->skillStocks = v3c;
    if (w->state != 0 && w->state != 1) {
        if (flags & 1)
            w->powerState = 0x10;
        if (g_1d4d918 & 4) {
            switch (w->skillStocks) {
            case 0:
                if (w->skillState != 0 && w->skillState != 1)
                    w->skillState = 0;
                break;
            case 1:
                if (w->skillState != 0x10 && w->skillState != 0x11 && w->skillState != 0x20 && w->skillState != 0x21)
                    w->skillState = 0x20;
                break;
            case 2:
                if (w->skillState != 0x30 && w->skillState != 0x31 && w->skillState != 0x40 && w->skillState != 0x41)
                    w->skillState = 0x40;
                break;
            }
        } else {
            hud_killStockCtrls(side);
        }
    }
    switch (w->state) {
    case 0:
        w->ctrl5 = a[side][0];
        director_createCtrlTask(w->ctrl5, 1, 2);
        w->state = 1;
        break;
    case 1:
        if (director_isCtrlDone(w->ctrl5, 2))
            w->state = 16;
        break;
    case 16:
        w->ctrl5 = a[side][1];
        director_createCtrlTask(w->ctrl5, 1, 2);
        w->state = 17;
        break;
    case 17:
        break;
    }
    switch (w->powerState) {
    case 0:
        w->ctrl6 = b[side][0];
        director_createCtrlTask(w->ctrl6, 1, 2);
        w->powerState = 1;
        break;
    case 1:
        break;
    case 16:
        w->ctrl6 = b[side][1];
        director_createCtrlTask(w->ctrl6, 1, 2);
        w->powerState = 17;
        break;
    case 17:
        if (director_isCtrlDone(w->ctrl6, 2))
            w->powerState = 0;
        break;
    }
    switch (w->skillState) {
    case 0:
        hud_killStockCtrls(side);
        w->skillState = 1;
        break;
    case 1:
        break;
    case 0x10:
        hud_killStockCtrls(side);
        w->ctrl7 = c[side][0];
        director_createCtrlTask(w->ctrl7, 1, 2);
        w->skillState = 0x11;
        break;
    case 0x11:
        break;
    case 0x20:
        hud_killStockCtrls(side);
        w->ctrl7 = c[side][1];
        director_createCtrlTask(w->ctrl7, 1, 2);
        w->skillState = 0x21;
        break;
    case 0x21:
        if (director_isCtrlDone(w->ctrl7, 2))
            w->skillState = 0x10;
        break;
    case 0x30:
        hud_killStockCtrls(side);
        w->ctrl8 = d[side][0];
        director_createCtrlTask(w->ctrl8, 1, 2);
        w->skillState = 0x31;
        break;
    case 0x31:
        break;
    case 0x40:
        hud_killStockCtrls(side);
        w->ctrl8 = d[side][1];
        director_createCtrlTask(w->ctrl8, 1, 2);
        w->skillState = 0x41;
        break;
    case 0x41:
        if (director_isCtrlDone(w->ctrl8, 2))
            w->skillState = 0x30;
        break;
    }
}
