#include "symbols.h"

/* actor_clearTimerBlock 0x189C20, 176 bytes */
/* desc: Zeroes the actor's block of timers and counters from 0x4a6 to 0x4ee. */
void actor_clearTimerBlock(char *p)
{
    int i;
    char *q;
    *(short *)(p + 0x4a6) = 0;
    *(short *)(p + 0x4a8) = 0;
    *(short *)(p + 0x4aa) = 0;
    *(short *)(p + 0x4ac) = 0;
    *(short *)(p + 0x4ae) = 0;
    *(short *)(p + 0x4b0) = 0;
    *(short *)(p + 0x4b2) = 0;
    *(short *)(p + 0x4b4) = 0;
    *(short *)(p + 0x4b6) = 0;
    *(short *)(p + 0x4b8) = 0;
    *(short *)(p + 0x4ba) = 0;
    *(short *)(p + 0x4bc) = 0;
    *(short *)(p + 0x4be) = 0;
    *(short *)(p + 0x4c0) = 0;
    *(short *)(p + 0x4c2) = 0;
    *(short *)(p + 0x4c4) = 0;
    *(short *)(p + 0x4c6) = 0;
    *(short *)(p + 0x4c8) = 0;
    *(short *)(p + 0x4ca) = 0;
    *(short *)(p + 0x4cc) = 0;
    *(short *)(p + 0x4ce) = 0;
    *(short *)(p + 0x4d0) = 0;
    *(short *)(p + 0x4d2) = 0;
    *(short *)(p + 0x4d4) = 0;
    *(short *)(p + 0x4d6) = 0;
    *(short *)(p + 0x4d8) = 0;
    i = 0;
    q = p;
    do {
        *(short *)(q + 0x4da) = 0;
        i++;
        *(short *)(q + 0x4dc) = 0;
        *(short *)(q + 0x4de) = 0;
        q += 6;
    } while (i < 2);
    p[0x4e6] = 0;
    p[0x4e7] = 0;
    p[0x4e8] = 0;
    p[0x4e9] = 0;
    p[0x4ea] = 0;
    p[0x4eb] = 0;
    *(short *)(p + 0x4ec) = 0;
    *(short *)(p + 0x4ee) = 0;
}
