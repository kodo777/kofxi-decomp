#include "symbols.h"

/* a UI part: a rectangle of the UI texture (12 bytes) */
typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
    unsigned char z;
    unsigned char pad9[3];
} UiPart334c10;

extern UiPart334c10 g_3d1b10[];
extern UiPart334c10 g_3d2160;
extern UiPart334c10 g_3d216c;
extern unsigned char g_3d1e58[];
extern void gfx_drawUiPart(UiPart334c10 *part, int x, int y);

/* the two digits of n, 0x20 and 0x38 right of x */
static inline void drawDigits(int n, int x, int y)
{
    gfx_drawUiPart(&g_3d1b10[g_3d1e58[n / 10]], x + 0x20, y);
    gfx_drawUiPart(&g_3d1b10[g_3d1e58[n % 10]], x + 0x38, y);
}

/* scene_DisplaySettingsDrawSignedValue 0x334C10, 496 bytes */
/* desc: Draws a signed value as a sign part (none for zero) and two digits. */
void scene_DisplaySettingsDrawSignedValue(signed char k, int x, unsigned int y)
{
    if (k == 0) {
        drawDigits(0, x, y);
    } else if (k > 0) {
        gfx_drawUiPart(&g_3d2160, x, y);
        drawDigits(k, x, y);
    } else {
        gfx_drawUiPart(&g_3d216c, x, y);
        drawDigits(-k, x, y);
    }
}
