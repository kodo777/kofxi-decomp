#include "symbols.h"

/* stage_applyAlphaAnim 0x30C780, 2864 bytes */
/* desc: Scales three per-triangle vertex words (apparently alpha) in a stage model's packet by the current frame's float factor. */
void stage_applyAlphaAnim(int *a)
{
    int *obj = (int *)a[8];
    if (((int *)obj[4])[0x158 / 4] != 0) {
        unsigned int i;
        unsigned int n;
        unsigned int *src;
        unsigned int *dst;
        float scale;
        scale = ((float *)a[12])[obj[44]];
        dst = (unsigned int *)(obj[46] + 16);
        src = (unsigned int *)a[11];
        n = a[9];
        for (i = 0; i < n; i++) {
            dst[3] = (unsigned int)(scale * src[0]);
            dst[15] = (unsigned int)(scale * src[1]);
            dst[27] = (unsigned int)(scale * src[2]);
            src += 3;
            dst += 36;
        }
    }
}
