#include "symbols.h"

extern unsigned short g_3d9784[];
extern unsigned short g_3d9790[];
extern void gfx_drawUiPartZ(unsigned short *, int, int, int);

/* fun_00352ee0 0x352EE0, 96 bytes */
/* desc: Draws the two-part challenge mode title in the menu header. */
void scene_ChallengeSelectDrawHeader(int a, int b)
{
    gfx_drawUiPartZ(g_3d9784, a, b, -22457);
    gfx_drawUiPartZ(g_3d9790, a + 256, b, -22457);
}
