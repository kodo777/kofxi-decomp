#include "symbols.h"

typedef int V4[4];
typedef struct Mdl { char pad0[0x10]; char *p10; char pad14[0xA4]; char *pB8; } Mdl;
typedef struct Ctx { char pad0[0x20]; Mdl *m; char pad24[8]; V4 *tbl; } Ctx;
typedef struct Own { char pad0[8]; Ctx *c; } Own;

/* FUN_0030bf50 0x30BF50, 272 bytes */
void FUN_0030bf50(Own *a, int n)
{
    Ctx *c = a->c;
    V4 *p = c->tbl;
    char *s;
    p += n * 6;
    s = c->m->pB8;
    if (*(int *)(c->m->p10 + 0x158) != 0) {
        FUN_00103ac8(s, p++);
        FUN_00103ac8(s + 0x30, p++);
        FUN_00103ac8(s + 0x60, p++);
        FUN_00103ac8(s + 0x90, p++);
        FUN_00103ac8(s + 0xC0, p++);
        FUN_00103ac8(s + 0xF0, p++);
    } else {
        FUN_00103ac8(s, p++);
        FUN_00103ac8(s + 0x20, p++);
        FUN_00103ac8(s + 0x40, p++);
        FUN_00103ac8(s + 0x60, p++);
        FUN_00103ac8(s + 0x80, p++);
        FUN_00103ac8(s + 0xA0, p++);
    }
}
