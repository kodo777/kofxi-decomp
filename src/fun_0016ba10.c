#include "symbols.h"

extern int FUN_00189e50(int);
extern void FUN_0017ec50(void *, int);
extern void FUN_00141b90(void *);
extern void FUN_0016b500(void *);

typedef struct { char p0[0xdc]; int a; char p1[0x270 - 0xe0]; unsigned b; char p2[0x48c - 0x274]; unsigned c; char p3[0x4fe - 0x490]; short d; } S16ba10;

/* FUN_0016ba10 0x16BA10, 160 bytes */
void FUN_0016ba10(int *arg)
{
    S16ba10 *o = (S16ba10 *)arg[4];
    int i;
    FUN_0016b500(o);
    o->c &= 0x84800000;
    o->c |= 0x04000000;
    o->d = 60;
    o->b &= 0x600;
    i = FUN_00189e50(o->a) & 0xff;
    g_9bdb57[i * 0x248] = 0;
    FUN_0017ec50(o, i);
    FUN_00141b90(o);
}
