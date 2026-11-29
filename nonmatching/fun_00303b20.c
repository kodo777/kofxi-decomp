/* NON-MATCHING best attempt: best 95.9%: explicit guarded do-while loops (if (i<b8E){y=0;do{j=0;if(j<b8D){x=0;do{...;j++;id++;x+=sx;z+=0.0001f;}while(j<b8D);}i++;y+=sy;}while(i<b8E);}) fix the outer/inner guards and s1/s0 init placement (92.6->95.9). opt_rotateloops off makes for-loops 'b to test' (83%) and has no effect on the do-while form; moving z=0 between the f60 and f64 loads changes nothing. Left: mtc1 zero,f31 9 slots too late in the prologue; inner tail: target mtc1 const(v1) before lbu b8D, addu x before lbu, add.s z in bnez delay slot (ours: const in a0, add.s before addu, 2 extra nops = +2 words). Next try: z+= before x+= or before j++, z as separate float incremented via temp, z=0 at function top, peephole/schedule pragmas */
#include "symbols.h"

typedef struct S303B20 {
    char p0[8];
    float f8, fC, f10;
    char p14[0x10];
    float f24, f28, f2C;
    char p30[0x10];
    float f40, f44, f48;
    char p4C[0x10];
    float f5C, f60, f64;
    char p68[0x14];
    int i7C;
    short s80;
    char p82[0xb];
    unsigned char b8D, b8E;
    char p8F;
    unsigned short h90;
    unsigned short h92, h94;
} S303B20;

extern void FUN_0019f370(int);
extern void gfx_drawWorldVerts(void *, int, int, int);

/* FUN_00303b20 0x303B20, 576 bytes */
void FUN_00303b20(S303B20 *a)
{
    int j, i;
    int id;
    int y, x;
    float v[4][7];
    float y0, y1, y2, y3;
    float z;
    float b10, b24, b2C, b40, b48, b5C, b64;
    int sx, sy;

    i = 0;
    id = a->s80;
    sx = a->h92;
    sy = a->h94;
    v[0][0] = a->f8;
    v[0][1] = y0 = a->fC;
    v[0][2] = b10 = a->f10;
    v[1][0] = b24 = a->f24;
    v[1][1] = y1 = a->f28;
    v[1][2] = b2C = a->f2C;
    v[2][0] = b40 = a->f40;
    v[2][1] = y2 = a->f44;
    v[2][2] = b48 = a->f48;
    v[3][0] = b5C = a->f5C;
    v[3][1] = y3 = a->f60;
    z = 0.0f;
    v[3][2] = b64 = a->f64;

    if (i < a->b8E) {
    y = 0;
    do {
        j = 0;
        if (j < a->b8D) {
        x = 0;
        do {
            FUN_0019f370(id);
            a->f8 = v[0][0] + x;
            a->fC = y0 + y;
            a->f10 = b10 + z;
            a->f24 = b24 + x;
            a->f28 = y1 + y;
            a->f2C = b2C + z;
            a->f40 = b40 + x;
            a->f44 = y2 + y;
            a->f48 = b48 + z;
            a->f5C = b5C + x;
            a->f60 = y3 + y;
            a->f64 = b64 + z;
            gfx_drawWorldVerts(&a->f8, 4, a->i7C, 0);
            j++;
            id++;
            x += sx;
            z += 0.0001f;
        } while (j < a->b8D);
        }
        i++;
        y += sy;
    } while (i < a->b8E);
    }
}
