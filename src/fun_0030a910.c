#include "symbols.h"

typedef struct B { char p[0x24]; unsigned f24; char q[0x158-0x28]; int f158; } B;
typedef struct A { char p[0x10]; B *b; } A;
extern int g_1d33ba8;
extern A *g_1d33dc0[];
extern void stage_drawMeshUnculled48(A *, B *);
extern void stage_drawMeshUnculled32(A *, B *);
extern void stage_drawMeshCulled48(A *, B *);
extern void stage_drawMeshCulled32(A *, B *);

/* desc: Draws every entry of the opaque draw table with the culled or unculled, 32 or 48 mesh routine. */
void stage_drawOpaqueMeshes(void)
{
    A **p = g_1d33dc0;
    A *a;
    B *b;
    while (g_1d33ba8--) {
        while (!(a = *p)) p++;
        b = a->b;
        if (b->f24 & 0x8000000) {
            if (b->f158) stage_drawMeshUnculled48(a, b);
            else stage_drawMeshUnculled32(a, b);
        } else {
            if (b->f158) stage_drawMeshCulled48(a, b);
            else stage_drawMeshCulled32(a, b);
        }
        p++;
    }
}
