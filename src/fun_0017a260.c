#include "symbols.h"

extern void gfx_queueCircle(float a, float x, float y, float b, float z, int col, short s);

typedef struct {
    char pad0[0x19];
    unsigned char f19;
    char pad1A[0xA];
    float f24;
    float f28;
    char pad2C[6];
    short f32;
    char pad34[0x12];
    unsigned short f46;
    char pad48[0x88];
    unsigned char fD0;
    unsigned char fD1;
    unsigned char fD2;
} Obj17A260;

/* Compile-time stand-in, not original code, for an earlier function of the original file (probably 0x178CF0, still parked, which
   also uses dpmul/dptofp). b198 keeps the argument registers of the last soft-double helper calls across functions, so the first
   helper call below counts as reading a1 and a1 stays taken up to it. Its section is not in the linker script (/DISCARD/), so
   none of it reaches the image. Drop it when this unit is merged with 0x178CF0. */
#ifdef __MWERKS__
#pragma define_section discard ".discard"
__declspec(discard) float prev_scaleDepth(float v)
{
    return 0.01 * v;
}
#endif

/* result_drawObjCircle 0x17A260, 256 bytes */
/* desc: Queues a circle at the object's position, with radius from its size and scale, in its own opaque colour. */
void result_drawObjCircle(Obj17A260 *o)
{
    int r;
    int col;
    float d;

    r = (unsigned short)(o->f32 >> 1);
    r = (unsigned short)((r * o->f46) >> 8);
    col = 0xFF000000;
    col |= o->fD0 << 16;
    col |= o->fD1 << 8;
    col |= o->fD2;
    d = 0.01 * (float)(o->f19 + 200);
    gfx_queueCircle(1.0f, o->f24, o->f28, d, (unsigned int)r, col, 56);
}
