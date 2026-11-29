#include "symbols.h"

extern void FUN_00322eb0(unsigned short a,int b, int c, float f0, float f1);

int FUN_0032c3e0(unsigned short *a0, char *a1)
{
    unsigned short id = *a0;
    if (((unsigned char *)a1)[0x274] & 2) {
        char *r;
        int i = id & 0xffff;
        r = director_createCtrlTask(i, 2, 1);
        if (r) {
            FUN_00322eb0(id, 2, 1, *(float *)(a1 + 4), 0.001f);
            *(short *)(*(char **)(r + 0x10) + 0x1a) = *(unsigned char *)(a1 + 0x79);
            FUN_00323820(i, *(short *)(a1 + 0), *(short *)(a1 + 2), 1);
        }
    }
    return 1;
}
