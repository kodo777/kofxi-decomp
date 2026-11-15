/* NON-MATCHING best attempt: best 92.8%: tA/tB/tC index expr scheduling (sp-offset adds) and g_sides.b05 address order differ in cases 1/2, 16 bytes short (s2 stride reg missing in case 2 loop), local init tables land in @N not original .data 0x35dac8 (unaligned start, needs infra). Tried 2D g_415c30[side][i], switch order 0,1,2,3,0x30, signed char cast on g_4158a0, hoisted p/r locals */
#include "symbols.h"
#include "scene.h"

typedef struct SlotIn {
    char pad0;
    signed char b1;
    signed char b2;
    char pad3[5];
    int i8;
    int pad0c;
    int i10;
    int i14;
    char pad18[8];
    int i20;
} SlotIn;

typedef struct SlotObj {
    char pad[0x10];
    SlotIn *in;
} SlotObj;

typedef struct Ctl {
    unsigned char side;
    signed char state;
    char pad2[2];
    int w4;
    unsigned char b8;
} Ctl;

extern SlotObj *g_415c00[];
extern SlotObj *g_415c28[];
extern SlotObj *g_415c30[][3];
extern SlotObj *g_415c48[];
extern int FUN_00323b40(int a, int b);

/* FUN_00137260 0x137260, 1200 bytes */
void FUN_00137260(SlotObj *obj)
{
    unsigned char tA[9] = { 1, 0, 0, 0, 2, 0, 0, 1, 2 };
    int tB[18] = { 14, 14, 14, 17, 17, 16, 21, 19, 20, 43, 43, 43, 46, 46, 45, 50, 48, 49 };
    int tC[18] = { 70, 70, 70, 74, 74, 72, 74, 70, 72, 76, 76, 76, 80, 80, 78, 80, 76, 78 };
    Ctl *c = (Ctl *)obj->in;
    SlotIn *p;
    SlotIn *q;
    SlotIn *r;
    SlotObj *o;
    int i;

    switch (c->state) {
    case 0:
        g_415c28[c->side]->in->b2 = 0;
        g_415c48[c->side]->in->b1 = 0;
        c->state = 1;
        break;
    case 1:
        p = g_415c28[c->side]->in;
        r = g_415c00[c->side]->in;
        if (((signed char *)g_4158a0)[c->side] == 0) {
            r->b1 = tA[p->b1 + g_sides[c->side].b05 * 3 - 3];
        } else {
            r->b1 = -1;
        }
        for (i = 0; i < g_sides[c->side].b05; i++) {
            q = g_415c30[c->side][i]->in;
            if (g_sides[c->side].b0a == 1) {
                if (p->b1 == i) {
                    q->i8 = 6;
                } else {
                    q->i8 = c->side + 1;
                }
            } else {
                q->i8 = c->side + 1;
            }
        }
        if (p->b2 != 0) {
            c->state = 2;
            c->w4 = 0;
        }
        break;
    case 2:
        g_415c48[c->side]->in->b1 = 0x40;
        g_415c00[c->side]->in->b1 = -1;
        for (i = 0; i < g_sides[c->side].b05; i++) {
            o = g_415c30[c->side][i];
            q = o->in;
            q->i8 = -1;
            q->i20 = -1;
            q->i14 = -1;
            q->i10 = -1;
            FUN_00155ca0(o);
        }
        p = g_415c28[c->side]->in;
        if (((signed char *)g_4158a0)[c->side] == 0) {
            c->b8 = tC[c->side * 9 + g_sides[c->side].b05 * 3 + p->b1 - 3];
            FUN_00323890(c->b8, 1, 0);
        }
        c->b8 = tB[c->side * 9 + g_sides[c->side].b05 * 3 + p->b1 - 3];
        FUN_00323890(c->b8, 1, 0);
        c->state = 3;
        break;
    case 3:
        if (FUN_00323b40(c->b8, 0)) {
            c->state = 0x30;
        }
        break;
    case 0x30:
        break;
    }
}
