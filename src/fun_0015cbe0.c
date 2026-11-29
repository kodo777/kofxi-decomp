#include "symbols.h"

/* gfx_stepQuadSideColor 0x15CBE0, 512 bytes */
extern void gfx_selectQuadSide(unsigned char mode, unsigned char *out, void *p);

typedef struct Vtx16 {
    int pad[3];
    unsigned int color;
} Vtx16;

/* desc: adds or subtracts a per-channel delta on the selected vertices with clamping, returns whether it clamped */
signed char gfx_stepQuadSideColor(Vtx16 *v, signed char sign, int mode, int delta)
{
    unsigned char d[4];
    unsigned char flags[4] = {0, 0, 0, 0};
    unsigned short c[4];
    unsigned char changed = 0;
    int i, j;

    d[0] = delta;
    d[1] = delta >> 8;
    d[2] = delta >> 16;
    d[3] = delta >> 24;
    gfx_selectQuadSide(mode, flags, v);
    for (i = 0; i < 4; i++, v++) {
        if (flags[i] != 0) {
            unsigned int col = v->color;
            for (j = 0; j < 4; j++)
                c[j] = (col >> (j * 8)) & 0xff;
            if (sign > 0) {
                for (j = 0; j < 4; j++) {
                    c[j] += d[j];
                    if (c[j] & 0xff00) {
                        c[j] = 0xff;
                        changed = 1;
                    }
                }
            } else {
                for (j = 0; j < 4; j++) {
                    c[j] -= d[j];
                    if (c[j] & 0xff00) {
                        c[j] = 0;
                        changed = 1;
                    }
                }
            }
            v->color = 0;
            for (j = 0; j < 4; j++)
                v->color += c[j] << (j * 8);
        }
    }
    return changed;
}
