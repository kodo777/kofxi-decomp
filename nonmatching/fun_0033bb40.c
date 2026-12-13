/* NON-MATCHING best attempt: best 93.7%: opt_unpromotetypes pragma around helper+function applied (93.2 -> 93.7%, ours 1728 vs 1720 bytes). Every u16 loop (1,2,2b,3,4,drawBtn) still keeps the andi'd copy of the counter in the s-reg and computes j+1 from it (copy-propagates j -> (u16)j); target keeps raw j in s3, n in s2, andi into a temp at each use. Tried with no change at all: plain j instead of (j & 0xffff) everywhere (CW normalises both), static inline drawPrev/drawNext(struct L33 *, unsigned short k) helpers for loops 3/4. Untested: int counter with j=(unsigned short)(j+1) and (unsigned short)j at uses, drawBtn(int i), counter declared per block / different decl order of j,n,i [2026-12-13: FUN_0033c460(PORT_ONLY(0)): the original passes nothing (garbage a0); score unchanged] */
#include "symbols.h"
#include "port.h"

extern char D_3D30B0[];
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
extern void FUN_0033c460(); /* old-style on purpose: one call passes nothing (port.h PORT_ONLY) */

/* FUN_0033bb40 0x33BB40, 1728 bytes */
struct L33 { unsigned short a, cnt, e[1]; };
#pragma push
#pragma opt_unpromotetypes on
static inline void drawBtn(unsigned short i)
{
    int x = D_3D3410[i * 4];
    int y = D_3D3410[i * 4 + 2];
    gfx_drawUiPart(D_3D30B0 + D_3D3460[i] * 12, x, y);
    if (g_1dde818 == 3) {
        FUN_003396f0((unsigned short)x + 36, (unsigned short)y, D_3D35C0 + i * 32, 0);
    } else {
        FUN_003396f0((unsigned short)x + 36, (unsigned short)y, D_3D3480 + i * 32, 0);
    }
}
void FUN_0033bb40(struct L33 *p, unsigned char flag)
{
    unsigned char pct;
    unsigned short i, j, n, x, y;
    unsigned int m = (unsigned int)g_9bda70 % 30;
    pct = (m * 255) / 30;

    if (g_1dde888 == 0) {
        g_1dde8a0 = p->e[g_1dde8c8];
    }
    if ((g_1dde8a0 & 0xff) && (g_1dde8a0 & 0x3f00)) {
        gfx_drawUiPart(D_3D30B0 + 0x1b0, 304, 24);
        if (!(flag & 0xff)) {
            FUN_0033c460(g_1dde8a0);
        }
        flag = 1;
    } else if ((g_1dde8a0 & 0xff) != 0) {
        unsigned short v;
        int a = g_1dde8a0 & 1, b = g_1dde8a0 & 2;
        if (a && (g_1dde8a0 & 8)) v = 23;
        else if (b && (g_1dde8a0 & 8)) v = 25;
        else if (b && (g_1dde8a0 & 4)) v = 27;
        else if (a && (g_1dde8a0 & 4)) v = 29;
        else if (a) v = 22;
        else if (g_1dde8a0 & 8) v = 24;
        else if (b) v = 26;
        else if (g_1dde8a0 & 4) v = 28;
        else v = 37;
        gfx_drawUiPart(D_3D30B0 + (v & 0xffff) * 12, 304, 24);
    } else {
        switch (g_1dde8a0 & 0x3f00) {
        case 0x100: j = 31; goto draw;
        case 0x200: j = 33; goto draw;
        case 0x400: j = 30; goto draw;
        case 0x800: j = 32; goto draw;
        case 0x1000: j = 34; goto draw;
        case 0x2000: j = 35; goto draw;
        default:
            j = 36;
            if (!(flag & 0xff)) {
                /* the original passes no argument: FUN_0033c460 gets whatever gfx_drawUiPart left in a0 (it compares the low
                   byte with a table); the port passes 0, as FUN_0033d070's default case does */
                FUN_0033c460(PORT_ONLY(0));
            }
            flag = 1;
        draw:
            gfx_drawUiPart(D_3D30B0 + (j & 0xffff) * 12, 304, 24);
            break;
        case 0:
            gfx_drawUiPart(D_3D30B0 + 0x1bc, 304, 24);
            break;
        }
    }
    if (flag) {
        gfx_drawUiPart(D_3D30B0 + 0xf0, 336, 48);
        practice_drawInputIcon((unsigned char)g_1dde8a0, 352, 48, 1);
        j = 1;
        if (g_1dde888 != 0) {
            i = 1;
            do {
                practice_drawInputIcon(g_3d33b8[(&g_1dde890)[i]], j * 16 + 352, 48, 1);
                i = i + 1;
                j = j + 1;
            } while (i < 6);
        } else {
            i = 0;
            do {
                int t = g_1dde8a0 & D_3D33A8[i];
                if (t) {
                    practice_drawInputIcon(t & 0xffff, j * 16 + 352, 48, 1);
                    j = j + 1;
                }
                i = i + 1;
            } while (i < 6);
            i = j;
            if (i < 6) {
                do {
                    practice_drawInputIcon(0, j * 16 + 352, 48, 1);
                    i = i + 1;
                    j = j + 1;
                } while (i <= 5);
            }
        }
        gfx_drawUiPart(D_3D30B0 + 0xfc, (((j & 0xffff) + 1) & 0xffff) * 16 + 336, 48);
    }
    gfx_drawUiPart(D_3D30B0 + 0x1c8, 272, 24);
    gfx_drawUiPart(D_3D30B0 + 0x1d4, 336, 24);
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
            j = j + 1;
        } while (j < n);
    }
    {
        unsigned short t = p->cnt;
        if (t >= g_1dde8c8) {
            n = t - g_1dde8c8;
            if (n >= 16) n = 15;
        } else n = 0;
    }
    j = 0;
    if (n > 0) {
        do {
            practice_drawInputIcon(p->e[g_1dde8c8 + j + 1], j * 16 + 344, 32, 0);
            j = j + 1;
        } while (j < n);
    }
    gfx_drawUiPart(D_3D30B0 + 0xc0, 16, 32);
    gfx_drawUiPart(D_3D30B0 + 0xc0, 32, 32);
    gfx_drawUiPart(D_3D30B0 + 0xcc, 608, 32);
    gfx_drawUiPart(D_3D30B0 + 0xcc, 592, 32);
    if (*(unsigned char *)(&g_9e8af0 + g_9e9730 * 12) != 3 && g_1dde888 != 0) {
        gfx_drawUiPartAlpha(D_3D30B0 + 0x228, g_1dde8c0 * 16 + 352, 64, pct);
    }
    j = 0;
    do {
        drawBtn(j);
        j = j + 1;
    } while (j < 10);
}
#pragma pop

