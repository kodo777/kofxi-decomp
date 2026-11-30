#include "symbols.h"

extern int side_getExtraTaskByIndex(unsigned a, unsigned char b);
extern void FUN_0018b4f0(char *);

/* actor_partnerBlinkLoop 0x163a50, 304 bytes */
/* desc: task state counting down byte +0x57c while toggling flag 4 on the linked actor */
void actor_partnerBlinkLoop(int arg)
{
    char *o;
    short r;
    int t = *(int *)(arg + 16);

    o = *(char **)(side_getExtraTaskByIndex(*(unsigned *)(t + 220), *(unsigned char *)(t + 1521)) + 16);
    side_getMemberTask(*(unsigned *)(o + 220));
    FUN_0018b4f0(o);
    *(unsigned *)(o + 624) |= 4;
    *(unsigned short *)(o + 932) |= 0x80;
    actor_partnerHandleContact(o);
    r = actor_checkFlagBranches(o);
    if (r != -1) {
        *(unsigned short *)(o + 240) = r;
        actor_startExtraAnim((Actor *)(o));
    } else {
        if (*(signed char *)(o + 1404) == 0) {
            *(unsigned *)(o + 624) |= 4;
            *(unsigned short *)(o + 932) |= 0x80;
            if (!(*(unsigned *)(o + 1172) & 0x10000))
                *(unsigned short *)(o + 242) = 11;
            *(unsigned *)(o + 1172) |= 0x10000;
        } else {
            signed char c = *(signed char *)(o + 1404) - 1;
            *(signed char *)(o + 1404) = c;
            if (c & 2)
                *(unsigned *)(o + 624) &= ~4;
            else
                *(unsigned *)(o + 624) |= 4;
        }
        if (*(unsigned short *)(o + 242) != 0xffff) {
            *(unsigned short *)(o + 240) = *(unsigned short *)(o + 242);
            actor_startExtraAnim((Actor *)(o));
        }
    }
}
