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
extern int director_isCtrlDone(int a, int b);

/* scene_LeaderSelectSideDirectorTask 0x137260, 1200 bytes */
/* desc: Per-side leader select task that highlights the member under the cursor and, once the leader is confirmed, removes the
 * member tasks and starts the picked leader's director controls. */
void scene_LeaderSelectSideDirectorTask(SlotObj *obj)
{
    unsigned char tA[3][3] = { { 1, 0, 0 }, { 0, 2, 0 }, { 0, 1, 2 } };
    int tB[2][3][3] = { { { 14, 14, 14 }, { 17, 17, 16 }, { 21, 19, 20 } }, { { 43, 43, 43 }, { 46, 46, 45 }, { 50, 48, 49 } } };
    int tC[2][3][3] = { { { 70, 70, 70 }, { 74, 74, 72 }, { 74, 70, 72 } }, { { 76, 76, 76 }, { 80, 80, 78 }, { 80, 76, 78 } } };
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
            r->b1 = tA[g_sides[c->side].b05 - 1][p->b1];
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
        p = g_415c48[c->side]->in;
        p->b1 = 0x40;
        p = g_415c00[c->side]->in;
        p->b1 = -1;
        for (i = 0; i < g_sides[c->side].b05; i++) {
            o = g_415c30[c->side][i];
            q = o->in;
            q->i8 = -1;
            q->i20 = -1;
            q->i14 = -1;
            q->i10 = -1;
            task_destroy(o);
        }
        p = g_415c28[c->side]->in;
        if (((signed char *)g_4158a0)[c->side] == 0) {
            c->b8 = tC[c->side][g_sides[c->side].b05 - 1][p->b1];
            director_createCtrlTask(c->b8, 1, 0);
        }
        c->b8 = tB[c->side][g_sides[c->side].b05 - 1][p->b1];
        director_createCtrlTask(c->b8, 1, 0);
        c->state = 3;
        break;
    case 3:
        if (director_isCtrlDone(c->b8, 0)) {
            c->state = 0x30;
        }
        break;
    case 0x30:
        break;
    }
}
