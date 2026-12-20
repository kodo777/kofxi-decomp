/* NON-MATCHING best attempt: seed from the 2026-12-21 library-label audit pilot (relabelled game): pilot 92.6% positional, shape 96.3%: two words of scheduling swapped (addiu a0,sp,16). */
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
