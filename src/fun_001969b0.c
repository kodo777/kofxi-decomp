#include "symbols.h"

typedef struct { char pad[0x8c]; unsigned char b8c; } P;
typedef struct { unsigned char pad[4]; unsigned char b4; unsigned char b5; unsigned char b6; } A;
typedef struct {
    char pad[0x58];
    unsigned char b58, b59, b5a, b5b;
    int i5c;
    void *p60;
    unsigned char b64, b65;
} R;
typedef struct {
    unsigned char f0, f1, f2, f3;
    int i4;
    void *p8;
    unsigned char fc, fd;
} S;
typedef struct {
    char pad[0x48];
    S s;
    char pad2[0x90 - 0x58];
    unsigned short h90;
} Q;

extern P *g_9bd178;
extern P *g_9bd0f8;
extern int g_9bd170;
extern int g_9bd0f0;
extern Q *g_9bd148;

/* actor_recordBoxContact 0x1969B0, 304 bytes */
/* desc: Stores both sides' box data and actor pointers into the contact records and marks the current record as hit. */
void actor_recordBoxContact(A *a, A *b) {
    R *r;
    Q *q;
    S *t;
    if (g_9bd178->b8c & 2) a->b5 |= 0x40; else a->b5 &= 0xbf;
    if (g_9bd0f8->b8c & 2) b->b5 |= 0x40; else b->b5 &= 0xbf;
    q = g_9bd148;
    t = &q->s;
    r = (R *)g_9bd0c8;
    r->b58 = 1;
    r->b59 = a->b4;
    r->b5a = a->b5;
    r->b5b = a->b6;
    r->i5c = g_9bd170;
    r->p60 = g_9bd178;
    r->b64 = b->b4;
    r->b65 = b->b5;
    if (!(q->s.f0 & 1)) {
        t->f0 = 1;
        t->f1 = b->b4;
        t->f2 = b->b5;
        t->f3 = b->b6;
        t->i4 = g_9bd0f0;
        t->p8 = g_9bd0f8;
        t->fc = a->b4;
        t->fd = a->b5;
    }
    g_9bd148->h90 |= 1;
}
