/* NON-MATCHING best attempt: best 98.9%: registers only (target a3/a2/t0/t1 for 0xff000000/colour acc/u16 0x46/half, ours a1/a1/a3/a4, so a1 is busy in the target) plus 'or s1,acc,blue' operand order. Needs '#pragma opt_propagation off' (else col/r sink below the soft-double calls: 6.5% -> 64.5%), r computed before col (65.5% -> 98.9%), local prototype gfx_queueCircle(float,float,float,float,float,int,short). Tried: swapping the or operands (same code), separate int blue local (74.7%), u16 half local first (65.5%). colorsolve: create the 0xd2 load before the final or. */
#include "symbols.h"

extern void gfx_queueCircle(float a, float x, float y, float b, float z, int col, short s);

/* FUN_0017a260 0x17A260, 256 bytes */
#pragma push
#pragma opt_propagation off
void FUN_0017a260(char *p)
{
    unsigned int r;
    int col;
    float d;

    r = (unsigned short)(((unsigned short)(*(short *)(p + 0x32) >> 1) * *(unsigned short *)(p + 0x46)) >> 8);
    col = 0xFF000000 | (*(unsigned char *)(p + 0xD0) << 16) | (*(unsigned char *)(p + 0xD1) << 8) | *(unsigned char *)(p + 0xD2);
    d = 0.01 * (float)(*(unsigned char *)(p + 0x19) + 200);
    gfx_queueCircle(1.0f, *(float *)(p + 0x24), *(float *)(p + 0x28), d, r, col, 56);
}
#pragma pop
