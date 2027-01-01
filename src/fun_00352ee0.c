#include "symbols.h"

extern UiPart g_3d9700[];          /* the challenge select screen's UI parts */
extern void gfx_drawUiPartZ(UiPart *, int, int, int);

/* fun_00352ee0 0x352EE0, 96 bytes */
/* desc: Draws the two-part challenge mode title in the menu header. */
void scene_ChallengeSelectDrawHeader(int a, int b)
{
    gfx_drawUiPartZ(&g_3d9700[11], a, b, -22457);
    gfx_drawUiPartZ(&g_3d9700[12], a + 256, b, -22457);
}
