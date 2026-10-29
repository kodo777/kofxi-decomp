#include "symbols.h"

typedef struct { short a, b, c; } V3;
typedef struct { char pad[0x1ac]; V3 v[6]; } Slot;

void FUN_0019fe60(int slot) {
    Slot *s = (Slot *)(g_9bdb50 + slot * 0x248);
    char *p = (char *)s;
    int i = 0;
    do {
        Slot *q = (Slot *)p;
        q->v[0].a = 0; q->v[0].b = 0; q->v[0].c = 0;
        i += 5;
        q->v[1].a = 0; q->v[1].b = 0; q->v[1].c = 0;
        q->v[2].a = 0; q->v[2].b = 0; q->v[2].c = 0;
        q->v[3].a = 0; q->v[3].b = 0; q->v[3].c = 0;
        q->v[4].a = 0; q->v[4].b = 0; q->v[4].c = 0;
        p += 30;
    } while (i < 6);
    s->v[i].a = 0;
    s->v[i].b = 0;
    s->v[i].c = 0;
}
