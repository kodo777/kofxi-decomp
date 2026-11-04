#include "symbols.h"

extern int FUN_0032a740(char *p);
extern int FUN_0032a850(char *obj, unsigned short v);

/* FUN_0032add0 0x32ADD0, 144 bytes */
int FUN_0032add0(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    unsigned short n = a[1];
    char *p;
    if (n != 0) {
        n = n - 1;
    }
    p = b + 0x124;
    if (FUN_0032a740(p)) {
        if (n > *(unsigned char *)(p + 17)) {
        } else {
            FUN_0032a850(b, v);
        }
    }
    return 2;
}
