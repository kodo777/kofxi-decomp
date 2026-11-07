#include "symbols.h"

typedef struct S158800 { char pad[0xdc]; unsigned dc; char pad2[0x5a0 - 0xe0]; int f5a0; } S158800;
typedef struct O158800 { char pad[0x10]; S158800 *p; } O158800;
typedef struct E158800 { int v; char pad[0x20]; } E158800;
typedef struct A158800 { short a; char pad[6]; short b; } A158800;

extern E158800 g_9b4084[];
extern O158800 *FUN_00164aa0(O158800 *, int, void *, int, int, int);
extern void FUN_001586b0(void);

/* FUN_00158800 0x158800, 176 bytes */
void FUN_00158800(int a0, O158800 *o, A158800 *a)
{
    S158800 *s = o->p;
    int v = (a->a << 16) + a->b;
    O158800 *r = FUN_00164aa0(o, 0, FUN_001586b0, 0, 0, 0);
    if (r) {
        S158800 *t = r->p;
        unsigned d = s->dc & 0x3f;
        t->dc = d;
        d |= 0x10000;
        t->dc = d;
        g_9b4084[(d & 0xc) >> 2].v = v;
        t->f5a0 = s->f5a0;
    }
}
