#include "symbols.h"

extern int FUN_001635f0(unsigned a, unsigned char b);
extern void FUN_0018b4f0(char *);
extern short FUN_00149df0(char *);
extern void FUN_0016af30(char *);
extern void FUN_00163630(char *);

/* FUN_00163a50 0x163a50, 304 bytes */
void FUN_00163a50(int arg)
{
    char *o;
    short r;
    int t = *(int *)(arg + 16);

    o = *(char **)(FUN_001635f0(*(unsigned *)(t + 220), *(unsigned char *)(t + 1521)) + 16);
    FUN_00189f20(*(unsigned *)(o + 220));
    FUN_0018b4f0(o);
    *(unsigned *)(o + 624) |= 4;
    *(unsigned short *)(o + 932) |= 0x80;
    FUN_00163630(o);
    r = FUN_00149df0(o);
    if (r != -1) {
        *(unsigned short *)(o + 240) = r;
        FUN_0016af30(o);
    } else {
        if (*(signed char *)(o + 1404) == 0) {
            *(unsigned *)(o + 624) |= 4;
            *(unsigned short *)(o + 932) |= 0x80;
            if (!(*(unsigned *)(o + 1172) & 0x10000))
                *(unsigned short *)(o + 242) = 11;
            *(unsigned *)(o + 1172) |= 0x10000;
        } else {
            signed char c = *(signed char *)(o + 1404) - 1;
            *(signed char *)(o + 1404) = c;
            if (c & 2)
                *(unsigned *)(o + 624) &= ~4;
            else
                *(unsigned *)(o + 624) |= 4;
        }
        if (*(unsigned short *)(o + 242) != 0xffff) {
            *(unsigned short *)(o + 240) = *(unsigned short *)(o + 242);
            FUN_0016af30(o);
        }
    }
}
