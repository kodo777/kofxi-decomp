/* NON-MATCHING best attempt: best 92.6%: one word moved, sw a2,0x18(sp) (v[0].z=16.0f) is picked before addiu a0,sp,16; target has it after. Post-RA scheduler t6 tie (both L3 h2, original order decides, pre-RA pass put the z store before the la). Tried: per-vertex x,y,z,c order (same), float z local (same), V *p = v before or after the colour stores (same), volatile v (84.9%) */
#include "symbols.h"
typedef struct { float x, y, z; int c; } V;
void FUN_0017a360(int c) {
    V v[4];
    v[0].c = c; v[1].c = c; v[2].c = c; v[3].c = c;
    v[0].z = 16.0f; v[1].y = 480.0f; v[3].y = 480.0f; v[1].z = 16.0f;
    v[2].x = 640.0f; v[3].x = 640.0f; v[2].z = 16.0f; v[3].z = 16.0f;
    v[0].x = 0.0f; v[0].y = 0.0f; v[1].x = 0.0f; v[2].y = 0.0f;
    gfx_queuePolygon(v, 4);
}
