/* NON-MATCHING best attempt: best 96.4%: extraction loop 'for j: c[j]=(col>>(j*8))&0xff' with unrolled recombine gives same size; remaining diff is loop-invariant hoisting (li v0,1 / &c[1..3] pointers hoisted in target) and lbu order in sub loop. Tried ptr locals (75%), return (signed char)int changed, flat extraction (87.5%) */
#include "symbols.h"

/* FUN_0015cbe0 0x15CBE0, 512 bytes */
extern void FUN_0015ca80(unsigned char mode, unsigned char *out, void *p);

typedef struct Vtx16 {
    int pad[3];
    unsigned int color;
} Vtx16;

signed char FUN_0015cbe0(Vtx16 *v, signed char sign, int mode, int delta)
{
    unsigned char flags[4] = {0, 0, 0, 0};
    signed char d[4];
    unsigned short c[4];
    int changed = 0;
    int i, j;

    d[0] = delta;
    d[1] = delta >> 8;
    d[2] = delta >> 16;
    d[3] = delta >> 24;
    FUN_0015ca80(mode, flags, v);
    for (i = 0; i < 4; i++, v++) {
        if (flags[i] != 0) {
            unsigned int col = v->color;
            for (j = 0; j < 4; j++)
                c[j] = (col >> (j * 8)) & 0xff;
            if (sign > 0) {
                for (j = 0; j < 4; j++) {
                    c[j] += (unsigned char)d[j];
                    if (c[j] & 0xff00) {
                        c[j] = 0xff;
                        changed = 1;
                    }
                }
            } else {
                for (j = 0; j < 4; j++) {
                    c[j] -= (unsigned char)d[j];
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
    return (signed char)changed;
}
