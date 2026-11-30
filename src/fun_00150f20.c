#include "symbols.h"

/* desc: Computes an object's position from its base coordinates, anchor flags and the layer's parallax factors. */
void stage_calcParallaxPos(int idx, unsigned char *p, short *b, short *out) {
    short dx, dy, x, y;
    unsigned char f;
    dx = (short)(g_stage.rangeX - g_stage.rangeX * g_92f130[idx][0]);
    dy = (short)(g_stage.rangeY - g_stage.rangeY * g_92f134[idx][0]);
    f = p[0];
    if (f & 8) {
        x = *(short *)(p + 2) - dx;
    } else if (f & 4) {
        x = *(short *)(p + 2) + dx;
    } else {
        x = *(short *)(p + 2);
    }
    if (f & 1) {
        y = *(short *)(p + 4) - dy;
    } else if (f & 2) {
        y = *(short *)(p + 4) + dy;
    } else {
        y = *(short *)(p + 4);
    }
    out[0] = x + b[1];
    out[1] = y + b[2];
}
