#include "symbols.h"

/* a vertex: position and a word */
typedef struct {
    float x;
    float y;
    float z;
    int w;
} Vtx15cde0;

extern void gfx_selectQuadSide(int side, unsigned char *out, Vtx15cde0 *v);

/* gfx_mirrorQuadVertically 0x15CDE0, 400 bytes */
/* desc: Copies a four-vertex quad unchanged (mode 0) or reflected in y across its own horizontal edge (mode 1). */
void gfx_mirrorQuadVertically(Vtx15cde0 *d, Vtx15cde0 *s, unsigned char k)
{
    int i;
    int n0 = 0;
    int n1 = 0;
    unsigned char o[4] = {0, 0, 0, 0};
    float fa[2];
    float fb[2];
    int unused;

    switch (k) {
    case 1:
        gfx_selectQuadSide(1, o, s);
        for (i = 0; i < 4; i++) {
            if (o[i]) {
                fb[n1] = s[i].y;
                n1++;
            } else {
                fa[n0] = s[i].y;
                n0++;
            }
        }
        n0 = 0;
        n1 = 0;
        break;
    case 0:
    default:
        break;
    }
    for (i = 0; i < 4; i++) {
        switch (o[i]) {
        case 1:
            d[i].x = s[i].x;
            d[i].y = fa[n0] - fb[n0] + fa[n0];
            n0++;
            d[i].z = s[i].z;
            d[i].w = s[i].w;
            break;
        case 0:
        default:
            d[i].x = s[i].x;
            d[i].y = s[i].y;
            d[i].z = s[i].z;
            d[i].w = s[i].w;
            break;
        }
    }
}
