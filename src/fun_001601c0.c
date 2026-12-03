#include "symbols.h"

typedef struct {
    unsigned char pad0;
    unsigned char type;
    unsigned char b2;
    unsigned char b3;
    unsigned char b4;
    unsigned char pad5;
    short s6;
    short s8;
    short s10;
    short s12;
    short s14;
} VecOut;

typedef int (*VecFn)(unsigned short *, VecOut *, unsigned char);
extern VecFn g_vecFnTable[];

/* actor_runVectorOp 0x1601C0 */
/* desc: Dispatches a motion vector load through the vector function table. */
int actor_runVectorOp(unsigned short idx, short a1, int a2, short a3, VecOut *out)
{
    short buf[4];
    buf[0] = a1;
    buf[1] = a3;
    g_vecFnTable[idx & 0xf]((unsigned short *)buf, out, 1);
    return -1;
}

int func_00160210(unsigned short *in, VecOut *out, unsigned char mode)
{
    return 0;
}

int func_00160220(unsigned short *in, VecOut *out, unsigned char mode)
{
    if (mode == 1) {
        out->type = 0;
        out->b2 = 255;
        out->b3 = 255;
        out->b4 = 255;
        out->s14 = 0;
        out->s6 = 0;
        out->s8 = 0;
        out->s10 = 0;
        out->s12 = 0;
    }
    return 0;
}

int func_00160270(unsigned short *in, VecOut *out, unsigned char mode)
{
    if (mode == 1) {
        out->type = 1;
        out->b2 = 1;
        out->b3 = 1;
        out->b4 = 255;
        out->s14 = 0;
        out->s6 = 0;
        out->s8 = 0;
        out->s10 = 0;
        out->s12 = 0;
    }
    return 0;
}

int func_001602C0(unsigned short *in, VecOut *out, unsigned char mode)
{
    if (mode == 1) {
        out->type = 2;
        out->b2 = 128;
        out->b3 = 128;
        out->b4 = 128;
        out->s14 = 0;
        out->s6 = 0;
        out->s8 = 0;
        out->s10 = 0;
        out->s12 = 0;
    }
    return 0;
}

int func_00160310(unsigned short *in, VecOut *out, unsigned char mode)
{
    if (mode == 1) {
        out->type = 3;
        out->b2 = 64;
        out->b3 = 192;
        out->b4 = 192;
        out->s14 = 0;
        out->s6 = -2560;
        out->s8 = 0;
        out->s10 = 0;
        out->s12 = 0;
    }
    return 0;
}

int func_00160360(unsigned short *in, VecOut *out, unsigned char mode)
{
    if (mode == 1) {
        unsigned short w0 = in[0];
        out->type = 1;
        out->b2 = w0 >> 8;
        out->b3 = w0;
        out->b4 = 255;
        out->s14 = 0;
        out->s6 = 0;
        out->s8 = 0;
        out->s10 = 0;
        out->s12 = 0;
    }
    return 2;
}

int func_001603B0(unsigned short *in, VecOut *out, unsigned char mode)
{
    if (mode == 1) {
        unsigned short w0 = in[0];
        out->type = 2;
        out->b2 = w0;
        out->b3 = w0;
        out->b4 = out->b3;
        out->s6 = 0;
        out->s8 = 0;
        out->s10 = 0;
        out->s12 = 0;
    }
    return 2;
}

int func_00160400(unsigned short *in, VecOut *out, unsigned char mode)
{
    if (mode == 1) {
        unsigned short w0 = in[0];
        unsigned short w1 = in[1];
        out->type = 3;
        out->b2 = w0 >> 8;
        out->b3 = w0;
        out->s14 = 0;
        out->s6 = w1;
        out->s8 = 0;
        out->s10 = 0;
        out->s12 = 0;
        if (out->s6 < 0) {
            out->b4 = out->b3;
        } else {
            out->b4 = out->b2;
        }
    }
    return 4;
}

int func_00160470(unsigned short *in, VecOut *out, unsigned char mode)
{
    if (mode == 1) {
        unsigned short w0 = in[0];
        unsigned short w1;
        short t;
        out->type = 1;
        out->b2 = w0 >> 8;
        out->b3 = w0;
        out->b4 = 255;
        out->s14 = 0;
        w1 = in[1];
        out->s6 = 0;
        t = (w1 >> 5) & 0x7f80;
        out->s6 = t;
        if (t & 0x400) {
            out->s6 = t | -1024;
        }
        out->s8 = 0;
        t = (w1 << 3) & 0x7f80;
        out->s8 = t;
        if (t & 0x400) {
            out->s8 = t | -1024;
        }
        out->s10 = 0;
        out->s12 = 0;
    }
    return 4;
}

int func_00160520(unsigned short *in, VecOut *out, unsigned char mode)
{
    if (mode == 1) {
        unsigned short w0 = in[0];
        out->type = 2;
        out->b2 = w0;
        out->b3 = w0;
        out->b4 = out->b3;
        out->s14 = 0;
        out->s6 = ((short *)in)[1];
        out->s8 = 0;
        out->s10 = 0;
        out->s12 = 0;
    }
    return 4;
}

int func_00160570(unsigned short *in, VecOut *out, unsigned char mode)
{
    if (mode == 1) {
        unsigned short w0 = in[0];
        unsigned short w1;
        unsigned short w2;
        short t;
        out->type = 1;
        out->b2 = w0 >> 8;
        out->b3 = w0;
        out->b4 = 255;
        out->s14 = 0;
        w1 = in[1];
        out->s6 = 0;
        t = (w1 >> 5) & 0x7f80;
        out->s6 = t;
        if (t & 0x400) {
            out->s6 = t | -1024;
        }
        out->s8 = 0;
        t = (w1 << 3) & 0x7f80;
        out->s8 = t;
        if (t & 0x400) {
            out->s8 = t | -1024;
        }
        w2 = in[2];
        out->s10 = 0;
        t = (w2 >> 6) & 0x3fc0;
        out->s10 = t;
        if (t & 0x200) {
            out->s10 = t | -512;
        }
        out->s12 = 0;
        t = (w2 << 2) & 0x3fc0;
        out->s12 = t;
        if (t & 0x200) {
            out->s12 = t | -512;
        }
    }
    return 6;
}

int func_00160680(unsigned short *in, VecOut *out, unsigned char mode)
{
    if (mode == 1) {
        unsigned short w0 = in[0];
        out->type = 2;
        out->b2 = w0;
        out->b3 = w0;
        out->b4 = out->b3;
        out->s14 = 0;
        out->s6 = ((short *)in)[1];
        out->s8 = 0;
        out->s10 = ((short *)in)[2];
        out->s12 = 0;
    }
    return 6;
}

int func_001606E0(unsigned short *in, VecOut *out, unsigned char mode)
{
    if (mode == 1) {
        unsigned short w0 = in[0];
        out->type = 3;
        out->b2 = w0 >> 8;
        out->b3 = w0;
        out->s14 = 0;
        out->s6 = ((short *)in)[1];
        out->s8 = 0;
        out->s10 = ((short *)in)[2];
        out->s12 = 0;
        if (out->s6 < 0) {
            out->b4 = out->b3;
        } else {
            out->b4 = out->b2;
        }
    }
    return 6;
}
