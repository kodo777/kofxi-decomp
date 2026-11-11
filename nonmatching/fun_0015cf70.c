/* NON-MATCHING best attempt: best 96.1%: only diff is final call FUN_0015d110(b48, f44): ours loads f44 before jal and lb a0 in delay slot, target lb a0 first and lwc1 f12 in delay slot; tried arg order, temps, f/t locals, return, prototype (float,int)/(int,float) */
#include "symbols.h"

extern unsigned char FUN_0015cbe0();
extern void FUN_0015d110(int, float);
extern void FUN_0019f2d0();
extern void FUN_0019f2e0();
extern void FUN_0019f2f0();
extern void FUN_0019f400();
extern void FUN_0019f420();
extern void FUN_0019f430();
extern char g_9b4074;

typedef struct Obj {
    float f[4][4];
    signed char b40;
    char pad41[3];
    float f44;
    signed char b48;
    signed char b49;
    signed char b4a;
} Obj;

/* FUN_0015cf70 0x15CF70, 416 bytes */
void FUN_0015cf70(int *arg)
{
    Obj *o;
    int i;
    float *p;
    int t;
    float f;

    if (g_9b4074 != 0) {
        o = *(Obj **)((char *)arg + 0x10);
        p = &o->f[0][0];
        for (i = 0; i < 4; i++) {
            if (o->b48 != 0) {
                *p = *p - o->b40;
            } else {
                *p = *p + o->b40;
            }
            p += 4;
        }
        if (o->b48 != 0) {
            t = FUN_0015cbe0(o, o->b4a, 3, 0x20000000);
        } else {
            t = FUN_0015cbe0(o, o->b4a, 2, 0x20000000);
        }
        if ((unsigned char)t) {
            o->b4a = -o->b4a;
        }
        FUN_0019f2d0();
        FUN_0019f2f0(0, (g_9bdb32 + g_9bdb30) / 2, 0, 0);
        FUN_0019f430(1);
        FUN_0019f400(o, 4);
        FUN_0019f420();
        FUN_0019f2e0();
        if (o->b49-- < 0) {
            FUN_00155ca0(arg);
        }
        if (o->b49 == 5) {
            f = o->f44;
            t = o->b48;
            FUN_0015d110(t, f);
        }
    } else {
        g_9b4074 = 0;
        FUN_00155ca0();
    }
}
