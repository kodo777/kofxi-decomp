#include "symbols.h"

extern int FUN_00142170(char *p);
extern int FUN_001421f0(char *p);
extern int FUN_00143850(char *p, unsigned short v);

/* FUN_00144bb0 0x144BB0, 128 bytes */
int FUN_00144bb0(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    if (a[1] != 0) {
        if ((unsigned short)FUN_00142170(b)) {
            FUN_00143850(b, v);
        }
    } else if ((unsigned short)FUN_001421f0(b)) {
        FUN_00143850(b, v);
    }
    return 2;
}
