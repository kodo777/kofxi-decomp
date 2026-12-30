#include "symbols.h"

extern char D_3D30B0[];
extern char D_003D3170[], D_003D317C[], D_003D31A0[], D_003D31AC[], D_003D3260[], D_003D326C[], D_003D3278[], D_003D3284[], D_003D32D8[];
extern unsigned short g_1dde8a0;
extern unsigned char g_1dde888;
extern int g_1dde8c0;
extern unsigned char g_9e9730;
extern unsigned short D_3D33A8[];
extern unsigned short D_3D3460[];
extern unsigned short D_3D3410[];
extern char D_3D3480[];
extern char D_3D35C0[];
extern void gfx_drawUiPart(void *, int, int);
extern void gfx_drawUiPartAlpha(void *, int, int, unsigned char);
extern void FUN_0033c460(int);

/* practice_drawInputSequence 0x33BB40, 1728 bytes */
struct L33 { unsigned short a, cnt, e[1]; };
static inline void drawBtn(unsigned short i)
{
    int x = D_3D3410[i * 4];
    int y = D_3D3410[i * 4 + 2];
    gfx_drawUiPart(D_3D30B0 + D_3D3460[i] * 12, x, y);
    if (g_1dde818 == 3) {
        menu_drawText((unsigned short)x + 36, (unsigned short)y, D_3D35C0 + i * 32, 0);
    } else {
        menu_drawText((unsigned short)x + 36, (unsigned short)y, D_3D3480 + i * 32, 0);
    }
}
/* desc: Draws the practice input list around the cursor: the current entry with its parts and up to 14 earlier and 15 later
 * entries. */
void practice_drawInputSequence(struct L33 *p, unsigned char flag)
{
    int a;
    unsigned char pct;
    unsigned short n, x, y;
    unsigned short i, j;
    unsigned int m = (unsigned int)g_9bda70 % 30;
    pct = (m * 255) / 30;

    if (g_1dde888 == 0) {
        g_1dde8a0 = p->e[g_1dde8c8];
    }
    if ((g_1dde8a0 & 0xff) && (g_1dde8a0 & 0x3f00)) {
        gfx_drawUiPart(D_003D3260, 304, 24);
        if (!(flag & 0xff)) {
            FUN_0033c460(g_1dde8a0);
        }
        flag = 1;
    } else if ((g_1dde8a0 & 0xff) != 0) {
        unsigned short v;
        a = g_1dde8a0 & 1;
        if (a && (g_1dde8a0 & 8)) v = 23;
        else if ((g_1dde8a0 & 2) && (g_1dde8a0 & 8)) v = 25;
        else if ((g_1dde8a0 & 2) && (g_1dde8a0 & 4)) v = 27;
        else if (a && (g_1dde8a0 & 4)) v = 29;
        else if (a) v = 22;
        else if (g_1dde8a0 & 8) v = 24;
        else if (g_1dde8a0 & 2) v = 26;
        else if (g_1dde8a0 & 4) v = 28;
        else v = 37;
        gfx_drawUiPart(D_3D30B0 + v * 12, 304, 24);
    } else {
        unsigned short k;
        switch (g_1dde8a0 & 0x3f00) {
        case 0x100: k = 31; goto draw;
        case 0x200: k = 33; goto draw;
        case 0x400: k = 30; goto draw;
        case 0x800: k = 32; goto draw;
        case 0x1000: k = 34; goto draw;
        case 0x2000: k = 35; goto draw;
        default:
            k = 36;
            if (!(flag & 0xff)) {
                FUN_0033c460(g_1dde8a0);
            }
            flag = 1;
        draw:
            gfx_drawUiPart(D_3D30B0 + k * 12, 304, 24);
            break;
        case 0:
            gfx_drawUiPart(D_003D326C, 304, 24);
            break;
        }
    }
    if (flag) {
        gfx_drawUiPart(D_003D31A0, 336, 48);
        practice_drawInputIcon((unsigned char)g_1dde8a0, 352, 48, 1);
        j = 1;
        if (g_1dde888 != 0) {
            i = j;
            do {
                practice_drawInputIcon(g_3d33b8[(&g_1dde890)[i]], j * 16 + 352, 48, 1);
                j++;
                i++;
            } while (i < 6);
        } else {
            i = 0;
            do {
                int t = g_1dde8a0 & D_3D33A8[i];
                if (t) {
                    practice_drawInputIcon(t & 0xffff, j * 16 + 352, 48, 1);
                    j++;
                }
                i++;
            } while (i < 6);
            i = j;
            if (i < 6) {
                do {
                    practice_drawInputIcon(0, j * 16 + 352, 48, 1);
                    j++;
                    i++;
                } while (i < 6);
            }
        }
        gfx_drawUiPart(D_003D31AC, ((j + 1) & 0xffff) * 16 + 336, 48);
    }
    gfx_drawUiPart(D_003D3278, 272, 24);
    gfx_drawUiPart(D_003D3284, 336, 24);
    {
        int c = g_1dde8c8;
        if (c >= 14) n = 14;
        else if (c > 0) n = c;
        else n = 0;
    }
    j = 0;
    if (n > 0) {
        do {
            practice_drawInputIcon(p->e[g_1dde8c8 - 1 - j], 280 - j * 16, 32, 0);
            j++;
        } while (j < n);
    }
    {
        unsigned short t = p->cnt;
        if (g_1dde8c8 <= t) {
            n = t - g_1dde8c8;
            if (n > 15) n = 15;
        } else n = 0;
    }
    j = 0;
    if (n > 0) {
        do {
            practice_drawInputIcon(p->e[g_1dde8c8 + j + 1], j * 16 + 344, 32, 0);
            j++;
        } while (j < n);
    }
    gfx_drawUiPart(D_003D3170, 16, 32);
    gfx_drawUiPart(D_003D3170, 32, 32);
    gfx_drawUiPart(D_003D317C, 608, 32);
    gfx_drawUiPart(D_003D317C, 592, 32);
    if (*(unsigned char *)(&g_9e8af0 + g_9e9730 * 12) != 3 && g_1dde888 != 0) {
        gfx_drawUiPartAlpha(D_003D32D8, g_1dde8c0 * 16 + 352, 64, pct);
    }
    j = 0;
    do {
        drawBtn(j);
        j++;
    } while (j < 10);
}
