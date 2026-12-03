#include "symbols.h"
extern void FUN_001038a8(void *d, void *s, void *t);
extern void FUN_00103b18(void *d, void *s);
extern void FUN_00103e80(float a, void *d, void *s);
extern void FUN_00103f78(float a, void *d, void *s);
extern void FUN_00103d90(float a, void *d, void *s);
typedef struct Node { char pad0[4]; struct Node *n4; struct Node *n8; int pad; float *obj; char pad14[0x8c]; char mA0[0x20]; char m20[1]; } Node;

/* stage_calcNodeTransforms 0x30AB40, 528 bytes */
/* desc: Recursively composes each node's world matrix and position from its parent and local scale, rotation and translation. */
void stage_calcNodeTransforms(int *a0, int nn)
{
    Node *n = (Node *)nn;
    float *o = n->obj;
    char sv1[64];
    char m2[64];
    char m1[64];
    char sv0[16];
    int i;
    FUN_00103b18(sv1, g_1d31f40);
    FUN_00103ac8(sv0, &g_1d31eb0);
    FUN_00103cc0(m1);
    FUN_00103a48(m1, m1, o + 0x34);
    stage_scaleMatrixAxes((float *)m1, o + 0x2c);
    FUN_00103cc0(m2);
    for (i = 0; i < 3; i++) {
        float f = o[0x30 + i];
        if (f > 3.1414213f) {
            o[0x30 + i] -= 6.2828426f * (int)((3.1414213f + f) / 6.2828426f);
        } else if (f < -3.1414213f) {
            o[0x30 + i] += 6.2828426f * -(int)((f - 3.1414213f) / 6.2828426f);
        }
    }
    FUN_00103e80(o[0x30], m2, m2);
    FUN_00103f78(o[0x31], m2, m2);
    FUN_00103d90(o[0x32], m2, m2);
    FUN_00103418(m1, m1, m2);
    FUN_00103418(g_1d31f40, g_1d31f40, m1);
    FUN_001038a8(&g_1d31eb0, &g_1d31eb0, o + 0x30);
    FUN_00103ac8((char *)n + 0xA0, &g_1d31eb0);
    FUN_00103b18((char *)n + 0x20, g_1d31f40);
    if (n->n8) stage_calcNodeTransforms(a0, (int)n->n8);
    FUN_00103b18(g_1d31f40, sv1);
    FUN_00103ac8(&g_1d31eb0, sv0);
    if (n->n4) stage_calcNodeTransforms(a0, (int)n->n4);
}
