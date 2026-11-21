/* NON-MATCHING best attempt: best 93.0%: x,y lh hoisted above flag lbu (target lbu a1 first, x=a0,y=v1; ours flag=a0,x=v1,y=a1) plus an extra dsll32/dsra32 copy of nx at the join; tried local order, no locals, short* /char* base, int x/y, in-place short x+=/-= (x reused as result), ternaries with (short) casts - all compile identically 93.0%; untried: struct type for p/o, flag as int/bitfield, helper inline per axis */
#include "symbols.h"

extern char *FUN_0018a010(int);
extern int FUN_00142bb0(char *, int);

/* FUN_00145fc0 0x145FC0, 368 bytes */
int FUN_00145fc0(char *obj, char *o, int arg)
{
    short *p = (short *)FUN_0018a010(*(int *)(o + 0xdc));
    unsigned char f = *((unsigned char *)p + 0x8c);
    short x = p[0];
    short y = p[1];
    x = (f & 2) ? (short)(x + *(short *)(o + 0x84) * *(float *)(o + 0x90))
                : (short)(x - *(short *)(o + 0x84) * *(float *)(o + 0x90));
    y = (f & 1) ? (short)(y + *(short *)(o + 0x86) * *(float *)(o + 0x94))
                : (short)(y - *(short *)(o + 0x86) * *(float *)(o + 0x94));
    *(short *)(o + 0x88) = x;
    *(short *)(o + 0x8a) = y;
    FUN_00142bb0(o, arg);
    return 0;
}
