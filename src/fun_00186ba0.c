#include "symbols.h"
#include "camera.h"

extern char *side_getMemberActor(int p);
extern void actor_resetSlots3B0(char *o);
extern void actor_startPartnerAnim(char *o);
extern void actor_updateFlagHandlers(char *o);
extern short actor_checkInterrupts(char *o);
extern void *charRes_get(int);

/* actor_memberEnterFromEdge 0x186BA0, 416 bytes */
/* desc: Moves a side's point actor just outside the view if it is offscreen and starts its next animation. */
void actor_memberEnterFromEdge(char *a)
{
    char *o;
    unsigned char s;
    int t;
    short x;
    short r;
    s = 1;
    o = side_getMemberActor(*(int *)(*(char **)(a + 16) + 220));
    actor_runPreUpdate(o);
    *(unsigned short *)(o + 932) |= 0x20;
    actor_resetSlots3B0(o);
    *(int *)(o + 624) |= 4;
    x = *(short *)o;
    if (x < g_cam.viewLeft) {
        *(short *)o = g_cam.viewLeft - 320;
    } else if (g_cam.viewRight < x) {
        *(short *)o = g_cam.viewRight + 320;
    }
    if (*(int *)(o + 1176) & 0x08000000) {
        t = *(int *)(o + 224);
        *(int *)(o + 228) = t;
        *(unsigned short *)(o + 234) = side_getMemberM01(t) & 0xff;
        *(void **)(o + 156) = charRes_get(*(unsigned short *)(o + 234));
        *(int *)(o + 1176) &= ~0x08000000;
        *(unsigned short *)(o + 240) = *(unsigned short *)(o + 232);
        actor_startPartnerAnim(o);
        s = 0;
    }
    if (s) {
        r = actor_checkInterrupts(o);
        if (r != -1) {
            *(short *)(o + 240) = r;
            actor_startPartnerAnim(o);
            s = 0;
        }
    }
    if (s) {
        r = actor_checkFlagBranches(o);
        if (r != -1) {
            *(short *)(o + 240) = r;
            actor_startPartnerAnim(o);
            s = 0;
        }
    }
    if (s) {
        if (*(unsigned short *)(o + 242) != 0xffff) {
            *(unsigned short *)(o + 240) = *(unsigned short *)(o + 242);
            actor_startPartnerAnim(o);
        }
    }
    actor_updateFlagHandlers(o);
}
