#include "symbols.h"
extern void FUN_001271d0(void *, void *, int);

extern unsigned char g_9e9730;
extern int g_1dde8c0;
extern unsigned short g_1dde8a0;
extern unsigned short g_3d33d0[];
extern int g_1dde8b0;
extern unsigned char g_1dde888;
extern unsigned short pad_readButtons(int, int, int);
extern signed char menu_moveCursorUpDown(int, int, int);
extern void FUN_0014e3f0(int, int);

#define tbl ((signed char *)&g_1dde890)
#define utbl ((unsigned char *)&g_1dde890)


/* practice_updateInputComposer 0x33D9B0, 1008 bytes */
/* desc: Practice input editor page that composes one direction and button entry and writes it into the input list. */
void practice_updateInputComposer(void)
{
    InputList *e = &g_9e8b10[g_9e9730];
    unsigned short s0 = pad_readButtons(g_9e9730, 2, 0);
    unsigned short i;
    int n;
    unsigned char t;

    g_1dde8c0 = (signed char)menu_moveCursorLeftRight((signed char)g_1dde8c0, 6, (signed char)(g_9e9730 + 1));
    if (s0 & 0x50) {
        FUN_0014e3f0(0x125, 0);
        if (g_1dde8c0 == 0) {
            tbl[g_1dde8c0] = menu_moveCursorUpDown(tbl[g_1dde8c0], 9, (signed char)(g_9e9730 + 1));
        } else {
            tbl[g_1dde8c0] = menu_moveCursorUpDown(tbl[g_1dde8c0], 7, (signed char)(g_9e9730 + 1));
        }
    } else if (menu_isButtonPressedNoDir(0xa000, (signed char)(g_9e9730 + 1))) {
        FUN_0014e3f0(0x126, 0);
        g_1dde888 = 0;
        g_1dde818 = 3;
        g_1dde8a0 = g_3d33d0[g_1dde890];
        for (i = 1; i < 7; i++) {
            if ((t = utbl[i]) != 0) {
                g_1dde8a0 |= g_3d33b8[t];
            }
        }
        if (g_1dde8b0 == 0) {
            if (e->len < 599) {
                e->len++;
            }
            if ((n = (unsigned short)(e->len - g_1dde8c8)) != 0) {
                InputList *p = &g_9e8b10[g_9e9730];
                FUN_001271d0(&p->data[g_1dde8c8 + 1], &p->data[g_1dde8c8], (unsigned short)n * 2);
            }
            e->data[g_1dde8c8] = g_1dde8a0;
            if (g_1dde8c8 < 599) {
                g_1dde8c8++;
                if (g_1dde8c8 < 599 && g_1dde8c8 == e->len) {
                    e->data[g_1dde8c8] = 0;
                }
            }
        } else {
            e->data[g_1dde8c8] = g_1dde8a0;
            if (e->len < 599 && g_1dde8c8 == e->len) {
                e->len++;
                e->data[e->len] = 0;
            }
        }
        return;
    } else if (menu_isButtonPressedNoDir(0x4000, (signed char)(g_9e9730 + 1))) {
        FUN_0014e3f0(0x13e, 0);
        g_1dde888 = 0;
        g_1dde818 = 3;
        return;
    }
    g_1dde8a0 = g_3d33d0[g_1dde890];
    for (i = 1; i < 7; i++) {
        if ((t = utbl[i]) != 0) {
            g_1dde8a0 |= g_3d33b8[t];
        }
    }
}
