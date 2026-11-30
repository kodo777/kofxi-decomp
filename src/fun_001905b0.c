#include "symbols.h"
#include "scene.h"

extern unsigned char g_9bd9d8;
extern int director_isCtrlDone(int a, int b);
extern void side_clampStockGauge(int a, int b, unsigned char c);

typedef struct W {
    unsigned char side, s1, s2, s3, b4, n5, n6, n7, n8, pad9[3];
    int i0c;
    int i10;
} W;

/* hud_stockCtrlTask 0x1905B0, 1616 bytes */
void hud_stockCtrlTask(struct { char pad[0x10]; W *w; } *arg)
{
    int a[2][2] = {{0x3a, 0x3b}, {0x42, 0x43}};
    int b[2][2] = {{0x3c, 0x3f}, {0x44, 0x47}};
    int c[2][2] = {{0x3d, 0x40}, {0x45, 0x48}};
    int d[2][5] = {{0x3e, 0x41, 0, 0, 0}, {0x46, 0x49, 0, 0, 0}};
    W *w = arg->w;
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
    if (w->i0c != v38) {
        w->i0c = v38;
        flags |= 1;
    }
    w->i10 = v3c;
    if (w->s1 != 0 && w->s1 != 1) {
        if (flags & 1)
            w->s2 = 0x10;
        if (g_1d4d918 & 4) {
            switch (w->i10) {
            case 0:
                if (w->s3 != 0 && w->s3 != 1)
                    w->s3 = 0;
                break;
            case 1:
                if (w->s3 != 0x10 && w->s3 != 0x11 && w->s3 != 0x20 && w->s3 != 0x21)
                    w->s3 = 0x20;
                break;
            case 2:
                if (w->s3 != 0x30 && w->s3 != 0x31 && w->s3 != 0x40 && w->s3 != 0x41)
                    w->s3 = 0x40;
                break;
            }
        } else {
            hud_killStockCtrls(side);
        }
    }
    switch (w->s1) {
    case 0:
        w->n5 = a[side][0];
        director_createCtrlTask(w->n5, 1, 2);
        w->s1 = 1;
        break;
    case 1:
        if (director_isCtrlDone(w->n5, 2))
            w->s1 = 16;
        break;
    case 16:
        w->n5 = a[side][1];
        director_createCtrlTask(w->n5, 1, 2);
        w->s1 = 17;
        break;
    case 17:
        break;
    }
    switch (w->s2) {
    case 0:
        w->n6 = b[side][0];
        director_createCtrlTask(w->n6, 1, 2);
        w->s2 = 1;
        break;
    case 1:
        break;
    case 16:
        w->n6 = b[side][1];
        director_createCtrlTask(w->n6, 1, 2);
        w->s2 = 17;
        break;
    case 17:
        if (director_isCtrlDone(w->n6, 2))
            w->s2 = 0;
        break;
    }
    switch (w->s3) {
    case 0:
        hud_killStockCtrls(side);
        w->s3 = 1;
        break;
    case 1:
        break;
    case 0x10:
        hud_killStockCtrls(side);
        w->n7 = c[side][0];
        director_createCtrlTask(w->n7, 1, 2);
        w->s3 = 0x11;
        break;
    case 0x11:
        break;
    case 0x20:
        hud_killStockCtrls(side);
        w->n7 = c[side][1];
        director_createCtrlTask(w->n7, 1, 2);
        w->s3 = 0x21;
        break;
    case 0x21:
        if (director_isCtrlDone(w->n7, 2))
            w->s3 = 0x10;
        break;
    case 0x30:
        hud_killStockCtrls(side);
        w->n8 = d[side][0];
        director_createCtrlTask(w->n8, 1, 2);
        w->s3 = 0x31;
        break;
    case 0x31:
        break;
    case 0x40:
        hud_killStockCtrls(side);
        w->n8 = d[side][1];
        director_createCtrlTask(w->n8, 1, 2);
        w->s3 = 0x41;
        break;
    case 0x41:
        if (director_isCtrlDone(w->n8, 2))
            w->s3 = 0x30;
        break;
    }
}
