#include "symbols.h"

extern int FUN_00189e50(int);
extern void FUN_0017ec50(void *, int);
extern void FUN_00141b90(void *);
extern void FUN_0016b500(void *);

typedef struct { char p0[0xdc]; int a; char p1[0x270 - 0xe0]; unsigned b; char p2[0x48c - 0x274]; unsigned c; char p3[0x500 - 0x490]; short d; } S16c710;

/* FUN_0016c710 0x16C710, 160 bytes */
void FUN_0016c710(int *arg)
{
    S16c710 *o = (S16c710 *)arg[4];
    int i;
    unsigned t;
    FUN_0016b500(o);
    t = o->c & 0x80801000;
    o->c = t;
    o->c = t | 0x1000;
    o->d = 1;
    o->b &= 0x600;
    i = FUN_00189e50(o->a) & 0xff;
    g_9bdb57[i * 0x248] = 0;
    FUN_0017ec50(o, i);
    FUN_00141b90(o);
}
