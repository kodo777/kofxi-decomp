#include "symbols.h"

extern unsigned char g_9cb246;
extern int g_9bdb8c, g_9bddd0, g_9bddd4;

/* gfx_setScreenSizeByMode 0x33A8D0, 128 bytes */
void gfx_setScreenSizeByMode(void)
{
    switch (g_9cb246) {
    case 1:
        g_9bdb8c = 224;
        g_9bddd4 = 224;
        break;
    case 2:
    case 3:
        *(int *)g_9bdb88 = 560;
        g_9bddd0 = 560;
        g_9bdb8c = 224;
        g_9bddd4 = 224;
        break;
    }
}
