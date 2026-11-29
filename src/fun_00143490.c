#include "symbols.h"
#include "camera.h"


/* bullet_isPastTopEdge 0x143490, 112 bytes */
/* desc: Returns 1 when an object with positive y velocity is past the top margin of the stage or camera. */
int bullet_isPastTopEdge(short *p, int flag, unsigned short n)
{
    if (*(int *)((char *)p + 0x1c) > 0) {
        if (flag != 0) {
            if (p[1] <= g_stage.marginTop + n) {
                return 1;
            }
        } else {
            if (p[1] <= g_cam.marginTop + n) {
                return 1;
            }
        }
    }
    return 0;
}
