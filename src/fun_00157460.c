#include "symbols.h"
#include "camera.h"

/* fx_opRecenterFighters 0x157460, 512 bytes */
/* desc: script op: shifts every side member's x by the camera scroll and a stored offset, in steps of 8 */
int fx_opRecenterFighters(int unused, char *p)
{
    int i, j;
    short d;
    short *q;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (g_sides[i].memberPtr[j] != 0) {
                q = *(short **)((char *)g_sides[i].memberPtr[j] + 0x10);
                q[0] = q[0] - g_cam.s40;
                q[5] = q[0];
            }
        }
    }
    if (!(math_fabsf(*(short *)(p + 0x5ec)) < 8.0f)) {
        d = 8.0f * (*(short *)(p + 0x5ec) / math_fabsf(*(short *)(p + 0x5ec)));
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
                if (g_sides[i].memberPtr[j] != 0) {
                    q = *(short **)((char *)g_sides[i].memberPtr[j] + 0x10);
                    q[0] = q[0] - d;
                    q[5] = q[0];
                }
            }
        }
        g_cam.viewLeft = -400;
        g_cam.viewRight = 400;
        *(short *)(p + 0x5ec) = *(short *)(p + 0x5ec) - d;
    } else {
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (g_sides[i].memberPtr[j] != 0) {
                q = *(short **)((char *)g_sides[i].memberPtr[j] + 0x10);
                q[0] = q[0] - *(short *)(p + 0x5ec);
                q[5] = q[0];
            }
        }
    }
    g_cam.s40 = 0;
    g_cam.viewLeft = -400;
    g_cam.viewRight = 400;
    *(short *)(p + 0x5ec) = 0;
    return 1;
    }
    return 0x80;
}
