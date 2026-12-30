#include "symbols.h"

typedef struct Fun1902f0Work {
    char pad00[8];
    int side;                  /* 0x08 */
    char pad0c[0xb8 - 0xc];
    unsigned char state;       /* 0xB8 */
    unsigned char sel;         /* 0xB9 */
} Fun1902f0Work;

typedef struct Fun1902f0Obj {
    char pad00[0x10];
    Fun1902f0Work *work;
} Fun1902f0Obj;

/* hud_hpBarCtrlTask 0x1902F0, 704 bytes */
/* desc: Per-side HPBAR task that starts the life bar's director controls for the side's team size and state. */
void hud_hpBarCtrlTask(Fun1902f0Obj *obj)
{
    Fun1902f0Work *w = obj->work;

    if (g_sides[w->side].flags0c & 0x20) {
        w->state = 0x20;
    }
    switch (w->state) {
    case 0:
        if (w->side != 0) {
            if (g_sides[w->side].b05 == 1) {
                w->sel = 0x38;
            } else {
                w->sel = 0x30;
            }
            director_createCtrlTask(w->sel, 1, 2);
        } else {
            if (g_sides[w->side].b05 == 1) {
                w->sel = 0x36;
            } else {
                w->sel = 0x2B;
            }
            director_createCtrlTask(w->sel, 1, 2);
        }
        w->state = 1;
    case 1:
        if (director_isCtrlDone(w->sel, 2) != 0) {
            w->state = 1;
        }
        break;
    case 0x10:
        if (w->side != 0) {
            if (g_sides[w->side].b05 == 1) {
                director_createCtrlTask(0x39, 1, 2);
            } else {
                director_createCtrlTask(0x31, 1, 2);
            }
        } else {
            if (g_sides[w->side].b05 == 1) {
                director_createCtrlTask(0x37, 1, 2);
            } else {
                director_createCtrlTask(0x2C, 1, 2);
            }
        }
        w->state = 0x11;
        break;
    case 0x11:
        break;
    case 0x20:
        if (w->side != 0) {
            director_createCtrlTask(0x31, 1, 2);
            director_createCtrlTask(0x32, 1, 2);
            director_createCtrlTask(0x33, 1, 2);
            director_createCtrlTask(0x34, 1, 2);
        } else {
            director_createCtrlTask(0x2C, 1, 2);
            director_createCtrlTask(0x2D, 1, 2);
            director_createCtrlTask(0x2E, 1, 2);
            director_createCtrlTask(0x2F, 1, 2);
        }
        w->state = 0x21;
        break;
    case 0x21:
        break;
    }
}
