#include "symbols.h"

typedef struct {
    short s0, s2;
    int pad4, w8, wC, w10, w14, w18, w1C;
    char b20, b21;
    int w24, w28, pad2C, w30, w34, w38, w3C;
    short s40, s42;
    int w44, w48;
} Obj321c20;

/* obj_paramClear 0x321C20, 96 bytes */
/* desc: Zeroes the script motion parameter block of a newly created object. */
void obj_paramClear(Obj321c20 *p)
{
    p->s0 = 0;
    p->s2 = 0;
    p->w8 = 0;
    p->wC = 0;
    p->w10 = 0;
    p->w14 = 0;
    p->w18 = 0;
    p->w1C = 0;
    p->w30 = 0;
    p->w34 = 0;
    p->w24 = 0;
    p->w28 = 0;
    p->b20 = 0;
    p->b21 = 0;
    p->s40 = 0;
    p->s42 = 0;
    p->w44 = 0;
    p->w48 = 0;
    p->w38 = 0;
    p->w3C = 0;
}
