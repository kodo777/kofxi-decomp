#include "symbols.h"

extern int FUN_0018ea60(unsigned char);
extern void FUN_0018efc0(unsigned char, void *, void *, void *, int);
extern void FUN_003036d0(void *);
extern void FUN_00303610(void *);
extern char g_3d0a18[], g_1dc7010[], g_1dc0410[], g_403ec8[];

/* FUN_003215d0 0x3215D0, 704 bytes */
int FUN_003215d0(int a)
{
    FUN_0018ea60(a);
    FUN_0018efc0(a,g_3d0a18, g_1dc7010, g_1dc0410, 0x4000);
    FUN_003036d0(g_3d0a18);
    FUN_00303610(g_403ec8);
    return 1;
}

typedef struct Slot {
    int pad0, pad1;
    int w8, wC, w10, w14, w18, w1C;
    char b20, b21;
    short pad22;
    int w24, w28, w2C, w30, w34;
} Slot;

int func_00321640(void)
{
    return 0;
}

int func_00321650(void *unused, Slot *s, unsigned char t)
{
    switch (t) {
    case 1:
        s->w8 = 0;
        s->w10 = 0;
        s->w18 = 0;
        s->w30 = 0;
        s->w24 = 0;
        s->b20 = 1;
        break;
    case 2:
        s->wC = 0;
        s->w14 = 0;
        s->w1C = 0;
        s->w34 = 0;
        s->w28 = 0;
        s->b21 = 1;
        break;
    }
    return 0;
}

int func_003216B0(short *p, Slot *s, unsigned char t)
{
    short v = p[0];
    switch (t) {
    case 1:
        s->w8 = v;
        s->w10 = 0;
        s->w18 = 0;
        s->w30 = 0;
        s->w24 = 0;
        s->b20 = 1;
        break;
    case 2:
        s->wC = v;
        s->w14 = 0;
        s->w1C = 0;
        s->w34 = 0;
        s->w28 = 0;
        s->b21 = 1;
        break;
    }
    return 2;
}

int func_00321730(short *p, Slot *s, unsigned char t)
{
    int v = p[0];
    switch (t) {
    case 1:
        s->w8 = 0;
        s->w10 = v << 8;
        s->w18 = 0;
        s->w30 = 0;
        s->w24 = 0;
        s->b20 = 1;
        break;
    case 2:
        s->wC = 0;
        s->w14 = v << 8;
        s->w1C = 0;
        s->w34 = 0;
        s->w28 = 0;
        s->b21 = 1;
        break;
    }
    return 2;
}

int func_003217A0(short *p, Slot *s, unsigned char t)
{
    int v = p[0];
    int w = p[1];
    switch (t) {
    case 1:
        s->w8 = 0;
        s->w10 = v << 8;
        s->w18 = w << 4;
        s->w30 = 0;
        s->w24 = 0;
        s->b20 = 1;
        break;
    case 2:
        s->wC = 0;
        s->w14 = v << 8;
        s->w1C = w << 4;
        s->w34 = 0;
        s->w28 = 0;
        s->b21 = 1;
        break;
    }
    return 4;
}

int func_00321820(short *p, Slot *s, unsigned char t)
{
    int v = p[0];
    switch (t) {
    case 1:
        s->w8 = 0;
        s->w18 = v << 4;
        s->w30 = 0;
        s->w24 = 0;
        s->b20 = 1;
        break;
    case 2:
        s->wC = 0;
        s->w1C = v << 4;
        s->w30 = 0;
        s->w28 = 0;
        s->b21 = 1;
        break;
    }
    return 2;
}
