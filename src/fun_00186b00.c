#include "symbols.h"
#include "camera.h"

extern void actor_startPartnerAnim(char *p);

/* actor_startAnimIfOffscreen 0x186B00, 160 bytes */
/* desc: Starts animation 87 on the actor when its x position is more than 128 outside the camera view. */
void actor_startAnimIfOffscreen(char *p)
{
    short lo = g_cam.viewLeft - 128;
    short hi = g_cam.viewRight + 128;
    *(unsigned char *)(p + 140) |= 0x30;
    if (*(short *)p < lo) {
        p[246] = 5;
        *(short *)(p + 240) = 87;
        actor_startPartnerAnim(p);
        return;
    }
    if (hi < *(short *)p) {
        p[246] = 5;
        *(short *)(p + 240) = 87;
        actor_startPartnerAnim(p);
    }
}
