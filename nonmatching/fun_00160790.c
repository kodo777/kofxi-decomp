/* NON-MATCHING best attempt: best 98.4%: case 2 clamp: target puts sh s6 in bnez delay slot with slti at, ours hoists sh and uses bnezl (+4 bytes). The 5 small helper fns (0x1609D0-0x160BB0) match 100% via switch(case1 first) + int/short locals loaded at top */
#include "symbols.h"

typedef struct Ramp {
    unsigned char b0;
    unsigned char mode;
    unsigned char lo;
    unsigned char hi;
    unsigned char val;
    unsigned char b5;
    short s6;
    short s8;
    short sA;
    short sC;
    short sE;
} Ramp;

typedef struct Chan {
    char pad[0x18];
    int w18, w1c, w20, w24, w28, w2c;
    unsigned char b30, b31;
    char pad2[2];
    int w34, w38, w3c, w40, w44;
} Chan;

/* FUN_00160790 0x160790, 1168 bytes */
int FUN_00160790(Ramp *p)
{
    short a;
    short b;
    short c;
    short d;
    int e;

    switch (p->mode) {
    case 0:
        p->val = 255;
        break;
    case 1:
        if (p->sE < p->lo)
            p->val = 255;
        else if (p->sE < p->lo + p->hi)
            p->val = 0;
        c = p->sE + 1;
        p->sE = c;
        if (c >= p->lo + p->hi)
            p->sE = 0;
        if (p->sE == 0) {
            p->lo += (signed char)(p->s6 >> 8) & 0xff;
            p->s6 += p->sA;
        } else if (p->sE == 0) {
            p->hi += (signed char)(p->s8 >> 8) & 0xff;
            p->s8 += p->sC;
        }
        break;
    case 2:
        d = p->val;
        e = (short)(d + (signed char)(p->s6 >> 8));
        c = p->s6;
        p->s6 = c + p->sA;
        if (e >= 256)
            e = 255;
        if ((short)e < 0)
            e = 0;
        p->val = (short)e;
        break;
    case 3:
        a = p->lo;
        c = p->hi;
        d = p->val;
        e = (short)(d + (signed char)(p->s6 >> 8));
        p->s6 += p->sA;
        if (e < a) {
            e = a;
            p->s6 = -p->s6;
            p->sA = -p->sA;
        } else {
            if (c < e) {
                e = c;
                p->s6 = -p->s6;
                p->sA = -p->sA;
            }
        }
        p->val = (short)e;
        break;
    }
    return 0;
}

int func_001609D0(void)
{
    return 0;
}

int func_001609E0(void *unused, Chan *c, unsigned char m)
{
    switch (m) {
    case 1:
        c->w28 = 0;
        c->w18 = 0;
        c->w20 = 0;
        c->w40 = 0;
        c->w34 = 0;
        c->b30 = 1;
        break;
    case 2:
        c->w2c = 0;
        c->w1c = 0;
        c->w24 = 0;
        c->w44 = 0;
        c->w38 = 0;
        c->b31 = 1;
        break;
    }
    return 0;
}

int func_00160A40(short *p, Chan *c, unsigned char m)
{
    short v = *p;

    switch (m) {
    case 1:
        c->w28 = v;
        c->w18 = 0;
        c->w20 = 0;
        c->w40 = 0;
        c->w34 = 0;
        c->b30 = 1;
        break;
    case 2:
        c->w2c = v;
        c->w1c = 0;
        c->w24 = 0;
        c->w44 = 0;
        c->w38 = 0;
        c->b31 = 1;
        break;
    }
    return 2;
}

int func_00160AC0(short *p, Chan *c, unsigned char m)
{
    int v = *p;

    switch (m) {
    case 1:
        c->w28 = 0;
        c->w18 = v << 8;
        c->w20 = 0;
        c->w40 = 0;
        c->w34 = 0;
        c->b30 = 1;
        break;
    case 2:
        c->w2c = 0;
        c->w1c = v << 8;
        c->w24 = 0;
        c->w44 = 0;
        c->w38 = 0;
        c->b31 = 1;
        break;
    }
    return 2;
}

int func_00160B30(short *p, Chan *c, unsigned char m)
{
    int v = p[0];
    int w = p[1];

    switch (m) {
    case 1:
        c->w28 = 0;
        c->w18 = v << 8;
        c->w20 = w << 4;
        c->w40 = 0;
        c->w34 = 0;
        c->b30 = 1;
        break;
    case 2:
        c->w2c = 0;
        c->w1c = v << 8;
        c->w24 = w << 4;
        c->w44 = 0;
        c->w38 = 0;
        c->b31 = 1;
        break;
    }
    return 4;
}

int func_00160BB0(short *p, Chan *c, unsigned char m)
{
    int v = *p;

    switch (m) {
    case 1:
        c->w28 = 0;
        c->w20 = v << 4;
        c->w40 = 0;
        c->w34 = 0;
        c->b30 = 1;
        break;
    case 2:
        c->w2c = 0;
        c->w24 = v << 4;
        c->w40 = 0;
        c->w38 = 0;
        c->b31 = 1;
        break;
    }
    return 2;
}
