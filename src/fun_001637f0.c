#include "symbols.h"
extern int side_getExtraTaskByIndex(unsigned a, unsigned char b);
extern void actor_updateTurnFlag(void *p);
extern int cam_outcode(void *p);

/* actor_partnerTask 0x1637F0, 336 bytes */
/* desc: task state driving the second actor linked through side+0xa8, switching to follow or blink states */
void actor_partnerTask(int *a)
{
    char *s0;
    int v;
    int t;
    short r;
    int r0 = a[4];

    s0 = *(char **)(side_getExtraTaskByIndex(*(unsigned *)(r0 + 220), *(unsigned char *)(r0 + 1521)) + 16);
    side_getMemberTask(*(int *)(s0 + 220));
    actor_updateTurnFlag(s0);
    v = side_getSlot1Actor((*(unsigned int *)(s0 + 220) & 0xc) >> 2);
    if (*(signed char *)(s0 + 1404) >= 0) {
        scene_change(actor_partnerBlinkLoop, (int)a);
    } else {
        if (*(unsigned char *)(((*(unsigned int *)(s0 + 220) & 0x30) >> 4) + v + 4) == 5) {
            if (cam_outcode(s0)) {
                scene_change(actor_partnerFollowTask, (int)a);
                *(int *)(s0 + 624) |= 4;
                *(unsigned short *)(s0 + 932) |= 0x80;
                *(short *)(s0 + 242) = 11;
            }
        } else {
            *(int *)(s0 + 624) &= ~4;
            *(unsigned short *)(s0 + 932) &= 0xff7f;
        }
    }
    actor_partnerHandleContact(s0);
    r = actor_checkFlagBranches(s0);
    if (r != -1) {
        *(unsigned short *)(s0 + 240) = r;
        actor_startExtraAnim((Actor *)(s0));
    } else {
        t = *(unsigned short *)(s0 + 242);
        if (t != 0xffff) {
            *(unsigned short *)(s0 + 240) = t;
            actor_startExtraAnim((Actor *)(s0));
        }
    }
}
