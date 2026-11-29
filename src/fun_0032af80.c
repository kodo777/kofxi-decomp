#include "symbols.h"

extern int obj_scriptRequest(char *obj, unsigned short v);
extern char *FUN_001559f0(int r);

/* FUN_0032af80 0x32AF80, 112 bytes */
int FUN_0032af80(unsigned short *a, unsigned char *b, int r)
{
    if (!(b[0x274] & 2)) {
        unsigned short v = a[0];
        if (*(int *)(FUN_001559f0(r) + 0x2c0) & 1) {
            obj_scriptRequest((char *)b, v);
        }
    }
    return 1;
}

int FUN_0032afe0(void)
{
    return 6;
}
