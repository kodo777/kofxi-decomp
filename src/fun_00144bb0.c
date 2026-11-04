#include "symbols.h"

extern int stage_outcode(char *p);
extern int cam_outcode(char *p);
extern int FUN_00143850(char *p, unsigned short v);

/* FUN_00144bb0 0x144BB0, 128 bytes */
int FUN_00144bb0(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    if (a[1] != 0) {
        if ((unsigned short)stage_outcode(b)) {
            FUN_00143850(b, v);
        }
    } else if ((unsigned short)cam_outcode(b)) {
        FUN_00143850(b, v);
    }
    return 2;
}
