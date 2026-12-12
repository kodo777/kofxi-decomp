#include "symbols.h"
extern void FUN_001271d0(void *dst, void *src, int n);
extern void FUN_0033c460(int);

extern unsigned char g_9e9730;
extern int g_1dde860;
extern int g_1dde864;
extern int g_1dde8b0;
extern int g_1dde8c0;
extern unsigned short g_1dde898;
extern unsigned short g_1dde8a0;
extern unsigned char g_1dde888;
extern int g_3d3700[][8];
extern unsigned short g_3d3760[][8];
extern unsigned short pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern signed char menu_moveCursorUpDown(int, int, int);

typedef struct ListEnt33d070 {
    short pad0;
    unsigned short count;
    unsigned short v[1];
} ListEnt33d070;

#define LIST ((ListEnt33d070 *)(&g_9e8b10 + g_9e9730 * 0x4B4))

/* practice_updateInputPalette 0x33D070, 2368 bytes */
/* desc: Practice input editor page that picks icons from a grid and inserts or overwrites them in the input list. */
void practice_updateInputPalette(void)
{
    ListEnt33d070 *e = LIST;
    unsigned short n;
    unsigned short pad = pad_readButtons(g_9e9730, 6, 0);

    g_1dde8a0 = e->v[g_1dde8c8];
    if (g_sides[g_9e9730].memberPtr[g_sides[g_9e9730].b03] == 0) {
        return;
    }
    g_1dde860 = menu_moveCursorLeftRight((signed char)g_1dde860, 8, (signed char)(g_9e9730 + 1));
    g_1dde864 = menu_moveCursorUpDown((signed char)g_1dde864, 3, (signed char)(g_9e9730 + 1));
    if ((pad & 0x20) && g_1dde860 == 7 && g_1dde864 != 0) {
        g_1dde860 = 0;
    } else if ((pad & 0x80) && g_1dde860 == 6 && *(volatile int *)&g_1dde864 != 0) {
        g_1dde860 = 5;
    }

    if (menu_isButtonPressedNoDir(0x2000, (signed char)(g_9e9730 + 1))) {
        switch (g_3d3700[g_1dde864][g_1dde860]) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        case 8: case 9: case 10: case 11: case 12: case 13: case 14:
            if (g_1dde8b0 == 0) {
                FUN_0014e3f0(294, 0);
                if (e->count < 599) {
                    e->count++;
                }
                n = e->count - g_1dde8c8;
                if (n) {
                    FUN_001271d0(&LIST->v[g_1dde8c8 + 1], &LIST->v[g_1dde8c8], n * 2);
                }
                e->v[g_1dde8c8] = g_3d3760[g_1dde864][g_1dde860];
                if (g_1dde8c8 < 599) {
                    g_1dde8c8++;
                    if (g_1dde8c8 < 599 && g_1dde8c8 == e->count) {
                        e->v[g_1dde8c8] = 0;
                    }
                }
            } else if (e->count < 600) {
                FUN_0014e3f0(294, 0);
                e->v[g_1dde8c8] = g_3d3760[g_1dde864][g_1dde860];
                if (e->count < 599) {
                    if (g_1dde8c8 == e->count) {
                        e->count++;
                        e->v[e->count] = 0;
                    }
                    g_1dde8c8++;
                }
            }
            break;
        case 15:
        case 16:
            break;
        case 17:
            g_1dde8b0 ^= 1;
            break;
        case 18:
            if (g_1dde8c8 > 0) {
                g_1dde8c8--;
                FUN_0014e3f0(293, 0);
            }
            break;
        case 19:
            if (g_1dde8c8 < e->count) {
                g_1dde8c8++;
                FUN_0014e3f0(293, 0);
            }
            break;
        case 20:
            FUN_0014e3f0(294, 0);
            if (g_1dde8b0 == 0) {
                g_1dde898 = 0;
                g_1dde8a0 = 0;
                FUN_0033c460(0);
            } else {
                g_1dde898 = g_1dde8a0;
                FUN_0033c460(g_1dde8a0);
            }
            g_1dde8c0 = 0;
            g_1dde888 = 1;
            g_1dde818 = 4;
            break;
        case 21:
            g_1dde818 = 1;
            FUN_0014e3f0(294, 0);
            break;
        }
    } else if (pad & 0x2000) {
        switch (g_3d3700[g_1dde864][g_1dde860]) {
        case 16:
            if (e->count > 0 && g_1dde8c8 > 0) {
                FUN_0014e3f0(294, 0);
                if (e->count >= g_1dde8c8) {
                    n = e->count - g_1dde8c8 + 1;
                    FUN_001271d0(&LIST->v[g_1dde8c8 - 1], &LIST->v[g_1dde8c8], n * 2);
                }
                e->count--;
                g_1dde8c8--;
            }
            break;
        case 15:
            if (e->count > 0) {
                FUN_0014e3f0(294, 0);
                e->count--;
                if (e->count >= g_1dde8c8) {
                    n = e->count - g_1dde8c8 + 1;
                    FUN_001271d0(&LIST->v[g_1dde8c8], &LIST->v[g_1dde8c8 + 1], n * 2);
                }
            } else {
                e->v[0] = 0;
            }
            if (e->count < g_1dde8c8) {
                g_1dde8c8--;
            }
            break;
        }
    } else if (pad & 0x200) {
        if (g_1dde8c8 < e->count) {
            g_1dde8c8++;
            FUN_0014e3f0(293, 0);
        }
    } else if (pad & 0x100) {
        if (g_1dde8c8 > 0) {
            g_1dde8c8--;
            FUN_0014e3f0(293, 0);
        }
    } else if (pad & 0x800) {
        if (g_1dde8c8 < e->count) {
            FUN_0014e3f0(293, 0);
            g_1dde8c8 += 15;
            if (e->count < g_1dde8c8) {
                g_1dde8c8 = e->count;
            }
        }
    } else if (pad & 0x400) {
        if (g_1dde8c8 > 0) {
            FUN_0014e3f0(293, 0);
            g_1dde8c8 -= 15;
            if (g_1dde8c8 < 0) {
                g_1dde8c8 = 0;
            }
        }
    } else if (pad & 0x4000) {
        if (e->count > 0) {
            FUN_0014e3f0(294, 0);
            e->count--;
            if (e->count >= g_1dde8c8) {
                n = e->count - g_1dde8c8 + 1;
                FUN_001271d0(&LIST->v[g_1dde8c8], &LIST->v[g_1dde8c8 + 1], n * 2);
            }
        } else {
            e->v[0] = 0;
        }
        if (e->count < g_1dde8c8) {
            g_1dde8c8--;
        }
    } else if (menu_isButtonPressedNoDir(0x1000, (signed char)(g_9e9730 + 1))) {
        g_1dde8b0 ^= 1;
    } else if (menu_isButtonPressedNoDir(0x8000, (signed char)(g_9e9730 + 1))) {
        FUN_0014e3f0(294, 0);
        if (g_1dde8b0 == 0) {
            g_1dde898 = 0;
            g_1dde8a0 = 0;
            FUN_0033c460(0);
        } else {
            g_1dde898 = g_1dde8a0;
            FUN_0033c460(g_1dde8a0);
        }
        g_1dde8c0 = 0;
        g_1dde888 = 1;
        g_1dde818 = 4;
    } else if (menu_isButtonPressedNoDir(8, (signed char)(g_9e9730 + 1))) {
        g_1dde818 = 1;
    }
}
