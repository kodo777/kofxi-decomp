#include "symbols.h"
#include "camera.h"

extern char *side_getMemberActor(int p);
extern void actor_resetSlots3B0(char *o);
extern void actor_startPartnerAnim(char *o);
extern void actor_updateFlagHandlers(char *o);

/* FUN_00186d40 0x186D40, 208 bytes */
void FUN_00186d40(char *a)
{
    char *o = side_getMemberActor(*(int *)(*(char **)(a + 16) + 220));
    short x;
    FUN_00186e70(o);
    *(unsigned short *)(o + 932) |= 0x20;
    actor_resetSlots3B0(o);
    *(int *)(o + 624) |= 4;
    *(unsigned char *)(o + 140) |= 0x3c;
    x = *(short *)o;
    if (x < g_cam.viewLeft) {
        *(short *)o = g_cam.viewLeft - 320;
    } else if (g_cam.viewRight < x) {
        *(short *)o = g_cam.viewRight + 320;
    }
    if (*(unsigned short *)(o + 242) != 0xffff) {
        *(unsigned short *)(o + 240) = *(unsigned short *)(o + 242);
        actor_startPartnerAnim(o);
    }
    actor_updateFlagHandlers(o);
}
