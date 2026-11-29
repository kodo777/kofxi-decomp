#include "symbols.h"

typedef struct {
    int a;
    int b;
    char pad[6];
    short h;
    char c0, c1, c2, c3, c4;
    char pad2[7];
} E1681a0;

typedef struct {
    char pad[0x3B0];
    E1681a0 e[1];
} S1681a0;

/* actor_clearSlot3B0 0x1681A0, 64 bytes */
/* desc: Zeroes one indexed record in the actor's array at offset 0x3B0. */
void actor_clearSlot3B0(S1681a0 *s, int idx)
{
    E1681a0 *p = (E1681a0 *)((char *)s + 0x3B0) + idx;
    p->c0 = 0;
    p->c1 = 0;
    p->c2 = 0;
    p->c3 = 0;
    p->h = 0;
    p->c4 = 0;
    p->a = 0;
    p->b = 0;
}
