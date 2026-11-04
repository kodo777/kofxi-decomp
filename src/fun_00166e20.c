#include "symbols.h"

extern int FUN_00171ab0(int a);
extern int FUN_00166eb0(int a, int b, int c);
extern int FUN_00167020(int a, int b, int c);

/* FUN_00166e20 0x166E20, 144 bytes */
int FUN_00166e20(int a, unsigned short *b)
{
    int r;
    int f = 0;
    r = FUN_00171ab0(*(int *)(a + 0xdc));
    if (b[2] < 35) {
        if (b[7] & 0x100) {
            f = 1;
        }
        if (FUN_00166eb0(r, *(unsigned char *)((char *)b + 10), f) != 0) {
            return 1;
        }
        return 0;
    }
    return FUN_00167020(r, (b[2] - 35) & 0xff, *(unsigned char *)((char *)b + 10));
}
