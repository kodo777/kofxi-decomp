#include "symbols.h"
#include "divcheck.h"

extern char s_3dd320[];
extern void FUN_0015cf70();
extern void FUN_0015ca40(float *d, float x, int w, float y, float z);

typedef struct V4 { float x, y, z, w; } V4;

typedef struct Obj {
    V4 f[4];
    signed char b40;
    char pad41[3];
    float f44;
    signed char b48;
    signed char b49;
    signed char b4a;
} Obj;

typedef struct Task { char pad[0x10]; Obj *obj; } Task;
extern Task *task_create(void (*)(), char *, int, int, int);

/* FUN_0015d110 0x15D110, 1088 bytes */
void FUN_0015d110(float arg, signed char side)
{
    Task *t;
    Obj *o;
    V4 a0, b0, c0, e0, a1, b1, c1, e1;
    float f;

    t = task_create(FUN_0015cf70, s_3dd320, 0x39, 0x4c, 0);
    if (t != 0) {
        o = t->obj;
        o->f44 = arg;
        o->b49 = 800 / (o->b40 = 40);
        o->b4a = -1;
        o->b48 = side;
        switch (side) {
        case 0:
            FUN_0015ca40(&a0.x, -256 - o->b40 * o->b49 / 2, 255, arg - 544.0f, 2.9f);
            o->f[0] = a0;
            FUN_0015ca40(&b0.x, -(o->b40 * o->b49 / 2), 0x800000ff, arg - 544.0f, 2.9f);
            o->f[1] = b0;
            f = 8.0f + (arg - 544.0f);
            FUN_0015ca40(&c0.x, -384 - o->b40 * o->b49 / 2, 255, f, 2.9f);
            o->f[2] = c0;
            FUN_0015ca40(&e0.x, -128 - o->b40 * o->b49 / 2, 0x800000ff, f, 2.9f);
            o->f[3] = e0;
            break;
        case 1:
            FUN_0015ca40(&a1.x, o->b40 * o->b49 / 2 + 256, 255, arg - 544.0f, 2.9f);
            o->f[0] = a1;
            FUN_0015ca40(&b1.x, o->b40 * o->b49 / 2, 0x800000ff, arg - 544.0f, 2.9f);
            o->f[1] = b1;
            f = 8.0f + (arg - 544.0f);
            FUN_0015ca40(&c1.x, o->b40 * o->b49 / 2 + 384, 255, f, 2.9f);
            o->f[2] = c1;
            FUN_0015ca40(&e1.x, o->b40 * o->b49 / 2 + 128, 0x800000ff, f, 2.9f);
            o->f[3] = e1;
            break;
        }
    }
}
