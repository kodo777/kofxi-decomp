#include "symbols.h"

typedef struct { unsigned char a, b, c, d; int e; int f; unsigned char g, h; } Sw;
typedef struct Obj {
    char pad0[0x35c];
    union {
        struct { Sw s0; Sw s1; } sw;
        struct { char p[8]; struct Obj *other; } o;
    } u;
    short h37c, h37e;
    char pad1[1];
    unsigned char b381;
    char pad2[0x3a6 - 0x382];
    unsigned char b3a6;
} Obj;

#define SWAP(o) do { \
    unsigned char ta = (o)->u.sw.s0.a, tb = (o)->u.sw.s0.b, tc = (o)->u.sw.s0.c, td = (o)->u.sw.s0.d; \
    int te = (o)->u.sw.s0.e, tf = (o)->u.sw.s0.f; \
    unsigned char tg = (o)->u.sw.s0.g, th = (o)->u.sw.s0.h; \
    (o)->u.sw.s0.a = (o)->u.sw.s1.a; (o)->u.sw.s0.b = (o)->u.sw.s1.b; \
    (o)->u.sw.s0.c = (o)->u.sw.s1.c; (o)->u.sw.s0.d = (o)->u.sw.s1.d; \
    (o)->u.sw.s0.e = (o)->u.sw.s1.e; (o)->u.sw.s0.f = (o)->u.sw.s1.f; \
    (o)->u.sw.s0.g = (o)->u.sw.s1.g; (o)->u.sw.s0.h = (o)->u.sw.s1.h; \
    (o)->u.sw.s1.a = ta; (o)->u.sw.s1.b = tb; (o)->u.sw.s1.c = tc; (o)->u.sw.s1.d = td; \
    (o)->u.sw.s1.e = te; (o)->u.sw.s1.f = tf; (o)->u.sw.s1.g = tg; (o)->u.sw.s1.h = th; \
} while (0)

/* actor_swapLinkRoles 0x197E00, 384 bytes */
/* desc: marks a member and its linked actor and exchanges their link records and related fields */
int actor_swapLinkRoles(int a, int b)
{
    Obj *a0 = (Obj *)g_sides[a].memberPtr[b];
    Obj *v1;
    short h;
    unsigned char c;
    a0 = *(Obj **)((char *)a0 + 0x10);
    a0->b3a6 = 0xff;
    v1 = a0->u.o.other;
    v1->b3a6 = 0xff;
    SWAP(v1);
    SWAP(a0);
    h = a0->h37c; a0->h37c = v1->h37c; v1->h37c = h;
    h = a0->h37e; a0->h37e = v1->h37e; v1->h37e = h;
    c = a0->b381; a0->b381 = v1->b381; v1->b381 = c;
    return 0;
}
