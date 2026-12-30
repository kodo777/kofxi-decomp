/* NON-MATCHING best attempt: best 99.7%: still only ym(y-16) s4 / k(q[0]*10+i, a compiler temp n68) s3 swapped in case0-3. Parked retry 2026-12-15 tried: y-16 inline without ym (not hoisted, 95.9%), #pragma opt_propagation off (85.3%), opt_common_subs off (96.0%), k = q[0]*10; k += i (99.6%, k still a temp), inline helper cell(k,xp,y,ym) for the body (99.7%, unchanged), inline helper row(q,x,y) for the whole loop with locals i,k,ym (99.4%). k never survives as a user var, so ym (var) is always created before it; needs a way to make ym a temp created after n68, or k a real var. */
#include "symbols.h"
#include "perm.h"

typedef struct { int pad[4]; unsigned char *p; } S352b30;
typedef struct { unsigned short s[6]; } E352b30;
extern E352b30 g_3d9700[];
extern E352b30 g_3d970c, g_3d9718, g_3d9778;
extern int g_3d9800[];
extern void menu_updateItemExit(void *a);
extern void gfx_drawUiPart(E352b30 *, int, int);
extern void gfx_drawUiPartSizedZAlpha(E352b30 *, int, int, int, int, int, int);
extern void gfx_drawUiPartZAlpha(E352b30 *, int, int, int, int);
extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);

/* scene_ChallengeSelectItemTask 0x352B30, 656 bytes */
/* desc: Task that draws one item of the challenge select screen: a row of ten numbered challenge cells or one of the two bottom
 * items. */
void scene_ChallengeSelectItemTask(S352b30 *a)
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
        /* PERM region: ym (y-16) s4 / k temp s3 swapped (target the reverse) */
        PERM_RANDOMIZE(
        i = 0;
        ym = y - 16;
        for (; i < 10; i++) {
            k = q[0] * 10 + i;
            gfx_drawUiPart(&g_3d9700[g_3d9800[g_9bec50[k]]], x + i * 48, y);
            gfx_queueUiQuad(x + i * 48, ym, -22477, 32, 32, (k % 8) * 32, (k / 8) * 32 + 192, 32, 32, 255, 0, 1);
        }
        )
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
