#include "symbols.h"

typedef struct Obj17a {
    char pad0[0x18];
    unsigned char f18;
    unsigned char f19;
    char pad1a[2];
    int f1c;
    short f20;
    char pad22[2];
    float f24;
    float f28;
    char pad2c[8];
    short f34, f36, f38, f3a, f3c, f3e, f40, f42;
    unsigned char f44, f45;
    short f46, f48;
    char pad4a[0xac - 0x4a];
    unsigned char fac;
    char padad[3];
    int fb0;
    char padb4[4];
    unsigned fb8;
} Obj17a;

typedef short *(*Fn17a)(short *, Obj17a *);
extern Fn17a g_363810[];
extern unsigned char g_9bb581[];

/* result_runScript 0x17A650, 672 bytes */
/* desc: Runs demo script commands through the handler table until one sets the yield flag. */
short *result_runScript(Obj17a *obj)
{
    short *p = *(short **)((char *)obj + 12);
    do {
        p = g_363810[*p](p, obj);
    } while (!(obj->fb8 & 4));
    obj->fb8 &= ~4;
    return p;
}

short *FUN_0017a6c0(short *p, Obj17a *o)
{
    o->f19 = p[1];
    return p + 2;
}

short *FUN_0017a6d0(short *p, Obj17a *o)
{
    o->f20 = p[1];
    return p + 2;
}

short *FUN_0017a6e0(short *p, Obj17a *o)
{
    int i, n;
    o->f1c = p[1] << 12;
    o->f34 = p[2];
    o->f36 = p[3];
    o->f38 = p[4];
    o->f3a = p[5];
    o->f24 = p[8];
    o->f28 = p[9];
    o->f46 = p[10];
    o->f48 = p[11];
    o->fac = p[12];
    o->fb0 = p[13];
    o->f40 = p[14];
    o->f42 = p[15];
    o->f3c = p[16];
    o->f3e = p[17];
    o->f18 = 0;
    o->f44 = 0;
    o->f45 = 0;
    g_9bb580[o->f19 * 2] = 0;
    o->fb8 &= ~0x40;
    if (o->f19 == (n = g_9bb570)) {
        g_9bb570 = n - 1;
        for (i = 0; i < g_9bb570; i++) {
            if (((signed char *)g_9bb580)[i * 2] == 1) {
                g_9bb570 = i;
                break;
            }
        }
    }
    g_9bb578 = 1;
    return p + 18;
}

short *FUN_0017a820(short *p, Obj17a *o)
{
    o->f38 = o->f38 + p[1];
    o->f24 = o->f24 + p[1];
    o->f34 = o->f34 + p[2];
    o->f28 = o->f28 + p[2];
    return p + 3;
}

short *FUN_0017a880(short *p, Obj17a *o)
{
    o->f46 = p[1];
    o->f48 = p[2];
    o->f3c = p[3];
    o->f3e = p[4];
    return p + 5;
}

short *FUN_0017a8b0(short *p, Obj17a *o)
{
    o->fac = p[1];
    g_9bb581[o->f19 * 2] =o->fac;
    return p + 2;
}

short *FUN_0017a8e0(short *p, Obj17a *o)
{
    o->fb0 = p[1];
    return p + 2;
}
