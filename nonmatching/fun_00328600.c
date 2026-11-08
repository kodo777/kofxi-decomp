/* NON-MATCHING best attempt: best 99.3%: only v0/v1 swap in 't->f10->f1A = p->fE2' (target ptr in v1, value in v0); tried local ptr, local value, decl order, int id with &0xffff, case order 0/1 before 2 */
#include "symbols.h"

typedef struct T328600c { char pad[0x1A]; unsigned short f1A; } T328600c;
typedef struct T328600b { char pad[0x10]; T328600c *f10; } T328600b;
typedef struct T328600 {
    char pad0[0x10]; float f10;
    char pad1[0xD4 - 0x14]; unsigned short fD4;
    char pad2[0xDC - 0xD6]; short fDC;
    short pad3; unsigned short fE0; unsigned short fE2; unsigned short fE4;
} T328600;

extern void FUN_00322eb0(int a, int b, int c, float d, float e);

/* FUN_00328600 0x328600, 256 bytes */
int FUN_00328600(unsigned short *a, T328600 *p)
{
    int id;
    T328600c *q;
    T328600b *t;
    unsigned short v;
    FUN_00328240(p);
    p->fD4 &= 0xf87f;
    p->fD4 |= 0x400;
    id = *a;
    switch (p->fE0) {
    case 0:
    case 1:
        t = (T328600b *)FUN_00323890(id & 0xffff, p->fE0, p->fDC);
        if (t) {
            v = p->fE2;
            q = t->f10;
            q->f1A = v;
            p->fE4 = id;
        }
        break;
    case 2:
        t = (T328600b *)FUN_00323890(id & 0xffff, p->fE0, p->fDC);
        if (t) {
            FUN_00322eb0(id, p->fE0,p->fDC, p->f10, 0.001f);
            v = p->fE2;
            q = t->f10;
            q->f1A = v;
            p->fE4 = id;
        }
        break;
    }
    return 1;
}
