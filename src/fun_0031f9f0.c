#include "symbols.h"
#include "camera.h"

extern int side_getMemberField10(int side, int member);

/* cam_getMembersScrollStepY 0x31F9F0, 336 bytes */
/* desc: Returns the Y scroll step, clamped to 16 either way, toward a height derived from the highest member on screen (smallest
 * Y); the camera task adds it to scrollY in the default Y mode. */
int cam_getMembersScrollStepY(void)
{
    int i, j;
    short minY = 672;
    int d;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            char *p = (char *)side_getMemberField10(i, j);
            if (p != 0 && !(*(unsigned char *)(p + 0x8c) & 4) && !(*(int *)(p + 0x494) & 1)) {
                short y = *(short *)(p + 2);
                if (y < minY) {
                    minY = y;
                }
            }
        }
    }
    if (minY < 672) {
        d = (g_stage.h - 480) - ((672 - minY) / 4) - (*(short *)&g_cam.scrollY);
        if (d > 16) {
            d = 16;
        } else if (d < -16) {
            d = -16;
        }
    } else {
        d = 672 - (*(short *)&g_cam.scrollY);
        if (d > 16) {
            d = 16;
        } else if (d < -16) {
            d = -16;
        }
    }
    return d;
}
