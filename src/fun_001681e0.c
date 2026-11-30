#include "symbols.h"

typedef struct S1681e0 {
    char pad[0x3b0];
    int w3b0;
    int w3b4;
    unsigned short h3b8;
    unsigned short h3ba;
    short h3bc;
    short h3be;
    char b3c0, b3c1, b3c2, b3c3, b3c4;
    char pad5;
    short h3c6;
    char b3c8;
    char pad6[0x1c - 0x19];
} S1681e0;

/* desc: Resets both records of the actor's array at +0x3B0 and the two bytes at +0x3E8. */
void actor_resetSlots3B0(S1681e0 *p) {
    int i;
    *(char *)((char *)p + 0x3e8) = 0;
    *(char *)((char *)p + 0x3e9) = 0;
    for (i = 0; i < 2; i++) {
        S1681e0 *e = (S1681e0 *)((char *)p + i * 0x1c);
        e->b3c0 = 0;
        e->b3c1 = 0;
        e->b3c2 = 0;
        e->b3c3 = 0;
        e->h3be = 0;
        e->b3c4 = 0;
        e->w3b0 = 0;
        e->w3b4 = 0;
        e->h3b8 = 0xffff;
        e->h3ba = 0xffff;
        e->h3bc = 0;
        e->h3c6 = 0;
        e->b3c8 = 0;
    }
}
