#include "symbols.h"
#include "camera.h"

/* FUN_001432f0 0x1432F0, 208 bytes */
int FUN_001432f0(short *p, int a, unsigned short n)
{
    if (((unsigned char *)p)[0x8c] & 2) {
        if (a) {
            if (*p <= g_stage.marginLeft + n) return 1;
        } else {
            if (*p <= g_cam.marginLeft + n) return 1;
        }
    } else {
        if (a) {
            if (*p >= g_stage.marginRight - n) return 1;
        } else {
            if (*p >= g_cam.marginRight - n) return 1;
        }
    }
    return 0;
}
