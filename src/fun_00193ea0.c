#include "symbols.h"

typedef struct { short a, b, c, d; } Ent193;

/* desc: Clears the actor's hit records, box data, hit timers and flags during common work setup. */
void actor_resetHitWork(unsigned char *p)
{
    int i = 0;
    unsigned char *q = p;

    p[0x35d] = 0;
    p[0x35f] = 0;
    p[0x35c] = 0;
    p[0x36d] = 0;
    p[0x36f] = 0;
    p[0x36c] = 0;
    *(short *)(p + 0x37c) = 0;
    *(short *)(p + 0x37e) = 0;
    p[0x380] = 0;
    p[0x381] = 0;
    do {
        *(short *)(q + 0x382) = 0;
        i++;
        *(short *)(q + 0x384) = 0;
        *(short *)(q + 0x386) = 0;
        *(short *)(q + 0x388) = 0;
        q += 6;
    } while (i < 4);
    *(short *)(p + 0x39a) = 0;
    *(short *)(p + 0x39c) = 0;
    p[0x39e] = 0;
    p[0x39f] = 0;
    p[0x3a0] = 0;
    p[0x3a1] = 0;
    p[0x3a2] = 0;
    *(unsigned short *)(p + 0x3a4) = 0;
    *(unsigned short *)(p + 0x3a4) |= 0x20;
    p[0x3a6] = 0;
}
