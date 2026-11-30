#include "symbols.h"
#include "camera.h"

#pragma opt_unroll_loops off

typedef struct Obj97 {
    char pad0[0xdc];
    unsigned int fdc;
    char pad1[0x382 - 0xe0];
    short v[4][3];
    char pad2[0x3a4 - 0x39a];
    unsigned short f3a4;
} Obj97;

/* desc: combines one actor's push offsets, moves it within the camera margins or redistributes opposing pushes, and clears them */
void actor_applyPush(short *p0)
{
    Obj97 *o = (Obj97 *)p0;
    int i, j;
    int big = 0;
    unsigned char flags = 0;
    unsigned int b = (o->fdc & 0xc) >> 2;
    unsigned int a = (o->fdc & 0x30) >> 4;
    if (o->f3a4 & 0x40) {
        flags |= 3;
    } else {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
                short s = o->v[i][j];
                if (s < 0) flags |= 2;
                if (s > 0) flags |= 1;
                if (!(math_fabsf(s) < big))
                    big = (short)math_fabsf(s);
            }
        }
    }
    if (flags == 3) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
                short d = o->v[i][j];
                int *m = g_sides[i].memberPtr[j];
                if (m != 0) {
                    Obj97 *t = *(Obj97 **)((char *)m + 0x10);
                    t->v[b][a] -= d;
                }
                o->v[i][j] = 0;
            }
        }
    } else if (big != 0) {
        if (flags & 1)
            *p0 = *p0 + big;
        else
            *p0 = *p0 + (short)-(short)big;
        if (*p0 < g_cam.marginLeft) *p0 = g_cam.marginLeft;
        if (g_cam.marginRight < *p0) *p0 = g_cam.marginRight;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
                ((Obj97 *)p0)->v[0][j] = 0;
            }
            p0 += 3;
        }
    }
}
