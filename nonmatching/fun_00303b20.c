/* NON-MATCHING best attempt: best 83.0%: original keeps spilled stack copies of the 4 vertex x/y/z (0xc0..0x12c, frame 0x140) and s2=id,s0=x,s1=y,s3/s4 loop regs; local vertex array + y copies attempt gave wrong frame/reg order; 5 attempts */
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
extern void FUN_00303d60(void *, int, int, int);

/* FUN_00303b20 0x303B20, 576 bytes */
void FUN_00303b20(S303B20 *a)
{
    int i, j;
    int x, y;
    int id = a->s80;
    float z = 0.0f;
    float v[4][7];
    float yy[4];
    float b10 = a->f10;
    float b24 = a->f24, b2C = a->f2C;
    float b40 = a->f40, b48 = a->f48;
    float b5C = a->f5C, b64 = a->f64;
    unsigned short sx = a->h92, sy = a->h94;
    yy[0] = v[0][1] = a->fC;
    yy[1] = v[1][1] = a->f28;
    yy[2] = v[2][1] = a->f44;
    yy[3] = v[3][1] = a->f60;
    v[0][0] = a->f8;
    v[0][2] = b10;
    v[1][0] = b24;
    v[1][2] = b2C;
    v[2][0] = b40;
    v[2][2] = b48;
    v[3][0] = b5C;
    v[3][2] = b64;
#define b8 v[0][0]
#define bC yy[0]
#define b28 yy[1]
#define b44 yy[2]
#define b60 yy[3]

    for (i = 0, y = 0; i < a->b8E; i++, y += sy) {
        for (j = 0, x = 0; j < a->b8D; j++, id++, x += sx, z += 0.0001f) {
            FUN_0019f370(id);
            a->f8 = b8 + x;
            a->fC = bC + y;
            a->f10 = b10 + z;
            a->f24 = b24 + x;
            a->f28 = b28 + y;
            a->f2C = b2C + z;
            a->f40 = b40 + x;
            a->f44 = b44 + y;
            a->f48 = b48 + z;
            a->f5C = b5C + x;
            a->f60 = b60 + y;
            a->f64 = b64 + z;
            FUN_00303d60(&a->f8, 4, a->i7C, 0);
        }
    }
}
