#include "symbols.h"

extern char *FUN_00189ec0(int v);
extern short FUN_00188220(char *a);
extern short FUN_001601a0(char *p);

/* FUN_00188170 0x188170, 176 bytes */
int FUN_00188170(char *a)
{
    unsigned char *p = (unsigned char *)FUN_00189ec0(*(int *)(a + 220));
    if (FUN_00188220(a) != 0) {
        return -1;
    }
    if (p[22] & 1) {
        if (p[22] & 2) {
            a[246] = 6;
            return -1;
        }
    }
    if (FUN_001601a0(a + 616) == 0) {
        return -1;
    }
    a[246] = 6;
    return 148;
}
