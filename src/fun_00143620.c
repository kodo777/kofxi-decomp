#include "symbols.h"

typedef struct { short *p; } Inner;
extern Inner *side_getOpponentPointTask(int);

/* FUN_00143620 0x143620, 288 bytes */
int FUN_00143620(char *a, int b)
{
    short d = (short)(int)((float)(unsigned int)b * *(float *)(a + 0x90));
    short *q;
    short e;
    int x;
    q = *(short **)((char *)side_getOpponentPointTask(*(int *)(a + 0xdc)) + 0x10);
    if (*(unsigned char *)(a + 0x8c) & 2) {
        x = *(short *)a;
        e = x + d;
    } else {
        x = *(short *)a;
        e = x - d;
    }
    if (e < x) {
        if (e > *q) goto zero;
        if (x < *q) goto zero;
        return 1;
    } else {
        if (x > *q) goto zero;
        if (e < *q) goto zero;
        return 1;
    }
zero:
    return 0;
}
