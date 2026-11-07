#include "symbols.h"

extern short *FUN_0018a040(int idx);
extern float math_fabsf(float x);
extern void FUN_0031fb80(short v);

/* FUN_0031fd50 0x31FD50, 176 bytes */
void FUN_0031fd50(void)
{
    short *a = FUN_0018a040(0);
    short *b = FUN_0018a040(1);
    int d = (int)(math_fabsf((float)(*a - *b)) / 2.0f);
    int r;
    if (*a < *b) {
        r = (short)(*a + d);
    } else {
        r = (short)(*b + d);
    }
    FUN_0031fb80(r);
}
