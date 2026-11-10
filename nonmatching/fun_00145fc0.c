/* NON-MATCHING best attempt: best 93.0%: loads of x,y hoisted above flag lbu and nx/ny regs differ (target flag=a1,x=a0,y=v1, nx reuses a0); tried local order, no locals, short* /char* base, int x/y */
#include "symbols.h"

extern char *FUN_0018a010(int);
extern int FUN_00142bb0(char *, int);

/* FUN_00145fc0 0x145FC0, 368 bytes */
int FUN_00145fc0(char *obj, char *o, int arg)
{
    short *p = (short *)FUN_0018a010(*(int *)(o + 0xdc));
    short nx, ny;
    unsigned char f = *((unsigned char *)p + 0x8c);
    int x = p[0];
    int y = p[1];
    if (f & 2) {
        nx = x + *(short *)(o + 0x84) * *(float *)(o + 0x90);
    } else {
        nx = x - *(short *)(o + 0x84) * *(float *)(o + 0x90);
    }
    if (f & 1) {
        ny = y + *(short *)(o + 0x86) * *(float *)(o + 0x94);
    } else {
        ny = y - *(short *)(o + 0x86) * *(float *)(o + 0x94);
    }
    *(short *)(o + 0x88) = nx;
    *(short *)(o + 0x8a) = ny;
    FUN_00142bb0(o, arg);
    return 0;
}
