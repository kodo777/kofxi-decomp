#include "symbols.h"

typedef struct { short *p; } Inner;
extern Inner *FUN_00189f60(int);

/* FUN_00143740 0x143740, 272 bytes */
int FUN_00143740(Actor *a, char *b)
{
    short lim = (short)(int)((float)(unsigned int)*(unsigned short *)(b + 2) * a->f090);
    short *q = *(short **)((char *)FUN_00189f60(a->id) + 0x10);
    short d;
    if (a->b8c & 2)
        d = *q - a->s000;
    else
        d = a->s000 - *q;
    if (lim < 0) {
        if (d <= lim) return 1;
    } else {
        if (d >= lim) return 1;
    }
    return 0;
}
