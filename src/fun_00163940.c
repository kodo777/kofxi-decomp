#include "symbols.h"

extern int FUN_001635f0(unsigned a, unsigned char b);
extern char *FUN_00189fe0(int a);
extern void FUN_0018b4f0(char *);
extern short FUN_00149df0(char *);
extern void FUN_0016af30(char *);
extern void FUN_001637f0(int);

/* FUN_00163940 0x163940, 272 bytes */
void FUN_00163940(int arg)
{
    char *p;
    char *o;
    short r;
    int t = *(int *)(arg + 16);

    o = *(char **)(FUN_001635f0(*(unsigned *)(t + 220), *(unsigned char *)(t + 1521)) + 16);
    p = FUN_00189fe0(*(int *)(o + 220));
    FUN_0018b4f0(o);
    *(short *)o = *(short *)p;
    *(int *)(o + 72) = 0;
    *(unsigned char *)(o + 140) = *(unsigned char *)(p + 140);
    r = FUN_00149df0(o);
    if (r != -1) {
        *(unsigned short *)(o + 240) = r;
        FUN_0016af30(o);
    } else {
        if (*(unsigned short *)(o + 242) != 0xffff) {
            *(unsigned short *)(o + 240) = *(unsigned short *)(o + 242);
            FUN_0016af30(o);
        }
        if (*(unsigned *)(p + 1164) & 0x8000) {
            *(unsigned *)(o + 624) |= 4;
            *(unsigned short *)(o + 932) |= 0x80;
        } else {
            *(unsigned *)(o + 624) &= ~4;
            *(unsigned short *)(o + 932) &= ~0x80;
            scene_change(FUN_001637f0, arg);
        }
    }
}
