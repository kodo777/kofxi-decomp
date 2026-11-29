#include "symbols.h"

/* gfx_selectQuadSide 0x15CA80, 352 bytes */
/* desc: marks which of four quad vertices lie on one side by comparing coordinates, optionally inverted */
void gfx_selectQuadSide(unsigned char mode, unsigned char *out, float *p)
{
    unsigned char flip = 0;
    int i;

    switch (mode) {
    case 0:
        flip = 1;
    case 1:
        if (p[1] < p[13]) {
            if (p[5] < p[9]) {
                out[0] = 1;
                out[1] = 1;
            } else {
                out[0] = 1;
                out[2] = 1;
            }
        } else if (p[5] < p[9]) {
            out[3] = 1;
            out[1] = 1;
        } else {
            out[3] = 1;
            out[2] = 1;
        }
        break;
    case 2:
        flip = 1;
    case 3:
        if (p[0] < p[12]) {
            if (p[4] < p[8]) {
                out[0] = 1;
                out[1] = 1;
            } else {
                out[0] = 1;
                out[2] = 1;
            }
        } else if (p[4] < p[8]) {
            out[3] = 1;
            out[1] = 1;
        } else {
            out[3] = 1;
            out[2] = 1;
        }
        break;
    }
    if (flip) {
        for (i = 0; i < 4; i++) {
            if (out[i]) out[i] = 0;
            else out[i] = 1;
        }
    }
}
