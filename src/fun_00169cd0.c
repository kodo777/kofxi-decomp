#include "symbols.h"
extern void pad_resetSlot(int a, int b);
extern int pad_getSlotBufferedInput(int a, int b, int c);
extern void actor_resetMoveState(char *p);
extern void actor_startPartnerAnim(char *p);
extern int actor_checkCmdButtons(char *o, short *b);

/* actor_checkThrowEscape 0x169CD0, 464 bytes */
int actor_checkThrowEscape(o)
char *o;
{
    int h = actor_getPadSlot(*(int *)(o + 0xdc));
    char *t = *(char **)(o + 0x51c);
    if ((*(int *)(o + 0x494) & 1) && t && !(*(unsigned short *)(o + 0x3a4) & 0x100) && (*(int *)(t + 0x498) & 0x4000)) {
        if (*(unsigned char *)(o + 0x287) & 4) {
            pad_resetSlot(h, 4);
            *(short *)(o + 0x50c) = 0x120;
            *(short *)(t + 0x50c) = 0x122;
            *(short *)(t + 0xf0) = 0x122;
            actor_resetMoveState(o);
            actor_resetMoveState(t);
            actor_startPartnerAnim(t);
            return 0x120;
        }
        if (!(*(int *)(o + 0x49c) & 0x40000000)) {
            int n = (unsigned short)pad_getSlotBufferedInput(h, 5, 0);
            int i;
            short buf[22];
            for (i = 0; i < n; i++) {
                int j;
                char *p;
                ((char *)buf)[0x28] = i;
                for (j = 0, p = t; j < 2; j++, p += 0x1c) {
                    buf[4] = *(unsigned short *)(p + 0x3c6);
                    buf[3] = buf[4];
                    buf[2] = *(unsigned char *)(p + 0x3c8);
                    buf[7] = 2;
                    buf[6] = 0;
                    if (*(unsigned short *)(p + 0x3ba) == *(unsigned short *)(t + 0xec)) {
                        if (actor_checkCmdButtons(o, buf)) {
                            pad_resetSlot(h, 4);
                            *(short *)(o + 0x50c) = 0x120;
                            *(short *)(t + 0x50c) = 0x122;
                            *(short *)(t + 0xf0) = 0x122;
                            actor_resetMoveState(o);
                            actor_resetMoveState(t);
                            actor_startPartnerAnim(t);
                            return 0x120;
                        }
                    }
                }
            }
        }
    }
    return 0xffff;
}
