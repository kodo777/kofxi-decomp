#include "symbols.h"
extern int FUN_0019c130();   /* K&R-style: its definition (0x19C130) takes the image and the texture list as pointers, passed here as ints */

/* gfx_stepUploadMesImage 0x19C060, 160 bytes */
/* desc: Once no load is pending, steps the image upload of the loaded message font data and returns 1 when finished. */
int gfx_stepUploadMesImage(int a, int b, int c, int d)
{
    if (file_getLoadStatus(0, 0) == -1) {
        if (FUN_0019c130(g_9bd4e0, a, b, c, d) != 0) {
            return 1;
        }
    }
    return 0;
}
