#include "symbols.h"

extern short g_92f118, g_92f11a, g_92f11c, g_92f11e;
extern short *FUN_00142270(void *obj);
extern short *FUN_0018a010(int p);

typedef struct { short x, y; char pad[0x44]; int ox, oy; char pad2[0x3c]; unsigned char fl; char pad3[0x4f]; int p; } O;

/* FUN_00145900 0x145900, 656 bytes */
int FUN_00145900(short *a, O *o)
{
    short t = a[2];
    short b = a[3];
    if (*((unsigned char *)o + 0x438) & 2) {
        switch (t) {
        case 0:
            break;
        case 1:
            o->x = *FUN_00142270(o);
            o->ox = 0;
            break;
        case 2:
            o->x = *FUN_0018a010(o->p);
            o->ox = 0;
            break;
        case 3: {
            short *q = FUN_00142270(o);
            if (o->fl & 2) {
                o->x = o->x + (short)(672 - q[1]);
            } else {
                o->x = o->x - (short)(672 - q[1]);
            }
            o->ox = 0;
            break;
        }
        case 4: {
            short h = (g_92f11e - g_92f11c) / 2;
            o->x = h + (short)(h - o->x);
            o->ox = 0;
            break;
        }
        }
        switch (b) {
        case 0:
            break;
        case 1:
            o->y = FUN_00142270(o)[1];
            o->oy = 0;
            break;
        case 2:
            o->y = FUN_0018a010(o->p)[1];
            o->oy = 0;
            break;
        case 3: {
            short *q = FUN_00142270(o);
            if (((unsigned char *)q)[0x8c] & 2) {
                o->y = o->y + (short)(q[0] - g_9bdb30);
            } else {
                o->y = o->y + (short)(g_9bdb32 - q[0]);
            }
            o->oy = 0;
            break;
        }
        case 4: {
            short h = (g_92f11a - g_92f118) / 2;
            o->y = h + (short)(h - o->y);
            o->oy = 0;
            break;
        }
        }
    }
    return 4;
}
