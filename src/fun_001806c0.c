#include "symbols.h"

typedef struct KEnt {
    unsigned char a, b, c, d;
    int e;
    struct KObj *f;
    unsigned char g;
} KEnt;

typedef struct KObj {
    char pad[0xdc];
    struct KObj *link;
    char pad2[0x518 - 0xe0];
    struct KObj *p518, *p51c;
    KEnt ent;
} KObj;

extern KObj *side_getPointActor(KObj *p);

/* actor_initDefaultContact 0x1806C0, 128 bytes */
/* desc: Fills the actor's contact record with default values aimed at a side's point actor. */
void actor_initDefaultContact(KObj *s)
{
    KEnt *e = &s->ent;
    KObj *r = side_getPointActor(s->link);
    e->a = 1;
    e->b = 0x35;
    e->d = 0;
    e->f = r;
    e->e = (int)r->link;
    e->g = 5;
    if (s->p518 == 0) s->p518 = r;
    if (s->p51c == 0) s->p51c = r;
}
