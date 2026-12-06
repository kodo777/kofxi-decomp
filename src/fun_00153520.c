#include "symbols.h"
#include "camera.h"

#define BODY \
    p->posX = p->posX - g_cam.unk_4A; \
    p->anchorPosX = p->posX; \
    p->activePosX = p->posX; \
    p->prevPosX = p->posX; \
    p->movedPosX = p->posX;

/* desc: For actors selected by flag bits, subtracts a camera offset from the X position and copies the result into the other X
 * fields. */
void actor_applyCamOffsetX(Actor *p) {
    unsigned flags = p->id;
    if (flags & 0x8300) {
        if (g_92ef50 & 4) {
            BODY
        }
    } else if (flags & 0x40000) {
        if (g_92ef50 & 8) {
            BODY
        }
    } else if ((g_92ef50 & 8) && !(p->scriptCtrlFlags & 0x80) && *(short *)((char *)p->bulletTask + 0x20) != 0) {
        BODY
    }
}
