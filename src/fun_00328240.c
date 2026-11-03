#include "symbols.h"

typedef struct S328240_in { char pad[0xc]; unsigned short flags; } S328240_in;
typedef struct S328240_e { char pad[0x10]; S328240_in *in; } S328240_e;
typedef struct S328240 {
    char pad0[0xd4]; unsigned short flags;
    char pad1[0x6]; short a;
    char pad2[0x6]; short b;
} S328240;

extern S328240_e **FUN_00321f90(int a, int b);
extern void FUN_00323780(int a, int b);

/* fun_00328240 0x328240, 112 bytes */
int FUN_00328240(void *arg)
{
    S328240 *p = (S328240 *)arg;
    S328240_e *e;
    if (p->flags & 0x400) {
        e = *FUN_00321f90(p->b, p->a);
        if (e != 0) {
            e->in->flags |= 0x20;
            FUN_00323780(p->b, p->a);
        }
        return 1;
    }
    return 0;
}
