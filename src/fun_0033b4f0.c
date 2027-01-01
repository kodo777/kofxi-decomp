#include "symbols.h"

extern volatile int g_1dde8e0;
extern void pause_open();
extern void gfx_drawUiPart(char *, int, int);
extern char s_3d2778[];
extern char s_404df0[];
extern char s_404e18[];
extern char s_404e20[];
extern char s_404e30[];

/* practice_drawInputDisplay 0x33B4F0, 1312 bytes */
int practice_drawInputDisplay(int side, int in)
{
    int flag;
    int *m;
    InputList *r;
    InputPlay *p;
    int v;
    int t;
    int u;

    r = &g_9e8b10[side];
    p = &g_9e8af0[side];
    if (side >= 2) {
        return in;
    }
    if (g_9e9478 & 0xFF000000) {
        return in;
    }
    m = g_sides[side].memberPtr[g_sides[side].b03];
    if (m == 0) {
        return in;
    }
    flag = (((unsigned char *)m[4])[0x8C] & 2) != 0;
    if (g_gameMode == 8 && g_9e95c0 == 9) {
        switch (r->state) {
        case 0:
            break;
        case 1:
            if ((unsigned short)in == 0) {
                if (g_gameMode == 8) {
                    menu_drawText(side * 0x170 + 0x20, 16, s_404e18, 0);
                }
                return in;
            }
            r->state = 2;
        case 2:
            v = (unsigned short)in;
            if (!flag && (v & 0xC)) {
                v = (unsigned short)(v ^ 0xC);
            }
            r->data[r->len] = v;
            r->len++;
            if (r->len >= 600) {
                r->len = 599;
                r->state = 0;
                g_9e95c0 = 9;
                pause_open();
                /* emits no code, but a second definition keeps r a real variable (coloured after p: r s1, p s0) */
                r = &g_9e8b10[side];
            }
            if (g_gameMode == 8) {
                g_1dde8e0 = 0;
                menu_drawText(side * 0x170 + 0x20, 16, s_404e20, 0);
                menu_drawText(side * 0x170 + 0xE0, 16, s_404df0+ (10 - r->len / 60) * 3, (signed char)g_1dde8e0);
            }
            return in;
        }
        {
            switch (p->state) {
            case 0:
                break;
            case 3:
                if (r->state == 0 && g_gameMode == 8) {
                    menu_drawText(side * 0x170 + 0x20, 16, s_404e30, 0);
                }
                if (in != 0) {
                    p->state = 0;
                } else {
                    t = p->live->data[p->pos];
                    u = t;
                    if (!flag && ((unsigned short)t & 0xC)) {
                        u = (unsigned short)(t ^ 0xC);
                    }
                    in = (unsigned short)((unsigned short)(t & 0x3F00) | (u & 0xFF));
                    p->pos++;
                    g_1dde8c8 = p->pos;
                    if (p->live->len < g_1dde8c8) {
                        p->pos = p->live->len;
                        g_1dde8c8 = p->pos;
                        p->state = 0;
                        p->pos = 0;
                    }
                }
                break;
            }
            return in;
        }
    } else {
        switch (p->state) {
        case 0:
            if (in != 0 && g_9bd590 == 0 && g_gameMode == 8 && g_practice.o0 == 0 && g_practice.o2 == 7 && side == (g_9e9748 ^ 1)) {
                return 0;
            }
            break;
        case 3:
            if (in != 0 && (g_gameMode != 8 || g_practice.o0 != 0 || g_practice.o2 != 7 || side != (g_9e9748 ^ 1))) {
                p->state = 0;
            } else {
                if (g_gameMode == 8) {
                    gfx_drawUiPart(s_3d2778, side * 0x170 + 0x20, 16);
                }
                t = p->rec->data[p->pos];
                u = t;
                if (!flag && ((unsigned short)t & 0xC)) {
                    u = (unsigned short)(t ^ 0xC);
                }
                in = (unsigned short)((unsigned short)(t & 0x3F00) | (u & 0xFF));
                p->pos++;
                if (p->pos > p->rec->len) {
                    p->state = 0;
                }
            }
            break;
        }
        return in;
    }
}
