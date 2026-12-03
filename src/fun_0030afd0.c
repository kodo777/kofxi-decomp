#include "symbols.h"
extern void FUN_001038a8(void *d, void *s, void *t);
extern void FUN_00103b18(void *d, void *s);
extern void FUN_00103e80(float a, void *d, void *s);
extern void FUN_00103f78(float a, void *d, void *s);
extern void FUN_00103d90(float a, void *d, void *s);
extern void stage_calcNodeTransforms(int *a0, int nn);
typedef struct Node { char pad0[4]; struct Node *n4; struct Node *n8; int pad; float *obj; char pad14[0x8c]; char mA0[0x20]; char m20[1]; } Node;

/* stage_updateNodeTransforms 0x30AFD0, 608 bytes */
void stage_updateNodeTransforms(a0, n) int *a0; Node *n;
{
    float *o = n->obj;
    char m2[64];
    char m1[64];
    int i;
    if (((unsigned char *)o)[0x12f]) {
        if (n->pad) {
            FUN_00103b18(g_1d31f40, (char *)n->pad + 0x20);
            FUN_00103ac8(&g_1d31eb0, (char *)n->pad + 0xA0);
        } else {
            FUN_00103cc0(g_1d31f40);
            g_1d31eb0 = 0;
            g_1d31eb4 = 0;
            g_1d31eb8 = 0;
            g_1d31ebc = 0;
        }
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
    } else {
        if (n->n8) stage_updateNodeTransforms(a0, n->n8);
    }
    if (n->n4) stage_updateNodeTransforms(a0, n->n4);
}
