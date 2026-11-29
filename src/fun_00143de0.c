#include "symbols.h"
extern void FUN_003046e0(float a, int col, int z, float *v, int n, float b);

typedef struct { int pad[4]; short *p; } Inner;
extern Inner *FUN_00189f60(int);
extern void FUN_00143850(char *obj, unsigned short a);

/* FUN_00143de0 0x143DE0, 496 bytes */
int FUN_00143de0(unsigned short *p, char *obj)
{
    unsigned short a;
    short d;
    short e;
    short *q;
    *(int *)(obj + 0x470) |= 2;
    *(unsigned short **)(obj + 0x47c) = p;
    a = p[0];
    d = (short)(p[1] * *(float *)(obj + 0x90));
    q = FUN_00189f60(*(int *)(obj + 0xdc))->p;
    if (!(*(unsigned char *)(obj + 0x8c) & 2)) {
        e = *(short *)obj - *q;
    } else {
        e = *q - *(short *)obj;
    }
    if (d < 0) {
        if (e <= d) FUN_00143850(obj, a);
    } else {
        if (e >= d) FUN_00143850(obj, a);
    }
    if (g_9ba208 & 0x800) {
        float v[10];
        v[0] = *(short *)obj;
        v[2] = *(short *)obj;
        v[4] = *(short *)obj + d * *(float *)(obj + 0x90);
        v[6] = *(short *)obj + d * *(float *)(obj + 0x90);
        v[8] = *(short *)obj;
        v[1] = *(short *)(obj + 2);
        v[3] = *(short *)(obj + 2) + d * *(float *)(obj + 0x94);
        v[5] = *(short *)(obj + 2) + d * *(float *)(obj + 0x94);
        v[7] = *(short *)(obj + 2);
        v[9] = *(short *)(obj + 2);
        FUN_003046e0(1.0f, 0xffff00, 0, v, 5, *(float *)(obj + 4));
    }
    return 2;
}
