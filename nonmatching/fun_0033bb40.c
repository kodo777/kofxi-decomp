/* NON-MATCHING best attempt: best 93.2%: last loop as static inline drawBtn(unsigned short i) with int x,y and (unsigned short)x+36/(unsigned short)y casts at FUN_003396f0 (target re-andi's x/y) +4%; clamp1 'else if (c > 0) n = c; else n = 0;' fixes blezl; clamp2 'if (t >= g) {...} else n = 0' fixes polarity (t=p->cnt still loaded after g, target loads cnt first). Left: loops 3/4 and flag-block loops keep (u16)j in s-reg and raw j in temp (target opposite: j/n in s3/s2, (u16)j in t0/a0); explicit (j & 0xffff) instead of k copy did not change it; ours 16 bytes longer (1736 vs 1720). Untested: inline helpers for loops 3/4 and the flag-block loops, ternary forms */
#include "symbols.h"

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
extern void FUN_00302ae0(void *, int, int);
extern void FUN_00302ba0(void *, int, int, unsigned char);
extern void FUN_0033c200(int, int, int, int);
extern void FUN_0033c460();

/* FUN_0033bb40 0x33BB40, 1728 bytes */
struct L33 { unsigned short a, cnt, e[1]; };
static inline void drawBtn(unsigned short i)
{
    int x = D_3D3410[i * 4];
    int y = D_3D3410[i * 4 + 2];
    FUN_00302ae0(D_3D30B0 + D_3D3460[i] * 12, x, y);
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
        FUN_00302ae0(D_3D30B0 + 0x1b0, 304, 24);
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
        FUN_00302ae0(D_3D30B0 + (v & 0xffff) * 12, 304, 24);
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
                FUN_0033c460();
            }
            flag = 1;
        draw:
            FUN_00302ae0(D_3D30B0 + (j & 0xffff) * 12, 304, 24);
            break;
        case 0:
            FUN_00302ae0(D_3D30B0 + 0x1bc, 304, 24);
            break;
        }
    }
    if (flag) {
        FUN_00302ae0(D_3D30B0 + 0xf0, 336, 48);
        FUN_0033c200((unsigned char)g_1dde8a0, 352, 48, 1);
        j = 1;
        if (g_1dde888 != 0) {
            i = 1;
            do {
                FUN_0033c200(g_3d33b8[(&g_1dde890)[i]], (j & 0xffff) * 16 + 352, 48, 1);
                i = i + 1;
                j = j + 1;
            } while (i < 6);
        } else {
            i = 0;
            do {
                int t = g_1dde8a0 & D_3D33A8[i];
                if (t) {
                    FUN_0033c200(t & 0xffff, (j & 0xffff) * 16 + 352, 48, 1);
                    j = j + 1;
                }
                i = i + 1;
            } while (i < 6);
            i = j;
            if (i < 6) {
                do {
                    FUN_0033c200(0, (j & 0xffff) * 16 + 352, 48, 1);
                    i = i + 1;
                    j = j + 1;
                } while (i < 6);
            }
        }
        FUN_00302ae0(D_3D30B0 + 0xfc, (((j & 0xffff) + 1) & 0xffff) * 16 + 336, 48);
    }
    FUN_00302ae0(D_3D30B0 + 0x1c8, 272, 24);
    FUN_00302ae0(D_3D30B0 + 0x1d4, 336, 24);
    {
        int c = g_1dde8c8;
        if (c >= 14) n = 14;
        else if (c > 0) n = c;
        else n = 0;
    }
    j = 0;
    if (n > 0) {
        do {
            FUN_0033c200(p->e[g_1dde8c8 - 1 - (j & 0xffff)], 280 - (j & 0xffff) * 16, 32, 0);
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
            FUN_0033c200(p->e[g_1dde8c8 + (j & 0xffff) + 1], (j & 0xffff) * 16 + 344, 32, 0);
            j = j + 1;
        } while (j < n);
    }
    FUN_00302ae0(D_3D30B0 + 0xc0, 16, 32);
    FUN_00302ae0(D_3D30B0 + 0xc0, 32, 32);
    FUN_00302ae0(D_3D30B0 + 0xcc, 608, 32);
    FUN_00302ae0(D_3D30B0 + 0xcc, 592, 32);
    if (*(unsigned char *)(&g_9e8af0 + g_9e9730 * 12) != 3 && g_1dde888 != 0) {
        FUN_00302ba0(D_3D30B0 + 0x228, g_1dde8c0 * 16 + 352, 64, pct);
    }
    j = 0;
    do {
        drawBtn(j);
        j = j + 1;
    } while (j < 10);
}
