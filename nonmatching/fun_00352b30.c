/* NON-MATCHING best attempt: best 99.7%: case4 fixed by writing x position as x + i*64 in both loops (no x+=64 / x+=128): strength reduction gives the separate s3 induction var in the else loop (99.2->99.7). Left: case0-3 only, ym (y-16) gets s4 and k (q[0]*10+i) s3; target ym s3, k s4. Tried: x + i*48 in case0-3 (no change), k at function scope, decl orders (y,x,i,ym,k)/(y,x,i,k,ym) same 99.7%, (k,ym,y,x,i) 99.5% (moves i too). Register-only: permuter candidate [2026-12-13: task_destroy(a), menu_updateItemExit(a) pass the task explicitly (passthrough census; score unchanged)] */
#include "symbols.h"

typedef struct { int pad[4]; unsigned char *p; } S352b30;
typedef struct { unsigned short s[6]; } E352b30;
extern E352b30 g_3d9700[];
extern E352b30 g_3d970c, g_3d9718, g_3d9778;
extern int g_3d9800[];
extern void menu_updateItemExit(void *a);
extern void gfx_drawUiPart(E352b30 *, int, int);
extern void gfx_drawUiPartSizedZAlpha(E352b30 *, int, int, int, int, int, int);
extern void gfx_drawUiPartZAlpha(E352b30 *, int, int, int, int);
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);

/* FUN_00352b30 0x352B30, 656 bytes */
void FUN_00352b30(S352b30 *a)
{
    signed char *q;
    int y, x, i, k, ym;
    if (g_1dde818 == 10) {
        task_destroy(a);
        return;
    }
    menu_updateItemExit(a);
    q = (signed char *)a->p;
    x = *(short *)(q + 2);
    y = *(short *)(q + 4);
    switch (q[0]) {
    case 0: case 1: case 2: case 3:
        i = 0;
        ym = y - 16;
        for (; i < 10; i++) {
            k = q[0] * 10 + i;
            gfx_drawUiPart(&g_3d9700[g_3d9800[g_9bec50[k]]], x + i * 48, y);
            FUN_00302ea0(x + i * 48, ym, -22477, 32, 32, (k % 8) * 32, (k / 8) * 32 + 192, 32, 32, 255, 0, 1);
        }
        break;
    case 4:
        if (g_1dde818 == 3) {
            for (i = 0; i < 4; i++) {
                gfx_drawUiPart(&g_3d9700[i + 17], x + i * 64, y);
            }
        } else {
            for (i = 2; i < 4; i++) {
                gfx_drawUiPart(&g_3d9700[i + 17], x + i * 64, y);
            }
        }
        break;
    case 5:
        gfx_drawUiPart(&g_3d9778, x, y);
        gfx_drawUiPartZAlpha(g_3d9700, x, y, -22488, 160);
        gfx_drawUiPartSizedZAlpha(&g_3d970c, x + 32, y, -22488, 64, 32, 160);
        gfx_drawUiPartZAlpha(&g_3d9718, x + 96, y, -22488, 160);
        break;
    }
}
