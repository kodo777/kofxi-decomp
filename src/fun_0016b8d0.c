#include "symbols.h"

extern int FUN_00189e50(int);
extern void FUN_0017ec50(void *, int);
extern void FUN_00141b90(void *);
extern void FUN_0016b500(void *);

typedef struct { char p0[0xdc]; int a; char p1[0x270 - 0xe0]; unsigned b; char p2[0x48c - 0x274]; unsigned c; } S16b8d0;

/* FUN_0016b8d0 0x16B8D0, 160 bytes */
void FUN_0016b8d0(int *arg)
{
    S16b8d0 *o = (S16b8d0 *)arg[4];
    int i;
    FUN_0016b500(o);
    o->c &= 0xA0800002;
    o->c |= 0x20000002;
    o->b &= 0x600;
    i = FUN_00189e50(o->a) & 0xff;
    g_9bdb57[i * 0x248] = 0;
    FUN_0017ec50(o, i);
    FUN_00141b90(o);
}
