#include "symbols.h"
extern void FUN_00103b18(void *d, void *s);
extern void FUN_00103e80(float a, void *d, void *s);
extern void FUN_00103f78(float a, void *d, void *s);
extern void FUN_00103d90(float a, void *d, void *s);
typedef struct Node { char pad0[4]; struct Node *n4; struct Node *n8; int pad; float *obj; char pad14[0x4c]; char m60[1]; } Node;

/* stage_calcNodeBaseMatrices 0x30ADB0, 448 bytes */
/* desc: Recursively builds each node's own matrix (at node+0x60, not composed with the parent) from the second set of scale,
 * rotation and translation fields at obj+0xE0..0x100, wrapping the angles to +-pi. */
void stage_calcNodeBaseMatrices(int a0, Node *n)
{
    float *o = n->obj;
    char m2[64];
    char m1[64];
    int i;
    FUN_00103cc0(g_1d31f40);
    FUN_00103cc0(m1);
    FUN_00103a48(m1, m1, o + 0x40);
    stage_scaleMatrixAxes((float *)m1, o + 0x38);
    FUN_00103cc0(m2);
    for (i = 0; i < 3; i++) {
        float f = o[0x30 + i];
        if (f > 3.1414213f) {
            o[0x3c + i] -= 6.2828426f * (int)((3.1414213f + f) / 6.2828426f);
        } else if (f < -3.1414213f) {
            o[0x3c + i] += 6.2828426f * -(int)((f - 3.1414213f) / 6.2828426f);
        }
    }
    FUN_00103e80(o[0x3c], m2, m2);
    FUN_00103f78(o[0x3d], m2, m2);
    FUN_00103d90(o[0x3e], m2, m2);
    FUN_00103418(m1, m1, m2);
    FUN_00103418(g_1d31f40, g_1d31f40, m1);
    FUN_00103b18(n->m60, g_1d31f40);
    if (n->n8) stage_calcNodeBaseMatrices(a0, n->n8);
    if (n->n4) stage_calcNodeBaseMatrices(a0, n->n4);
}
