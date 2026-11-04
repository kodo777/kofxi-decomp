#include "symbols.h"

extern int FUN_00189e50(int);
extern void FUN_0017ec50(void *, int);
extern void FUN_00141b90(void *);
extern void FUN_0016b500(void *);

typedef struct { char p0[0xdc]; int a; char p1[0x264 - 0xe0]; char d; char p1b[0x270 - 0x265]; unsigned b; char p2[0x48c - 0x274]; unsigned c; } S16bc70;

/* FUN_0016bc70 0x16BC70, 160 bytes */
void FUN_0016bc70(int *arg)
{
    S16bc70 *o = (S16bc70 *)arg[4];
    int i;
    unsigned t;
    FUN_0016b500(o);
    t = o->c & 0x80800020;
    o->c = t;
    o->c = t | 0x20;
    o->b &= 0x600;
    i = FUN_00189e50(o->a) & 0xff;
    g_9bdb57[i * 0x248] = 0;
    FUN_0017ec50(o, i);
    FUN_00141b90(o);
    o->d = 0;
}
