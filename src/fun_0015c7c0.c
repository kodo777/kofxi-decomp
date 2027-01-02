#include "symbols.h"

typedef struct E {
    short a;
    struct S *p;
    short b;
    short c;
} E;

typedef struct S {
    char pad0[0x59C];
    unsigned char flags;
    char pad1[0xB];
    unsigned char count;
    char pad2[0x3];
    E e[3];
} S;

typedef struct O {
    char pad[0x10];
    S *s;
} O;

/* fx_deferCommand 0x15C7C0, 96 bytes */
/* desc: Stores an effect command, its task and two arguments in the object's list of up to three, which the handler of command
 * 0x100 runs later. */
void fx_deferCommand(a, o, b, c)   /* K&R-style definition: its caller (0x15C870) calls it unprototyped */
    short a;
    O *o;
    short b;
    short c;
{
    S *s;
    E *e;
    int n;
    if (o != 0) {
        s = o->s;
        n = s->count;
        if (n < 3) {
            s->flags |= 1;
            s->e[n].a = a;
            s->e[n].p = (S *)o;
            s->e[n].b = b;
            s->e[n].c = c;
            s->count++;
        }
    }
}
