#include "symbols.h"
#include "camera.h"

/* bullet_isPastBottomEdge 0x143280, 112 bytes */
/* desc: Returns 1 when an object with negative y velocity is past the bottom margin of the stage or camera. */
int bullet_isPastBottomEdge(short *p, int a, unsigned short b)
{
    if (*(int *)((char *)p + 0x1c) < 0) {
        if (a != 0) {
            if (!(p[1] < g_stage.marginBottom - b)) {
                return 1;
            }
        } else {
            if (!(p[1] < g_cam.marginBottom - b)) {
                return 1;
            }
        }
    }
    return 0;
}
