#include "symbols.h"
#include "camera.h"

extern void actor_startPartnerAnim(char *p);

/* FUN_00186b00 0x186B00, 160 bytes */
void FUN_00186b00(char *p)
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
