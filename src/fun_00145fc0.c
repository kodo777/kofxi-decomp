#include "symbols.h"

extern char *FUN_0018a010(int);
extern int bullet_initHoming(char *, int);

/* FUN_00145fc0 0x145FC0, 368 bytes */
#pragma push
#pragma opt_rebuildconditionals off
int FUN_00145fc0(char *obj, char *o, int arg)
{
    short *p = (short *)FUN_0018a010(*(int *)(o + 0xdc));
    int f = *((unsigned char *)p + 0x8c);
    short x = p[0];
    short y = p[1];
    x = (f & 2) ? (short)(x + *(short *)(o + 0x84) * *(float *)(o + 0x90))
                : (short)(x - *(short *)(o + 0x84) * *(float *)(o + 0x90));
    y = (f & 1) ? (short)(y + *(short *)(o + 0x86) * *(float *)(o + 0x94))
                : (short)(y - *(short *)(o + 0x86) * *(float *)(o + 0x94));
    *(short *)(o + 0x88) = x;
    *(short *)(o + 0x8a) = y;
    bullet_initHoming(o, arg);
    return 0;
}
#pragma pop
