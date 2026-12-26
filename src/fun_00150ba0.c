/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_92f130 g_92f130_shared_h
#include "symbols.h"
#undef g_92f130

/* one of the 16 stage layers at 0x92F130 (24 bytes) */
typedef struct {
    float f0;
    float f4;
    float f8;
    float base0;                /* 0x0C */
    float base1;                /* 0x10 */
    unsigned char step0;        /* 0x14 */
    unsigned char step1;        /* 0x15 */
    unsigned char b16;
    char pad17;
} Layer150ba0;

extern Layer150ba0 g_92f130[16];

/* FUN_00150ba0 0x150BA0, 288 bytes */
/* desc: Next value of layer k's first or second counter: base + steps * 0.01, the step count then advanced. */
float FUN_00150ba0(unsigned char k, char second)
{
    unsigned char n;
    float f;

    f = 0.0f;
    if (second) {
        n = g_92f130[k].step1;
        f = n * 0.01f + g_92f130[k].base1;
        g_92f130[k].step1++;
    } else {
        n = g_92f130[k].step0;
        f = n * 0.01f + g_92f130[k].base0;
        g_92f130[k].step0++;
    }
    return f;
}
