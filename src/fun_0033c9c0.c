#include "symbols.h"
extern void practice_drawInputSequence(InputList *p, unsigned char flag);

typedef struct { unsigned short x, y; char d[40]; } SelEnt;
extern SelEnt g_404a00[];
extern char s_404e68[];
extern char g_3d2f90[];
extern char g_3d32fc[], g_3d3398[], g_3d3314[], g_3d3308[];
extern unsigned char g_9e9730;
extern int g_1dde8e0, g_1dde8b0, g_1dde864, g_1dde860;
extern void gfx_drawUiPart(void *, int, int);
extern void gfx_drawUiPartAlpha(void *, int, int, unsigned char);

/* practice_menuOverlayTask 0x33C9C0, 720 bytes */
#pragma push
#pragma opt_propagation off
/* desc: Task that draws the practice pause menu items, confirm prompt, input palette and input list according to the menu state. */
void practice_menuOverlayTask(void *task)
{
    int i;
    InputList *p;
    int x, y;

    p = &g_9e8b10[g_9e9730];

    if (g_9e9738 == 0 || g_9e95c0 == 0) {
        task_destroy(task);
        return;
    }
    switch (g_1dde818) {
    case 0:
        return;
    case 1:
        break;
    case 2:
        x = g_404a00[g_1dde8f0].x + 180;
        y = g_404a00[g_1dde8f0].y;
        menu_drawText(x, y, g_3d2f90 + (g_1dde8f0 << 5), 0);
        menu_drawYesNoAt(x + 36, y + 18, g_1dde8e8);
        break;
    case 3:
        x = 192;
        y = 128;
        gfx_drawUiPart(g_3d32fc, x, y);
        if (g_1dde8b0 != 0) {
            gfx_drawUiPartAlpha(g_3d3398, 352, x, 160);
        }
        if (g_1dde864 != 0 && (unsigned)g_1dde860 >= 6) {
            gfx_drawUiPart(g_3d3314, 384, y + (g_1dde864 << 5));
        } else {
            gfx_drawUiPart(g_3d3308, x + (g_1dde860 << 5), y + (g_1dde864 << 5));
        }
        break;
    case 4:
        practice_drawInputSequence(p, 1);
        return;
    case 9:
        task_destroy(task);
        break;
    }
    {
        SelEnt *e = g_404a00;
        SelEnt *f = g_404a00;
        i = 0;
        do {
            g_1dde8e0 = g_1dde8f0 != i;
            menu_drawText(f->x, f->y, e->d, g_1dde8f0 != i);
            i++, e++, f++;
        } while (i < 9);
    }
    menu_drawText(g_404a00[g_1dde8f0].x - 18, g_404a00[g_1dde8f0].y, s_404e68, 0);
    practice_drawInputSequence(p, 0);
}
#pragma pop
