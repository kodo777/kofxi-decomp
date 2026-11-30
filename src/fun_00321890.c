#include "symbols.h"

typedef struct S321890 {
    int pad0[2];
    int v8;
    int vc;
    int v10;
    int v14;
    int v18;
    int v1c;
    char v20;
    char v21;
    char pad22[2];
    int v24;
    int v28;
    int pad2c[1];
    int v30;
    int v34;
} S321890;

/* obj_paramLoadVelScale 0x321890, 176 bytes */
/* desc: Script parameter loader that sets an axis velocity with a multiplicative per-frame factor and consumes 4 bytes. */
int obj_paramLoadVelScale(short *a, S321890 *o, unsigned char k)
{
    int n = a[0];
    switch (k) {
    case 1:
        o->v8 = 0;
        o->v10 = n << 8;
        o->v18 = 0;
        o->v30 = 0;
        o->v24 = ((unsigned short *)a)[1] * 2;
        o->v20 = 2;
        o->v10 = math_mulFixed16(o->v10, o->v24);
        break;
    case 2:
        o->vc = 0;
        o->v14 = n << 8;
        o->v1c = 0;
        o->v34 = 0;
        o->v28 = ((unsigned short *)a)[1] * 2;
        o->v21 = 2;
        o->v14 = math_mulFixed16(o->v14, o->v28);
        break;
    }
    return 4;
}
