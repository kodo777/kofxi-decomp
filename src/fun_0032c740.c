#include "symbols.h"

extern int FUN_00323b40(unsigned short a, int b);
extern int FUN_0032a850(char *obj, unsigned short v);

/* fun_0032c740 0x32C740, 80 bytes */
int FUN_0032c740(unsigned short *p, char *obj)
{
    unsigned short a = p[0];
    if (FUN_00323b40(p[1], 1)) {
        FUN_0032a850(obj, a);
    }
    return 2;
}
