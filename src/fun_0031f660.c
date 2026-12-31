#include "symbols.h"
#include "actor.h"
#include "camera.h"

extern int side_getMemberField10(int side, int member);

/* cam_getMembersScrollStepX 0x31F660, 912 bytes */
/* desc: Returns the X scroll step, clamped to 16 either way, that the camera takes when members near or past the left and right
 * view edges call for it; the camera task adds it to scrollX in the default X mode. */
int cam_getMembersScrollStepX(void)
{
    int i;
    int j;
    Actor *o;
    int d = 0;
    short y = 672;
    unsigned char f = 0;
    unsigned char g = 255;
    short dl = 0;
    short dr = 0;
    short t;
    short a = 640;
    short b = -640;
    short u;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            o = (Actor *)side_getMemberField10(i, j);
            if (o) {
                if (!(o->flipFlags & 8)) {
                    if ((short)o->anchorPosX < g_cam.viewLeft + 32) {
                        f |= 1;
                        t = (short)o->anchorPosX - (g_cam.viewLeft + 32);
                        if (t < dl) {
                            dl = t;
                        }
                    } else if ((short)o->anchorPosX <= g_cam.viewLeft + 160) {
                        f |= 4;
                        t = (short)o->anchorPosX - (g_cam.viewLeft + 160);
                        if (t < dl) {
                            dl = t;
                        }
                    }
                    if ((short)o->anchorPosX > g_cam.viewRight - 32) {
                        f |= 2;
                        t = (short)o->anchorPosX - (g_cam.viewRight - 32);
                        if (t > dr) {
                            dr = t;
                        }
                    } else if ((short)o->anchorPosX >= g_cam.viewRight - 160) {
                        f |= 8;
                        t = (short)o->anchorPosX - (g_cam.viewRight - 160);
                        if (t > dr) {
                            dr = t;
                        }
                    }
                    if ((short)o->anchorPosX <= g_cam.viewLeft + 160) {
                        f |= 16;
                    }
                    if ((short)o->anchorPosX >= g_cam.viewRight - 160) {
                        f |= 32;
                    }
                    u = (short)o->anchorPosX - (g_cam.viewLeft + 32);
                    if (u < a) {
                        a = u;
                    }
                    u = (short)o->anchorPosX - (g_cam.viewRight - 32);
                    if (u > b) {
                        b = u;
                    }
                }
            }
        }
    }
    if (f & 15) {
        if (a <= 0) {
            g &= ~10;
        }
        if (b >= 0) {
            g &= ~5;
        }
        switch (f & 48) {
        case 48:
            u = a + (b - a) / 2;
            if (u < 0 && (g & 5)) {
                d = u;
            } else if (u > 0 && (g & 10)) {
                d = u;
            }
            break;
        case 16:
            if (b > dl) {
                d = b;
            } else {
                d = dl;
            }
            break;
        case 32:
            if (a < dr) {
                d = a;
            } else {
                d = dr;
            }
            break;
        default:
            d = 0;
            break;
        }
    }
    if (d <= -16) {
        d = -16;
    } else if (d >= 16) {
        d = 16;
    }
    return d;
}
