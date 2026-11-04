/* NON-MATCHING best attempt: best 90.5%: target keeps -1 in v0 (hoisted li before bd/be stores, temps in v1) with sw in b delay slot of 1st branch; ours uses v0 temps, li v1 at tail. Tried tail dup, common tail, param reuse for rec (a0), s28 hoist */
#include "symbols.h"

typedef struct { unsigned short w0, w2, w4, w6, w8, wA, wC; } F328440Rec;
typedef struct {
    unsigned short idx; char pad0[0x1a]; unsigned char f1c; char pad1[3];
    float f20, f24; short s28; char pad2[0x93];
    unsigned char bd, be, bf, c0; char pad3[7]; F328440Rec *tbl;
    char pad4[0x6c]; int i138;
} F328440Obj;

/* FUN_00328440 0x328440, 352 bytes */
int FUN_00328440(F328440Rec *r, F328440Obj *o)
{
    r = &o->tbl[o->idx];
    if (r->w0 != 0) {
        o->f1c = 0xff;
        o->f20 = r->wA;
        o->f24 = r->wC;
        o->bd = r->w6;
        o->be = r->w8;
        o->bf = (r->w4 >> 8) & 0xf;
        o->c0 = (r->w4 >> 12) & 0xf;
        o->s28 = 0;
    } else {
        o->f1c = 0xff;
        o->f20 = r->wA;
        o->f24 = r->wC;
        o->s28 = 0;
    }
    o->i138 = -1;
    return 0;
}
