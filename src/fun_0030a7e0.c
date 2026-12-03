#include "symbols.h"
extern void FUN_001a77f0(void);
extern void FUN_001a79b0(void);

typedef struct B { char p[0x24]; unsigned f24; char q[0x158-0x28]; int f158; } B;
typedef struct A { char p[0x10]; B *b; } A;
extern int g_1d33bc0[];
extern int g_1d320c0;
extern void stage_drawMeshCulled48(A *);
extern void stage_drawMeshCulled32(A *);

/* stage_drawBlendedMeshes 0x30A7E0, 304 bytes */
/* desc: Draws the nodes queued in the second draw table (g_1d34520), switching a render mode according to each node's flag
 * 0x1000000. */
void stage_drawBlendedMeshes(void)
{
    A **p;
    int *q;
    int on;
    A *a;
    B *b;
    on = 0;
    p = (A **)g_1d34520;
    q = g_1d33bc0;
    while (g_1d33bb0--) {
        while (!(a = *p)) { p++; q++; }
        b = a->b;
        if (b->f24 & 0x1000000) {
            if (on) { FUN_001a77f0(); on = 0; }
        } else if (!on) {
            FUN_001a79b0();
            on = 1;
        }
        g_1d320c0 = *q;
        a = *p;
        if (a->b->f158) stage_drawMeshCulled48(a);
        else stage_drawMeshCulled32(a);
        p++; q++;
    }
    if (on) FUN_001a77f0();
}
