#include "symbols.h"
#include "camera.h"

#define BODY \
    o[0] = o[0] - g_cam.unk_4A; \
    o[9] = o[0]; \
    o[0x1e] = o[0]; \
    o[5] = o[0]; \
    o[7] = o[0];

/* desc: For actors selected by flag bits, subtracts a camera offset from the X position and copies the result into the other X
 * fields. */
void actor_applyCamOffsetX(void *p) {
    short *o = (short *)p;
    unsigned flags = *(unsigned *)((char *)p + 0xdc);
    if (flags & 0x8300) {
        if (g_92ef50 & 4) {
            BODY
        }
    } else if (flags & 0x40000) {
        if (g_92ef50 & 8) {
            BODY
        }
    } else if ((g_92ef50 & 8) && !(*((unsigned char *)p + 0x438) & 0x80) && *(short *)(*(char **)((char *)p + 0x5dc) + 0x20) != 0) {
        BODY
    }
}
