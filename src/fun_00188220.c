#include "symbols.h"

extern char *FUN_00189ec0(int v);

/* fun_00188220 0x188220, 112 bytes */
int FUN_00188220(char *a)
{
    char *p = FUN_00189ec0(*(int *)(a + 220));
    int r;
    if (*(unsigned short *)(a + 236) == 78) {
        r = 0;
    } else {
        unsigned char f = *(unsigned char *)(p + 22);
        if ((f & 1) && (f & 2)) {
            r = 0;
        } else {
            r = -1;
        }
    }
    return r;
}
