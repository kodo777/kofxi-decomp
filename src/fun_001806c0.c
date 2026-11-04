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

extern KObj *FUN_0018a010(KObj *p);

/* FUN_001806c0 0x1806C0, 128 bytes */
void FUN_001806c0(KObj *s)
{
    KEnt *e = &s->ent;
    KObj *r = FUN_0018a010(s->link);
    e->a = 1;
    e->b = 0x35;
    e->d = 0;
    e->f = r;
    e->e = (int)r->link;
    e->g = 5;
    if (s->p518 == 0) s->p518 = r;
    if (s->p51c == 0) s->p51c = r;
}
